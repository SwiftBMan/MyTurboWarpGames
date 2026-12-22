"""Parse Unity YAML scene/mesh/clip for Ida; shared by diagnostics and baker."""
import re, os, math
import numpy as np

from mvpaths import UNITY_ASSETS
ROOT = str(UNITY_ASSETS)
SCENE = os.path.join(ROOT, r"Scenes\Final\Prelude Export\Prelude Export.unity")
MESH = os.path.join(ROOT, r"Mesh\Ida.asset")
CLIPS = os.path.join(ROOT, "AnimationClip")


def split_docs(path):
    """Return list of (classid, fileid, [lines])"""
    docs = []
    cur = None
    with open(path, "r", encoding="utf-8", errors="replace") as f:
        for line in f:
            m = re.match(r"^--- !u!(\d+) &(-?\d+)", line)
            if m:
                if cur:
                    docs.append(cur)
                cur = (int(m.group(1)), int(m.group(2)), [])
            elif cur:
                cur[2].append(line.rstrip("\n"))
    if cur:
        docs.append(cur)
    return docs


NUM = r"-?\d+(?:\.\d*)?(?:[eE][+-]?\d+)?"


def _vec(s):
    # "{x: 1, y: 2, z: 3}" or "{x: .., y: .., z: .., w: ..}"
    return {k: float(v) for k, v in re.findall(r"(\w+):\s*(" + NUM + ")", s)}


def _ref(s):
    m = re.search(r"fileID:\s*(-?\d+)", s)
    return int(m.group(1)) if m else 0


def parse_scene(path):
    gos, trs = {}, {}
    for cid, fid, lines in split_docs(path):
        if cid == 1:  # GameObject
            name = None
            comps = []
            in_comp = False
            for ln in lines:
                if ln.startswith("  m_Component:"):
                    in_comp = True
                    continue
                if in_comp:
                    m = re.match(r"^  - component: \{fileID: (-?\d+)\}", ln)
                    if m:
                        comps.append(int(m.group(1)))
                        continue
                    if not ln.startswith("  - ") and not ln.startswith("    "):
                        in_comp = False
                m = re.match(r"^  m_Name: (.*)$", ln)
                if m:
                    name = m.group(1).strip()
            gos[fid] = {"name": name, "comps": comps}
        elif cid == 4:  # Transform
            d = {}
            children = []
            in_ch = False
            for ln in lines:
                if ln.startswith("  - {fileID:") and in_ch:
                    m = re.match(r"^  - \{fileID: (-?\d+)\}", ln)
                    if m:
                        children.append(int(m.group(1)))
                    continue
                in_ch = False
                if ln.startswith("  m_LocalRotation:"):
                    d["rot"] = _vec(ln)
                elif ln.startswith("  m_LocalPosition:"):
                    d["pos"] = _vec(ln)
                elif ln.startswith("  m_LocalScale:"):
                    d["scl"] = _vec(ln)
                elif ln.startswith("  m_Children:"):
                    in_ch = True
                elif ln.startswith("  m_Father:"):
                    d["father"] = _ref(ln)
                elif ln.startswith("  m_GameObject:"):
                    d["go"] = _ref(ln)
            d["children"] = children
            trs[fid] = d
    return gos, trs


