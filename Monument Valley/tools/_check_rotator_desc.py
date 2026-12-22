import sys
sys.path.insert(0, "tools")
import re
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
sn = nc.script_names()
tf_of_go = {t["go"]: f for f, t in tfs.items()}

# Find Rotator and check all descendant rotations
for gfid, g in gos.items():
    if g["name"] != "Rotator":
        continue
    tf = tf_of_go.get(gfid)
    
    # BFS through descendants
    def descendants(parent_tf):
        result = []
        for cfid, ct in tfs.items():
            if ct["parent"] == parent_tf:
                result.append(cfid)
                result.extend(descendants(cfid))
        return result
    
    descs = descendants(tf)
    print(f"Rotator has {len(descs)} descendants")
    for d in descs:
        dg = gos[tfs[d]["go"]]
        W = E.world(tfs, d)
        # Extract rotation
        R = W[:3, :3]
        # Check if rotation is identity
        is_identity = np.allclose(R, np.eye(3), atol=1e-4)
        if not is_identity:
            pos = W[:3, 3]
            print(f"  NON-IDENTITY: {dg['name']} pos=({pos[0]:.2f},{pos[1]:.2f},{pos[2]:.2f})")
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
            print(f"    euler: x={x:.2f} y={y:.2f} z={z:.2f}")
    break
