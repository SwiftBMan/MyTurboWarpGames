# -*- coding: utf-8 -*-
"""解析二进制静态资源表（CTRResourceMgr init 中 setResList:&DAT_00322050）
并汇总反编译代码中的 playSound/stopSound 调用，输出 reverse/sound_map.json。

资源表每项 12 字节：{NSString* name; int type_flag; int field2}
资源 ID 即表下标（getResource:(id) 直接按索引取 resources 数组）。
"""
import json
import os
import re
import struct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "iOS", "extracted", "CutTheRope")
SUMMARY = os.path.join(ROOT, "reverse", "macho_summary.json")
DECOMP = os.path.join(ROOT, "reverse", "decompiled")
OUT = os.path.join(ROOT, "reverse", "sound_map.json")
RESLIST_VM = 0x322050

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


def cstr(vm):
    o = voff(vm)
    if o is None:
        return None
    e = blob.find(b"\x00", o)
    raw = blob[o:e]
    if not raw or len(raw) > 200:
        return None
    try:
        s = raw.decode("ascii")
    except Exception:
        return None
    return s if all(32 <= ord(c) < 127 for c in s) else None


def parse_table():
    rows = []
    o0 = voff(RESLIST_VM)
    for i in range(3000):
        o = o0 + i * 12
        a, flag, c = struct.unpack("<3I", blob[o:o + 12])
        if not (0x300000 <= a < 0x340000):
            break
        wo = voff(a)
        if wo is None:
            break
        ws = struct.unpack("<4I", blob[wo:wo + 16])
        name = None
        for x in ws:
            s = cstr(x)
            if s and len(s) >= 3:
                name = s
                break
        rows.append({"id": i, "name": name, "flag": flag, "field2": c, "obj": hex(a)})
    return rows


def scan_usage():
    usage = {}
    pats = [
        re.compile(r"(playSound\w*)\([^\n;]{0,160}?\b0x([0-9a-fA-F]+)"),
        re.compile(r'"(playSound[^"]*)"[^\n]{0,90}?\b0x([0-9a-fA-F]+)'),
        re.compile(r"(stopSound\w*)\([^\n;]{0,160}?\b0x([0-9a-fA-F]+)"),
        re.compile(r'"(stopSound[^"]*)"[^\n]{0,90}?\b0x([0-9a-fA-F]+)'),
    ]
    for base, _, files in os.walk(DECOMP):
        for fn in files:
            if not fn.endswith(".c"):
                continue
            path = os.path.join(base, fn)
            rel = os.path.relpath(path, DECOMP).replace("\\", "/")
            lines = open(path, encoding="utf-8", errors="ignore").read().splitlines()
            for ln, line in enumerate(lines, 1):
                for pat in pats:
                    for m in pat.finditer(line):
                        sid = int(m.group(2), 16)
                        kind = m.group(1)
                        if sid > 600:
                            continue
                        usage.setdefault(sid, []).append(
                            {"file": rel, "line": ln, "kind": kind, "ctx": line.strip()[:160]}
                        )
    return usage


def main():
    rows = parse_table()
    usage = scan_usage()
    sounds = {}
    for r in rows:
        nm = r["name"] or ""
        if not nm.endswith(".caf"):
            continue
        sounds[str(r["id"])] = {
            "file": "assets/audio/" + ("music/" if nm in ("game_music.caf", "menu_music.caf") else "sfx/") + nm[:-4] + ".wav",
            "caf": nm,
            "flag": r["flag"],
            "usage": usage.get(r["id"], []),
        }
    out = {
        "source": "CTRResourceMgr init -> setResList:&DAT_00322050（12 字节/项，资源 ID=表下标）",
        "table_base_vm": hex(RESLIST_VM),
        "entry_count": len(rows),
        "sound_count": len(sounds),
        "sounds": dict(sorted(sounds.items(), key=lambda kv: int(kv[0]))),
        "resources": rows,
    }
    json.dump(out, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    unnamed = [r["id"] for r in rows if not r["name"]]
    print("entries:", len(rows), "sounds:", len(sounds), "unnamed:", len(unnamed), unnamed[:10])
    print("unused sound ids:", [i for i in sorted(sounds, key=int) if not sounds[i]["usage"]])


if __name__ == "__main__":
    main()
