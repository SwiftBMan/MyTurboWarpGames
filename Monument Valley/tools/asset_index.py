# -*- coding: utf-8 -*-
"""原版素材索引：把 iOS 导出资产整理成一份可机器读取的清单。

只读脚本，不改任何资产、不重建 build/prelude。输出 build/asset_inventory.json，
并在控制台打印按类别的摘要与「章节表 + 现有脚本覆盖」。

字段：
  roots        各资产根目录（相对工程根）
  counts       每类资产的文件数
  chapters     章节表：BuildSettings 的打包顺序 + 本地化标题 + 场景/GLB 文件
  scenes       场景规模、相机、引用的 mesh/material/脚本
  meshes       网格：顶点/三角/是否蒙皮/材质/出现场景/GLB 路径
  materials    材质：shader 名、_MainTex 指向的贴图、贴图槽与颜色参数
  textures     贴图：像素尺寸、是否带 alpha
  clips        动画：时长、采样率、曲线数、目标节点
  audio        音频：路径、格式、字节数
  fonts/shaders/scripts/textassets
  localization 本地化表（英文 + 简体中文）
"""
import csv
import datetime
import io
import json
import re
import struct
from pathlib import Path

from PIL import Image

import mvpaths

IL = mvpaths.IL2CPP_ASSETS                     # IL2CPP 工程（有 .asset/.mat/.anim/.png）
ROOT = mvpaths.ROOT
EXPORT = ROOT / "iOS" / "AssetRipper_Export" / "Assets"   # 直出（glb/wav/png）
MESH_GLB = EXPORT / "Mesh"
SCENE_GLB = EXPORT / "SceneHierarchyObject"
RES = EXPORT / "Resources"
OUT = mvpaths.BUILD / "asset_inventory.json"


def read(p):
    return Path(p).read_text(encoding="utf-8", errors="replace")


def guid_map(folder, suffix):
    """{guid: 资产名}。suffix 是去掉 .meta 后的扩展名（如 '.asset'）。"""
    out = {}
    for p in Path(folder).rglob("*" + suffix + ".meta"):
        m = re.search(r"^guid: (\w+)", read(p), re.M)
        if m:
            out[m.group(1)] = p.name[:-len(".meta") - len(suffix)]
    return out


GUID_TEX = guid_map(IL / "Texture2D", ".png")
GUID_MAT = guid_map(IL / "Material", ".mat")
GUID_MESH = guid_map(IL / "Mesh", ".asset")
GUID_SCRIPT = guid_map(IL / "Scripts", ".cs")
GUID_SHADER = {}
for _p in (IL / "Shader").rglob("*.shader.meta"):
    _m = re.search(r"^guid: (\w+)", read(_p), re.M)
    if _m:
        GUID_SHADER[_m.group(1)] = _p.name[:-len(".shader.meta")]

SHADER_NAME = {}
for _p in (IL / "Shader").glob("*.shader"):
    _m = re.search(r'^Shader\s+"([^"]+)"', read(_p), re.M)
    SHADER_NAME[_p.stem] = _m.group(1) if _m else _p.stem


# ---------------------------------------------------------------- GLB
def glb_json(path):
    """只读 GLB 的 JSON 块（第一个 chunk）。"""
    with open(path, "rb") as f:
        head = f.read(12)
        if len(head) < 12:
            return None
        magic, ver, length = struct.unpack_from("<III", head, 0)
        if magic != 0x46546C67:
            return None
        clen, ctype = struct.unpack_from("<II", f.read(8))
        if ctype != 0x4E4F534A:
            return None
        return json.loads(f.read(clen).decode("utf-8"))


def mesh_stats(path):
    js = glb_json(path)
    if not js:
        return {}
    acc = js.get("accessors", [])
    verts = tris = prims = 0
    skinned = False
    for m in js.get("meshes", []):
        for pr in m.get("primitives", []):
            prims += 1
            at = pr.get("attributes", {})
            if "POSITION" in at:
                verts += acc[at["POSITION"]]["count"]
            if "JOINTS_0" in at:
                skinned = True
            if "indices" in pr:
                tris += acc[pr["indices"]]["count"] // 3
    return {"verts": verts, "tris": tris, "prims": prims, "skinned": skinned}


# ---------------------------------------------------------------- meshes
MESHES = {}
for _p in sorted(MESH_GLB.glob("*.glb")):
    st = mesh_stats(_p)
    MESHES[_p.stem] = {
        "glb": str(_p.relative_to(ROOT)).replace("\\", "/"),
        "bytes": _p.stat().st_size,
        "verts": st.get("verts", 0),
        "tris": st.get("tris", 0),
        "prims": st.get("prims", 0),
        "skinned": st.get("skinned", False),
        "scenes": [],
    }
MESH_OF_GUID = {g: n for g, n in GUID_MESH.items() if n in MESHES}


