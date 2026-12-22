"""用原版资产直译 Prelude 的静态外观。

输入资产：
  * Prelude Export.glb：世界几何、NORMAL、TEXCOORD_0；
  * Prelude.png / PreludeLightPool.png / Prelude_RotatorAnimated.png：原版图集；
  * 三个 .mat：三向光照、环境色和着色参数。

原版 Custom/InterpolatedLightsAO 顶点阶段（反编译 GLSL）：
  worldN = normalize(ObjectToWorld * n)
  base   = 三向法线光照 + AmbientColour1
片元阶段：
  color = base * LightTint * texture(_MainTex, uv0)

Simple3D 的片元固定为「图集 × 顶点色」，所以顶点色直接取 base，图集保持原样。
参考渲染（build/probe/ref3d.py）证明：法线取 glTF * (-1,1,-1)、UV 不做 V 翻转、
逐像素采样图集，能复现原版截图里的终点平台同心贴花。

Simple3D 的顶点色是 8 位，base 可能略大于 1，所以每张图集统一乘一个增益：
  gain = min(max(1, max(base)), 1 / max(采样到的图集亮度))
  图集像素 *= gain，顶点色 = clamp(base / gain)
两者相乘等于 base × 图集，增益只影响 8 位量化精度。
图集本身不做其它改动（不 flatten、不加颗粒、不从截图取像素）。

近似（相对原版）：
  * 不烘 Unity lightmap 阴影（base 里没有阴影项）。实测开阴影整图误差反而更大，
    且 Simple3D 无片元阶段，逐顶点折入阴影会在面上留下原版没有的硬条纹。
  * 每材质统一增益引入的量化误差。

输出：level/rotor/handle/pool.obj、tex0/tex1/tex4.png。
"""
import json
import math
import os
import re
import struct
import sys

import numpy as np
from PIL import Image

from mvpaths import GLB, BUILD, IL2CPP_ASSETS
import mvgeo

SRC = sys.argv[1] if len(sys.argv) > 1 else str(GLB)
OUT = sys.argv[2] if len(sys.argv) > 2 else str(BUILD)
FLIP = "--flip" in sys.argv
os.makedirs(OUT, exist_ok=True)

ASSET_ROOT = GLB.parent.parent
TEXTURE_ROOT = ASSET_ROOT / "Texture2D"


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


G, BIN = load_glb(SRC)
NODES, MESHES, ACC, BV = G["nodes"], G["meshes"], G["accessors"], G["bufferViews"]
CT = {5120: ("b", 1), 5121: ("B", 1), 5122: ("h", 2),
      5123: ("H", 2), 5125: ("I", 4), 5126: ("f", 4)}
NC = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}


def read_accessor(i):
    a = ACC[i]
    bv = BV[a["bufferView"]]
    fmt, sz = CT[a["componentType"]]
    n = NC[a["type"]]
    stride = bv.get("byteStride") or sz * n
    base = bv.get("byteOffset", 0) + a.get("byteOffset", 0)
    out = []
    for k in range(a["count"]):
        vals = struct.unpack_from("<" + fmt * n, BIN, base + k * stride)
        if a.get("normalized") and fmt in "BH":
            vals = tuple(v / 255.0 for v in vals)
        out.append(vals)
    return out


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
    return [[R[i][0] * s[0], R[i][1] * s[1], R[i][2] * s[2], t[i]]
            for i in range(3)] + [[0, 0, 0, 1]]


I4 = [[1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]


def mul(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)]
            for i in range(4)]


def xf(M, p):
    return tuple(M[i][0] * p[0] + M[i][1] * p[1] + M[i][2] * p[2] + M[i][3]
                 for i in range(3))


def normal_xf(M, n):
    v = np.asarray(n, dtype=np.float64)
    out = np.asarray([[M[i][j] for j in range(3)] for i in range(3)]) @ v
    length = float(np.linalg.norm(out))
    return out / length if length > 1e-12 else np.array([0.0, 1.0, 0.0])


PARENT = {}
for i, n in enumerate(NODES):
    for c in n.get("children", []):
        PARENT[c] = i


def path(i):
    p = []
    while i is not None:
        p.append(NODES[i].get("name", "#%d" % i))
        i = PARENT.get(i)
    return "/".join(reversed(p))


def group_of(idx):
    p = path(idx)
    if p.startswith("Floor/Rotator/Handle/"):
        return "handle"
    if p.startswith("Floor/Rotator/") and "Handle" not in p:
        return "rotor"
    if p == "Floor/_Vis/_Combined_VisChild_Prelude_Mat":
        return "level"
    if p == "Floor/_Vis/_Combined_VisChild_PreludeLightPool_Mat":
        return "pool"
    return None


raw = {"level": [], "rotor": [], "handle": [], "pool": []}
items = []


