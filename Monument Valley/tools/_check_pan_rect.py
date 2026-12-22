import sys
sys.path.insert(0, "tools")
import numpy as np
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
pan = nc.pan_matrix("Intro Export")

# Check tiles at (6,6,-2) and (6,6,-6)
for t in ts:
    c = t["center"]
    if (abs(c[0]-6)<0.1 and abs(c[1]-6)<0.1 and abs(c[2]-(-2))<0.1) or \
       (abs(c[0]-6)<0.1 and abs(c[1]-6)<0.1 and abs(c[2]-(-6))<0.1):
        print(f"i={t['i']} center={c} u={t['u']} v={t['v']}")
        rect = nc.pan_rect(t, pan)
        print(f"  pan rect: ({rect[0]:.3f},{rect[1]:.3f})-({rect[2]:.3f},{rect[3]:.3f})")
        # Also compute for rotated positions
        for ang in [90, 180, -90]:
            # Rotate center around (6,9.5,-6) axis [0,1,0]
            piv = np.array([6, 9.5, -6])
            axis = np.array([0, 1, 0])
            q = np.array(c) - piv
            th = np.radians(ang)
            q_rot = q * np.cos(th) + np.cross(axis, q) * np.sin(th) + axis * (axis @ q) * (1 - np.cos(th))
            new_c = piv + q_rot
            # Rotate u and v
            u = np.array(t["u"])
            v = np.array(t["v"])
            u_rot = u * np.cos(th) + np.cross(axis, u) * np.sin(th) + axis * (axis @ u) * (1 - np.cos(th))
            v_rot = v * np.cos(th) + np.cross(axis, v) * np.sin(th) + axis * (axis @ v) * (1 - np.cos(th))
            t_rot = {"center": new_c, "u": u_rot, "v": v_rot}
            rect_rot = nc.pan_rect(t_rot, pan)
            print(f"  after {ang}deg: center=({new_c[0]:.1f},{new_c[1]:.1f},{new_c[2]:.1f}) pan rect=({rect_rot[0]:.3f},{rect_rot[1]:.3f})-({rect_rot[2]:.3f},{rect_rot[3]:.3f})")
