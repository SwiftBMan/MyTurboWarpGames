import sys
sys.path.insert(0, "tools")
import numpy as np
import nav_chapter as nc
import json

d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
tiles = d["tiles"]
edges = d["edges"]

inv = nc.pan_matrix("Intro Export")

def pan_rect_of(t):
    return nc.pan_rect(t, inv)

# spawn tile i=22 and i=15
for i in [22, 15]:
    t = tiles[i]
    r = pan_rect_of(t)
    print(f"tile {i} center={t['center']} pan_rect={[round(x,4) for x in r]}")

print()
print("Rotator tiles (from nav mechanisms):")
mech = d["mechanisms"]
rot_tiles = mech.get("Chunk/Ascender2/Mover/Ascender1/Mover/Rotator", {}).get("tiles", [])
print(f"  Rotator tiles (1-based): {rot_tiles}")

for ti in rot_tiles:
    i = ti - 1
    t = tiles[i]
    r = pan_rect_of(t)
    print(f"  tile {ti} (i={i}) center={t['center']} pan_rect={[round(x,4) for x in r]}")

print()
# Check if spawn (i=15) overlaps with any Rotator tile
print("Overlap check between spawn i=15 and Rotator tiles:")
r15 = pan_rect_of(tiles[15])
for ti in rot_tiles:
    i = ti - 1
    r = pan_rect_of(tiles[i])
    overlap_x = not (r15[0] > r[2] + 1e-3 or r[0] > r15[2] + 1e-3)
    overlap_y = not (r15[1] > r[3] + 1e-3 or r[1] > r15[3] + 1e-3)
    print(f"  tile {ti}: overlap_x={overlap_x} overlap_y={overlap_y} -> connected={overlap_x and overlap_y}")
