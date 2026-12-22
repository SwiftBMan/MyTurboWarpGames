import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# Find Handle GO
for gfid, g in gos.items():
    if g["name"] == "Handle":
        for c in g["components"]:
            if c in docs and docs[c][0] == 114:
                body = docs[c][1]
                m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
                guid = m.group(1) if m else "?"
                if "RotatorHandle" in body or guid != "?":
                    print(f"Handle component {c} guid={guid}")
                    print(body[:2000])
                    print()
        break
