import sys
sys.path.insert(0, "tools")
import export_chapter as E
import numpy as np

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}

# Find exit
for gfid, g in gos.items():
    if g["name"] == "Exit" and g.get("parent") is not None:
        # Check if it's the right Exit (has TopFlatBrush child)
        for cg in g.get("children", []):
            c = gos.get(cg)
            if c and c["name"] == "TopFlatBrush":
                tf = tf_of_go[cg]
                W = E.world(tfs, tf)
                pos = W[:3, 3]
                print(f"Exit TopFlatBrush world=({pos[0]:.2f},{pos[1]:.2f},{pos[2]:.2f})")
                lvl = [-pos[0], pos[1], pos[2]]
                print(f"  level=({lvl[0]:.2f},{lvl[1]:.2f},{lvl[2]:.2f})")
                break
