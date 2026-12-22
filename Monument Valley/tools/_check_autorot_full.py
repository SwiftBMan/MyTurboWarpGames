import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# AutoRotateForRise is GO 107
for gfid, g in gos.items():
    if g["name"] == "AutoRotateForRise":
        for c in g["components"]:
            if c in docs and docs[c][0] == 114:
                body = docs[c][1]
                if "AutoRotator" in body or "startAngle" in body:
                    print(f"=== GO {gfid} component {c} ===")
                    print(body)
                    print()
        break
