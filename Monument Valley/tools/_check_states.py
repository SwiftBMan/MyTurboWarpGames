import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))

# Check Automover tiles in each state
auto_tiles = [3, 11, 13, 17, 26, 35]  # 0-based for tiles 4,12,14,18,27,36
print("Automover tiles across states:")
for idx in auto_tiles:
    t = nav["tiles"][idx]
    print("tile %d (%s):" % (idx+1, t["path"].split("/")[-3]))
    print("  top center:", t["center"])
    for si, s in enumerate(nav["states"]):
        print("  state %d center: %s" % (si, s["tiles"][idx]["center"]))
    print()

# Check BACK tiles
print("BACK tiles:")
for idx in [15, 22]:  # tiles 16, 23
    t = nav["tiles"][idx]
    print("tile %d (%s):" % (idx+1, t["path"]))
    print("  top center:", t["center"])
    for si, s in enumerate(nav["states"]):
        print("  state %d center: %s" % (si, s["tiles"][idx]["center"]))
    print()
