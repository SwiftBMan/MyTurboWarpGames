# -*- coding: utf-8 -*-
"""通用章节导出器：把任意场景 GLB 直译成 Simple3D 能直接吃的 OBJ + 图集 + manifest。

与 export_obj.py（写死 Prelude 的 4 个分组）不同，这里全部按原版资产自动分：
  * 分组 = glTF 材质的同名 Unity .mat（一个材质一个 OBJ）；
  * 光照 = 按 .mat 的 shader 名分派，只复刻导出资产里真实存在的三族：
        Custom/InterpolatedLightsAO|NoAO|AOMultiply  -> 逐顶点三向光照（与 Prelude 同式）
        Custom/HeightFog|HeightFogNoAO               -> 光照 + 雾混合（与封面塔体同式）
        其它（unlit / 贴花 / 加法）                   -> 顶点色 1，贴图原样
    材质里带 COLOR_0 的网格（原版烘过顶点色）直接取 COLOR_0。
  * 相机 = 场景里 orthographic 的 Main Camera：VIEW = Rᵀ·S、CENTER = S·c、
    SCALE = 1/(2·orthographic size)，S = diag(-1,1,1) 是 AssetRipper 的 x 取反。

蒙皮网格（Ida、乌鸦、花）不在这里烘：静态导出会把骨骼摆成散架姿态，
它们按章另外处理（Prelude 的艾达是图集广告牌）。manifest 里逐条记录跳过原因。

用法（工程根 = Monument Valley/）：
  .venv\\Scripts\\python.exe tools\\export_chapter.py --camera        # 只看相机
  .venv\\Scripts\\python.exe tools\\export_chapter.py --all           # 导出全部章节
  .venv\\Scripts\\python.exe tools\\export_chapter.py "Intro Export"  # 单章
输出：build/chapters/<slug>/manifest.json + m*.obj/mtl/png
"""
import json
import math
import re
import struct
import sys
from pathlib import Path

import numpy as np
from PIL import Image

import mvpaths
import mvgeo

IL = mvpaths.IL2CPP_ASSETS
ASSET_ROOT = mvpaths.ROOT / "iOS" / "AssetRipper_Export" / "Assets"
MESH_GLB = ASSET_ROOT / "Mesh"
SCENE_GLB = ASSET_ROOT / "SceneHierarchyObject"
MAT_ROOT = IL / "Material"
TEX_ROOT = IL / "Texture2D"
OUT_ROOT = mvpaths.BUILD / "chapters"

SCENE_DIR = IL / "Scenes" / "Final"
SCENES = {p.stem: p for p in SCENE_DIR.rglob("*.unity")}

S = np.diag([-1.0, 1.0, 1.0])          # AssetRipper GLB 空间 = Unity 世界 x 取反
S4 = np.diag([-1.0, 1.0, 1.0, 1.0])


def read(p):
    return Path(p).read_text(encoding="utf-8", errors="replace")


# ---------------------------------------------------------------- Unity 场景
def parse_scene(path):
    """{fid: (class, body)} + GameObject/Transform 表。"""
    text = read(path)
    parts = re.split(r"^--- !u!(\d+) &(\d+)\n", text, flags=re.M)
    docs = {}
    for k in range(1, len(parts), 3):
        docs[int(parts[k + 1])] = (int(parts[k]), parts[k + 2])

    def field(body, key):
        m = re.search(r"^\s+%s: (.+)$" % re.escape(key), body, flags=re.M)
        return m.group(1).strip() if m else None

    def vec(body, key):
        m = re.search(r"%s: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}" % re.escape(key), body)
        return tuple(float(x) for x in m.groups()) if m else None

    def quat(body, key):
        m = re.search(r"%s: \{x: ([^,]+), y: ([^,]+), z: ([^,]+), w: ([^}]+)\}" %
                      re.escape(key), body)
        return tuple(float(x) for x in m.groups()) if m else None

    def ref(body, key):
        m = re.search(r"%s: \{fileID: (\d+)\}" % re.escape(key), body)
        return int(m.group(1)) if m else None

    gos, tfs = {}, {}
    for fid, (cls, body) in docs.items():
        if cls == 1:
            act = field(body, "m_IsActive")
            gos[fid] = {"name": field(body, "m_Name"),
                        "active": act is None or act.strip() != "0",
                        "components": [int(x) for x in
                                       re.findall(r"component: \{fileID: (\d+)\}", body)]}
        elif cls in (4, 224):
            tfs[fid] = {"go": ref(body, "m_GameObject"), "parent": ref(body, "m_Father"),
                        "pos": vec(body, "m_LocalPosition") or (0.0, 0.0, 0.0),
                        "rot": quat(body, "m_LocalRotation") or (0.0, 0.0, 0.0, 1.0),
                        "scale": vec(body, "m_LocalScale") or (1.0, 1.0, 1.0)}
    return docs, gos, tfs


