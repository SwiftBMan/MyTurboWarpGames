import sys
sys.path.insert(0, "tools")
import numpy as np
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
from pathlib import Path
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)

# state 0
s0 = states[0]
print(f"State 0: {s0['name']} on={s0['on']}")
print()
print("State 0: y=0 tiles:")
for t in s0["tiles"]:
    if abs(t["center"][1]) < 0.1:
        print(f"  i={t['i']} center={t['center']}")

print()
print("State 0: x near 6 tiles:")
for t in s0["tiles"]:
    if abs(t["center"][0] - 6) < 1:
        print(f"  i={t['i']} center={t['center']}")

print()
print("Rotator tiles in state 0:")
rot_tiles = [4, 5, 6, 14, 31, 32, 36]
for ti in rot_tiles:
    t = s0["tiles"][ti-1]
    print(f"  tile {ti} (i={ti-1}) center={t['center']}")
