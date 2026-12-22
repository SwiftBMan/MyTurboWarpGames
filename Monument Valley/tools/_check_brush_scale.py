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

print("Brush world matrix scales (u-axis length, v-axis length):")
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" not in sc:
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    W = E.world(tfs, tf)
    u_len = np.linalg.norm(W[:3, 0])
    v_len = np.linalg.norm(W[:3, 2])
    if abs(u_len - 1.0) > 0.01 or abs(v_len - 1.0) > 0.01:
        print("  NON-UNIT: u=%.3f v=%.3f  %s" % (u_len, v_len, path))
