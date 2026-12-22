import json
d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
mech = d["mechanisms"]
tiles = d["tiles"]

# Find IllusionMover tiles
ill = mech.get("Chunk/RIGHT/IllusionMover/Mover", {})
print("IllusionMover mechanism:", ill)
ill_tiles = ill.get("tiles", [])
print(f"IllusionMover tiles: {ill_tiles}")

for ti in ill_tiles:
    t = tiles[ti-1]
    print(f"  tile {ti}: center={t['center']} path={t['path']}")

print()
# Check all tiles and their paths
print("All tile paths:")
for t in tiles:
    print(f"  i={t['i']} center={t['center']} path={t['path']}")
