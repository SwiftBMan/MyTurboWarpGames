import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}
sn = nc.script_names()

# Find Exit GO
for gfid, g in gos.items():
    if g["name"] == "Exit" and g["components"]:
        path = E.go_path(gos, tfs, tf_of_go[gfid])
        if path == "Exit":
            print(f"Exit GO {gfid}:")
            for c in g["components"]:
                if c in docs:
                    typ = docs[c][0]
                    if typ == 114:
                        body = docs[c][1]
                        m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
                        name = sn.get(m.group(1), "?") if m else "?"
                        print(f"  component {c}: {name}")
            break
