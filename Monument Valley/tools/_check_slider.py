import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# Rotatable is fileID 3981
body = docs[3981][1]
# Extract notchedSlider section
lines = body.split("\n")
in_slider = False
for line in lines:
    if "notchedSlider" in line:
        in_slider = True
    if in_slider:
        print(line)
        if line.strip() == "" or (not line.startswith("    ") and in_slider and "notchedSlider" not in line):
            break
