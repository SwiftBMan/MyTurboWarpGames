import sys
sys.path.insert(0, "tools")
import numpy as np
import export_chapter as E
import mech_chapter as mc
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}

# Find Rotator GO 620
rotator_tf = None
for gfid, g in gos.items():
    if g["name"] == "Rotator" and 3981 in g["components"]:
        rotator_tf = tf_of_go[gfid]
        break

W = E.world(tfs, rotator_tf)
print("Rotator world matrix:")
print(W)
print()
print(f"Position: {W[:3, 3]}")
R = W[:3, :3]
print(f"Rotation matrix:\n{R}")
print(f"Is identity: {np.allclose(R, np.eye(3))}")

# Euler angles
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

axis = [0, 1, 0]
angle = mc.angle_about(W, axis)
print(f"angle_about([0,1,0]): {angle:.4f}")
