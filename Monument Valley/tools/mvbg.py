"""Prelude 背景/结构解析库（原版资产 -> 网格 + 世界矩阵 + 材质参数）。
供离线渲染原型与导出脚本共用；只读原版资产，不做任何视觉推断。
"""
import binascii
import math
import re
from pathlib import Path

import numpy as np

ROOT = Path(r"c:\Users\kifary\Desktop\MyTurboWarpGames\Monument Valley\iOS"
            r"\AssetRipper_UnityProject_IL2CPP\ExportedProject\Assets")
SCENE = ROOT / "Scenes" / "Final" / "Prelude Export" / "Prelude Export.unity"
MESHDIR = ROOT / "Mesh"
TEXDIR = ROOT / "Texture2D"
MATDIR = ROOT / "Material"

_text = SCENE.read_text(encoding="utf-8", errors="replace")
DOCS = {}
for _m in re.finditer(r"^--- !u!(\d+) &(-?\d+).*$", _text, re.M):
    _s = _m.end()
    _nx = _text.find("\n--- !u!", _s)
    DOCS[_m.group(2)] = (int(_m.group(1)), _text[_s:_nx if _nx != -1 else len(_text)])


def field(body, name, default=None):
    m = re.search(r"^\s*%s: (.*)$" % re.escape(name), body, re.M)
    return m.group(1).strip() if m else default


def vec(body, name):
    m = re.search(r"%s: \{x: ([-\d.eE]+), y: ([-\d.eE]+), z: ([-\d.eE]+)"
                  r"(?:, w: ([-\d.eE]+))?\}" % name, body)
    return [float(x) for x in m.groups() if x is not None] if m else None


def qmat(q):
    x, y, z, w = q
    n = math.sqrt(x * x + y * y + z * z + w * w) or 1.0
    x, y, z, w = x / n, y / n, z / n, w / n
    return [[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
            [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
            [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]]


def mat4(pos, rot, scl):
    R = qmat(rot)
    return [[R[i][0] * scl[0], R[i][1] * scl[1], R[i][2] * scl[2], pos[i]]
            for i in range(3)] + [[0, 0, 0, 1]]


def mul(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)]
            for i in range(4)]


def xf(M, p):
    return (M[0][0] * p[0] + M[0][1] * p[1] + M[0][2] * p[2] + M[0][3],
            M[1][0] * p[0] + M[1][1] * p[1] + M[1][2] * p[2] + M[1][3],
            M[2][0] * p[0] + M[2][1] * p[1] + M[2][2] * p[2] + M[2][3])


GO_NAME, GO_COMPS, COMP_GO = {}, {}, {}
for _fid, (_cid, _body) in DOCS.items():
    if _cid == 1:
        GO_NAME[_fid] = (field(_body, "m_Name") or "").strip("'\"")
        GO_COMPS[_fid] = re.findall(r"component: \{fileID: (-?\d+)\}", _body)
    elif _cid == 4:
        _g = re.search(r"m_GameObject: \{fileID: (-?\d+)\}", _body)
        if _g:
            COMP_GO[_fid] = _g.group(1)

TF_FATHER, TF_LOCAL = {}, {}
for _fid, (_cid, _body) in DOCS.items():
    if _cid == 4:
        _fa = re.search(r"m_Father: \{fileID: (-?\d+)\}", _body)
        TF_FATHER[_fid] = _fa.group(1) if _fa else "0"
        TF_LOCAL[_fid] = (vec(_body, "m_LocalPosition") or [0, 0, 0],
                          vec(_body, "m_LocalRotation") or [0, 0, 0, 1],
                          vec(_body, "m_LocalScale") or [1, 1, 1])
_WM = {}


def world_tf(tf):
    if tf in _WM:
        return _WM[tf]
    M = mat4(*TF_LOCAL[tf])
    fa = TF_FATHER.get(tf, "0")
    if fa not in ("0", None) and fa in TF_LOCAL:
        M = mul(world_tf(fa), M)
    _WM[tf] = M
    return M


def find(name, parent=None):
    hits = [g for g, nm in GO_NAME.items() if nm == name]
    if parent and len(hits) > 1:
        keep = []
        for h in hits:
            tf = next((c for c in GO_COMPS.get(h, []) if c in TF_LOCAL), None)
            fa = TF_FATHER.get(tf, "0")
            if GO_NAME.get(COMP_GO.get(fa, "")) == parent:
                keep.append(h)
        hits = keep or hits
    return hits


def go_matrix(go):
    for c in GO_COMPS.get(go, []):
        if c in TF_LOCAL:
            return world_tf(c)


