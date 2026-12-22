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

discarded = []
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" not in sc:
        continue
    body = sc["NavBrushComponent"]
    disc = nc.field(body, "discarded")
    touch = nc.field(body, "touchable")
    if disc == "1" or touch == "0":
        tf = tf_of_go.get(gfid)
        W = E.world(tfs, tf) if tf else None
        path = E.go_path(gos, tfs, tf) if tf else "?"
        pos = [round(float(x), 4) for x in W[:3, 3]] if W is not None else "?"
        discarded.append((path, pos, disc, touch))

print("Discarded or non-touchable brushes (%d):" % len(discarded))
for path, pos, disc, touch in sorted(discarded):
    print("  discarded=%s touchable=%s pos=%s  %s" % (disc, touch, pos, path))
