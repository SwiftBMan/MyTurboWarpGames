"""用原版资产直译 LevelSelect（封面）的静态外观。

数据来源：
  * LevelSelect.glb：台座塔体 / 章节箱 / 关卡图标 / 投影 / 两张天空板的世界几何、法线、UV0；
  * Dreidel_Mat / IdaCube_Mat / LevelSelect_Background*_Mat / BoxShadow / Icon_*_Mat 的
    材质参数与 Texture2D 贴图。

几何分组（按节点路径 + 材质名，全部来自原版层级）：
  LEVELSELECTTOY/45/45Rotator/**           Dreidel_Mat  -> tower（塔体 + 章节箱 + 圆顶）
  LEVELSELECTTOY/45/45Rotator/**/Pedastal  IdaCube_Mat  -> ped  （台座，与 Prelude 同一 shader）
  LEVELSELECTTOY/45/45Rotator/ShadowTilt   BoxShadow    -> shadow（乘法混合的地面投影）
  LEVELSELECTTOY/BackgroundA|Atop          BackgroundA_Mat -> bga
  LEVELSELECTTOY/BackgroundB               BackgroundB_Mat -> bgb
  LEVELSELECTTOY/45/45Rotator/**/Artifact  Icon_*_Mat   -> icon<k>（加法混合的关卡徽记）

着色：
  * tower 用 Custom/HeightFog：光照项与 InterpolatedLightsAO 同名同义，直接复用
    export_obj.py 的 base_light()；雾项按编译后 GLSL 原样复刻：
    alpha = saturate((dot(worldPos, _Plane.xyz) - _Plane.w) * _Density)，
    再 mix 到 _FogColour。逐顶点混合的残差记在 cover_manifest.json 的 fog 字段。
  * ped 用 InterpolatedLightsAO，与 Prelude 完全同路。
  * bga/bgb/shadow/icon 都是 unlit：顶点色 = 1，贴图原样，靠 Simple3D 的混合模式还原。
  * logo 是 SkinnedMeshRenderer（LevelSelect.glb 未导出其网格），几何由 mvlogo.py 按
    T-Pose_002 首帧蒙皮还原；材质 WHITEMAT = Custom/FlatColour，纯白不受光。

输出：build/prelude/cover_*.obj、cover_tex_*.png、cover_manifest.json。
"""
import json
import math
import os
import re
import struct
import sys

import numpy as np
from PIL import Image
from pathlib import Path

from mvpaths import BUILD, IL2CPP_ASSETS
import mvgeo
import mvkaleido
import mvlogo

GLB = (r"c:\Users\kifary\Desktop\MyTurboWarpGames\Monument Valley\iOS"
       r"\AssetRipper_Export\Assets\SceneHierarchyObject\LevelSelect.glb")
OUT = str(BUILD)
MATERIAL_ROOT = IL2CPP_ASSETS / "Material"
TEXTURE_ROOT = IL2CPP_ASSETS / "Texture2D"

#  原版相机：Scene/CameraOrientation/CameraShake/Main Camera，orthographic size = 12.3，
#  世界旋转与 Prelude 逐元素相同（见 mvgeo.VIEW），所以 SCALE = 1/(2*12.3)。
CAM_ORTHO = 12.3
SCALE0 = 1.0 / (2.0 * CAM_ORTHO)
#  取景参照：ref/cover_orig.jpg（原版 iOS 关卡选择实机截图，iPhone 8 全屏 608x1080，
#  即 build/probe/refsearch/pf_2.jpg）。塔体白色像素包围盒 x 116..490、y 250..807
#  （判据 v>0.8 且 s<0.10，排除顶部 UI 图标）。正交投影下改取景 = 等比缩放 + 平移：
#  缩放由「塔体高占比」定，平移由「包围盒中心」定。实测缩放 1.674x（ortho 12.3 -> 7.35），
#  塔体中心落在 (0.498 W, 0.489 H)；这是实机截图反推的近似，误差见 manifest 的 framing 字段。
REF_W, REF_H = 608.0, 1080.0
REF_TOWER = (116.0, 250.0, 490.0, 807.0)