# ---------------------------------------------------------------- materials
MATERIALS = {}
_re_name = re.compile(r"^  m_Name: (.+)$", re.M)
_re_shader = re.compile(r"m_Shader: \{fileID: \d+, guid: (\w+)")
_re_queue = re.compile(r"m_CustomRenderQueue: (-?\d+)")
_re_texenv = re.compile(r"(\w+):\n\s+m_Texture: \{fileID: \d+(?:, guid: (\w+))?")
_re_float = re.compile(r"^      (\w+): (-?[\d.eE+-]+)$", re.M)
_re_color = re.compile(r"^      (\w+): \{r: ([^,]+), g: ([^,]+), b: ([^,]+), a: ([^}]+)\}", re.M)

for _p in sorted((IL / "Material").glob("*.mat")):
    t = read(_p)
    name = (_re_name.search(t).group(1).strip() if _re_name.search(t) else _p.stem)
    sh = _re_shader.search(t)
    shader = SHADER_NAME.get(GUID_SHADER.get(sh.group(1), ""), "?") if sh else None
    q = _re_queue.search(t)
    tex = {}
    seg = t.split("m_TexEnvs:", 1)[1] if "m_TexEnvs:" in t else ""
    seg = seg.split("m_Floats:", 1)[0]
    for slot, g in _re_texenv.findall(seg):
        tex[slot] = GUID_TEX.get(g) if g else None
    fl = {k: float(v) for k, v in _re_float.findall(t)}
    co = {k: [round(float(x), 4) for x in (r, g, b, a)]
          for k, r, g, b, a in _re_color.findall(t)}
    MATERIALS[name] = {"shader": shader, "queue": int(q.group(1)) if q else None,
                       "tex": tex, "floats": fl, "colors": co}
MAT_OF_GUID = {g: n for g, n in GUID_MAT.items() if n in MATERIALS}


# ---------------------------------------------------------------- textures
TEXTURES = {}
for _p in sorted((IL / "Texture2D").glob("*.png")):
    with Image.open(_p) as im:
        w, h = im.size
        alpha = im.mode in ("RGBA", "LA") or "transparency" in im.info
    TEXTURES[_p.stem] = {"png": str(_p.relative_to(ROOT)).replace("\\", "/"),
                         "w": w, "h": h, "alpha": bool(alpha),
                         "bytes": _p.stat().st_size}


# ---------------------------------------------------------------- clips
CLIPS = {}
_re_clip_name = re.compile(r"^  m_Name: (.+)$", re.M)
_re_rate = re.compile(r"m_SampleRate: ([\d.]+)")
_re_stop = re.compile(r"m_StopTime: ([\d.]+)")
for _p in sorted((IL / "AnimationClip").glob("*.anim")):
    t = read(_p)
    nm = _re_clip_name.search(t)
    paths = set(re.findall(r"^    path: (.+)$", t, re.M))
    CLIPS[_p.stem] = {
        "name": nm.group(1).strip() if nm else _p.stem,
        "file": str(_p.relative_to(ROOT)).replace("\\", "/"),
        "rate": float(_re_rate.search(t).group(1)) if _re_rate.search(t) else None,
        "stop": float(_re_stop.search(t).group(1)) if _re_stop.search(t) else None,
        "curves": len(re.findall(r"^  - curve:$", t, re.M)),
        "targets": sorted(paths)[:64],
        "target_count": len(paths),
    }


# ---------------------------------------------------------------- scenes
RE_GO = re.compile(r"^--- !u!1 &", re.M)
RE_TF = re.compile(r"^--- !u!4 &", re.M)
RE_MR = re.compile(r"^--- !u!23 &", re.M)
RE_SMR = re.compile(r"^--- !u!137 &", re.M)
RE_MB = re.compile(r"^--- !u!114 &", re.M)
RE_CAM = re.compile(r"^--- !u!20 &", re.M)
RE_AUDIO = re.compile(r"^--- !u!82 &", re.M)
RE_MESH_REF = re.compile(r"m_Mesh: \{fileID: \d+(?:, guid: (\w+))?")
RE_MAT_REF = re.compile(r"m_Materials:\n((?:\s*- \{fileID: \d+(?:, guid: \w+)?[^\n]*\}\n)+)")
RE_MAT_GUID = re.compile(r"guid: (\w+)")
RE_SCRIPT_REF = re.compile(r"m_Script: \{fileID: \d+, guid: (\w+)")
RE_ORTHO = re.compile(r"orthographic size: ([\d.]+)")

