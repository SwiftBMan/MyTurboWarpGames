import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}

def scripts_of(gfid):
    out = {}
    for c in gos[gfid]["components"]:
        if c in docs and docs[c][0] == 114:
            body = docs[c][1]
            m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
            out[c] = body
    return out

# Find target fileID 3981
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    for cid, body in sc.items():
        m = re.search(r"target: \{fileID: (\d+)", body)
        if m and m.group(1) == "3981":
            path = E.go_path(gos, tfs, tf_of_go[gfid])
            print(f"AutoRotator with target 3981: {path}")
            # Find what fileID 3981 is
            for cid2, body2 in docs.items():
                if body2[0] == 114:
                    # Check if this is the target
                    pass
            break

# fileID 3981 is probably a Rotatable component
for cid, (typ, body) in docs.items():
    if cid == 3981:
        print(f"\nfileID 3981 type={typ}")
        # Find which GO has this component
        for gfid, g in gos.items():
            if 3981 in g["components"]:
                path = E.go_path(gos, tfs, tf_of_go[gfid])
                print(f"  GO: {g['name']} path={path}")
                # Check if it has Rotatable
                m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
                sn = nc.script_names()
                name = sn.get(m.group(1), "?") if m else "?"
                print(f"  Script: {name}")
        break
