import sys
sys.path.insert(0, "tools")
import numpy as np
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
pan = nc.pan_matrix("Intro Export")

# Rotator tiles: i=4,5,6,14,31,32,36
rotator_tiles = [4, 5, 6, 14, 31, 32, 36]
# Exit tiles near rotator: i=23 (6,6,-2), i=2 (6,6,-1)
exit_tiles = [23, 2]

piv = np.array([6, 9.5, -6])
axis = np.array([0, 1, 0])

def rotate_point(p, ang):
    q = np.array(p) - piv
    th = np.radians(ang)
    q_rot = q * np.cos(th) + np.cross(axis, q) * np.sin(th) + axis * (axis @ q) * (1 - np.cos(th))
    return piv + q_rot

def rotate_vec(v, ang):
    th = np.radians(ang)
    return v * np.cos(th) + np.cross(axis, v) * np.sin(th) + axis * (axis @ v) * (1 - np.cos(th))

for ang in [0, 90, 180, -90]:
    print(f"\n=== Rotation {ang} degrees ===")
    print("Exit tiles:")
    for i in exit_tiles:
        t = ts[i]
        rect = nc.pan_rect(t, pan)
        print(f"  i={i} center={t['center']} pan=({rect[0]:.3f},{rect[1]:.3f})-({rect[2]:.3f},{rect[3]:.3f})")
    
    print("Rotator tiles:")
    for i in rotator_tiles:
        t = ts[i]
        c_rot = rotate_point(t["center"], ang)
        u_rot = rotate_vec(np.array(t["u"]), ang)
        v_rot = rotate_vec(np.array(t["v"]), ang)
        t_rot = {"center": c_rot, "u": u_rot, "v": v_rot}
        rect = nc.pan_rect(t_rot, pan)
        print(f"  i={i} center=({c_rot[0]:.1f},{c_rot[1]:.1f},{c_rot[2]:.1f}) pan=({rect[0]:.3f},{rect[1]:.3f})-({rect[2]:.3f},{rect[3]:.3f})")
