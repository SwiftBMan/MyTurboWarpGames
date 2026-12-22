import sys
sys.path.insert(0, "tools")
import json
import nav_chapter as nc
from pathlib import Path

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)

print("IllusionMover tile (i=38):")
for si, s in enumerate(states):
    t = s["tiles"][38]
    print(f"  state {si} ({s['name']}): center={t['center']}")

print()
print("Rotator tile 5 (i=4):")
for si, s in enumerate(states):
    t = s["tiles"][4]
    print(f"  state {si} ({s['name']}): center={t['center']}")
