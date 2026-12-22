import sys
sys.path.insert(0, "tools")
import json

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))

print("Brushes with non-up normals (flat=False):")
for i, t in enumerate(nav["tiles"]):
    if not t["flat"]:
        print("  tile %d: normal=%s type=%s center=%s  %s" % (
            i+1, t["normal"], t["type"], t["center"], t["path"]))

print("\nAll brush normals:")
for i, t in enumerate(nav["tiles"]):
    n = t["normal"]
    if abs(n[1]) < 0.9:
        print("  tile %d: normal=%s center=%s  %s" % (i+1, n, t["center"], t["path"]))
