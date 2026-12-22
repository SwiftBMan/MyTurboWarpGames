import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv
from PIL import Image

# v2_stage.png is the stage screenshot
img = Image.open("build/shots/v2_stage.png").convert("RGB")
arr = np.array(img)
print(f"v2_stage.png shape: {arr.shape}")

scale_x = arr.shape[1] / 480.0
scale_y = arr.shape[0] / 805.0

def s2r(sx, sy):
    return int(sx*scale_x), int(sy*scale_y)

# Rotator pivot
piv = np.array([6, 9.5, -6])
axis = np.array([0, 1, 0])

def rotate_point(p, ang):
    q = np.array(p) - piv
    th = np.radians(ang)
    q_rot = q * np.cos(th) + np.cross(axis, q) * np.sin(th) + axis * (axis @ q) * (1 - np.cos(th))
    return piv + q_rot

base_tiles = [(6,6,-3),(6,6,-4),(6,6,-5),(6,6,-6),(5,6,-6),(4,6,-6),(3,6,-6)]

print("\nRotator tile colors in v2_stage.png:")
for ang in [0, 180]:
    print(f"\n  === {ang} deg ===")
    total_bright = 0
    for t in base_tiles:
        p = rotate_point(t, ang)
        sx, sy, d = mv.stage(p)
        rx, ry = s2r(sx, sy)
        if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
            c = arr[ry, rx]
            bright = int(c[0]) + int(c[1]) + int(c[2])
            total_bright += bright
            print(f"    ({p[0]:.1f},{p[1]:.1f},{p[2]:.1f}) -> ({rx},{ry}): {c.tolist()} bright={bright}")
    print(f"  Total brightness: {total_bright}")