def quat_to_mat(x, y, z, w):
    n = math.sqrt(x * x + y * y + z * z + w * w) or 1.0
    x, y, z, w = x / n, y / n, z / n, w / n
    return np.array([
        [1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
        [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
        [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)],
    ], dtype=np.float64)


def trs_matrix(t):
    M = np.eye(4)
    R = quat_to_mat(t.get("rot", {}).get("x", 0), t.get("rot", {}).get("y", 0),
                    t.get("rot", {}).get("z", 0), t.get("rot", {}).get("w", 1))
    s = t.get("scl", {})
    S = np.diag([s.get("x", 1), s.get("y", 1), s.get("z", 1)])
    M[:3, :3] = R @ S
    p = t.get("pos", {})
    M[:3, 3] = [p.get("x", 0), p.get("y", 0), p.get("z", 0)]
    return M


def world_matrix(trs, tid, cache):
    if tid in cache:
        return cache[tid]
    t = trs.get(tid)
    if t is None:
        return np.eye(4)
    f = t.get("father", 0)
    M = (world_matrix(trs, f, cache) if f and f in trs else np.eye(4)) @ trs_matrix(t)
    cache[tid] = M
    return M


def node_path(trs, gos, tid):
    parts = []
    cur = tid
    guard = 0
    while cur and cur in trs and guard < 200:
        g = trs[cur].get("go")
        parts.append(gos.get(g, {}).get("name", "?"))
        cur = trs[cur].get("father", 0)
        guard += 1
    return "/".join(reversed(parts))


def find_ida_renderer(scene_path, ida_mesh_guid):
    """Locate SkinnedMeshRenderer whose mesh guid matches; return doc lines."""
    txt = open(scene_path, "r", encoding="utf-8", errors="replace").read()
    blocks = re.split(r"^(?=--- !u!)", txt, flags=re.M)
    for b in blocks:
        if not b.startswith("--- !u!137 &"):
            continue
        if ida_mesh_guid in b:
            return b
    return None


def parse_renderer(block):
    bones = []
    mats = []
    mesh = None
    in_bones = in_mats = False
    for ln in block.splitlines():
        if ln.startswith("  m_Materials:"):
            in_mats = True; in_bones = False; continue
        if ln.startswith("  m_Bones:"):
            in_bones = True; in_mats = False; continue
        if in_bones:
            m = re.match(r"^  - \{fileID: (-?\d+)\}", ln)
            if m:
                bones.append(int(m.group(1))); continue
            in_bones = False
        if in_mats:
            m = re.match(r"^  - \{fileID: \d+, guid: (\w+)", ln)
            if m:
                mats.append(m.group(1)); continue
            in_mats = False
        m = re.match(r"^  m_Mesh: \{fileID: \d+, guid: (\w+)", ln)
        if m:
            mesh = m.group(1)
    return {"bones": bones, "materials": mats, "mesh": mesh}


# ---------------- mesh ----------------

FMT_SIZE = {0: 4, 1: 2, 2: 1, 3: 1}


def parse_mesh(path):
    docs = split_docs(path)
    cid, fid, lines = docs[0]
    n = len(lines)
    out = {"submeshes": [], "bindpose": [], "skin": []}

    def find(pred, start=0):
        for k in range(start, n):
            if pred(lines[k]):
                return k
        return n

    def section_end(start, indent="  "):
        k = start + 1
        while k < n:
            ln = lines[k]
            if ln[:len(indent)] == indent and ln[len(indent):len(indent) + 1] not in (" ", "-"):
                return k
            k += 1
        return n

    # submeshes
    s = find(lambda x: x.startswith("  m_SubMeshes:"))
    e = section_end(s)
    sm = {}
    for k in range(s + 1, e):
        t = lines[k].strip().lstrip("- ")
        m = re.match(r"(\w+):\s*(-?\d+)\s*$", t)
        if m:
            sm[m.group(1)] = int(m.group(2))
    for k in range(s + 1, e):
        if lines[k].startswith("  - "):
            out["submeshes"].append({})
    # regroup by entries
    out["submeshes"] = []
    cur = None
    for k in range(s + 1, e):
        ln = lines[k]
        if ln.startswith("  - "):
            cur = {}
            out["submeshes"].append(cur)
            ln = "    " + ln[4:]
        t = ln.strip()
        m = re.match(r"(\w+):\s*(-?\d+)\s*$", t)
        if m and cur is not None:
            cur[m.group(1)] = int(m.group(2))

    # bindpose
    s = find(lambda x: x.startswith("  m_BindPose:"))
    e = section_end(s)
    cur = None
    for k in range(s + 1, e):
        t = lines[k].strip()
        if t.startswith("- "):
            cur = []
            out["bindpose"].append(cur)
            t = t[2:]
        m = re.match(r"e(\d)(\d):\s*(-?" + r"[\d.]+(?:[eE][+-]?\d+)?)", t)
        if m and cur is not None:
            cur.append((int(m.group(1)), int(m.group(2)), float(m.group(3))))

    # vertex data
    s = find(lambda x: x.startswith("  m_VertexData:"))
    e = section_end(s)
    chan = None
    k = s + 1
    while k < e:
        t = lines[k].strip()
        if t.startswith("m_VertexCount:"):
            out["vcount"] = int(t.split(":")[1])
        elif t.startswith("m_Channels:"):
            chan = []
            k += 1
            while k < e and lines[k].startswith("    - "):
                d = {}
                while k < e and (lines[k].startswith("    - ") or lines[k].startswith("      ")):
                    tt = lines[k].strip().lstrip("- ").strip()
                    mm = re.match(r"(\w+):\s*(-?\d+)\s*$", tt)
                    if mm:
                        d[mm.group(1)] = int(mm.group(2))
                    k += 1
                    if not (k < e and lines[k].startswith("      ")):
                        break
                chan.append(d)
            continue
        elif t.startswith("_typelessdata:"):
            out["raw"] = bytes.fromhex(t.split(":", 1)[1].strip())
        k += 1

    # skin
    s = find(lambda x: x.startswith("  m_Skin:"))
    e = section_end(s)
    flat = []
    for k in range(s + 1, e):
        t = lines[k].strip().lstrip("- ").strip()
        mm = re.match(r"(weight|boneIndex)\[(\d)\]:\s*(" + r"-?[\d.]+(?:[eE][+-]?\d+)?" + ")", t)
        if mm:
            flat.append((mm.group(1), int(mm.group(2)), float(mm.group(3))))
    for k in range(0, len(flat), 8):
        d = {}
        for nm, idx, val in flat[k:k + 8]:
            d[nm + str(idx)] = val
        out["skin"].append(d)

    ib = find(lambda x: x.startswith("  m_IndexBuffer:"))
    if ib < n:
        out["index_hex"] = lines[ib].split(":", 1)[1].strip()

    out["channels"] = chan
    out["vcount"] = out.get("vcount", 0)
    bps = []
    for bp in out["bindpose"]:
        M = np.zeros((4, 4))
        for r, c, v in bp:
            M[r, c] = v
        bps.append(M)
    out["bindposelist"] = bps
    return out


def decode_streams(m, stride_streams=None):
    """Split typelessdata into per-stream arrays."""
    raw = m["raw"]
    vc = m["vcount"]
    # stream sizes
    stream_bytes = {}
    for ch in m["channels"]:
        if ch.get("dimension", 0) == 0:
            continue
        sz = FMT_SIZE[ch["format"]] * ch["dimension"]
        st = ch["stream"]
        stream_bytes[st] = max(stream_bytes.get(st, 0), ch["offset"] + sz)
    # streams are stored sequentially
    out = {}
    off = 0
    for st in sorted(stream_bytes):
        size = stream_bytes[st]
        arr = np.frombuffer(raw[off:off + size * vc], dtype=np.uint8).reshape(vc, size)
        out[st] = arr
        off += size * vc
    chans = []
    for ch in m["channels"]:
        if ch.get("dimension", 0) == 0:
            continue
        st = ch["stream"]; off_c = ch["offset"]; dim = ch["dimension"]
        if ch["format"] == 0:
            a = out[st][:, off_c:off_c + 4 * dim].copy().view(np.float32).reshape(vc, dim)
        else:
            a = out[st][:, off_c:off_c + FMT_SIZE[ch["format"]] * dim]
        chans.append((st, off_c, ch["format"], dim, a))
    return chans


# ---------------- animation clip ----------------

def parse_clip(path):
    docs = split_docs(path)
    cid, fid, lines = docs[0]
    clips = {"rot": [], "pos": [], "scl": [], "euler": []}
    cur_kind = None
    i = 0
    n = len(lines)
    while i < n:
        ln = lines[i]
        m = re.match(r"^  m_(Rotation|Position|Scale|Euler)Curves:", ln)
        if m:
            cur_kind = {"Rotation": "rot", "Position": "pos", "Scale": "scl", "Euler": "euler"}[m.group(1)]
            i += 1
            # each entry: "  - curve:" ... then "    path: xxx"
            while i < n and lines[i].startswith("  - "):
                keys = []
                pth = None
                attr = None
                i += 1
                in_curve = True
                while i < n and (lines[i].startswith("      ") or lines[i].startswith("    ")):
                    s = lines[i].strip()
                    mm = re.match(r"time:\s*(-?[\d.eE+-]+)", s)
                    if mm:
                        t = float(mm.group(1)); val = None
                        i += 1
                        while i < n and (lines[i].startswith("        ") or lines[i].startswith("      ") and "value" in lines[i]):
                            s2 = lines[i].strip()
                            mv = re.match(r"value:\s*(\{.*\}|-?[\d.eE+-]+)", s2)
                            if mv:
                                v = mv.group(1)
                                if v.startswith("{"):
                                    val = _vec(v)
                                else:
                                    val = float(v)
                                break
                            i += 1
                        keys.append((t, val))
                        continue
                    mp = re.match(r"path:\s*(.*)$", s)
                    if mp:
                        pth = mp.group(1).strip()
                    ma = re.match(r"attribute:\s*(.*)$", s)
                    if ma:
                        attr = ma.group(1).strip()
                    i += 1
                if pth is not None and keys:
                    clips[cur_kind].append({"path": pth, "attr": attr, "keys": keys})
            continue
        i += 1
    # duration
    d = 0.0
    for k in ("rot", "pos", "scl"):
        for c in clips[k]:
            if c["keys"]:
                d = max(d, c["keys"][-1][0])
    clips["duration"] = d
    return clips
