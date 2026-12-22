import json, zipfile, sys

from mvpaths import BUILD
#  默认校验 prelude.sb3；传参可以校验任意章节（章节 sb3 与整包结构规则相同）
p = str(BUILD / (sys.argv[1] if len(sys.argv) > 1 else "prelude.sb3"))
with zipfile.ZipFile(p) as z:
    names = z.namelist()
    proj = json.loads(z.read("project.json"))

errs = []
for t in proj["targets"]:
    B = t["blocks"]
    ids = set(B)
    for bid, b in B.items():
        if b["parent"] and b["parent"] not in ids:
            errs.append("%s/%s parent %s missing" % (t["name"], bid, b["parent"]))
        if b["next"]:
            if b["next"] not in ids:
                errs.append("%s/%s next %s missing" % (t["name"], bid, b["next"]))
            elif B[b["next"]]["parent"] != bid:
                errs.append("%s/%s next %s parent=%r" % (t["name"], bid, b["next"], B[b["next"]]["parent"]))
        for slot, inp in b["inputs"].items():
            if isinstance(inp, list) and len(inp) > 1 and isinstance(inp[1], str) and inp[1] in ids:
                if B[inp[1]]["parent"] != bid:
                    errs.append("%s/%s in %s -> %s parent=%r" % (t["name"], bid, slot, inp[1], B[inp[1]]["parent"]))
    tops = [k for k, v in B.items() if v["topLevel"]]
    seen = set()
    def walk(i):
        chain = []
        while i and i not in seen:
            if i in chain:
                errs.append("%s cycle at %s" % (t["name"], i))
                return
            chain.append(i)
            seen.add(i)
            for slot, inp in B[i]["inputs"].items():
                if isinstance(inp, list) and len(inp) > 1 and isinstance(inp[1], str) and inp[1] in ids:
                    walk(inp[1])
            i = B[i]["next"]
    for tp in tops:
        walk(tp)
    orph = [k for k in B if k not in seen]
    if orph:
        errs.append("%s orphans %s" % (t["name"], orph[:8]))
    print("%-10s blocks=%3d tops=%s costumes=%s sounds=%s" % (
        t["name"], len(B), [B[k]["opcode"] for k in tops],
        [(c["name"], c.get("md5ext")) for c in t["costumes"]],
        [(s["name"], s.get("md5ext")) for s in t.get("sounds", [])]))

need = set()
for t in proj["targets"]:
    need |= {c["md5ext"] for c in t["costumes"] if c.get("md5ext")}
    need |= {s["md5ext"] for s in t.get("sounds", []) if s.get("md5ext")}
missing = [n for n in need if n not in names]
print("zip entries:", len(names), "missing assets:", missing)
print("errors:", len(errs))
for e in errs[:25]:
    print("  ", e)
