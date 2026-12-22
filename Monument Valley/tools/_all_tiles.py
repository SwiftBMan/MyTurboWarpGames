import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
print("All tiles (sorted by x, z):")
tiles = []
for i, t in enumerate(nav["tiles"]):
    c = t["center"]
    tiles.append((c[0], c[2], i + 1, t["path"]))
tiles.sort()
for x, z, idx, path in tiles:
    short = "/".join(path.split("/")[-3:])
    print("  tile %2d  x=%5.1f z=%5.1f  %s" % (idx, x, z, short))
