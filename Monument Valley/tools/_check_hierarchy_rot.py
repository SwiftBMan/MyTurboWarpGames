import sys
sys.path.insert(0, "tools")
import numpy as np
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}

# Find Rotator GO 620
rotator_tf = tf_of_go[620]

# Walk up the hierarchy
current = rotator_tf
chain = []
while current:
    g = gos[tfs[current]["go"]]
    q = tfs[current]["rot"]
    chain.append((g["name"], q))
    current = tfs[current]["parent"]

chain.reverse()
print("Rotator hierarchy (root to leaf):")
for name, q in chain:
    # Convert quaternion to euler
    w, x, y, z = q
    # Roll (x), Pitch (y), Yaw (z)
    sinr_cosp = 2 * (w * x + y * z)
    cosr_cosp = 1 - 2 * (x * x + y * y)
    roll = np.degrees(np.arctan2(sinr_cosp, cosr_cosp))
    sinp = 2 * (w * y - z * x)
    if abs(sinp) >= 1:
        pitch = np.degrees(np.sign(sinp) * np.pi / 2)
    else:
        pitch = np.degrees(np.arcsin(sinp))
    siny_cosp = 2 * (w * z + x * y)
    cosy_cosp = 1 - 2 * (y * y + z * z)
    yaw = np.degrees(np.arctan2(siny_cosp, cosy_cosp))
    print(f"  {name}: q=({x:.4f},{y:.4f},{z:.4f},{w:.4f}) euler=({roll:.2f},{pitch:.2f},{yaw:.2f})")
