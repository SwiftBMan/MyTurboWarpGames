import sys
sys.path.insert(0, "tools")
import re
import numpy as np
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

for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" not in sc:
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    if "Automover4" not in path:
        continue
    W = E.world(tfs, tf)
    print("Automover4 brush:", path)
    print("  world pos (Unity):", [round(float(x), 4) for x in W[:3, 3]])
    print("  level pos:", nc.level(W[:3, 3]))
    print("  u-axis:", [round(float(x), 4) for x in W[:3, 0]])
    print("  v-axis:", [round(float(x), 4) for x in W[:3, 2]])
    print("  full W:")
    for row in W:
        print("   ", [round(float(x), 4) for x in row])
    break
