import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

print("All tiles with type and center (top-level):")
for i, t in enumerate(nav["tiles"]):
    print("tile %d: type=%s flat=%s center=%s  %s" % (
        i + 1, t["type"], t["flat"], t["center"], t["path"]))
