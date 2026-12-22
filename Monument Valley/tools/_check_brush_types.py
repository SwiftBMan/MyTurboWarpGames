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

types = {}
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" not in sc:
        continue
    body = sc["NavBrushComponent"]
    t = nc.field(body, "type")
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf) if tf else "?"
    types.setdefault(t, []).append((path, g["name"]))

for t, items in sorted(types.items(), key=lambda x: x[0] or ""):
    print("type=%s (%d brushes):" % (t, len(items)))
    for path, name in items[:5]:
        print("  %s (%s)" % (path, name))
    if len(items) > 5:
        print("  ... and %d more" % (len(items) - 5))
    print()
