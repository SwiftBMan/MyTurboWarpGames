import sys
sys.path.insert(0, "tools")
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)

print("Ladder tiles (type=2):")
for t in ts:
    if t["type"] != "2":
        continue
    print(f"  i={t['i']} name={t['name']} path={t['path']}")
    print(f"    center={t['center']} u={t['u']} v={t['v']}")
    print(f"    corners={t['corners']}")
    print(f"    normal={t['normal']} flat={t['flat']}")

print("\nAll y=-2 tiles:")
for t in ts:
    if abs(t["center"][1] - (-2.0)) < 0.01:
        print(f"  i={t['i']} center={t['center']} type={t['type']} path={t['path']}")