def mesh_guid(go):
    for c in GO_COMPS.get(go, []):
        d = DOCS.get(c)
        if d and d[0] == 33:
            m = re.search(r"m_Mesh: \{fileID: -?\d+, guid: ([0-9a-f]+)", d[1])
            return m.group(1) if m else None


def mat_guids(go):
    for c in GO_COMPS.get(go, []):
        d = DOCS.get(c)
        if d and d[0] == 23:
            return re.findall(r"- \{fileID: -?\d+, guid: ([0-9a-f]+)", d[1])
    return []


GUID2MESH, GUID2MAT = {}, {}
for p in MESHDIR.glob("*.meta"):
    mm = re.search(r"guid: ([0-9a-f]{32})", p.read_text(encoding="utf-8", errors="replace"))
    if mm:
        GUID2MESH[mm.group(1)] = p.stem
for p in MATDIR.glob("*.meta"):
    mm = re.search(r"guid: ([0-9a-f]{32})", p.read_text(encoding="utf-8", errors="replace"))
    if mm:
        GUID2MAT[mm.group(1)] = p.stem


def parse_mesh(path):
    t = Path(path).read_text(encoding="utf-8", errors="replace")
    subs = []
    for m in re.finditer(r"firstByte: (\d+)\n\s+indexCount: (\d+)\n\s+topology: (\d+)\n"
                         r"\s+firstVertex: (\d+)\n\s+vertexCount: (\d+)", t):
        subs.append(tuple(int(x) for x in m.groups()))
    idx_hex = re.search(r"m_IndexBuffer: ([0-9a-fA-F]*)", t).group(1)
    indices = list(np.frombuffer(binascii.unhexlify(idx_hex), dtype="<u2"))
    raw = binascii.unhexlify(re.search(r"_typelessdata: ([0-9a-fA-F]*)", t).group(1))
    vcount = int(re.search(r"m_VertexCount: (\d+)", t).group(1))
    chans = [tuple(int(x) for x in m.groups()) for m in
             re.finditer(r"- stream: (\d+)\n\s+offset: (\d+)\n\s+format: (\d+)\n"
                         r"\s+dimension: (\d+)", t)]
    stride = len(raw) // vcount
    keys = ("pos", "nrm", "col", "uv0", "uv1")
    verts = []
    for v in range(vcount):
        base = v * stride
        rec = {}
        for ci, (stream, off, fmt, dim) in enumerate(chans[:5]):
            if dim == 0:
                continue
            if fmt == 0:
                vals = np.frombuffer(raw, dtype="<f4", count=dim, offset=base + off)
            elif fmt == 1:
                vals = np.frombuffer(raw, dtype="<f2", count=dim, offset=base + off)
            else:
                vals = np.frombuffer(raw, dtype=np.uint8, count=dim,
                                     offset=base + off).astype(np.float64) / 255.0
            rec[keys[ci]] = np.asarray(vals, dtype=np.float64)
        rec.setdefault('nrm', np.array([0.0, 1.0, 0.0]))
        rec.setdefault('col', np.array([1.0, 1.0, 1.0, 1.0]))
        rec.setdefault('uv0', np.array([0.0, 0.0]))
        rec.setdefault('uv1', np.array([0.0, 0.0]))
        verts.append(rec)
    return {"verts": verts, "indices": indices, "submeshes": subs, "stride": stride}


def load_mesh(go):
    guid = mesh_guid(go)
    return parse_mesh(MESHDIR / GUID2MESH[guid]), guid


def load_tex(name):
    from PIL import Image
    im = Image.open(TEXDIR / (name + ".png")).convert("RGBA")
    return np.asarray(im, dtype=np.float64) / 255.0


def material_params(name):
    t = (MATDIR / (name + ".mat")).read_text(encoding="utf-8", errors="replace")
    out = {"color": {}, "num": {}, "tex": {}}
    for m in re.finditer(r"^\s+(\w+): \{r: ([-\d.eE]+), g: ([-\d.eE]+), b: ([-\d.eE]+), a: ([-\d.eE]+)\}", t, re.M):
        out["color"][m.group(1)] = tuple(float(m.group(i)) for i in range(2, 6))
    for m in re.finditer(r"^\s+(\w+): ([-\d.eE]+)\s*$", t, re.M):
        out["num"][m.group(1)] = float(m.group(2))
    for m in re.finditer(r"(\w+):\s*\n\s+m_Texture: \{fileID: \d+, guid: ([0-9a-f]{32})", t):
        out["tex"][m.group(1)] = m.group(2)
    return out
