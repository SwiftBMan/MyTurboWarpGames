import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# Rotatable is fileID 3981
body = docs[3981][1]
print("Rotatable full body:")
print(body[:3000])
