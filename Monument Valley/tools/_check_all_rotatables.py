import sys
sys.path.insert(0, "tools")
import re
import numpy as np
import export_chapter as E
import mech_chapter as mc
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}
sn = nc.script_names()

# Find all GOs with Rotatable script (guid 76c66a50b0204bd6b2ea60235986c234)
ROTATABLE_GUID = "76c66a50b0204bd6b2ea60235986c234"
for gfid, g in gos.items():
    for c in g["components"]:
        if c in docs and docs[c][0] == 114:
            body = docs[c][1]
            m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
            if m and m.group(1) == ROTATABLE_GUID:
                tf = tf_of_go.get(gfid)
                W = E.world(tfs, tf)
                axis_field = re.search(r"axis: \{x: ([-\d.]+), y: ([-\d.]+), z: ([-\d.]+)\}", body)
                axis = [float(axis_field.group(1)), float(axis_field.group(2)), float(axis_field.group(3))]
                angle = mc.angle_about(W, nc.level(axis))
                pos = nc.level(W[:3, 3])
                snap = re.search(r"snapAngle: ([-\d.]+)", body)
                print(f"GO {gfid} '{g['name']}': angle_now={angle:.2f} pos=({pos[0]:.2f},{pos[1]:.2f},{pos[2]:.2f}) axis={axis} snapAngle={snap.group(1) if snap else '?'}")
