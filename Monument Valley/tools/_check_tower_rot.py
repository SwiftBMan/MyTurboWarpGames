import sys
sys.path.insert(0, "tools")
import numpy as np
import export_chapter as E
import mech_chapter as mc
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}

# TowerRotator GO 805
g = gos[805]
tf = tf_of_go[805]
W = E.world(tfs, tf)
print(f"TowerRotator world matrix:")
print(W)
R = W[:3, :3]
sy = np.sqrt(R[0,0]**2 + R[1,0]**2)
if sy > 1e-6:
    x = np.degrees(np.arctan2(R[2,1], R[2,2]))
    y = np.degrees(np.arctan2(-R[2,0], sy))
    z = np.degrees(np.arctan2(R[1,0], R[0,0]))
else:
    x = np.degrees(np.arctan2(-R[1,2], R[1,1]))
    y = np.degrees(np.arctan2(-R[2,0], sy))
    z = 0
print(f"Euler: x={x:.4f} y={y:.4f} z={z:.4f}")

# Check angle_about with axis [-1,0,0]
axis = [-1, 0, 0]
angle = mc.angle_about(W, nc.level(axis))
print(f"angle_about([-1,0,0]): {angle:.4f}")

# Also check with [1,0,0]
angle2 = mc.angle_about(W, [1, 0, 0])
print(f"angle_about([1,0,0]): {angle2:.4f}")
