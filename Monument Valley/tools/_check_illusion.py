import sys
sys.path.insert(0, "tools")
import json
import numpy as np
import nav_chapter as nc

d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
states = d["states"]
mech = d["mechanisms"]

# Find IllusionMover tile
ill_tiles = mech.get("Chunk/RIGHT/IllusionMover", {}).get("tiles", [])
print(f"IllusionMover tiles: {ill_tiles}")

for ti in ill_tiles:
    i = ti - 1
    print(f"\nTile {ti} (i={i}):")
    for si, s in enumerate(states):
        t = s["tiles"][i]
        print(f"  state {si} ({s['name']}): center={t['center']}")

# Also check Rotator tiles in all states
rot_tiles = mech.get("Chunk/Ascender2/Mover/Ascender1/Mover/Rotator", {}).get("tiles", [])
print(f"\nRotator tiles: {rot_tiles}")
for ti in rot_tiles:
    i = ti - 1
    positions = [states[si]["tiles"][i]["center"] for si in range(len(states))]
    print(f"  tile {ti}: state0={positions[0]} state2={positions[2]}")
