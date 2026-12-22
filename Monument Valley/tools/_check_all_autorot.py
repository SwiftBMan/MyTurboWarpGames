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

# Find Rotator
for gfid, g in gos.items():
    if g["name"] != "Rotator":
        continue
    tf = tf_of_go.get(gfid)
    
    # BFS descendants
    def descendants(parent_tf):
        result = []
        for cfid, ct in tfs.items():
            if ct["parent"] == parent_tf:
                result.append(cfid)
                result.extend(descendants(cfid))
        return result
    
    descs = descendants(tf)
    for d in descs:
        dg = gos[tfs[d]["go"]]
        sc = scripts_of(tfs[d]["go"])
        if "AutoRotator" in sc:
            path = E.go_path(gos, tfs, d)
            body = sc["AutoRotator"]
            print(f"AutoRotator: {path}")
            print(f"  startAngle={nc.field(body, 'startAngle')} endAngle={nc.field(body, 'endAngle')} mode={nc.field(body, 'mode')}")
            print(f"  target={nc.field(body, 'target')}")
    break
