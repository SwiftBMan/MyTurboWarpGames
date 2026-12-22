# -*- coding: utf-8 -*-
"""导出关卡 XML 与本地化字符串：
    iOS/extracted/{1..17}_{1..25}.xml  ->  assets/levels/json/pXX/N_M.json（结构化）+ 原 XML 副本
    iOS/extracted/strings.xml          ->  assets/strings/strings.json
同时生成 schema.json（全部元素/属性统计）与 index.json（章节、关卡、机关类型索引）。

关卡坐标系：320x480 设计坐标，原点左上，gridSize=32。
chapter 编号映射（与 hint 文件名 p00..p16 对应）：
    p00 = 1_x.xml = BOX1_LABEL Cardboard Box ... p16 = 17_x.xml = BOX17_LABEL Mechanical
"""
import collections
import glob
import json
import os
import re
import shutil
import xml.etree.ElementTree as ET

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "iOS", "extracted")
OUT = os.path.join(ROOT, "assets", "levels")

BOX_LABELS = [
    ("BOX1_LABEL", "Cardboard Box"),
    ("BOX2_LABEL", "Fabric Box"),
    ("BOX3_LABEL", "Foil Box"),
    ("BOX4_LABEL", "Magic Box"),
    ("BOX5_LABEL", "Valentine Box"),
    ("BOX6_LABEL", "Toy box"),
    ("BOX7_LABEL", "Gift Box"),
    ("BOX8_LABEL", "Cosmic Box"),
    ("BOX9_LABEL", "Toolbox"),
    ("BOX10_LABEL", "Buzz Box"),
    ("BOX11_LABEL", "DJ Box"),
    ("BOX12_LABEL", "Spooky Box"),
    ("BOX13_LABEL", "Steam Box"),
    ("BOX14_LABEL", "Lantern Box"),
    ("BOX15_LABEL", "Cheese Box"),
    ("BOX16_LABEL", "Pillow Box"),
    ("BOX17_LABEL", "Mechanical"),
]

RE_INT = re.compile(r"^[+-]?\d+$")
RE_FLOAT = re.compile(r"^[+-]?(?:\d+\.\d*|\.\d+)$")


def typed(v):
    if v is None:
        return None
    if RE_INT.match(v):
        return int(v)
    if RE_FLOAT.match(v):
        return float(v)
    return v


def elem_to_obj(el):
    return {"type": el.tag, "attrs": {k: typed(v) for k, v in el.attrib.items()}}


def export_level(src_path, chapter_idx, level_idx, dst_json, dst_xml):
    root = ET.parse(src_path).getroot()
    layers = {}
    layer_order = []
    for layer in root:
        if layer.tag != "layer":
            continue
        lname = layer.get("name")
        layer_order.append(lname)
        if lname == "settings":
            settings = {}
            for ch in layer:
                if ch.tag == "map":
                    settings["canvas"] = {k: typed(v) for k, v in ch.attrib.items()}
                elif ch.tag == "gameDesign":
                    settings["gameDesign"] = {k: typed(v) for k, v in ch.attrib.items()}
                else:
                    settings.setdefault(ch.tag, []).append(elem_to_obj(ch))
            layers[lname] = settings
        else:
            layers[lname] = [elem_to_obj(ch) for ch in layer]

    # 兼容个别关卡 Objects 层被写成 Object / Layer 1 等情况
    objects_layer = None
    for lname in layer_order:
        if lname.lower() in ("objects", "object"):
            objects_layer = lname
            break
    if objects_layer is None:
        # 9_9.xml / 10_16.xml 只有 settings + Layer 1，Layer 1 即对象层
        non_settings = [n for n in layer_order if n != "settings"]
        if len(non_settings) == 1:
            objects_layer = non_settings[0]
    objects = layers.get(objects_layer, []) if objects_layer else []

    settings = layers.get("settings", {})
    doc = {
        "id": "p%02d_l%02d" % (chapter_idx, level_idx),
        "source": os.path.basename(src_path),
        "chapter": {
            "index": chapter_idx,
            "box": chapter_idx + 1,
            "labelKey": BOX_LABELS[chapter_idx][0],
            "name": BOX_LABELS[chapter_idx][1],
        },
        "level": {"index": level_idx, "number": level_idx + 1},
        "canvas": settings.get("canvas", {"width": 320, "height": 480, "gridSize": 32}),
        "gameDesign": settings.get("gameDesign", {}),
        "objectsLayer": objects_layer,
        "objects": objects,
        "layerOrder": layer_order,
        "layers": {k: v for k, v in layers.items() if k != "settings"},
        "localized": {k: v for k, v in layers.items() if k not in ("settings", objects_layer)},
    }
    os.makedirs(os.path.dirname(dst_json), exist_ok=True)
    with open(dst_json, "w", encoding="utf-8") as f:
        json.dump(doc, f, ensure_ascii=False, indent=1)
    os.makedirs(os.path.dirname(dst_xml), exist_ok=True)
    shutil.copyfile(src_path, dst_xml)
    return doc, layers


