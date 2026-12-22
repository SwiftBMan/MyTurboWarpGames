import sys
sys.path.insert(0, "tools")
import re
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}
sn = nc.script_names()

# Find Exit/Nav_RotateMe
for gfid, g in gos.items():
    if g["name"] == "Nav_RotateMe":
        path = E.go_path(gos, tfs, tf_of_go[gfid])
        print(f"GO {gfid} '{g['name']}' path={path}")
        # Check components
        for c in g["components"]:
            if c in docs and docs[c][0] == 114:
                body = docs[c][1]
                m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
                name = sn.get(m.group(1), "?") if m else "?"
                print(f"  component {c}: {name}")
                if name == "Rotatable":
                    axis = re.search(r"axis: \{x: ([-\d.]+), y: ([-\d.]+), z: ([-\d.]+)\}", body)
                    snap = re.search(r"snapAngle: ([-\d.]+)", body)
                    print(f"    axis={axis.groups() if axis else '?'} snapAngle={snap.group(1) if snap else '?'}")
                    # Check notchedSlider
                    pos = re.search(r"pos: ([-\d.]+)", body)
                    origin = re.search(r"origin: ([-\d.]+)", body)
                    print(f"    slider pos={pos.group(1) if pos else '?'} origin={origin.group(1) if origin else '?'}")
        # Check world transform
        tf = tf_of_go.get(gfid)
        if tf:
            W = E.world(tfs, tf)
            print(f"  world pos={W[:3,3]}")
        print()