def load_glb(path):
    data = open(path, "rb").read()
    magic, ver, length = struct.unpack_from("<III", data, 0)
    assert magic == 0x46546C67
    off, js, bn = 12, None, None
    while off < length:
        clen, ctype = struct.unpack_from("<II", data, off)
        chunk = data[off + 8:off + 8 + clen]
        if ctype == 0x4E4F534A:
            js = json.loads(chunk.decode("utf-8"))
        elif ctype == 0x004E4942:
            bn = chunk
        off += 8 + clen
    return js, bn


G, BIN = load_glb(GLB)
NODES, MESHES, ACC, BV = G["nodes"], G["meshes"], G["accessors"], G["bufferViews"]
MATS = G.get("materials", [])
CT = {5120: ("b", 1), 5121: ("B", 1), 5122: ("h", 2),
      5123: ("H", 2), 5125: ("I", 4), 5126: ("f", 4)}
NC = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}


def acc_reader(acc, bvs, bn):
    """给定 accessor/bufferView/二进制块，返回按索引读取的函子。"""
    def read(i):
        a = acc[i]
        bv = bvs[a["bufferView"]]
        fmt, sz = CT[a["componentType"]]
        n = NC[a["type"]]
        stride = bv.get("byteStride") or sz * n
        base = bv.get("byteOffset", 0) + a.get("byteOffset", 0)
        out = []
        for k in range(a["count"]):
            vals = struct.unpack_from("<" + fmt * n, bn, base + k * stride)
            if a.get("normalized") and fmt in "BH":
                vals = tuple(v / 255.0 for v in vals)
            out.append(vals)
        return out
    return read


read_accessor = acc_reader(ACC, BV, BIN)


