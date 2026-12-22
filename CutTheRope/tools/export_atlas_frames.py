# -*- coding: utf-8 -*-
"""导出二进制资源表内嵌的 <info> 图集元数据（quads/offsets/preCut/chars/kerning）。

资源表位于 DAT_00322050：每项 12 字节 {NSString* name; int flag; NSString* info}
  flag: 0=普通图片(部分为 jpeg/png), 1=位图字体, 2=音效(.caf), 4=strings.xml
NSString 对象布局（32 位 ARM Mach-O 常量字符串）：4 个 word，word[2]=字符指针，word[3]=字符数；
若字符指针处呈 UTF-16LE（第二个字节为 0）则按 utf-16-le 解码，否则按 utf-8/ascii。
输出：reverse/atlas_frames.json
"""
import json
import os
import re
import struct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "iOS", "extracted", "CutTheRope")
SUMMARY = os.path.join(ROOT, "reverse", "macho_summary.json")
OUT = os.path.join(ROOT, "reverse", "atlas_frames.json")
IMAGE_ROOT = os.path.join(ROOT, "assets", "images")
RESLIST_VM = 0x322050
ENTRY_COUNT = 505

segs = json.load(open(SUMMARY, encoding="utf-8"))["segments"]
blob = open(BIN, "rb").read()


def voff(vm):
    for s in segs:
        va = int(s["vmaddr"], 16)
        fo = int(s["fileoff"], 16)
        fs = int(s["filesize"], 16)
        if va <= vm < va + fs:
            return fo + vm - va
    return None


def read_nsstring(ptr):
    o = voff(ptr)
    if o is None or not (0x320000 <= ptr < 0x350000):
        return None
    ws = struct.unpack("<4I", blob[o:o + 16])
    sp, ln = ws[2], ws[3]
    so = voff(sp)
    if so is None or ln <= 0 or ln > 200000:
        return None
    if so + 1 < len(blob) and blob[so + 1] == 0 and blob[so] != 0 and blob[so] < 0x80:
        raw = blob[so:so + 2 * ln]
        return raw.decode("utf-16-le", errors="replace")
    raw = blob[so:so + ln]
    return raw.decode("utf-8", errors="replace")


ATTR_RE = re.compile(r"([A-Za-z]+)='([^']*)'")
TAG_RE = re.compile(r"<([A-Za-z]+)([^>]*)>(.*?)</\1>", re.S)


def num_list(s):
    vals = []
    for x in s.replace("\n", ",").split(","):
        x = x.strip()
        if not x:
            continue
        try:
            f = float(x)
            vals.append(int(f) if f.is_integer() else f)
        except ValueError:
            pass
    return vals


def parse_info(text):
    if not text or not text.startswith("<info"):
        return None
    head_end = text.find(">")
    head = text[:head_end + 1]
    info = {"attrs": {k: v for k, v in ATTR_RE.findall(head)}}
    for k, v in info["attrs"].items():
        try:
            info["attrs"][k] = int(v)
        except ValueError:
            pass
    children = {}
    for m in TAG_RE.finditer(text[head_end + 1:]):
        tag, attrs, body = m.group(1), m.group(2), m.group(3)
        if body.startswith("<![CDATA[") and body.endswith("]]>"):
            body = body[9:-3]
        children[tag] = body
    quads = num_list(children.get("quads", ""))
    offsets = num_list(children.get("offsets", ""))
    frames = []
    for i in range(0, len(quads) - 3, 4):
        fi = i // 4
        ox = offsets[fi * 2] if fi * 2 + 1 < len(offsets) else 0
        oy = offsets[fi * 2 + 1] if fi * 2 + 1 < len(offsets) else 0
        frames.append({"i": fi, "x": quads[i], "y": quads[i + 1], "w": quads[i + 2], "h": quads[i + 3], "ox": ox, "oy": oy})
    info["frames"] = frames
    info["frameCount"] = len(frames)
    info["quadValues"] = len(quads)
    info["offsetValues"] = len(offsets)
    for k in ("preCutWidth", "preCutHeight"):
        if k in children:
            info[k.lower()] = num_list(children[k])[0] if num_list(children[k]) else None
    for k in ("chars", "kerning"):
        if k in children:
            info[k] = children[k]
    return info


