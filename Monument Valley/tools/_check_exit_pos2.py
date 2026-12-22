import sys
sys.path.insert(0, "tools")
import export_chapter as E
import numpy as np

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}

# Find all GOs named Exit or TopFlatBrush
for gfid, g in gos.items():
    if g["name"] in ("Exit", "TopFlatBrush"):
        tf = tf_of_go.get(gfid)
        if tf:
            W = E.world(tfs, tf)
            pos = W[:3, 3]
            lvl = [-pos[0], pos[1], pos[2]]
            print(f"{g['name']} (GO {gfid}): world=({pos[0]:.2f},{pos[1]:.2f},{pos[2]:.2f}) level=({lvl[0]:.2f},{lvl[1]:.2f},{lvl[2]:.2f}) parent={g.get('parent')}")