def qmat(q):
    x, y, z, w = q
    return [[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
            [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
            [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]]


def local_mat(n):
    if "matrix" in n:
        m = n["matrix"]
        return [[m[0], m[4], m[8], m[12]], [m[1], m[5], m[9], m[13]],
                [m[2], m[6], m[10], m[14]], [0, 0, 0, 1]]
    t = n.get("translation", [0, 0, 0])
    r = n.get("rotation", [0, 0, 0, 1])
    s = n.get("scale", [1, 1, 1])
    R = qmat(r)
    return [[R[i][0] * s[0], R[i][1] * s[1], R[i][2] * s[2], t[i]] for i in range(3)] + [[0, 0, 0, 1]]


I4 = [[1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]


def mul(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def xf(M, p):
    return tuple(M[i][0] * p[0] + M[i][1] * p[1] + M[i][2] * p[2] + M[i][3] for i in range(3))


def normal_xf(M, n):
    v = np.asarray(n, dtype=np.float64)
    out = np.asarray([[M[i][j] for j in range(3)] for i in range(3)]) @ v
    L = float(np.linalg.norm(out))
    return out / L if L > 1e-12 else np.array([0.0, 1.0, 0.0])


PARENT = {c: i for i, n in enumerate(NODES) for c in n.get("children", [])}


def path(i):
    p = []
    while i is not None:
        p.append(NODES[i].get("name", "#%d" % i))
        i = PARENT.get(i)
    return "/".join(reversed(p))


TOWER_ROOT = "LEVELSELECTTOY/45/45Rotator/"


def group_of(p, mat):
    """节点路径 + 材质名 -> 渲染分组。返回 None 表示本期不画。"""
    #  LevelPortal_Template 是挂图标的模板节点（运行时复制用），不参与渲染。
    if "LevelPortal_Template" in p:
        return None
    if mat.startswith("Icon_"):
        return "icon_" + mat[5:-4]
    if p.startswith("LEVELSELECTTOY/BackgroundAtop") or p.startswith("LEVELSELECTTOY/BackgroundA"):
        return "bga"
    if p.startswith("LEVELSELECTTOY/BackgroundB"):
        return "bgb"
    if not p.startswith(TOWER_ROOT):
        return None
    if mat == "Dreidel_Mat":
        return "tower"
    if mat == "IdaCube_Mat":
        return "ped"
    if mat == "BoxShadow":
        return "shadow"
    return None


items = []


def walk(idx, parent):
    n = NODES[idx]
    world = mul(parent, local_mat(n))
    if "mesh" in n:
        for prim in MESHES[n["mesh"]]["primitives"]:
            mat = MATS[prim["material"]]["name"] if "material" in prim else "-"
            g = group_of(path(idx), mat)
            if g:
                items.append((g, prim, world))
    for child in n.get("children", []):
        walk(child, world)


for root in G["scenes"][G.get("scene", 0)]["nodes"]:
    walk(root, I4)

# ---------------------------------------------------------------- 材质
def material(name):
    text = (MATERIAL_ROOT / (name + ".mat")).read_text(encoding="utf-8", errors="replace")

    def color(key, default=(0.0, 0.0, 0.0)):
        m = re.search(r"%s: \{r: ([^,]+), g: ([^,]+), b: ([^,]+), a: [^}]+\}" %
                      re.escape(key), text)
        return np.asarray([float(x) for x in m.groups()] if m else default,
                          dtype=np.float64)

    return {
        "light0": color("_LightColour0"),
        "light1": color("_LightColour1"),
        "light2": color("_LightColour2"),
        "light3": color("_LightColour3"),
        "ambient": color("_AmbientColour1"),
        "tint": color("_LightTint", (1.0, 1.0, 1.0)),
        "fog": color("_FogColour"),
    }


DREIDEL = material("Dreidel_Mat")
IDA_CUBE = material("IdaCube_Mat")
SHADOW_GAIN = 1.0

#  Custom/HeightFog 的雾项（由 build/probe/unshader.py 解出的编译 shader 原文）：
#    v = (dot(worldPos, _Plane.xyz) - _Plane.w) * _Density
#    out.rgb = mix(colour, _FogColour, clamp(v, 0, 1))
#  这里逐顶点求 v 并混合；_Plane 是 Unity 世界坐标，而本脚本的顶点是 GLB 坐标（x 取反）。
_fog_text = (MATERIAL_ROOT / "Dreidel_Mat.mat").read_text(encoding="utf-8", errors="replace")
FOG = {
    "colour": DREIDEL["fog"].tolist(),
    "density": float(re.search(r"_Density: ([^\s]+)", _fog_text).group(1)),
    "plane": [float(x) for x in re.search(
        r"_Plane: \{r: ([^,]+), g: ([^,]+), b: ([^,]+), a: ([^}]+)\}", _fog_text).groups()],
}
FOG_STEP = 0.0          # 单个三角形内雾 alpha 的最大跳变（逐顶点插值的残差上界）


def fog_alpha(pos):
    p = FOG["plane"]
    d = (-pos[0]) * p[0] + pos[1] * p[1] + pos[2] * p[2] - p[3]
    return min(max(d * FOG["density"], 0.0), 1.0)


def asin_approx(x):
    """原版 shader 的 asin 多项式（GLSL 里 x 已 clamp 到 [-1,1]）。"""
    x = np.clip(x, -1.0, 1.0)
    ax = abs(float(x))
    return math.copysign(1.0, x) * (1.570796 - math.sqrt(1.0 - ax) * (
        1.570796 + ax * (-0.2146018 + ax * (0.08656672 + ax * -0.03102955))))


def base_light(normal, mat):
    """与 tools/export_obj.py 的同名函数一致（原版 InterpolatedLightsAO 顶点光照）。"""
    n = np.asarray(normal, dtype=np.float64) * np.array([-1.0, 1.0, -1.0])
    flat = np.array([n[0], n[1], 0.0])
    ln = float(np.linalg.norm(flat))
    if ln > 1e-4:
        flat /= ln
    dark = mat["light3"]
    t14 = (1.570796 - asin_approx(-flat[0])) / 1.5708
    a = mat["light0"] if flat[0] < 0.0 else dark
    b = mat["light1"] if flat[1] > 0.0 else dark
    wx = (2.0 - t14) if flat[0] >= 0.0 else t14
    horizontal = a * (1.0 - wx) + b * wx
    t16 = (1.570796 - asin_approx(-n[2])) / 1.5708
    angle2 = 1.0 - t16
    if angle2 <= 0.0:
        angle2 = -angle2
    side_z = mat["light2"] if n[2] >= 0.0 else dark
    base = horizontal * (1.0 - angle2) + side_z * angle2 + mat["ambient"]
    return base * mat["tint"]


# ---------------------------------------------------------------- 图元装配
GROUPS = {}
for g, prim, world in items:
    at = prim["attributes"]
    pos = read_accessor(at["POSITION"])
    uv0 = read_accessor(at["TEXCOORD_0"])
    normal = read_accessor(at["NORMAL"]) if "NORMAL" in at else None
    idx = ([t[0] for t in read_accessor(prim["indices"])]
           if "indices" in prim else list(range(len(pos))))
    tris = GROUPS.setdefault(g, [])
    for t in range(0, len(idx), 3):
        k = (idx[t], idx[t + 1], idx[t + 2])
        tri = []
        for vi in k:
            tri.append([xf(world, pos[vi]), tuple(uv0[vi]),
                        normal_xf(world, normal[vi]) if normal else np.array([0.0, 1.0, 0.0])])
        tris.append(tri)

# ---------------------------------------------------------------- 3D 字标
#  Logo 是 SkinnedMeshRenderer，LevelSelect.glb 里没有它的网格；几何由 mvlogo 按
#  T-Pose_002 首帧蒙皮还原（场景里保存的骨骼局部变换是散开状态，不能直接用）。
#  材质 WHITEMAT = Custom/FlatColour：纯白、不受光、不透明、背面剔除。
LOGO_GROUP = "logo"
for _pname, (_verts, _tris) in mvlogo.logo_parts().items():
    _acc = GROUPS.setdefault(LOGO_GROUP, [])
    for _a, _b, _c in _tris:
        _acc.append([[_verts[i], (0.0, 0.0), (0.0, 0.0, 1.0)] for i in (_a, _b, _c)])


# ---------------------------------------------------------------- 关卡徽章
#  LevelPortal0/Kaleidoscope 是 SkinnedMeshRenderer（Animator 在父节点），
#  LevelSelect.glb 里没有它的网格；几何由 mvkaleido 按 m_BindPose 逐顶点蒙皮还原。
#  场景保存的骨骼姿态是刚体，所以结果是静态的。两个子网格与 m_Materials 顺序一致：
#    portal_plate  = Button_I_Mat        八角数字板（Button_I.png 左上象限，罗马数字 I）
#    portal_petals = Prelude_Panning_Mat 8 瓣环（Prelude_Panning.png 的暖色渐变）
#  两个材质都是 builtin 的 cutout 着色器，贴图没有 alpha 通道，按 unlit 原样绘制。
#  视空间 |z|：数字板均值 3.1364、花瓣环 3.1451，数字板在花瓣之前，深度测试天然正确
#  （与原版截图一致：数字板压住花瓣内缘）。
for _pname, (_verts, _uv, _tris) in mvkaleido.groups(pose="scene").items():
    _acc = GROUPS.setdefault(_pname, [])
    for _a, _b, _c in _tris:
        #  mvkaleido 的输出把 x 取反到 GLB 空间（与 LevelSelect.glb 一致），几何因此镜像，
        #  UV 的 u 也要跟着镜像才能取到原版那一块图集象限。
        _acc.append([[_verts[i], (1.0 - _uv[i][0], _uv[i][1]), np.array([0.0, 1.0, 0.0])]
                     for i in (_a, _b, _c)])


Image.new("RGB", (16, 16), (255, 255, 255)).save(os.path.join(OUT, "cover_tex_logo.png"))

#  材质 -> 光照参数 / 贴图 / 混合方式 / 是否背面剔除
GROUP_LIGHT = {"tower": DREIDEL, "ped": IDA_CUBE}
GROUP_TEXTURE = {
    "tower": TEXTURE_ROOT / "Dreidel.png",
    "ped": TEXTURE_ROOT / "White.png",
    "shadow": TEXTURE_ROOT / "Shadow.png",
    "bga": TEXTURE_ROOT / "LevelSelect_Background_Tex.png",
    "bgb": TEXTURE_ROOT / "LevelSelect_BackgroundB_Tex.png",
    "portal_plate": TEXTURE_ROOT / "Button_I.png",
    "portal_petals": TEXTURE_ROOT / "Prelude_Panning.png",
    LOGO_GROUP: Path(OUT) / "cover_tex_logo.png",
}
for g in GROUPS:
    if g.startswith("icon_"):
        GROUP_TEXTURE[g] = TEXTURE_ROOT / ("Icon_%s.png" % g[5:])

GROUP_BLEND = {"shadow": "multiply"}
for g in GROUPS:
    if g.startswith("icon_"):
        GROUP_BLEND[g] = "additive"
GROUP_CULL = {"tower": True, "ped": True, "shadow": False, "bga": False, "bgb": False,
              "portal_plate": True, "portal_petals": True, LOGO_GROUP: True}
for g in GROUPS:
    GROUP_CULL.setdefault(g, False)
#  manifest 里记录的原始贴图名（build_prelude 据此读 .meta 的过滤模式）。
GROUP_TEXTURE_SRC = {g: Path(p).stem for g, p in GROUP_TEXTURE.items()}
GROUP_TEXTURE_SRC[LOGO_GROUP] = "White"

# ---------------------------------------------------------------- 逐顶点着色
#  与原版一致：lit 分组逐顶点求 base，unlit 分组顶点色恒为 1。
#  8 位顶点色的增益：图集整体乘 gain，顶点色除回去，两者相乘结果不变。
max_base = {g: 1.0 for g in GROUPS if g in GROUP_LIGHT}
max_texel = {g: 0.0 for g in GROUPS if g in GROUP_LIGHT}

images = {}
for g, p in GROUP_TEXTURE.items():
    im = Image.open(p)
    im.load()          # logo 的贴图与输出同名，必须先解码再覆盖写
    images[g] = im
pixels = {g: np.asarray(im.convert("RGB"), dtype=np.float64) / 255.0
          for g, im in images.items()}


def sample(arr, uv, nearest=False, repeat=False):
    h, w = arr.shape[:2]
    u, v = float(uv[0]), float(uv[1])
    if repeat:
        u %= 1.0
        v %= 1.0
    if nearest:
        x = min(max(int(math.floor(u * w)), 0), w - 1)
        y = min(max(int(math.floor(v * h)), 0), h - 1)
        return arr[y, x]
    x, y = u * w - 0.5, v * h - 0.5
    ix, iy = int(math.floor(x)), int(math.floor(y))
    fx, fy = x - ix, y - iy
    if repeat:
        x0, y0 = ix % w, iy % h
        x1, y1 = (x0 + 1) % w, (y0 + 1) % h
    else:
        x = min(max(x, 0.0), w - 1.0)
        y = min(max(y, 0.0), h - 1.0)
        x0, y0 = int(math.floor(x)), int(math.floor(y))
        x1, y1 = min(x0 + 1, w - 1), min(y0 + 1, h - 1)
        fx, fy = x - x0, y - y0
    return ((1 - fx) * (1 - fy) * arr[y0, x0] + fx * (1 - fy) * arr[y0, x1] +
            (1 - fx) * fy * arr[y1, x0] + fx * fy * arr[y1, x1])


#  原版贴图导入设置：Dreidel / Background / Icon / Shadow 都是 Point + Clamp。
shading = {}
for g, tris in GROUPS.items():
    if g not in GROUP_LIGHT:
        shading[g] = [[np.ones(3)] * 3 for _ in tris]
        continue
    mat = GROUP_LIGHT[g]
    rows = []
    for tri in tris:
        row = []
        for _pos, uv0, normal in tri:
            base = base_light(normal, mat)
            if g == "tower":
                #  Dreidel_Mat 用 Custom/HeightFog，只有它有雾；台座是 InterpolatedLightsAO。
                a = fog_alpha(_pos)
                base = base * (1.0 - a) + np.asarray(FOG["colour"]) * a
            texel = float(sample(pixels[g], uv0, nearest=True).mean())
            max_base[g] = max(max_base[g], float(np.max(base)))
            max_texel[g] = max(max_texel[g], texel)
            row.append(base)
        rows.append(row)
        if g == "tower":
            A = [fog_alpha(v[0]) for v in tri]
            FOG_STEP = max(FOG_STEP, max(A) - min(A))
    shading[g] = rows

gain = {}
for g in GROUP_LIGHT:
    hi = max(1.0, max_base[g])
    lo = 1.0 / max(max_texel[g], 1.0 / 255.0)
    gain[g] = round(min(hi, lo), 6)

# ---------------------------------------------------------------- 写 obj / 贴图
manifest_meshes = []
for g, tris in GROUPS.items():
    out_tex = "cover_tex_" + g
    im = images[g]
    if g in gain and gain[g] != 1.0:
        arr = np.asarray(im.convert("RGB"), dtype=np.float64) * gain[g]
        im = Image.fromarray(np.clip(np.rint(arr), 0, 255).astype(np.uint8), "RGB")
    if im.mode not in ("RGB", "RGBA"):
        im = im.convert("RGBA")
    im.save(os.path.join(OUT, out_tex + ".png"), optimize=True)

    objname = "cover_" + g
    lines = ["# Monument Valley LevelSelect - original assets - %s" % g,
             "mtllib %s.mtl" % objname, "o %s" % g]
    vs, vts, fs = [], [], []
    clipped = 0
    for ti, tri in enumerate(tris):
        base_index = len(vs)
        for vi, (pos, uv0, _normal) in enumerate(tri):
            base = shading[g][ti][vi] / (gain.get(g, 1.0))
            if float(np.max(base)) > 1.0:
                clipped += 1
            color = np.clip(base, 0.0, 1.0)
            vs.append("v %.6f %.6f %.6f %.6f %.6f %.6f" %
                      (pos[0], pos[1], pos[2], color[0], color[1], color[2]))
            vts.append("vt %.8f %.8f" % (uv0[0], 1.0 - uv0[1]))
        fs.append("f %d/%d %d/%d %d/%d" %
                  (base_index + 1, base_index + 1, base_index + 2, base_index + 2,
                   base_index + 3, base_index + 3))
    lines += vs + vts + ["usemtl %s" % g, "s 1"] + fs
    with open(os.path.join(OUT, objname + ".obj"), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    with open(os.path.join(OUT, objname + ".mtl"), "w", newline="\n") as f:
        f.write("newmtl %s\nKd 1 1 1\nKa 0 0 0\nKs 0 0 0\nd 1\nillum 1\n" % g)
    ps = [v[0] for tri in tris for v in tri]
    manifest_meshes.append({
        "name": g, "obj": objname + ".obj", "texture": out_tex,
        "texture_src": GROUP_TEXTURE_SRC[g],
        "blend": GROUP_BLEND.get(g, "default"), "cull": GROUP_CULL[g],
        "tris": len(tris), "clipped_verts": clipped,
        "bbox": [round(min(p[k] for p in ps), 3) for k in range(3)] +
                [round(max(p[k] for p in ps), 3) for k in range(3)],
        "alpha": images[g].mode == "RGBA" and bool(
            np.asarray(images[g].convert("RGBA"))[..., 3].min() < 255),
    })

# ---------------------------------------------------------------- 取景
#  CENTER：把 tower+ped 的屏幕包围盒中心对到原版实机截图的对应位置；缩放由塔体高占比定。
ATLAS_PTS = np.asarray([v[0] for g in ("tower", "ped") for tri in GROUPS[g] for v in tri],
                       dtype=np.float64)
VIEW = np.asarray(mvgeo.VIEW, dtype=np.float64)
CENTER = np.asarray(mvgeo.CENTER, dtype=np.float64)


def screen_bbox(pts, center, scale):
    q = (pts - center) * scale
    v = q @ VIEW.T
    px = (v[:, 0] / mvgeo.ASPECT + 1.0) * 0.5 * mvgeo.W
    py = (1.0 - v[:, 1]) * 0.5 * mvgeo.H
    return px.min(), px.max(), py.min(), py.max()


SCALE = SCALE0
_bx0, _bx1, _by0, _by1 = screen_bbox(ATLAS_PTS, CENTER, SCALE0)
ZOOM = (REF_TOWER[3] - REF_TOWER[1]) / REF_H * mvgeo.H / (_by1 - _by0)
SCALE = SCALE0 * ZOOM
TARGET = ((REF_TOWER[0] + REF_TOWER[2]) * 0.5 / REF_W * mvgeo.W,
          (REF_TOWER[1] + REF_TOWER[3]) * 0.5 / REF_H * mvgeo.H)
bx0, bx1, by0, by1 = screen_bbox(ATLAS_PTS, CENTER, SCALE)
dx = TARGET[0] - 0.5 * (bx0 + bx1)
dy = TARGET[1] - 0.5 * (by0 + by1)
AX = SCALE * mvgeo.W / (2.0 * mvgeo.ASPECT)
AY = -SCALE * mvgeo.H / 2.0
CENTER = CENTER + VIEW[0] * (-dx / AX) + VIEW[1] * (-dy / AY)
bx0, bx1, by0, by1 = screen_bbox(ATLAS_PTS, CENTER, SCALE)

#  3D 字标：原版关卡选择画面里没有它（实机截图顶部只有 UI 图标），按实测取景它会整体
#  移出画面顶端，这里只记录位置，不做额外下移。
LOGO_PTS = np.asarray([v[0] for tri in GROUPS[LOGO_GROUP] for v in tri],
                      dtype=np.float64)
lx0, lx1, ly0, ly1 = screen_bbox(LOGO_PTS, CENTER, SCALE)

#  近远裁剪面：Simple3D 的 modelToWorld 里带 T(-CENTER)，worldToView 里带 T(0,0,CAM_Z)，
#  相机的视空间 z 为负，正交投影按 |z| 落在 [NEAR, FAR] 内才可见（第一章 NEAR/FAR=1/3 与此一致）。
#  字标按实测取景整体在画面外，不参与裁剪范围。
ALL_PTS = np.asarray([v[0] for g in GROUPS if g != LOGO_GROUP
                      for tri in GROUPS[g] for v in tri], dtype=np.float64)
vz = ((ALL_PTS - CENTER) * SCALE) @ VIEW[2] + mvgeo.CAM_Z
NEAR = max(0.01, math.floor((-vz.max() - 0.25) * 100) / 100.0)
FAR = math.ceil((-vz.min() + 0.25) * 100) / 100.0

ORDER = ["bga", "bgb", "shadow", LOGO_GROUP, "tower", "ped",
         "portal_petals", "portal_plate"] + sorted(
    g for g in GROUPS if g.startswith("icon_"))
manifest_meshes.sort(key=lambda m: ORDER.index(m["name"]) if m["name"] in ORDER else 99)

manifest = {
    "camera": {"scale": round(SCALE, 8), "center": [round(float(x), 6) for x in CENTER],
               "near": NEAR, "far": FAR, "ortho_size": round(CAM_ORTHO / ZOOM, 4)},
    "framing": {
        "note": "按原版实机截图反推：正交投影下等比缩放 + 平移。zoom 由塔体白色包围盒的高占比"
                "定，平移由包围盒中心定。",
        "ref": "ref/cover_orig.jpg (608x1080)",
        "ref_tower_white_bbox": list(REF_TOWER),
        "zoom": round(ZOOM, 6),
        "target": [round(TARGET[0], 2), round(TARGET[1], 2)],
    },
    "tower_screen_bbox": [round(bx0, 2), round(bx1, 2), round(by0, 2), round(by1, 2)],
    "logo_screen_bbox": [round(lx0, 2), round(lx1, 2), round(ly0, 2), round(ly1, 2)],
    "meshes": manifest_meshes,
    "fog": {
        "note": "Custom/HeightFog 的雾项已按编译后 GLSL 复刻："
                "alpha = saturate((dot(worldPos, _Plane.xyz) - _Plane.w) * _Density)，"
                "rgb = mix(colour, _FogColour, alpha)；逐顶点混合。",
        "params": FOG,
        "max_vertex_alpha_step": round(FOG_STEP, 6),
        "measured_residual": {
            "note": "逐顶点混合 vs 逐片元混合的实测差异（build/probe/fog_vf.py，封面相机，"
                    "塔体覆盖 20594 px）：平均 |Δ| 0.00025，p99 0.0098，最大 0.0205；"
                    "差异只出现在雾过渡带跨越单个三角形的 0.13% 像素上。",
            "mean_abs": 0.00025,
            "p99": 0.0098,
            "max_abs": 0.0205,
        },
    },
}
with open(os.path.join(OUT, "cover_manifest.json"), "w", encoding="utf-8") as f:
    json.dump(manifest, f, ensure_ascii=False, indent=1)

print(json.dumps({"camera": manifest["camera"],
                  "tower_screen_bbox": manifest["tower_screen_bbox"],
                  "meshes": [(m["name"], m["tris"], m["blend"], m["bbox"])
                             for m in manifest_meshes],
                  "gain": gain}, indent=1))