def walk(idx, parent):
    n = NODES[idx]
    world = mul(parent, local_mat(n))
    if "mesh" in n:
        group = group_of(idx)
        if group:
            items.append((group, n["mesh"], world))
    for child in n.get("children", []):
        walk(child, world)


for root in G["scenes"][G.get("scene", 0)]["nodes"]:
    walk(root, I4)

# 每个顶点保留：世界位置、glTF UV0、世界法线。
for group, mesh_index, world in items:
    for primitive in MESHES[mesh_index]["primitives"]:
        at = primitive["attributes"]
        pos = read_accessor(at["POSITION"])
        normal = read_accessor(at["NORMAL"])
        uv0 = read_accessor(at["TEXCOORD_0"])
        indices = ([t[0] for t in read_accessor(primitive["indices"])]
                   if "indices" in primitive else list(range(len(pos))))
        for t in range(0, len(indices), 3):
            k = (indices[t], indices[t + 1], indices[t + 2])
            if FLIP:
                k = (k[0], k[2], k[1])
            tri = []
            for vi in k:
                tri.append([xf(world, pos[vi]), tuple(uv0[vi]),
                            normal_xf(world, normal[vi])])
            raw[group].append(tri)

GROUPS = {k: v for k, v in raw.items() if v}


def material(path):
    text = path.read_text(encoding="utf-8")

    def color(name, default=(0.0, 0.0, 0.0)):
        m = re.search(r"%s: \{r: ([^,]+), g: ([^,]+), b: ([^,]+), a: [^}]+\}" %
                      re.escape(name), text)
        return np.asarray([float(x) for x in m.groups()] if m else default,
                          dtype=np.float64)

    return {
        "light0": color("_LightColour0"),
        "light1": color("_LightColour1"),
        "light2": color("_LightColour2"),
        "light3": color("_LightColour3"),
        "ambient": color("_AmbientColour1"),
        "tint": color("_LightTint", (1.0, 1.0, 1.0)),
    }


MATERIAL_ROOT = IL2CPP_ASSETS / "Material"
LEVEL_MAT = material(MATERIAL_ROOT / "Prelude_Mat.mat")
POOL_MAT = material(MATERIAL_ROOT / "PreludeLightPool_Mat.mat")
HANDLE_MAT = material(MATERIAL_ROOT / "Prelude_RotatorAnimated_Mat.mat")
GROUP_MAT = {"level": LEVEL_MAT, "rotor": LEVEL_MAT,
             "pool": POOL_MAT, "handle": HANDLE_MAT}
GROUP_TEXTURE = {"level": "main", "rotor": "main",
                 "pool": "pool", "handle": "handle"}
TEXTURE_FILES = {
    "main": TEXTURE_ROOT / "Prelude.png",
    "pool": TEXTURE_ROOT / "PreludeLightPool.png",
    "handle": TEXTURE_ROOT / "Prelude_RotatorAnimated.png",
}
TEXTURE_OUT = {"main": "tex0", "pool": "tex1", "handle": "tex4"}

images = {k: Image.open(v).convert("RGB") for k, v in TEXTURE_FILES.items()}
pixels = {k: np.asarray(v, dtype=np.float64) / 255.0 for k, v in images.items()}


def sample(arr, uv, nearest=False, repeat=False):
    """按原版纹理导入设置采样；arr 的第一轴是图片自上而下。"""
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


def sample_texture(key, uv):
    # Prelude：Point + Clamp；把手：Bilinear + Repeat；光池：Bilinear + Clamp。
    return sample(pixels[key], uv, nearest=key == "main", repeat=key == "handle")


def asin_approx(x):
    """原版 shader 的 asin 多项式（GLSL 里 x 已 clamp 到 [-1,1]）。"""
    x = np.clip(x, -1.0, 1.0)
    ax = abs(float(x))
    return math.copysign(1.0, x) * (1.570796 - math.sqrt(1.0 - ax) * (
        1.570796 + ax * (-0.2146018 + ax * (0.08656672 + ax * -0.03102955))))


def base_light(normal, mat):
    """原版 InterpolatedLightsAO 顶点 shader 的逐顶点光照。"""
    # glTF 导出为匹配坐标系把 X、Z 镜像；原版光照仍按 Unity 世界法线求值。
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
    #  与原版截图统计最吻合的分支（见 build/probe/ref3d.py 的约定扫描）：
    #  n.z >= 0 取 LightColour2，否则取 LightColour3。
    side_z = mat["light2"] if n[2] >= 0.0 else dark
    base = horizontal * (1.0 - angle2) + side_z * angle2 + mat["ambient"]
    return base * mat["tint"]


