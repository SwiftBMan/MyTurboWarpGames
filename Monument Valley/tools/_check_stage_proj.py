import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv

piv = np.array([6, 9.5, -6])
axis = np.array([0, 1, 0])

def rotate_point(p, ang):
    q = np.array(p) - piv
    th = np.radians(ang)
    q_rot = q * np.cos(th) + np.cross(axis, q) * np.sin(th) + axis * (axis @ q) * (1 - np.cos(th))
    return piv + q_rot

# Rotator tile centers (level coords, state 2: Ascender at dy1=0)
tiles = [(6,6,-3), (6,6,-4), (6,6,-5), (6,6,-6), (5,6,-6), (4,6,-6), (3,6,-6)]

# Also exit tiles
exit_tiles = [(6,6,-2), (6,6,-1), (0,6,-1), (2,6,-6)]

print("Screen positions (stage coords, 480x805):")
for ang in [0, 90, 180, -90]:
    print(f"\n=== Rotation {ang} deg ===")
    print("Rotator tiles:")
    for t in tiles:
        p = rotate_point(t, ang)
        sx, sy, depth = mv.stage(p)
        print(f"  world=({p[0]:.1f},{p[1]:.1f},{p[2]:.1f}) -> screen=({sx:.0f},{sy:.0f}) depth={depth:.2f}")
    print("Exit tiles:")
    for t in exit_tiles:
        sx, sy, depth = mv.stage(t)
        print(f"  world=({t[0]:.1f},{t[1]:.1f},{t[2]:.1f}) -> screen=({sx:.0f},{sy:.0f}) depth={depth:.2f}")
