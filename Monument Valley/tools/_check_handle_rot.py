import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}
sn = nc.script_names()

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
    if g["name"] not in ("Handle", "AutoRotateForRise"):
        continue
    sc = scripts_of(gfid)
    path = E.go_path(gos, tfs, tf_of_go[gfid])
    for name, body in sc.items():
        if "Rotat" in name:
            print(f"{path}: {name}")
            for k in ["startAngle", "endAngle", "duration", "mode", "target", "useShortestRotation"]:
                print(f"  {k}={nc.field(body, k)}")
            print()
