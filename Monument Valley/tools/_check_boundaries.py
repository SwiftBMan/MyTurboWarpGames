import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
sn = nc.script_names()
tf_of_go = {t["go"]: f for f, t in tfs.items()}

def scripts_of(gfid):
    out = {}
    for c in gos[gfid]["components"]:
        if c in docs and docs[c][0] == 114:
            body = docs[c][1]
            m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
            name = sn.get(m.group(1), "?") if m else "?"
            out[name] = body
    return out

# Find all NavBoundaryComponent and their positions
bounds = []
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBoundaryComponent" not in sc:
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    W = E.world(tfs, tf)
    pos = [round(float(x), 4) for x in W[:3, 3]]
    bounds.append((pos, path))

print("All NavBoundaryComponent positions:")
for pos, path in sorted(bounds):
    print("  pos=%s  %s" % (pos, path))

print("\nTotal boundaries:", len(bounds))

# Check boundaries near spawn (6,0,-1) and tile 3 (6,6,-1)
print("\nBoundaries near x~6:")
for pos, path in bounds:
    if 5 <= pos[0] <= 7:
        print("  pos=%s  %s" % (pos, path))
