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

total_gos = len(gos)
brush_count = 0
boundary_count = 0
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" in sc:
        brush_count += 1
    elif "NavBoundaryComponent" in sc:
        boundary_count += 1

print("Total GameObjects:", total_gos)
print("NavBrushComponent:", brush_count)
print("NavBoundaryComponent:", boundary_count)

# List all unique script names
all_scripts = set()
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    all_scripts.update(sc.keys())
print("\nAll script names:", sorted(all_scripts))
