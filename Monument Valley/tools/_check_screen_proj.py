import sys
sys.path.insert(0, "tools")
import numpy as np
import camera as cam
from PIL import Image

# Get camera for Intro Export
cam_mat = cam.camera_matrix("Intro Export")
print("Camera matrix:")
print(cam_mat)
print()

# Project Rotator tile centers at different rotations
piv = np.array([6, 9.5, -6])
axis = np.array([0, 1, 0])

def rotate_point(p, ang):
    q = np.array(p) - piv
    th = np.radians(ang)
    q_rot = q * np.cos(th) + np.cross(axis, q) * np.sin(th) + axis * (axis @ q) * (1 - np.cos(th))
    return piv + q_rot

def project(p):
    # p is level coords [x, y, z]
    # camera matrix transforms to screen
    v = np.array([p[0], p[1], p[2], 1.0])
    s = cam_mat @ v
    if s[3] != 0:
        s = s / s[3]
    return s[:2]

# Rotator tile centers (level coords)
tiles = [(6,6,-3), (6,6,-4), (6,6,-5), (6,6,-6), (5,6,-6), (4,6,-6), (3,6,-6)]

# Also need Ascender offset for state 2 (dy1 = 0)
# In state 2, Ascender1/2 are at dy1=(0,0,0), so no offset

for ang in [0, 90, 180, -90]:
    print(f"Rotation {ang} deg:")
    for t in tiles:
        p = rotate_point(t, ang)
        s = project(p)
        print(f"  world=({p[0]:.1f},{p[1]:.1f},{p[2]:.1f}) -> screen=({s[0]:.1f},{s[1]:.1f})")
    print()
