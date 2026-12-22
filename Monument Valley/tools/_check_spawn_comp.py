import json
d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
tiles = d["tiles"]
print("spawn tile (searching for [6,0,-1]):")
for t in tiles:
    c = t["center"]
    if abs(c[0]-6) < 0.1 and abs(c[1]-0) < 0.1 and abs(c[2]+1) < 0.1:
        print(f"  i={t['i']} center={c} type={t['type']} path={t['path']}")

print()
print("tiles in spawn component [15, 22]:")
for idx in [15, 22]:
    t = tiles[idx]
    print(f"  i={t['i']} center={t['center']} type={t['type']} path={t['path']}")

print()
print("All tiles with y=0:")
for t in tiles:
    if abs(t["center"][1]) < 0.1:
        print(f"  i={t['i']} center={t['center']} type={t['type']}")
