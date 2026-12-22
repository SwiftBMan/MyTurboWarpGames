import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# Rotatable is fileID 3981
body = docs[3981][1]
print(body)
