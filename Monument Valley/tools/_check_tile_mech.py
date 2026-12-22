import sys
sys.path.insert(0, "tools")
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)

print("Tile 38 (i=37) and 39 (i=38):")
for t in ts:
    if t["i"] in (37, 38):
        print(f"  i={t['i']} center={t['center']} path={t['path']} mech={t.get('mech')}")

print()
# Check all tiles with mech
print("All tiles with mech:")
for t in ts:
    if t.get("mech"):
        print(f"  i={t['i']} path={t['path']} mech_path={t['mech']['path']} script={t['mech']['script']}")