SCENES = {}
for _p in sorted((IL / "Scenes").rglob("*.unity")):
    t = read(_p)
    mesh_g = {g for g in RE_MESH_REF.findall(t) if g}
    mat_g = set()
    for blk in RE_MAT_REF.findall(t):
        mat_g.update(RE_MAT_GUID.findall(blk))
    scr_g = set(RE_SCRIPT_REF.findall(t))
    glb = SCENE_GLB / (_p.stem.replace(" Export", "") + ".glb")
    if not glb.exists():
        glb = SCENE_GLB / (_p.stem + ".glb")
    SCENES[_p.stem] = {
        "unity": str(_p.relative_to(ROOT)).replace("\\", "/"),
        "bytes": _p.stat().st_size,
        "glb": str(glb.relative_to(ROOT)).replace("\\", "/") if glb.exists() else None,
        "glb_bytes": glb.stat().st_size if glb.exists() else 0,
        "gameobjects": len(RE_GO.findall(t)),
        "transforms": len(RE_TF.findall(t)),
        "mesh_renderers": len(RE_MR.findall(t)),
        "skinned_renderers": len(RE_SMR.findall(t)),
        "monobehaviours": len(RE_MB.findall(t)),
        "cameras": len(RE_CAM.findall(t)),
        "camera_ortho": [float(x) for x in RE_ORTHO.findall(t)][:8],
        "audio_sources": len(RE_AUDIO.findall(t)),
        "meshes": sorted({MESH_OF_GUID[g] for g in mesh_g if g in MESH_OF_GUID}),
        "mesh_guids_unknown": len([g for g in mesh_g if g not in MESH_OF_GUID]),
        "materials": sorted({MAT_OF_GUID[g] for g in mat_g if g in MAT_OF_GUID}),
        "scripts": sorted({GUID_SCRIPT.get(g, g) for g in scr_g}),
    }
    s = SCENES[_p.stem]
    s["shaders"] = sorted({MATERIALS[m]["shader"] for m in s["materials"]
                           if MATERIALS.get(m, {}).get("shader")})
    s["textures"] = len({t for m in s["materials"]
                         for t in (MATERIALS.get(m, {}).get("tex") or {}).values() if t})

for sname, s in SCENES.items():
    for mn in s["meshes"]:
        MESHES[mn]["scenes"].append(sname)


# ---------------------------------------------------------------- audio / fonts / misc
AUDIO = []
for _p in sorted(RES.rglob("*")):
    if _p.is_file() and _p.suffix.lower() in (".wav", ".ogg", ".mp3"):
        AUDIO.append({"path": str(_p.relative_to(ROOT)).replace("\\", "/"),
                      "bytes": _p.stat().st_size})
AUDIO_BY_DIR = {}
for a in AUDIO:
    d = Path(a["path"]).parent.name
    AUDIO_BY_DIR[d] = AUDIO_BY_DIR.get(d, 0) + 1

FONTS = [str(p.relative_to(ROOT)).replace("\\", "/")
         for p in (IL / "Font").glob("*") if p.suffix in (".ttf", ".otf")]
SCRIPTS = sorted(p.stem for p in (IL / "Scripts").rglob("*.cs"))
SHADERS = sorted(SHADER_NAME.get(p.stem, p.stem) for p in (IL / "Shader").rglob("*.shader"))


# ---------------------------------------------------------------- localization
LOC = {}
_p = IL / "TextAsset" / "Localised Strings.txt"
if _p.exists():
    rows = list(csv.reader(io.StringIO(read(_p).lstrip("\ufeff"))))
    if rows:
        hdr = rows[0]
        ie = hdr.index("English")
        iz = hdr.index("ChineseSimplified")
        for r in rows[1:]:
            if len(r) > iz and r[0]:
                LOC[r[0]] = {"en": r[ie], "zh": r[iz]}


# ---------------------------------------------------------------- chapters
BS = json.loads(read(EXPORT / "BuildSettings" / "BuildSettings.json"))
CHAPTERS = []
for i, path in enumerate(BS.get("m_Scenes", [])):
    scene = Path(path).stem                           # "Prelude Export"
    slug = scene.lower().replace(" export", "").replace(" ", "_")
    title = LOC.get("level_%s_name" % slug, {}).get("en")
    sub = LOC.get("level_%s_subtitle" % slug, {}).get("en")
    s = SCENES.get(scene, {})
    CHAPTERS.append({
        "build_index": i,
        "scene": scene,
        "title": title,
        "title_zh": LOC.get("level_%s_name" % slug, {}).get("zh"),
        "subtitle": sub,
        "glb": s.get("glb"),
        "glb_bytes": s.get("glb_bytes", 0),
        "unity_bytes": s.get("bytes", 0),
        "meshes": len(s.get("meshes", [])),
        "materials": len(s.get("materials", [])),
        "scripts": len(s.get("scripts", [])),
        "gameobjects": s.get("gameobjects", 0),
        "skinned_renderers": s.get("skinned_renderers", 0),
        "camera_ortho": s.get("camera_ortho", []),
        "shaders": len(s.get("shaders", [])),
        "textures": s.get("textures", 0),
    })

