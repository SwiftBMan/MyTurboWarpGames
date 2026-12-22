import sys
sys.path.insert(0, "tools")
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)

# Check tiles near (6,6,-6) and (6,6,-2)
print("Tiles at y=6, x=6:")
for t in ts:
    c = t["center"]
    if abs(c[1] - 6) < 0.1 and abs(c[0] - 6) < 0.1:
        print(f"  i={t['i']} center={c} corners={t.get('corners')} size={t.get('size')}")
        print(f"    path={t['path']}")

print()
print("Tiles at y=6, z=-6:")
for t in ts:
    c = t["center"]
    if abs(c[1] - 6) < 0.1 and abs(c[2] - (-6)) < 0.1:
        print(f"  i={t['i']} center={c} corners={t.get('corners')}")
