import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv

# Check pivot and handle positions
piv = np.array([6, 9.5, -6])
sx, sy, depth = mv.stage(piv)
print(f"Pivot (6,9.5,-6) -> stage=({sx:.0f},{sy:.0f})")

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0
rx, ry = int(sx*scale_x), int(sy*scale_y)
print(f"  -> ref=({rx},{ry})")

# Check handle position (Handle GO)
# Handle is child of Rotator, let me check its position
import export_chapter as E
docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}

for gfid, g in gos.items():
    if g["name"] == "Handle":
        tf = tf_of_go[gfid]
        W = E.world(tfs, tf)
        pos = W[:3, 3]
        # Convert to level coords
        lvl_pos = [-pos[0], pos[1], pos[2]]
        sx, sy, depth = mv.stage(lvl_pos)
        print(f"Handle world=({pos[0]:.2f},{pos[1]:.2f},{pos[2]:.2f}) level=({lvl_pos[0]:.2f},{lvl_pos[1]:.2f},{lvl_pos[2]:.2f})")
        print(f"  -> stage=({sx:.0f},{sy:.0f}) ref=({int(sx*scale_x)},{int(sy*scale_y)})")
        break