def qmat(q):
    x, y, z, w = q
    return np.array([
        [1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
        [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
        [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])


def local_mat(t):
    M = np.eye(4)
    M[:3, :3] = qmat(t["rot"]) * np.asarray(t["scale"])[None, :]
    M[:3, 3] = t["pos"]
    return M


def world(tfs, tfid):
    chain, cur = [], tfid
    while cur is not None and cur in tfs:
        chain.append(tfs[cur])
        cur = tfs[cur]["parent"]
    M = np.eye(4)
    for t in reversed(chain):
        M = M @ local_mat(t)
    return M


def go_path(gos, tfs, tfid):
    names = []
    cur = tfid
    while cur is not None and cur in tfs:
        g = gos.get(tfs[cur]["go"])
        names.append(g["name"] if g else "?")
        cur = tfs[cur]["parent"]
    return "/".join(reversed(names))


def cameras(scene_path):
    """场景里的全部正交相机（按 m_Depth 高的优先）。"""
    docs, gos, tfs = parse_scene(scene_path)
    out = []
    tf_of_go = {t["go"]: fid for fid, t in tfs.items()}
    for fid, (cls, body) in docs.items():
        if cls != 20:
            continue
        go = int(re.search(r"m_GameObject: \{fileID: (\d+)\}", body).group(1))
        tf = tf_of_go.get(go)
        if tf is None:
            continue

        def num(key, default=0.0):
            m = re.search(r"%s: ([-\d.]+)" % re.escape(key), body)
            return float(m.group(1)) if m else default

        W = world(tfs, tf)
        R = W[:3, :3]
        c = W[:3, 3]
        size = num("orthographic size", 0.0)
        ortho = num("orthographic", 0.0) > 0.5
        # Unity 是世界->相机 Rᵀ；GLB 空间再乘 x 取反的 S。
        # 第三行取反：与 mvgeo.VIEW 同约定（v.z 越大越近），供画家算法排序。
        V = R.T @ S
        V[2] = -V[2]
        out.append({
            "gameobject": gos.get(go, {}).get("name"),
            "path": go_path(gos, tfs, tf),
            "ortho": ortho, "size": size,
            "near": num("near clip plane"), "far": num("far clip plane"),
            "depth": num("m_Depth"),
            "view": V.tolist(),
            "center_glb": (S @ c).tolist(),
            "scale": 1.0 / (2.0 * size) if size else None,
        })
    out.sort(key=lambda c: -c["depth"])
    return out


# ---------------------------------------------------------------- GLB
def load_glb(path):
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


CT = {5120: "b", 5121: "B", 5122: "h", 5123: "H", 5125: "I", 5126: "f"}
NC = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}
SZ = {"b": 1, "B": 1, "h": 2, "H": 2, "I": 4, "f": 4}


def accessor(js, bn, idx):
    a = js["accessors"][idx]
    bv = js["bufferViews"][a["bufferView"]]
    fmt, n = CT[a["componentType"]], NC[a["type"]]
    stride = bv.get("byteStride") or SZ[fmt] * n
    base = bv.get("byteOffset", 0) + a.get("byteOffset", 0)
    arr = np.ndarray((a["count"], n), dtype=np.dtype("<" + fmt), buffer=bn,
                     offset=base, strides=(stride, SZ[fmt]))
    if a.get("normalized") and fmt in "BH":
        return arr.astype(np.float64) / 255.0
    return arr.astype(np.float64)


def qmat_glb(n):
    if "matrix" in n:
        m = n["matrix"]
        return np.array([[m[0], m[4], m[8], m[12]], [m[1], m[5], m[9], m[13]],
                         [m[2], m[6], m[10], m[14]], [0, 0, 0, 1]], dtype=np.float64)
    t = np.asarray(n.get("translation", [0, 0, 0]), dtype=np.float64)
    r = n.get("rotation", [0, 0, 0, 1])
    s = np.asarray(n.get("scale", [1, 1, 1]), dtype=np.float64)
    M = np.eye(4)
    M[:3, :3] = qmat(r) * s[None, :]
    M[:3, 3] = t
    return M


# ---------------------------------------------------------------- 材质 / shader
_mat_cache = {}


def material_params(name):
    if name in _mat_cache:
        return _mat_cache[name]
    p = MAT_ROOT / (name + ".mat")
    if not p.exists():
        _mat_cache[name] = None
        return None
    t = read(p)

    def color(key, default=(0.0, 0.0, 0.0, 0.0)):
        m = re.search(r"%s: \{r: ([^,]+), g: ([^,]+), b: ([^,]+), a: ([^}]+)\}" %
                      re.escape(key), t)
        return [float(x) for x in m.groups()] if m else list(default)

    def num(key, default=0.0):
        m = re.search(r"^  %s: ([-\d.eE]+)$" % re.escape(key), t, re.M)
        return float(m.group(1)) if m else default

    sh = re.search(r"m_Shader: \{fileID: (-?\d+), guid: (\w+)", t)
    tex = re.search(r"_MainTex:\s*\n\s+m_Texture: \{fileID: \d+(?:, guid: (\w+))?", t)
    til = re.search(r"_MainTex:\s*\n\s+m_Texture: [^\n]*\n\s+m_Scale: \{x: ([^,]+), y: ([^}]+)\}"
                    r"\n\s+m_Offset: \{x: ([^,]+), y: ([^}]+)\}", t)
    d = {
        "shader_guid": sh.group(2) if sh else None,
        "shader_fileid": int(sh.group(1)) if sh else None,
        "tex_guid": tex.group(1) if tex else None,
        "tiling": [1.0, 1.0, 0.0, 0.0] if not til else
                  [float(x) for x in (til.group(1), til.group(2), til.group(3), til.group(4))],
        "light0": np.array(color("_LightColour0")[:3]),
        "light1": np.array(color("_LightColour1")[:3]),
        "light2": np.array(color("_LightColour2")[:3]),
        "light3": np.array(color("_LightColour3")[:3]),
        "ambient": np.array(color("_AmbientColour1")[:3]),
        "tint": np.array(color("_LightTint", (1, 1, 1, 0))[:3]),
        "fog": np.array(color("_FogColour", (1, 1, 1, 1))[:3]),
        "fog_density": num("_Density"),
        "fog_plane": np.array(color("_Plane", (0, 0, 0, 0))),
        #  Custom/FlatColour 的唯一输入是材质上的 _Colour（shader 源码是导出器生成的
        #  占位实现，恒返白，不能当事实来源）。网格没有 COLOR_0，所以底色只能取这里。
        "flat": np.array(color("_Colour", (1, 1, 1, 1))[:3]),
    }
    _mat_cache[name] = d
    return d


_tex_guid, _shader_guid, _shader_state = {}, {}, {}


def build_guid_maps():
    for p in TEX_ROOT.glob("*.png.meta"):
        m = re.search(r"^guid: (\w+)", read(p), re.M)
        if m:
            _tex_guid[m.group(1)] = p.name[:-len(".png.meta")]
    for p in (IL / "Shader").rglob("*.shader.meta"):
        m = re.search(r"^guid: (\w+)", read(p), re.M)
        if m:
            _shader_guid[m.group(1)] = p.name[:-len(".shader.meta")]


build_guid_maps()

SHADER_NAME = {}
for p in (IL / "Shader").rglob("*.shader"):
    m = re.search(r'^Shader\s+"([^"]+)"', read(p), re.M)
    SHADER_NAME[p.stem] = m.group(1) if m else p.stem

BLEND_CODE = {"SrcAlpha OneMinusSrcAlpha": "alpha", "One One": "add",
              "SrcAlpha One": "add_alpha", "DstColor Zero": "multiply",
              "OneMinusDstColor Zero": "screen", "DstColor SrcColor": "multiply2"}
BUILTIN = {"46": "Standard", "7": "Builtin/Unlit", "10752": "Sprites/Default",
           "10750": "Builtin/10750", "10708": "Builtin/10708", "10720": "Builtin/10720",
           "200": "Builtin/200", "203": "Builtin/203", "205": "Builtin/205"}


#  原版这批 shader 的源码是 AssetRipper 的占位实现（DummyShaderTextExporter），
#  只有一句贴图采样，没有 Blend/Cull 指令，真实行为只能按用途还原：
#    Vert/GardenPlant    灌木/花丛：顶点摆动量存在 COLOR_0.R（不是颜色），
#                        颜色由材质 _LightColour* 决定 —— 按 InterpolatedLights 同式预算；
#                        网格是整片叶子，不需要挖空。
#    Vert/Flag2          三角旗：单层面片 + 贴图 alpha 挖空，原版两面都可见。
#    Custom/VertexColor  粒子/植被面片（_MainTex 属性名就是 Particle Texture）：
#                        整张图集只有 2.3% 不透明，必须按 alpha 挖空，且面片可朝任意方向。
STATE_OVERRIDE = {
    "Vert/GardenPlant": {"cull": "back", "alpha_test": 0.0},
    "Vert/Flag2": {"cull": "off", "alpha_test": 0.5, "ignore_vcol": True},
    "Custom/VertexColor": {"cull": "off", "alpha_test": 0.5},
    #  AssetRipper 导出的是 DummyShader 存根：只有 RenderType=Opaque，没有真实
    #  Blend/ZWrite 行。加法类光效/雾只能按 shader 名语义还原混合方式：
    #    *Additive*        -> 加法混合（不写深度）
    #    *HeightFog*       -> 半透明（不写深度）
    #  这些 mesh（光柱 / 幽灵 / 雾）在原版是叠加效果，不能当不透明几何遮挡关卡。
    "Custom/TintedAdditive": {"blend": "additive"},
    "Vert/GhostAdditive": {"blend": "additive"},
    "Custom/Additive": {"blend": "additive"},
    "Custom/Additive100": {"blend": "additive"},
    "Blend/BlendAdditive": {"blend": "additive"},
    "Custom/HeightFog": {"blend": "alpha"},
}


def shader_state(name):
    """shader 名 -> {shader, blend, zwrite, cull, alpha_test}。"""
    if name in _shader_state:
        return _shader_state[name]
    p = IL / "Shader" / (name + ".shader")
    st = {"shader": SHADER_NAME.get(name, name), "blend": "opaque",
          "zwrite": "on", "cull": "back", "alpha_test": 0.0}
    st.update(STATE_OVERRIDE.get(st["shader"], {}))
    if p.exists():
        t = read(p)
        m = re.search(r"^\s*Blend\s+(.+)$", t, re.M | re.I)
        if m:
            st["blend"] = BLEND_CODE.get(m.group(1).strip(), m.group(1).strip())
        z = re.search(r"^\s*ZWrite\s+(\w+)", t, re.M | re.I)
        if z:
            st["zwrite"] = z.group(1).lower()
        c = re.search(r"^\s*Cull\s+(\w+)", t, re.M | re.I)
        if c:
            st["cull"] = c.group(1).lower()
    _shader_state[name] = st
    return st


def family_of(shader_name):
    s = (shader_name or "").lower()
    if "heightfog" in s:
        return "fog"
    #  Handle/RotatorHandle、Handle/Totem 与 InterpolatedLights* 是同一套顶点光照，
    #  只是多带了把手/图腾的额外参数。Vert/GardenPlant 是摆动灌木的同一套光照，
    #  只是把摆动权重塞在 COLOR_0 里（见 STATE_OVERRIDE），所以也走 lit。
    if "interpolatedlights" in s or "rotatorhandle" in s or "totem" in s \
            or "gardenplant" in s:
        return "lit"
    return "unlit"


# ---------------------------------------------------------------- 颜色与光照
def asin_approx(x):
    x = np.clip(x, -1.0, 1.0)
    ax = np.abs(x)
    return np.sign(x) * (1.570796 - np.sqrt(1.0 - ax) * (
        1.570796 + ax * (-0.2146018 + ax * (0.08656672 + ax * -0.03102955))))


def base_light(normals, mat):
    """InterpolatedLightsAO 顶点光照，逐顶点向量化。

    SceneHierarchyObject 的 GLB 只把 Unity 世界 X 取反（位置、法线都一样），
    与 export_obj.py 所读的 Prelude 网格（X/Z 均取反）不同。已用
    Mesh/Combined Mesh (root_ scene)_3.asset 的原始法线逐项核对：Z 必须保留。
    """
    n = np.asarray(normals, dtype=np.float64) * np.array([-1.0, 1.0, 1.0])
    flat = n.copy()
    flat[:, 2] = 0.0
    ln = np.linalg.norm(flat, axis=1)
    good = ln > 1e-4
    flat[good] /= ln[good, None]

    dark = mat["light3"]
    t14 = (1.570796 - asin_approx(-flat[:, 0])) / 1.5708
    a = np.where(flat[:, 0:1] < 0.0, mat["light0"], dark)
    b = np.where(flat[:, 1:2] > 0.0, mat["light1"], dark)
    wx = np.where(flat[:, 0] >= 0.0, 2.0 - t14, t14)[:, None]
    horizontal = a * (1.0 - wx) + b * wx

    t16 = (1.570796 - asin_approx(-n[:, 2])) / 1.5708
    angle2 = np.abs(1.0 - t16)[:, None]
    side_z = np.where(n[:, 2:3] >= 0.0, dark, mat["light2"])
    return (horizontal * (1.0 - angle2) + side_z * angle2 + mat["ambient"]) * mat["tint"]


def fog_alpha(pos, mat):
    """HeightFog 的雾项：saturate((dot(worldPos, _Plane.xyz) - _Plane.w) * _Density)。"""
    p = mat["fog_plane"]
    d = (-pos[:, 0]) * p[0] + pos[:, 1] * p[1] + pos[:, 2] * p[2] - p[3]
    return np.clip(d * mat["fog_density"], 0.0, 1.0)[:, None]


# ---------------------------------------------------------------- 贴图采样（只用于选增益）
_tex_cache = {}


def texture_rgb(name):
    if name not in _tex_cache:
        p = TEX_ROOT / (name + ".png")
        im = Image.open(p)
        arr = np.asarray(im.convert("RGB"), dtype=np.float64) / 255.0
        _tex_cache[name] = arr
    return _tex_cache[name]


def sample_bilinear(arr, uv):
    h, w = arr.shape[:2]
    x = np.clip(uv[:, 0] % 1.0, 0.0, 1.0) * w - 0.5
    y = np.clip(uv[:, 1] % 1.0, 0.0, 1.0) * h - 0.5
    x = np.clip(x, 0.0, w - 1.0)
    y = np.clip(y, 0.0, h - 1.0)
    x0 = np.floor(x).astype(int)
    y0 = np.floor(y).astype(int)
    x1 = np.minimum(x0 + 1, w - 1)
    y1 = np.minimum(y0 + 1, h - 1)
    fx = (x - x0)[:, None]
    fy = (y - y0)[:, None]
    return ((1 - fx) * (1 - fy) * arr[y0, x0] + fx * (1 - fy) * arr[y0, x1] +
            (1 - fx) * fy * arr[y1, x0] + fx * fy * arr[y1, x1])


# ---------------------------------------------------------------- 单章导出
def slug(name):
    return re.sub(r"[^0-9A-Za-z_]+", "_", name).strip("_") or "obj"


def _wrap180(a):
    a = a % 360.0
    return a - 360.0 if a > 180.0 else a


def mech_split(scene_name):
    """机关子树单独成组：AutoMover 的 target 整块平移，被触发链调用的 AutoRotator
    的 Rotatable 子树整块旋转。

    位姿一律相对「场景序列化位姿」——GLB 就是照序列化位姿烘的（关卡解完时的摆法），
    所以 dy0 = startPoint - 序列化、dy1 = endPoint - 序列化，dθ0 = startAngle - 当前角。
    子级机关（Ascender1 ⊂ Ascender2）只记自己的位移，parent 指向父组，运行时叠加。
    返回 [(GLB 节点路径前缀, 组名, {dy0,dy1,dur,path,parent,rot?})]，最长前缀优先。
    """
    p = mvpaths.BUILD / "chapters" / slug(scene_name) / "mech.json"
    if not p.exists() or scene_name not in SCENES:
        return []
    mech = json.loads(p.read_text(encoding="utf-8"))
    _docs, gos, tfs = parse_scene(SCENES[scene_name])
    by_path = {}
    for tf in tfs:
        by_path.setdefault(go_path(gos, tfs, tf), tf)

    def ser(path_str):
        tf = by_path.get(path_str)
        if tf is None:
            return None
        W = world(tfs, tf)
        return [-float(W[0, 3]), float(W[1, 3]), float(W[2, 3])]

    out = []
    for m in mech.get("movers", []):
        if m.get("moveMode") != 1:
            continue
        c = ser(m["target_path"])
        if c is None:
            continue
        s, e = m["start"]["pos"], m["end"]["pos"]
        d0 = [round(s[k] - c[k], 5) for k in range(3)]
        d1 = [round(e[k] - c[k], 5) for k in range(3)]
        if max(abs(x) for x in d0 + d1) < 1e-4:
            continue
        parts = m["target_path"].rstrip("/").split("/")
        #  target 一律叫 Mover，取它的父级（AutoMover 的 GameObject 名）当组名
        key = parts[-2] if len(parts) > 1 else parts[0]
        out.append((m["target_path"], key,
                    {"dy0": d0, "dy1": d1, "dur": m.get("snapDuration", 0),
                     "path": m["target_path"], "parent": ""}))

    #  只有真正被动作表调用过的 AutoRotator 才拆组；其余（本章的 TowerRotator）
    #  保持烘死的静态位姿，避免无触发也会翻面。
    called = set()
    for tabs in (mech.get("action_tables") or {}).values():
        for ent in tabs:
            for a in ent.get("actions", []):
                if a.get("component") == "AutoRotator":
                    called.add(a.get("target_path"))
    rot_of = {r["fid"]: r for r in mech.get("rotatables", [])}
    for ar in mech.get("autorotators", []):
        if ar.get("path") not in called:
            continue
        rot = rot_of.get(ar.get("target_fid"))
        if not rot or not rot.get("pos"):
            continue
        now = float(rot.get("angle_now") or 0.0)
        #  AutoRotator 在 Start() 时把 target 角度推到 startAngle（见 IL2CPP
        #  AutoRotator.Start），故开局角度 = startAngle；触发后 Move() 推到 endAngle。
        #  ang0/ang1 是相对场景 Transform（angle_now）的偏移。
        out.append((rot["path"], rot["path"].rstrip("/").split("/")[-1],
                    {"dy0": [0.0, 0.0, 0.0], "dy1": [0.0, 0.0, 0.0],
                     "dur": ar.get("duration") or 0.0,
                     "path": rot["path"], "parent": "",
                     "rot": {"axis": rot["axis"], "pivot": rot["pos"],
                             "ang0": round(_wrap180(float(ar.get("startAngle", 0.0)) - now), 4),
                             "ang1": round(_wrap180(float(ar.get("endAngle", 0.0)) - now), 4),
                             "dur": ar.get("duration") or 0.0}}))

    #  遗物自旋：ArtifactSpin.anim 是挂在 Artifact/Offset/Spin 上的循环旋转，
    #  m_PlayAutomatically=1、m_WrapMode=Loop。原曲线 q(t)=(−sin²α, sinαcosα,
    #  −sinαcosα, cos²α) (α=πt/3) 精确分解为 RotY(2α)·RotZ(−2α)；由于 Artifact
    #  的初始旋转 R_A 把局部 Y→世界 X、局部 Z→世界 Y，烘进网格后只需对烘焙顶点
    #  施加 RotX(120t°)·RotY(−120t°)（右乘：先 Y 后 X），pivot = Spin 世界坐标。
    spin_p = ser("Artifact/Offset/Spin")
    if spin_p is not None:
        out.append(("Artifact/Offset/Spin", "ArtifactSpin",
                    {"dy0": [0.0, 0.0, 0.0], "dy1": [0.0, 0.0, 0.0], "dur": 0.0,
                     "path": "Artifact/Offset/Spin", "parent": "",
                     "spin": {"pivot": [round(float(x), 5) for x in spin_p],
                              "rateX": 120.0, "rateY": -120.0}}))

    #  父子关系：目标路径前缀嵌套的取最长的那个当父级
    for path_i, _key_i, meta_i in out:
        best = None
        for path_j, key_j, _meta_j in out:
            if path_j == path_i or not path_i.startswith(path_j + "/"):
                continue
            if best is None or len(path_j) > len(best[0]):
                best = (path_j, key_j)
        if best:
            meta_i["parent"] = best[1]
    return out


def export_scene(scene_name, out_root=OUT_ROOT, split=None):
    scene_path = SCENES[scene_name]
    glb_path = SCENE_GLB / (scene_name.replace(" Export", "") + ".glb")
    if not glb_path.exists():
        glb_path = SCENE_GLB / (scene_name + ".glb")
    if not glb_path.exists():
        return {"scene": scene_name, "error": "no glb"}

    cams = cameras(scene_path)
    #  场景里还有 UICamera/LandscapeCamera（size 512）、HeightMap/Nav/Invert 等辅助相机，
    #  世界相机统一叫 Main Camera；取不到时退化为 size 落在 1..100 的最小者。
    cam = next((c for c in cams if c["gameobject"] == "Main Camera"), None) or \
        next((c for c in cams if c["ortho"] and 1.0 < c["size"] < 100.0), None)

    js, bn = load_glb(glb_path)
    if "meshes" not in js or "nodes" not in js:
        return {"scene": scene_name, "error": "empty scene"}   # LoadingScene/PreGameLogic
    nodes, meshes = js["nodes"], js["meshes"]
    gmats = js.get("materials", [])

    groups = {}          # 材质名 -> 顶点/索引累积
    node_rows = []
    skipped = []
    parent = {}
    for i, n in enumerate(nodes):
        for c in n.get("children", []):
            parent[c] = i

    def path(i):
        p = []
        while i is not None:
            p.append(nodes[i].get("name", "#%d" % i))
            i = parent.get(i)
        return "/".join(reversed(p))

    #  原版场景里有一批 GameObject 是 m_IsActive: 0（灰掉的），例如本章的
    #  Chunk/_Plants（草叶 billboard，解谜后才会长出来）、Garden（测试用灌木丛）。
    #  GLB 只按序列化数据烘几体，不带激活状态，必须回场景读一遍：否则会把
    #  原版根本看不见的东西画出来（实测：白杆红球 + 悬空叶片）。
    _docs, _gos, _tfs = parse_scene(scene_path)

    def _tf_on(tfid):
        cur = tfid
        while cur is not None and cur in _tfs:
            if not _gos.get(_tfs[cur]["go"], {}).get("active", True):
                return False
            cur = _tfs[cur]["parent"]
        return True

    inactive = {go_path(_gos, _tfs, t) for t in _tfs if not _tf_on(t)}

    # SceneHierarchyObject GLB 会把根节点的变换丢成单位矩阵；子节点仍是局部坐标。
    # 例如 Intro 的 Chunk 在 GLB 是 y=0，Unity 场景实际是 y=-2.5。根节点名称
    # 唯一时直接采用 Unity 世界矩阵，保证网格与 NavBrush/AutoMover 使用同一坐标系。
    unity_roots = {}
    for tfid, t in _tfs.items():
        if t["parent"]:
            continue
        name = _gos.get(t["go"], {}).get("name")
        if name:
            unity_roots.setdefault(name, []).append(S4 @ world(_tfs, tfid) @ S4)
    root_world = {}
    root_corrections = []
    scene_roots = js["scenes"][js.get("scene", 0)]["nodes"]
    for root in scene_roots:
        name = nodes[root].get("name")
        candidates = unity_roots.get(name, [])
        if len(candidates) != 1:
            continue
        W = candidates[0]
        root_world[root] = W
        before = qmat_glb(nodes[root])[:3, 3]
        after = W[:3, 3]
        if not np.allclose(before, after, atol=1e-7):
            root_corrections.append({"path": name,
                                     "glb": [round(float(x), 7) for x in before],
                                     "unity": [round(float(x), 7) for x in after]})

    #  GLB 节点世界矩阵：蒙皮网格要按骨骼求蒙皮矩阵，得先有全部关节的世界矩阵。
    NW = {}

    def build(idx, P):
        W = root_world[idx] if idx in root_world else P @ qmat_glb(nodes[idx])
        NW[idx] = W
        for c in nodes[idx].get("children", []):
            build(c, W)

    for root in scene_roots:
        build(root, np.eye(4))

    def walk(idx, P):
        n = nodes[idx]
        W = NW[idx]
        pth = path(idx)
        for pre in inactive:
            if pth == pre or pth.startswith(pre + "/"):
                skipped.append({"path": pth, "reason": "inactive"})
                return
        mk = None
        for pre, key, meta in (split or []):
            if pth == pre or pth.startswith(pre + "/"):
                if mk is None or len(pre) > len(mk[0]):
                    mk = (pre, key, meta)
        if "mesh" in n:
            mi = n["mesh"]
            bb = None
            prim_rows = []
            skin = js["skins"][n["skin"]] if "skin" in n else None
            has_joints = any("JOINTS_0" in pr["attributes"]
                             for pr in meshes[mi]["primitives"])
            SM = None
            if skin:
                #  绑定姿态直接烘：skinMat = jointWorld · inverseBind。
                #  原版这些网格（压力开关的压板）静止时就是绑定姿态。
                joints = skin["joints"]
                ibm = accessor(js, bn, skin["inverseBindMatrices"]).reshape(-1, 4, 4)
                ibm = ibm.transpose(0, 2, 1)          # glTF 列主序 -> 行主序
                SM = np.stack([NW[j] @ ibm[k] for k, j in enumerate(joints)])
                skipped.append({"path": path(idx), "reason": "skinned-bake"})
            elif has_joints:
                #  AssetRipper 这批场景导出丢掉了 skins，JOINTS_0 没有对应的
                #  inverseBind/关节表；顶点本身就是绑定姿态，直接按节点变换烘。
                skipped.append({"path": path(idx), "reason": "bindpose-no-skin"})
            for pr in meshes[mi]["primitives"]:
                if pr.get("mode", 4) != 4:
                    continue
                at = pr["attributes"]
                pos = accessor(js, bn, at["POSITION"])
                if pos.size == 0:
                    continue
                if "indices" in pr:
                    idx_arr = accessor(js, bn, pr["indices"]).astype(np.int64).ravel()
                else:
                    idx_arr = np.arange(len(pos), dtype=np.int64)
                idx_arr = idx_arr[:len(idx_arr) // 3 * 3].reshape(-1, 3)
                keep = ((idx_arr[:, 0] != idx_arr[:, 1]) & (idx_arr[:, 1] != idx_arr[:, 2]) &
                        (idx_arr[:, 0] != idx_arr[:, 2]))
                idx_arr = idx_arr[keep]

                normal = (accessor(js, bn, at["NORMAL"]) if "NORMAL" in at
                          else np.zeros_like(pos))
                uv = (accessor(js, bn, at["TEXCOORD_0"]) if "TEXCOORD_0" in at
                      else np.zeros((len(pos), 2)))
                col = (accessor(js, bn, at["COLOR_0"]) if "COLOR_0" in at else None)

                if SM is not None and "JOINTS_0" in at:
                    J = accessor(js, bn, at["JOINTS_0"]).astype(np.int64)
                    WT = accessor(js, bn, at["WEIGHTS_0"])
                    pv = np.zeros_like(pos)
                    nv = np.zeros_like(pos)
                    for k in range(min(4, J.shape[1])):
                        Mi = SM[J[:, k]]
                        w = WT[:, k][:, None]
                        pv += w * (np.einsum("nij,nj->ni", Mi[:, :3, :3], pos) +
                                   Mi[:, :3, 3])
                        nv += w * np.einsum("nij,nj->ni", Mi[:, :3, :3], normal)
                    pos_w, nor_w = pv, nv
                else:
                    pos_w = pos
                    nor_w = normal

                # 展开成逐三角形顶点（与 export_obj 一致，不做共享）
                tri = idx_arr.ravel()
                if SM is not None and "JOINTS_0" in at:
                    p_w, n_w = pos_w[tri], nor_w[tri]
                else:
                    p_w = (W[:3, :3] @ pos_w[tri].T).T + W[:3, 3]
                    n_w = (W[:3, :3] @ nor_w[tri].T).T
                ln = np.linalg.norm(n_w, axis=1)
                good = ln > 1e-9
                n_w[good] /= ln[good, None]
                n_w[~good] = (0.0, 1.0, 0.0)
                uv_t = uv[tri]
                c_t = (col[tri][:, :3] if col is not None
                       else np.ones((len(tri), 3)))

                gname = (gmats[pr["material"]].get("name")
                         if "material" in pr else None) or "_untextured"
                gk = gname if mk is None else gname + "@" + mk[1]
                #  旋转把手（Rotator/Handle 下的 RotatorCylinder*）按节点拆开：
                #  原版 RotatorHandle 的 Open/Close 是逐子物体的 AnimationClip
                #  （四臂沿径向缩放、四个端帽沿径向平移），合并成一个材质就没法逐件设矩阵。
                if "/Rotator/Handle/" in pth and n.get("name", "").startswith("RotatorCylinder"):
                    gk += "#" + n["name"]
                g = groups.setdefault(gk, {"p": [], "uv": [], "n": [], "c": [],
                                           "mat": gname,
                                           "mech": mk[1] if mk else ""})
                g["p"].append(p_w)
                g["uv"].append(uv_t)
                g["n"].append(n_w)
                g["c"].append(c_t)
                prim_rows.append({"tris": int(len(idx_arr))})
                b = np.vstack([p_w.min(0), p_w.max(0)]).ravel()
                bb = b if bb is None else np.concatenate(
                    [np.minimum(bb[:3], b[:3]), np.maximum(bb[3:], b[3:])])
            node_rows.append({"path": path(idx), "mesh": meshes[mi].get("name"),
                              "skinned": bool(skin),
                              "prims": prim_rows,
                              "bbox": None if bb is None else [round(float(x), 3) for x in bb]})
        for c in n.get("children", []):
            walk(c, W)

    for root in js["scenes"][js.get("scene", 0)]["nodes"]:
        walk(root, np.eye(4))

    out_dir = Path(out_root) / slug(scene_name)
    out_dir.mkdir(parents=True, exist_ok=True)

    mats_out, groups_out = {}, []
    #  gain 是「材质级」的（同一材质的所有机关分组必须同色），先按材质求并集
    union = {}
    for gk, g in sorted(groups.items()):
        u = union.setdefault(g["mat"], {"p": [], "uv": [], "n": [], "c": []})
        for f in ("p", "uv", "n", "c"):
            u[f].extend(g[f])
    gain_of = {}
    for matname, u in union.items():
        mp = material_params(matname) or {}
        shader_name = SHADER_NAME.get(_shader_guid.get(mp.get("shader_guid") or "", ""))
        st = shader_state(shader_name) if shader_name else {
            "shader": BUILTIN.get(str(mp.get("shader_fileid")), "Builtin"),
            "blend": "alpha", "zwrite": "off", "cull": "off", "alpha_test": 0.0}
        fam = family_of(st["shader"])
        upos, unor, uuv = np.vstack(u["p"]), np.vstack(u["n"]), np.vstack(u["uv"])
        ucol = np.vstack(u["c"])
        if fam == "lit":
            base = base_light(unor, mp)
        elif fam == "fog":
            a = fog_alpha(upos, mp)
            base = base_light(unor, mp) * (1.0 - a) + mp["fog"] * a
        else:
            base = np.ones((len(upos), 3))
            if st["shader"] == "Custom/FlatColour" and mp:
                base = np.tile(mp["flat"], (len(upos), 1))
            if np.any(ucol != 1.0):
                base = np.clip(ucol, 0.0, 1.0)
        tex_name = _tex_guid.get(mp.get("tex_guid") or "", None) if mp else None
        gain = 1.0
        if tex_name:
            arr = texture_rgb(tex_name)
            texel = float(sample_bilinear(arr, uuv).mean(1).max()) if len(uuv) else 0.0
            if fam in ("lit", "fog"):
                hi = max(1.0, float(base.max()))
                lo = 1.0 / max(texel, 1.0 / 255.0)
                gain = round(min(hi, lo), 6)
            else:
                gain = round(1.0 / max(texel, 1.0 / 255.0), 6) if texel > 1.0 else 1.0
        gain_of[matname] = gain

    for i, (gname, g) in enumerate(sorted(groups.items())):
        pos = np.vstack(g["p"])
        uv = np.vstack(g["uv"])
        nor = np.vstack(g["n"])
        col = np.vstack(g["c"])
        matname = g["mat"]
        mp = material_params(matname) or {}
        shader_name = SHADER_NAME.get(_shader_guid.get(mp.get("shader_guid") or "", ""))
        if shader_name:
            st = shader_state(shader_name)
        else:
            # 内置 shader（guid 0000…）：导出里没有源码，按透明混合处理。
            st = {"shader": BUILTIN.get(str(mp.get("shader_fileid")), "Builtin"),
                  "blend": "alpha", "zwrite": "off", "cull": "off",
                  "alpha_test": 0.0}
        shader = st["shader"]
        fam = family_of(shader)

        if fam == "lit":
            base = base_light(nor, mp)
        elif fam == "fog":
            base = base_light(nor, mp)
            a = fog_alpha(pos, mp)
            base = base * (1.0 - a) + mp["fog"] * a
        else:
            base = np.ones((len(pos), 3))     # unlit：顶点色交给 COLOR_0 或纯白
            #  Custom/FlatColour：整块面用材质 _Colour 恒色（天空板、远处水面）。
            if shader == "Custom/FlatColour" and mp:
                base = np.tile(mp["flat"], (len(pos), 1))

        tex_name = _tex_guid.get(mp.get("tex_guid") or "", None) if mp else None
        gain = gain_of.get(matname, 1.0)

        # unlit 且网格自带 COLOR_0：原版烘过的顶点色直接相乘
        # （Vert/Flag2 的 COLOR_0 是布料摆动权重，不是颜色，按 ignore_vcol 忽略）
        if fam == "unlit" and g["c"] and not st.get("ignore_vcol") \
                and np.any(col != 1.0):
            base = np.clip(col, 0.0, 1.0)

        name = "m%02d_%s" % (i, slug(gname))
        vcol = np.clip(base / gain, 0.0, 1.0)
        lines = ["# Monument Valley chapter export - %s - %s" % (scene_name, gname),
                 "mtllib %s.mtl" % name, "o %s" % name]
        vs, vts, fs = [], [], []
        for k in range(len(vcol)):
            vs.append("v %.6f %.6f %.6f %.5f %.5f %.5f" %
                      (pos[k, 0], pos[k, 1], pos[k, 2], vcol[k, 0], vcol[k, 1], vcol[k, 2]))
            vts.append("vt %.6f %.6f" % (uv[k, 0], 1.0 - uv[k, 1]))
        for t in range(len(vcol) // 3):
            a = t * 3 + 1
            fs.append("f %d/%d %d/%d %d/%d" % (a, a, a + 1, a + 1, a + 2, a + 2))
        (out_dir / (name + ".obj")).write_text("\n".join(lines + vs + vts + fs) + "\n",
                                               encoding="utf-8", newline="\n")
        (out_dir / (name + ".mtl")).write_text(
            "newmtl %s\nKd 1 1 1\nKa 0 0 0\nKs 0 0 0\nd 1\nillum 1\n" % name,
            encoding="utf-8", newline="\n")

        tex_out = None
        if tex_name:
            arr = texture_rgb(tex_name)
            im = Image.open(TEX_ROOT / (tex_name + ".png"))
            if gain != 1.0:
                a8 = np.asarray(im.convert("RGB"), dtype=np.float64) * gain
                rgb = Image.fromarray(np.clip(np.rint(a8), 0, 255).astype(np.uint8), "RGB")
                if im.mode == "RGBA":
                    rgb = Image.merge("RGBA", (*rgb.split(), im.getchannel("A")))
                im = rgb
            tex_out = name + ".png"
            im.save(out_dir / tex_out, optimize=True)

        mats_out[gname] = {
            "obj": name + ".obj", "texture": tex_out, "gain": gain,
            "texture_src": tex_name, "mech": g["mech"],
            "shader": shader, "family": fam, "blend": st["blend"],
            "zwrite": st["zwrite"], "cull": st["cull"],
            "alpha_test": st.get("alpha_test", 0.0),
            "tiling": mp.get("tiling", [1, 1, 0, 0]) if mp else [1, 1, 0, 0],
            "tris": len(vcol) // 3, "verts": len(vcol),
            "bbox": [round(float(x), 3) for x in
                     np.concatenate([pos.min(0), pos.max(0)])],
            "clipped": int(np.sum(np.max(base / gain, axis=1) > 1.0)),
        }

    #  取景：原版相机只给得出朝向和相对比例（参考截图是竖屏裁切，绝对缩放/中心
    #  必须按参考图拟合，见 Prelude 的 mvgeo.SCALE 与封面的 ZOOM）。这里额外给一份
    #  「把整章几何装进舞台」的自动取景，只作为没参考图时的初值，不是原版数值。
    if cam and mats_out:
        #  只用受光/雾材质算取景：背景板、远山、光晕的坐标远在关卡之外，
        #  把它们算进来会把取景拉成整张场景的包围盒。
        play = {k: v for k, v in mats_out.items() if v["family"] in ("lit", "fog")}
        if not play:
            play = mats_out
        lo = np.array([min(m["bbox"][k] for m in play.values()) for k in range(3)])
        hi = np.array([max(m["bbox"][k + 3] for m in play.values()) for k in range(3)])
        #  比关卡本体大 3 倍以上的无光照材质是背景层（远山/白底/水面/光晕），
        #  它们必须最先画且不参与深度，否则大平面的近角会盖掉关卡。
        span = float(max(hi - lo))
        for m in mats_out.values():
            b = m["bbox"]
            m["backdrop"] = bool(m["family"] == "unlit" and
                                 max(b[3] - b[0], b[4] - b[1], b[5] - b[2]) > span * 3.0)
        V = np.array(cam["view"])
        cen = np.array(cam["center_glb"])
        corners = np.array([[x, y, z] for x in (lo[0], hi[0])
                            for y in (lo[1], hi[1]) for z in (lo[2], hi[2])])
        bc = (lo + hi) * 0.5
        q = V @ (bc - cen)
        center_auto = bc - V.T @ np.array([q[0], q[1], 0.0])
        vv = (V @ (corners - center_auto).T).T
        mx, my = float(np.abs(vv[:, 0]).max()), float(np.abs(vv[:, 1]).max())
        scale_auto = min(0.95 * mvgeo.ASPECT / max(mx, 1e-6), 0.95 / max(my, 1e-6))
        cam = dict(cam)
        cam["autoframe"] = {
            "center": [round(float(x), 5) for x in center_auto],
            "scale": round(scale_auto, 6),
            "margin": 0.95,
            "bbox": [[round(float(x), 3) for x in lo],
                     [round(float(x), 3) for x in hi]],
            "raw_half_extent": [round(mx, 4), round(my, 4)],
        }

    manifest = {
        "scene": scene_name,
        "glb": str(glb_path.relative_to(mvpaths.ROOT)).replace("\\", "/"),
        "cameras": cams,
        "camera": cam,
        "root_corrections": root_corrections,
        "materials": mats_out,
        "mech_groups": {key: meta for _pre, key, meta in (split or [])},
        "skipped": skipped,
        "nodes": node_rows,
        "totals": {
            "materials": len(mats_out),
            "nodes": len(node_rows),
            "tris": sum(m["tris"] for m in mats_out.values()),
            "verts": sum(m["verts"] for m in mats_out.values()),
            "skinned_baked": sum(1 for s in skipped
                                 if s["reason"] in ("skinned-bake", "bindpose-no-skin")),
            "shaders": sorted({m["shader"] for m in mats_out.values()}),
            "bytes": sum(p.stat().st_size for p in out_dir.iterdir()),
        },
    }
    (out_dir / "manifest.json").write_text(
        json.dumps(manifest, ensure_ascii=False, indent=1), encoding="utf-8")
    return manifest


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if "--camera" in sys.argv:
        print("%-20s %-24s %7s %6s %6s  %s" %
              ("scene", "camera", "size", "near", "far", "scale"))
        for name in sorted(SCENES):
            cams = cameras(SCENES[name])
            c = next((c for c in cams if c["ortho"] and 1.0 < c["size"] < 100.0), None)
            if not c:
                print("%-20s %-24s %s" % (name, "no world camera",
                                          ",".join("%s/%g" % (x["gameobject"], x["size"])
                                                   for x in cams)))
                continue
            print("%-20s %-24s %7.3f %6.2f %6.1f  %s" % (
                name, (c["gameobject"] or "?")[:24], c["size"], c["near"], c["far"],
                "%.6f" % c["scale"] if c["scale"] else "?"))
        return

    targets = sorted(SCENES) if ("--all" in sys.argv or not args) else args
    for name in targets:
        if name not in SCENES:
            print("skip %s: not a scene" % name)
            continue
        m = export_scene(name, split=mech_split(name))
        if m.get("error"):
            print("%-20s %s" % (name, m["error"]))
            continue
        t = m["totals"]
        print("%-20s %3d mats %4d nodes %7d tris %7d verts  skin-bake %2d  %6.1f MB  %s" % (
            name, t["materials"], t["nodes"], t["tris"], t["verts"], t["skinned_baked"],
            t["bytes"] / 1e6, ",".join(t["shaders"][:4])))


if __name__ == "__main__":
    main()
