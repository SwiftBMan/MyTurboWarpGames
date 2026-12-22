import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# Check parent of GO 81
g81 = gos.get(81)
print(f"GO 81: name={g81['name']}, parent={g81.get('parent')}")

# Find parent chain
def path_of(gfid):
    parts = []
    cur = gfid
    while cur is not None:
        g = gos.get(cur)
        if not g:
            break
        parts.append(g["name"])
        cur = g.get("parent")
    return " / ".join(reversed(parts))

# Check exit-related tiles
for gfid in [60, 81, 304, 320, 617, 632, 674, 880, 886, 891]:
    g = gos.get(gfid)
    if g:
        print(f"GO {gfid} ({g['name']}): {path_of(gfid)}")
