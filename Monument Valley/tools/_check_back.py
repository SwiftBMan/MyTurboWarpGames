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

# Find all brushes under Chunk/BACK
print("Brushes under Chunk/BACK:")
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" not in sc:
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    if "BACK" in path:
        W = E.world(tfs, tf)
        pos = [round(float(x), 4) for x in W[:3, 3]]
        body = sc["NavBrushComponent"]
        t = nc.field(body, "type")
        print("  type=%s pos=%s  %s" % (t, nc.level(W[:3, 3]), path))

# Also check all GO names that might be stairs
print("\nGOs with stair/step/ramp/slope in name:")
for gfid, g in gos.items():
    name = g.get("name", "").lower()
    if any(k in name for k in ["stair", "step", "ramp", "slope", "ladder", "climb"]):
        tf = tf_of_go.get(gfid)
        path = E.go_path(gos, tfs, tf) if tf else "?"
        print("  %s" % path)