def main():
    files = []
    for p in glob.glob(os.path.join(SRC, "*.xml")):
        m = re.match(r"^(\d+)_(\d+)\.xml$", os.path.basename(p))
        if m:
            files.append((int(m.group(1)), int(m.group(2)), p))
    files.sort()

    schema = {}
    index_chapters = {}
    n_levels = 0
    for chap_no, lvl_no, p in files:
        ch_i, lv_i = chap_no - 1, lvl_no - 1
        pid = "p%02d" % ch_i
        base = os.path.splitext(os.path.basename(p))[0]
        dst_json = os.path.join(OUT, "json", pid, base + ".json")
        dst_xml = os.path.join(OUT, "xml", pid, base + ".xml")
        doc, layers = export_level(p, ch_i, lv_i, dst_json, dst_xml)
        n_levels += 1

        # schema 统计
        for lname, val in layers.items():
            if lname == "settings":
                for k, v in val.items():
                    tag = "settings." + k
                    st = schema.setdefault(tag, {"count": 0, "attrs": {}})
                    if isinstance(v, dict):
                        st["count"] += 1
                        for ak, av in v.items():
                            st["attrs"].setdefault(ak, set()).add(str(av))
            else:
                for e in val:
                    st = schema.setdefault(e["type"], {"count": 0, "attrs": {}})
                    st["count"] += 1
                    for ak, av in e["attrs"].items():
                        st["attrs"].setdefault(ak, set()).add(str(av))

        chap = index_chapters.setdefault(pid, {
            "index": ch_i, "box": ch_i + 1, "labelKey": BOX_LABELS[ch_i][0],
            "name": BOX_LABELS[ch_i][1], "levels": [],
        })
        types = collections.Counter(o["type"] for o in doc["objects"])
        chap["levels"].append({
            "id": doc["id"], "level": lv_i + 1, "source": doc["source"],
            "json": os.path.relpath(dst_json, ROOT).replace("\\", "/"),
            "objectTypes": dict(sorted(types.items())),
        })

    # schema 收尾：属性样例值（按出现次数降序前 12）
    schema_out = {}
    for tag, st in sorted(schema.items()):
        schema_out[tag] = {
            "count": st["count"],
            "attrs": {ak: sorted(vals)[:24] for ak, vals in sorted(st["attrs"].items())},
        }
    os.makedirs(OUT, exist_ok=True)
    with open(os.path.join(OUT, "schema.json"), "w", encoding="utf-8") as f:
        json.dump(schema_out, f, ensure_ascii=False, indent=1)
    with open(os.path.join(OUT, "index.json"), "w", encoding="utf-8") as f:
        json.dump({
            "levelCount": n_levels,
            "chapterCount": len(index_chapters),
            "chapters": [index_chapters[k] for k in sorted(index_chapters)],
        }, f, ensure_ascii=False, indent=1)

    # strings.xml
    st_root = ET.parse(os.path.join(SRC, "strings.xml")).getroot()
    locales = st_root.get("locales", "").split(",")
    strings = {}
    by_locale = {loc: {} for loc in locales}
    for s in st_root.findall("string"):
        key = s.get("name")
        entry = {}
        for loc in locales:
            ch = s.find(loc)
            if ch is not None:
                entry[loc] = ch.text or ""
                by_locale[loc][key] = ch.text or ""
        strings[key] = entry
    out_strings = os.path.join(ROOT, "assets", "strings")
    os.makedirs(out_strings, exist_ok=True)
    with open(os.path.join(out_strings, "strings.json"), "w", encoding="utf-8") as f:
        json.dump({"locales": locales, "strings": strings, "byLocale": by_locale},
                  f, ensure_ascii=False, indent=1)
    print("levels:", n_levels, "chapters:", len(index_chapters),
          "tags:", len(schema_out), "string keys:", len(strings), "locales:", len(locales))


if __name__ == "__main__":
    main()
