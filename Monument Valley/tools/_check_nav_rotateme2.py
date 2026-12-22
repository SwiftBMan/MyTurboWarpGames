import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}
sn = nc.script_names()

# Find Nav_RotateMe GO 868 and its descendants
nav_rotate_tf = tf_of_go[868]

def descendants(parent_tf):
    result = []
    for cfid, ct in tfs.items():
        if ct["parent"] == parent_tf:
            result.append(cfid)
            result.extend(descendants(cfid))
    return result

descs = descendants(nav_rotate_tf)
print(f"Nav_RotateMe has {len(descs)} descendants:")
for d in descs:
    dg = gos[tfs[d]["go"]]
    path = E.go_path(gos, tfs, d)
    # Check for NavBrush
    has_brush = False
    for c in dg["components"]:
        if c in docs and docs[c][0] == 114:
            body = docs[c][1]
            m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
            name = sn.get(m.group(1), "?") if m else "?"
            if "NavBrush" in name or "Brush" in name:
                has_brush = True
    W = E.world(tfs, d)
    print(f"  {dg['name']}: pos={W[:3,3]} brush={has_brush}")
