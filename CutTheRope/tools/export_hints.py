# -*- coding: utf-8 -*-
"""解码官方关卡提示（hint）数据 iOS/extracted/*.dat（NSKeyedArchiver bplist）。

文件命名：hint_pXX_lYY_K.dddddd[_candy|_lamp].dat
  pXX = 章节 0..16，lYY = 关卡 0..24，K = 1/2（提示第 1/2 段或第 1/2 种解法）
  无后缀     -> TouchRecord 数组：触摸轨迹（type 0=began 1=moved 2=ended，x/y 为 320x480 屏幕坐标，time 秒）
  _candy     -> CandyRecord 字典（key=帧序号 1..N）：每帧糖果/双糖果位置（物理世界坐标，约 2x 屏幕像素）
  _lamp      -> 同 _candy，用于 Pillow Box 提灯（lantern/light bulb）相关轨迹
输出到 assets/hints/。
"""
import collections
import glob
import json
import os
import plistlib
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "iOS", "extracted")
OUT = os.path.join(ROOT, "assets", "hints")

RE = re.compile(r"^hint_p(\d+)_l(\d+)_(\d+)\.\d+(?:_(candy|lamp))?\.dat$")


def resolve(obj, objects):
    if isinstance(obj, plistlib.UID):
        return resolve(objects[obj.data], objects)
    if isinstance(obj, dict):
        return {k: resolve(v, objects) for k, v in obj.items() if k != "$class"}
    if isinstance(obj, list):
        return [resolve(x, objects) for x in obj]
    return obj


def load_archive(path):
    raw = plistlib.load(open(path, "rb"))
    return resolve(raw["$top"], raw["$objects"])["root"]


def tidy_num(v):
    if isinstance(v, float):
        return round(v, 6)
    return v


def build_strokes(events):
    strokes = []
    cur = {}
    for e in events:
        idx = e.get("index", 0)
        t = e.get("type")
        p = [tidy_num(e.get("x", 0)), tidy_num(e.get("y", 0)), round(e.get("time", 0), 6)]
        if t == 0 or idx not in cur:
            cur[idx] = {"index": idx, "points": []}
            strokes.append(cur[idx])
        cur[idx]["points"].append(p)
        if t == 2:
            cur.pop(idx, None)
    return strokes


def export_dir(src_dir, out_root, origin, entries, stats):
    for p in sorted(glob.glob(os.path.join(src_dir, "hint_*.dat"))):
        name = os.path.basename(p)
        m = RE.match(name)
        if not m:
            continue
        ch, lv, variant, kind = int(m.group(1)), int(m.group(2)), int(m.group(3)), m.group(4) or "touch"
        pid = "p%02d" % ch
        root = load_archive(p)
        base = os.path.splitext(name)[0]
        if kind == "touch":
            recs = root.get("NS.objects", []) if isinstance(root, dict) else root
            events = []
            for r in recs:
                events.append({
                    "x": tidy_num(float(r.get("x", 0))),
                    "y": tidy_num(float(r.get("y", 0))),
                    "time": round(float(r.get("time", 0)), 6),
                    "type": r.get("type"),
                    "index": r.get("index", 0),
                })
            strokes = build_strokes(events)
            doc = {
                "id": "hint_p%02d_l%02d_%d" % (ch, lv, variant),
                "origin": origin,
                "chapter": ch, "level": lv, "variant": variant, "kind": "touch",
                "source": name,
                "eventCount": len(events),
                "strokeCount": len(strokes),
                "duration": round(events[-1]["time"] - events[0]["time"], 4) if events else 0,
                "events": events,
                "strokes": strokes,
            }
            dst = os.path.join(out_root, "json", pid, base + ".json")
        else:
            ks = root.get("NS.keys", [])
            objs = root.get("NS.objects", [])
            pairs = sorted(zip(ks, objs), key=lambda kv: kv[0])
            frames = []
            for frame_no, r in pairs:
                rec = {"frame": frame_no}
                for k, v in r.items():
                    rec[k] = tidy_num(v)
                frames.append(rec)
            doc = {
                "id": "hint_p%02d_l%02d_%d_%s" % (ch, lv, variant, kind),
                "origin": origin,
                "chapter": ch, "level": lv, "variant": variant, "kind": kind,
                "source": name,
                "frameCount": len(frames),
                "twoCandies": any(bool(f.get("twoCandies")) for f in frames),
                "frames": frames,
            }
            dst = os.path.join(out_root, kind, pid, base + ".json")
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        with open(dst, "w", encoding="utf-8") as f:
            json.dump(doc, f, ensure_ascii=False)
        stats[origin + ":" + kind] += 1
        entries.append({
            "id": doc["id"], "origin": origin, "chapter": ch, "level": lv, "variant": variant,
            "kind": kind, "source": name,
            "output": os.path.relpath(dst, ROOT).replace("\\", "/"),
            "count": doc.get("eventCount", doc.get("frameCount")),
        })


def main():
    entries = []
    stats = collections.Counter()
    export_dir(SRC, OUT, "top", entries, stats)
    # 子目录 5：另一套 hint 录制（425 个 _2 轨迹 + 14 个 candy 轨迹，其中 10 个顶层没有）
    export_dir(os.path.join(SRC, "5"), os.path.join(OUT, "alt5"), "alt5", entries, stats)
    meta = {
        "count": len(entries),
        "byKind": dict(stats),
        "layouts": {
            "top": "一级目录（原始打包）：每关 _1/_2 两条 TouchRecord 轨迹，部分关卡附带 _candy/_lamp 轨迹",
            "alt5": "extracted/5/ 子目录：另一套 _2 轨迹（每关都有）与 14 条 candy/lamp 轨迹",
        },
        "entries": entries,
    }
    with open(os.path.join(OUT, "index.json"), "w", encoding="utf-8") as f:
        json.dump(meta, f, ensure_ascii=False, indent=1)
    print("hints exported:", len(entries), dict(stats))


if __name__ == "__main__":
    main()