USED_MESH = sorted(m for m, v in MESHES.items() if v["scenes"])
USED_MAT = sorted({m for s in SCENES.values() for m in s["materials"]})
COVERAGE = {
    "meshes_used": len(USED_MESH),
    "meshes_unused": len(MESHES) - len(USED_MESH),
    "mesh_refs_unknown": sum(s["mesh_guids_unknown"] for s in SCENES.values()),
    "materials_used": len(USED_MAT),
    "materials_unused": len(MATERIALS) - len(USED_MAT),
}

# 现有脚本覆盖：哪些场景的几何已经导出过（对照 tools/ 的实际输出）
DONE = {"Prelude Export": "export_obj.py -> build/prelude/level|pool|rotor|handle|bg.obj",
        "LevelSelect": "export_cover.py -> build/prelude/cover_*.obj"}

INV = {
    "generated": datetime.datetime.now().isoformat(timespec="seconds"),
    "roots": {
        "il2cpp_assets": str(IL.relative_to(ROOT)).replace("\\", "/"),
        "ripper_export": str(EXPORT.relative_to(ROOT)).replace("\\", "/"),
        "mesh_glb": str(MESH_GLB.relative_to(ROOT)).replace("\\", "/"),
        "scene_glb": str(SCENE_GLB.relative_to(ROOT)).replace("\\", "/"),
        "resources": str(RES.relative_to(ROOT)).replace("\\", "/"),
        "il2cpp_dump": "iOS/il2cpp_dump/dump.cs",
    },
    "counts": {
        "scenes": len(SCENES),
        "scene_glb": len(list(SCENE_GLB.glob("*.glb"))),
        "meshes": len(MESHES),
        "materials": len(MATERIALS),
        "textures": len(TEXTURES),
        "clips": len(CLIPS),
        "animator_controllers": 0,
        "shaders": len(SHADERS),
        "fonts": len(FONTS),
        "scripts_cs": len(SCRIPTS),
        "audio": len(AUDIO),
        "localisation_keys": len(LOC),
    },
    "notes": {
        "no_sprite": "Sprite/ 只有 UnitySplash-cube.json；UI 图标没有 Sprite 资产，只能另找来源",
        "no_animator": "导出里没有 AnimatorController，机关/镜头的运动全在 Scripts/Assembly-CSharp/*.cs 里",
        "empty_scenes": "LoadingScene.glb 516 B、PreGameLogic.glb 288 B，均为空壳",
        "mesh_split": "IL2CPP 导出 Mesh/*.asset 只存 bindpose 元数据，顶点在 AssetRipper_Export/Mesh/*.glb",
    },
    "chapters": CHAPTERS,
    "coverage": COVERAGE,
    "scenes": SCENES,
    "meshes": MESHES,
    "materials": MATERIALS,
    "textures": TEXTURES,
    "clips": CLIPS,
    "audio": AUDIO,
    "audio_by_dir": AUDIO_BY_DIR,
    "fonts": FONTS,
    "shaders": SHADERS,
    "scripts": SCRIPTS,
    "localization": LOC,
    "done": DONE,
}

OUT.write_text(json.dumps(INV, ensure_ascii=False, indent=1), encoding="utf-8")

# ---------------------------------------------------------------- console
print("asset inventory -> %s (%.1f MB)" % (OUT, OUT.stat().st_size / 1e6))
for k, v in INV["counts"].items():
    print("  %-20s %5s" % (k, v))
print("  audio by dir: %s" % ", ".join(
    "%s=%d" % (k, v) for k, v in sorted(AUDIO_BY_DIR.items(), key=lambda kv: -kv[1])[:8]))
print("\nbuild order / chapters:")
print("  %-3s %-18s %-22s %-8s %-6s %-6s %-5s %-5s %s" %
      ("#", "scene", "title", "glb", "mesh", "mat", "sh", "tex", "done"))
for c in CHAPTERS:
    print("  %-3d %-18s %-22s %-8s %-6d %-6d %-5d %-5d %s" % (
        c["build_index"], c["scene"], (c["title"] or "?").replace("\n", " "),
        "%.1fMB" % (c["glb_bytes"] / 1e6), c["meshes"], c["materials"],
        c["shaders"], c["textures"], DONE.get(c["scene"], "")))
print("\ncoverage: " + ", ".join("%s=%d" % kv for kv in COVERAGE.items()))
top = sorted(MESHES.items(), key=lambda kv: -kv[1]["verts"])[:10]
print("\nheaviest meshes:")
for n, m in top:
    print("  %-34s %6d v %6d t %s %s" % (n, m["verts"], m["tris"],
                                         "skin" if m["skinned"] else "    ",
                                         ",".join(m["scenes"][:3])))
