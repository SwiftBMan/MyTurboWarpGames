"""从原版资产还原 LevelSelect 3D 字标（LogoPart1/2/3）的静态几何。

事实来源：
  * LevelSelect.unity：Logo 的层级、SkinnedMeshRenderer 的 m_Bones 顺序；
  * Mesh/LogoPart*.asset：m_BindPose（每根骨骼的绑定逆矩阵）；
  * Mesh/LogoPart*.glb：POSITION / JOINTS_0 / WEIGHTS_0（AssetRipper 导出，顶点 x 已取反）；
  * AnimationClip/T-Pose_002.anim：LogoArmature 的绑定姿态关键帧。

为什么用 T-Pose_002 而不是场景里保存的局部变换：场景 YAML 里的骨骼局部变换是
**散开**状态（17 根骨骼与 T-Pose_002 不一致），直接蒙皮会得到一堆漂浮笔画；
T-Pose_002 的首帧能让 26 根骨骼的 skinning 矩阵收敛到同一个刚体变换，蒙皮结果
正好拼出完整的 "MONUMENT VALLEY"（见 tools 的验证闭环与交付说明）。

蒙皮公式：v_world = Σ w_i · (boneWorld_i · bindPose_i · v_mesh)
输出坐标是 GLB 空间（与 LevelSelect.glb 一致，x 轴取反）。
"""
import json
import re
import struct
from pathlib import Path

import numpy as np

from mvpaths import IL2CPP_ASSETS as ASSETS

SCENE = ASSETS / "Scenes" / "Final" / "LevelSelect.unity"
ANIM = ASSETS / "AnimationClip" / "T-Pose_002.anim"
MESH_DIR = ASSETS / "Mesh"
MESH_GLB = ASSETS.parents[2] / "AssetRipper_Export" / "Assets" / "Mesh"
LOGO_ROOT = "LEVELSELECTTOY/LookAt0_High/45_Toggle/Tilt/Offset/Logo/Default"
PARTS = ("LogoPart1", "LogoPart2", "LogoPart3")


# ---------------------------------------------------------------- 场景 YAML
def _field(body, key, default=None):
    m = re.search(r"^\s+%s: (.+)$" % re.escape(key), body, flags=re.M)
    return m.group(1).strip() if m else default


def _vec(body, key):
    m = re.search(r"%s: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}" % re.escape(key), body)
    return tuple(float(x) for x in m.groups()) if m else None


def _quat(body, key):
    m = re.search(r"%s: \{x: ([^,]+), y: ([^,]+), z: ([^,]+), w: ([^}]+)\}" % re.escape(key), body)
    return tuple(float(x) for x in m.groups()) if m else None


def _ref(body, key):
    m = re.search(r"%s: \{fileID: (\d+)\}" % re.escape(key), body)
    return int(m.group(1)) if m else None


def load_scene(path):
    text = Path(path).read_text(encoding="utf-8", errors="replace")
    parts = re.split(r"^--- !u!(\d+) &(\d+)\n", text, flags=re.M)
    docs, gos, tfs = {}, {}, {}
    for k in range(1, len(parts), 3):
        cls, fid, body = int(parts[k]), int(parts[k + 1]), parts[k + 2]
        docs[fid] = (cls, body)
        if cls == 1:
            gos[fid] = {"name": _field(body, "m_Name"),
                        "active": _field(body, "m_IsActive") == "1",
                        "components": [int(x) for x in
                                       re.findall(r"component: \{fileID: (\d+)\}", body)]}
        elif cls in (4, 224):
            tfs[fid] = {"go": _ref(body, "m_GameObject"), "parent": _ref(body, "m_Father"),
                        "pos": _vec(body, "m_LocalPosition"),
                        "rot": _quat(body, "m_LocalRotation"),
                        "scale": _vec(body, "m_LocalScale")}
    return docs, gos, tfs


DOCS, GOS, TFS = load_scene(SCENE)
GO_OF_TF = {t["go"]: i for i, t in TFS.items()}


def path_of(tfid):
    names = []
    cur = tfid
    while cur is not None and cur in TFS:
        g = GOS.get(TFS[cur]["go"])
        names.append(g["name"] if g else "?")
        cur = TFS[cur]["parent"]
    return "/".join(reversed(names))