def build_asset_index():
    idx = {}
    if not os.path.isdir(IMAGE_ROOT):
        return idx
    for dp, _, files in os.walk(IMAGE_ROOT):
        for f in files:
            if f == "_manifest.json":
                continue
            rel = os.path.relpath(os.path.join(dp, f), IMAGE_ROOT).replace("\\", "/")
            idx.setdefault(f.lower(), []).append("assets/images/" + rel)
    return idx


def resolve_asset(name, idx):
    low = name.lower()
    if low.endswith(".raw"):
        key = low[:-4] + ".png"
    else:
        key = low
    cands = idx.get(key)
    if not cands:
        return None
    # 优先非 backgrounds/drawings 的归档（raw 解码结果优先）
    cands = sorted(cands, key=lambda p: (0 if "/raw_png/" in p else 1, len(p)))
    return cands[0]


def main():
    idx = build_asset_index()
    o0 = voff(RESLIST_VM)
    entries = []
    issues = []
    for i in range(ENTRY_COUNT):
        a, flag, c = struct.unpack("<3I", blob[o0 + i * 12:o0 + i * 12 + 12])
        name = read_nsstring(a)
        info_text = read_nsstring(c) if c else None
        if flag == 2 or name == "strings.xml":
            continue
        info = parse_info(info_text)
        if info is None:
            issues.append({"id": i, "name": name, "error": "no/invalid info"})
            continue
        if info["quadValues"] % 4 != 0:
            issues.append({"id": i, "name": name, "error": "quads not multiple of 4"})
        if info["offsetValues"] not in (0, info["frameCount"] * 2):
            issues.append({"id": i, "name": name, "error": "offsets count mismatch",
                           "frames": info["frameCount"], "offsetValues": info["offsetValues"]})
        entry = {
            "id": i,
            "name": name,
            "flag": flag,
            "asset": resolve_asset(name, idx),
            "format": info["attrs"].get("format"),
            "fileFormat": info["attrs"].get("fileFormat"),
            "filter": info["attrs"].get("filter"),
            "scale": info["attrs"].get("scale"),
            "preCutWidth": info.get("precutwidth"),
            "preCutHeight": info.get("precutheight"),
            "frameCount": info["frameCount"],
            "frames": info["frames"],
        }
        for k in ("charoff", "lineoff", "space"):
            if k in info["attrs"]:
                entry[k] = info["attrs"][k]
        for k in ("chars", "kerning"):
            if k in info:
                entry[k] = info[k]
        entries.append(entry)

    out = {
        "source": "CTRResourceMgr 静态资源表第三字段（NSString* info 内嵌 <info> XML），由 tools/export_atlas_frames.py 解析",
        "summary": {
            "imageEntries": len(entries),
            "fonts": sum(1 for e in entries if e["flag"] == 1),
            "framesTotal": sum(e["frameCount"] for e in entries),
            "multiFrameAtlas": sum(1 for e in entries if e["frameCount"] > 1),
            "unresolvedAsset": [e["name"] for e in entries if not e["asset"]],
            "issues": issues,
        },
        "notes": [
            "quads 每帧 4 个数 x,y,w,h，单位像素，相对图集原图（未按 scale 缩放）",
            "offsets 每帧 2 个数 ox,oy，为精灵放入 preCutWidth×preCutHeight 逻辑画布时的裁剪偏移",
            "format 0/1/2/3 对应原版纹理格式（与 convert_raw.py 解码时识别的格式对应）；fileFormat 4=.raw, 1=.jpeg, 0=.png 等",
            "flag=1 的位图字体：chars 为可用字符集合，按顺序与 frames 一一对应（第 i 个字符取 frames[i]），kerning CDATA 为字距调整",
            "filter/scale 为原版纹理过滤与缩放标记，scale=1 表示该图需按 0.5 缩放绘制",
        ],
        "entries": sorted(entries, key=lambda e: e["id"]),
    }
    json.dump(out, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    s = out["summary"]
    print("entries:", s["imageEntries"], "fonts:", s["fonts"], "frames:", s["framesTotal"],
          "multiFrame:", s["multiFrameAtlas"], "unresolved:", len(s["unresolvedAsset"]), "issues:", len(s["issues"]))
    for x in issues[:12]:
        print("  ISSUE", x)
    for e in entries:
        if e["frameCount"] >= 80 or e["flag"] == 1:
            print("  big:", e["id"], e["name"], "frames", e["frameCount"], "preCut", e["preCutWidth"], e["preCutHeight"],
                  "chars", len(e.get("chars", "")))
    print("size", os.path.getsize(OUT))


if __name__ == "__main__":
    main()
