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

# Find NavBrushTouchProxy
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushTouchProxy" not in sc:
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    body = sc["NavBrushTouchProxy"]
    print("NavBrushTouchProxy:", path)
    # print all fields
    for line in body.split("\n"):
        if ":" in line and not line.strip().startswith("m_") or line.strip().startswith("m_"):
            print("  ", line.strip())
    print()