def _qmat(q):
    x, y, z, w = q
    M = np.array([
        [1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
        [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
        [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])
    return M


def local_mat(t):
    p = t["pos"] or (0.0, 0.0, 0.0)
    r = t["rot"] or (0.0, 0.0, 0.0, 1.0)
    s = t["scale"] or (1.0, 1.0, 1.0)
    M = np.eye(4)
    M[:3, :3] = _qmat(r) * np.asarray(s)[None, :]
    M[:3, 3] = p
    return M


def world(tfid):
    M = np.eye(4)
    chain = []
    cur = tfid
    while cur is not None and cur in TFS:
        chain.append(TFS[cur])
        cur = TFS[cur]["parent"]
    for t in reversed(chain):
        M = M @ local_mat(t)
    return M


# ---------------------------------------------------------------- T-Pose 关键帧
def _anim_curves(path):
    text = Path(path).read_text(encoding="utf-8", errors="replace")
    out = {"pos": {}, "rot": {}, "scl": {}}
    for key, tag in (("rot", "m_RotationCurves"), ("pos", "m_PositionCurves"),
                     ("scl", "m_ScaleCurves")):
        if tag not in text:
            continue
        seg = text.split(tag, 1)[1]
        cut = re.search(r"\n  m_[A-Za-z]+:", seg)
        if cut:
            seg = seg[:cut.start()]
        for m in re.finditer(r"- curve:\n(.*?)\n    path: ([^\n]+)", seg, flags=re.S):
            k = re.search(r"time: [^\n]+\n\s+value: \{([^}]+)\}", m.group(1))
            if not k:
                continue
            vals = dict(re.findall(r"(\w): ([^\s,]+)", k.group(1)))
            out[key][m.group(2)] = [float(vals[c]) for c in ("x", "y", "z", "w")
                                    if c in vals]
    return out


CURVES = _anim_curves(ANIM)

ROOT_TF = next(t for t in TFS if path_of(t).endswith(LOGO_ROOT))
ROOT_W = world(ROOT_TF)


def _rel(tfid):
    p = path_of(tfid)
    return p[p.find(LOGO_ROOT) + len(LOGO_ROOT) + 1:]


def _anim_local(tfid):
    rp = _rel(tfid)
    t = TFS[tfid]
    M = np.eye(4)
    M[:3, :3] = _qmat(CURVES["rot"].get(rp, t["rot"] or (0, 0, 0, 1))) * \
        np.asarray(CURVES["scl"].get(rp, t["scale"] or (1, 1, 1)))[None, :]
    M[:3, 3] = CURVES["pos"].get(rp, t["pos"] or (0, 0, 0))
    return M


def _world_anim(tfid):
    chain = []
    cur = tfid
    while cur is not None:
        chain.append(cur)
        if cur == ROOT_TF:
            break
        cur = TFS[cur]["parent"]
    M = ROOT_W
    for t in reversed(chain[:-1]):
        M = M @ _anim_local(t)
    return M


# ---------------------------------------------------------------- 网格 + 蒙皮
def _guid_map():
    out = {}
    for p in MESH_DIR.glob("*.asset.meta"):
        m = re.search(r"guid: (\w+)", p.read_text(encoding="utf-8", errors="replace"))
        if m:
            out[m.group(1)] = p.name[:-len(".asset.meta")]
    return out


GUID = _guid_map()


def _bindposes(asset):
    text = (MESH_DIR / (asset + ".asset")).read_text(encoding="utf-8", errors="replace")
    body = text.split("m_BindPose:", 1)[1]
    mats = []
    for m in re.finditer(r"- e00: .*?e33: [^\s]+", body, flags=re.S):
        e = {k: float(v) for k, v in re.findall(r"(e\d\d): ([^\s]+)", m.group(0))}
        mats.append(np.array([[e["e%d%d" % (r, c)] for c in range(4)] for r in range(4)]))
    return mats


_CT = {5120: ("b", 1), 5121: ("B", 1), 5122: ("h", 2), 5123: ("H", 2),
       5125: ("I", 4), 5126: ("f", 4)}
_NC = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}


def _read_glb(path):
    data = Path(path).read_bytes()
    off, js, bn = 12, None, None
    while off < len(data):
        clen, ctype = struct.unpack_from("<II", data, off)
        chunk = data[off + 8:off + 8 + clen]
        if ctype == 0x4E4F534A:
            js = json.loads(chunk.decode("utf-8"))
        elif ctype == 0x004E4942:
            bn = chunk
        off += 8 + clen
    return js, bn


def _accessor_reader(js, bn):
    acc, bvs = js["accessors"], js["bufferViews"]

    def read(i):
        a = acc[i]
        bv = bvs[a["bufferView"]]
        fmt, sz = _CT[a["componentType"]]
        n = _NC[a["type"]]
        stride = bv.get("byteStride") or sz * n
        base = bv.get("byteOffset", 0) + a.get("byteOffset", 0)
        rows = []
        for k in range(a["count"]):
            rows.append(struct.unpack_from("<" + fmt * n, bn, base + k * stride))
        return rows
    return read


def _renderer(gid):
    for c in GOS[gid]["components"]:
        cls, body = DOCS.get(c, (None, ""))
        if cls == 137:
            guid = re.search(r"m_Mesh: \{fileID: \d+, guid: (\w+)", body).group(1)
            block = re.search(r"m_Bones:\s*\n((?:\s*- \{fileID: \d+\}\n)+)", body).group(1)
            bones = [int(x) for x in re.findall(r"fileID: (\d+)", block)]
            return guid, bones
    return None, None


def part_geometry(part):
    """返回该 LogoPart 在 GLB 空间的顶点与三角索引（已蒙皮到 T-Pose 姿态）。"""
    gid = next(g for g, v in GOS.items()
               if v["name"] == part and path_of(GO_OF_TF[g]).endswith(LOGO_ROOT + "/" + part))
    guid, bones = _renderer(gid)
    asset = GUID[guid]
    bp = _bindposes(asset)
    js, bn = _read_glb(MESH_GLB / (asset + ".glb"))
    rd = _accessor_reader(js, bn)
    prim = js["meshes"][0]["primitives"][0]
    pos = rd(prim["attributes"]["POSITION"])
    joints = rd(prim["attributes"]["JOINTS_0"])
    weights = rd(prim["attributes"]["WEIGHTS_0"])
    idx = [t[0] for t in rd(prim["indices"])]
    assert len(bp) == len(bones), (asset, len(bp), len(bones))
    BW = [_world_anim(b) for b in bones]
    skin = [BW[j] @ bp[j] for j in range(len(bones))]
    verts = []
    for k, p in enumerate(pos):
        v = np.array([-p[0], p[1], p[2], 1.0])
        acc = np.zeros(3)
        for j in range(4):
            w = float(weights[k][j])
            if w > 0.0:
                acc += w * (skin[int(joints[k][j])] @ v)[:3]
        verts.append((-acc[0], acc[1], acc[2]))
    tris = [(idx[t], idx[t + 1], idx[t + 2]) for t in range(0, len(idx), 3)]
    return verts, tris


def logo_parts():
    return {p: part_geometry(p) for p in PARTS}
