import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
for idx in [4, 5, 11, 14, 26, 38]:  # tiles 5,6,12,15,27,39
    print("tile %d (%s):" % (idx + 1, nav["tiles"][idx]["path"][:45]))
    for si, s in enumerate(nav["states"]):
        c = s["tiles"][idx]["center"]
        print("  state %d: (%s)" % (si, ", ".join("%.2f" % x for x in c)))
    print()

# check edges between tile 12 (11) and tile 5 (4)
print("=== edges tile12<->tile5 ===")
for si, s in enumerate(nav["states"]):
    for e in s["edges"]:
        if (e["a"] == 11 and e["b"] == 4) or (e["a"] == 4 and e["b"] == 11):
            print("state %d: via=%s permanent=%s" % (si, e.get("via"), e.get("permanent")))