# 逐顶点求 base，同时记录各图集实际被采样到的最大亮度（用于选增益）。
shading = {}
max_base = {k: 1.0 for k in TEXTURE_FILES}
max_texel = {k: 0.0 for k in TEXTURE_FILES}
for group, tris in GROUPS.items():
    mat = GROUP_MAT[group]
    key = GROUP_TEXTURE[group]
    rows = []
    for tri in tris:
        row = []
        for _pos, uv0, normal in tri:
            base = base_light(normal, mat)
            texel = float(sample_texture(key, uv0).mean())
            max_base[key] = max(max_base[key], float(np.max(base)))
            max_texel[key] = max(max_texel[key], texel)
            row.append(base)
        rows.append(row)
    shading[group] = rows

#  gain 同时受两条 8 位上限约束；达不到时顶点色截断，误差只落在最亮的面上。
gain = {}
for key in TEXTURE_FILES:
    hi = max(1.0, max_base[key])
    lo = 1.0 / max(max_texel[key], 1.0 / 255.0)
    gain[key] = round(min(hi, lo), 6)
    print("%s: max base %.4f  max texel %.4f  ->  gain %.4f%s"
          % (TEXTURE_OUT[key], max_base[key], max_texel[key], gain[key],
             "  (顶点色截断)" if gain[key] + 1e-9 < hi else ""))

for key in images:
    arr = pixels[key] * 255.0 * gain[key]
    out_image = Image.fromarray(np.clip(np.rint(arr), 0, 255).astype(np.uint8), "RGB")
    out_image.save(os.path.join(OUT, TEXTURE_OUT[key] + ".png"), optimize=True)

summary = {}
dynamic_output = {}
for group, tris in GROUPS.items():
    key = GROUP_TEXTURE[group]
    if group in ("rotor", "handle"):
        dynamic_output[group] = {k: [] for k in
                                 ("nx", "ny", "nz", "scale", "or", "og", "ob")}
    lines = ["# Monument Valley Prelude - original assets - %s" % group,
             "mtllib %s.mtl" % group, "o %s" % group]
    vs, vts, fs = [], [], []
    clipped = 0
    for ti, tri in enumerate(tris):
        base_index = len(vs)
        for vi, (pos, uv0, normal) in enumerate(tri):
            base = shading[group][ti][vi] / gain[key]
            if float(np.max(base)) > 1.0:
                clipped += 1
            color = np.clip(base, 0.0, 1.0)
            if group in dynamic_output:
                dyn = dynamic_output[group]
                unity_normal = normal * np.array([-1.0, 1.0, -1.0])
                dyn["nx"].append(float(unity_normal[0]))
                dyn["ny"].append(float(unity_normal[1]))
                dyn["nz"].append(float(unity_normal[2]))
                dyn["scale"].append(float(1.0 / gain[key]))
                for k in ("or", "og", "ob"):
                    dyn[k].append(0.0)
            vs.append("v %.6f %.6f %.6f %.6f %.6f %.6f" %
                      (pos[0], pos[1], pos[2], color[0], color[1], color[2]))
            # Simple3D 的 OBJ 导入器还会翻一次 V，净效果就是 glTF 原生 UV。
            vts.append("vt %.8f %.8f" % (uv0[0], 1.0 - uv0[1]))
        fs.append("f %d/%d %d/%d %d/%d" %
                  (base_index + 1, base_index + 1, base_index + 2, base_index + 2,
                   base_index + 3, base_index + 3))
    lines += vs + vts
    lines += ["usemtl %s" % group, "s 1"] + fs
    with open(os.path.join(OUT, group + ".obj"), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    with open(os.path.join(OUT, group + ".mtl"), "w", newline="\n") as f:
        f.write("newmtl %s\nKd 1 1 1\nKa 0 0 0\nKs 0 0 0\nd 1\nillum 1\n" % group)
    ps = [v[0] for tri in tris for v in tri]
    summary[group] = {
        "tris": len(tris), "verts": len(vs), "texture": TEXTURE_OUT[key],
        "clipped_verts": clipped,
        "bbox": [round(min(p[k] for p in ps), 3) for k in range(3)] +
                [round(max(p[k] for p in ps), 3) for k in range(3)],
    }

import gen_bg_obj  # noqa: F401  # 背景板几何与此次材质替换无关，沿用原生成器。

dynamic_materials = {}
for group in dynamic_output:
    mat = GROUP_MAT[group]
    dynamic_materials[group] = {
        key: (mat[key] * mat["tint"]).tolist()
        for key in ("light0", "light1", "light2", "ambient")
    }
with open(os.path.join(OUT, "dynamic_light.json"), "w", encoding="utf-8") as f:
    json.dump({"groups": dynamic_output, "materials": dynamic_materials},
              f, separators=(",", ":"))

texture_summary = {TEXTURE_OUT[k]: {"size": list(images[k].size),
                                    "gain": gain[k]}
                   for k in TEXTURE_FILES}
print(json.dumps({"groups": summary, "textures": texture_summary}, indent=1))
print("OUT:", OUT)
