import sys
sys.path.insert(0, "tools")
import numpy as np
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
pan = nc.pan_matrix("Intro Export")

# Check all exit component tiles
exit_tiles = [1, 2, 7, 8, 10, 12, 18, 20, 23, 24, 27, 28, 29, 30, 33, 37]
print("Exit component pan rects:")
for i in exit_tiles:
    t = ts[i]
    rect = nc.pan_rect(t, pan)
    print(f"  i={i} center=({t['center'][0]:.0f},{t['center'][1]:.0f},{t['center'][2]:.0f}) pan=({rect[0]:.3f},{rect[1]:.3f})-({rect[2]:.3f},{rect[3]:.3f})")

# Now check -90 and 90 degree rotator tiles against ALL exit tiles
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

rotator_tiles = [4, 5, 6, 14, 31, 32, 36]
PAN_EPS = 0.01

for ang in [90, -90, 180]:
    print(f"\n=== Rotation {ang} degrees ===")
    # Build rotated rotator rects
    rot_rects = {}
    for i in rotator_tiles:
        t = ts[i]
        c_rot = rotate_point(t["center"], ang)
        u_rot = rotate_vec(np.array(t["u"]), ang)
        v_rot = rotate_vec(np.array(t["v"]), ang)
        t_rot = {"center": c_rot, "u": u_rot, "v": v_rot}
        rot_rects[i] = nc.pan_rect(t_rot, pan)
    
    # Check overlap with exit tiles
    for ei in exit_tiles:
        er = nc.pan_rect(ts[ei], pan)
        for ri, rr in rot_rects.items():
            if rr[0] > er[2] + PAN_EPS or er[0] > rr[2] + PAN_EPS:
                continue
            if rr[1] > er[3] + PAN_EPS or er[1] > rr[3] + PAN_EPS:
                continue
            print(f"  OVERLAP: rotator i={ri} and exit i={ei}")
