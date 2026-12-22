import sys
sys.path.insert(0, "tools")
import nav_chapter as nc
from pathlib import Path

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)

s2 = states[2]
# Find neighbors of i=38
for e in s2["edges"]:
    if e["a"] == 38 or e["b"] == 38:
        other = e["b"] if e["a"] == 38 else e["a"]
        t = s2["tiles"][other]
        print(f"  38 <-> {other}: center={t['center']}")

print()
# Check all tiles near (6,6,-12)
print("Tiles near z=-12 in state 2:")
for t in s2["tiles"]:
    c = t["center"]
    if abs(c[2] - (-12)) < 1.5:
        print(f"  i={t['i']} center={c}")
