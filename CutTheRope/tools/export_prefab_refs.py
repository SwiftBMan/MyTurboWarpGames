# -*- coding: utf-8 -*-
"""扫描反编译代码中 createWithResID / createWithResID:Quad: 调用，提取元素贴图/动画资源引用。

结果写入 reverse/prefab_resources.json：
  { source_file: [ {line, owner, kind, res_id, res_name, quad} ... ] }
"""
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DECOMP = os.path.join(ROOT, "reverse", "decompiled")
RES_MAP_FILE = os.path.join(ROOT, "reverse", "sound_map.json")
OUT = os.path.join(ROOT, "reverse", "prefab_resources.json")

res = json.load(open(RES_MAP_FILE, encoding="utf-8"))["resources"]
id2name = {r["id"]: r["name"] for r in res}

CALL_RE = re.compile(r'createWithResID[^;]{0,260}', re.S)
NUM_RE = re.compile(r'\b(0x[0-9a-fA-F]+|\d+)\b')
HDR_RE = re.compile(r'// ===== -\[(\w+) ([^\]]+)\] @ (0x[0-9a-f]+)')


def literals(seg):
    vals = []
    for tok in NUM_RE.findall(seg):
        v = int(tok, 16) if tok.lower().startswith("0x") else int(tok)
        vals.append(v)
    return vals


def main():
    out = {}
    unresolved = []
    total = 0
    for base, _, files in os.walk(DECOMP):
        for fn in sorted(files):
            if not fn.endswith(".c") or fn == "sfe.c":
                continue
            path = os.path.join(base, fn)
            rel = os.path.relpath(path, DECOMP).replace("\\", "/")
            text = open(path, encoding="utf-8", errors="ignore").read()
            # 当前方法 owner
            owners = []
            for m in HDR_RE.finditer(text):
                owners.append((m.start(), m.group(1) + " " + m.group(2)))
            calls = []
            for m in CALL_RE.finditer(text):
                seg = m.group(0)
                if "PTR_s_createWithResID" not in seg and "createWithResID" not in seg:
                    continue
                # 跳过作为指针/选择器赋值但不是调用的片段
                vals = literals(seg)
                small = [v for v in vals if v <= 600]
                if not small:
                    continue
                rid = small[0]
                if rid not in id2name:
                    unresolved.append({"file": rel, "snippet": seg[:120]})
                    continue
                kind = "quad" if ("Quad" in seg or ",0x" in seg and len(small) > 1) else "image"
                quad = None
                if len(small) > 1:
                    quad = small[1]
                    if quad <= 600 and small[1] == rid:
                        quad = None
                line = text.count("\n", 0, m.start()) + 1
                owner = None
                for pos, name in owners:
                    if pos <= m.start():
                        owner = name
                    else:
                        break
                calls.append({
                    "line": line,
                    "owner": owner,
                    "kind": "quad" if quad is not None else "image",
                    "res_id": rid,
                    "res_name": id2name[rid],
                    "quad": quad,
                    "snippet": " ".join(seg.split())[:170],
                })
                total += 1
            if calls:
                out[rel] = calls
    out_obj = {
        "source": "反编译代码 createWithResID 调用静态扫描（tools/export_prefab_refs.py）；元素创建主体在 GameScene.show（GameScene.c 行 1074-4452）",
        "total_refs": total,
        "files": len(out),
        "unresolved": len(unresolved),
        "by_file": out,
    }
    json.dump(out_obj, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    print("refs:", total, "files:", len(out), "unresolved:", len(unresolved))
    for rel in sorted(out, key=lambda k: -len(out[k]))[:10]:
        print(" ", rel, len(out[rel]))
    sample = out.get("GameScene.c", [])[:8]
    for s in sample:
        print("  GS", s["line"], s["owner"], s["res_id"], s["res_name"], "quad", s["quad"], "|", s["snippet"][:100])
    print("size", os.path.getsize(OUT))


if __name__ == "__main__":
    main()
