import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv
from PIL import Image

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def s2r(sx, sy):
    return int(sx*scale_x), int(sy*scale_y)

# Rotator tiles at different angles (state 2: Ascender at y=6)
piv = np.array([6, 9.5, -6])
axis = np.array([0, 1, 0])

def rotate_point(p, ang):
    q = np.array(p) - piv
    th = np.radians(ang)
    q_rot = q * np.cos(th) + np.cross(axis, q) * np.sin(th) + axis * (axis @ q) * (1 - np.cos(th))
    return piv + q_rot

base_tiles = [(6,6,-3),(6,6,-4),(6,6,-5),(6,6,-6),(5,6,-6),(4,6,-6),(3,6,-6)]

for ang in [0, 90, 180, -90]:
    print(f"\n=== Rotation {ang} deg ===")
    for t in base_tiles:
        p = rotate_point(t, ang)
        sx, sy, d = mv.stage(p)
        rx, ry = s2r(sx, sy)
        print(f"  ({p[0]:.1f},{p[1]:.1f},{p[2]:.1f}) -> ref=({rx},{ry})")

# Check ref colors for 90 and 180
print("\nRef colors for 90deg:")
for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    colors = []
    for t in base_tiles:
        p = rotate_point(t, 90)
        sx, sy, d = mv.stage(p)
        rx, ry = s2r(sx, sy)
        if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
            c = arr[ry, rx]
            colors.append(str(c.tolist()))
    print(f"  {ref_name}: {', '.join(colors)}")

print("\nRef colors for 180deg:")
for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    colors = []
    for t in base_tiles:
        p = rotate_point(t, 180)
        sx, sy, d = mv.stage(p)
        rx, ry = s2r(sx, sy)
        if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
            c = arr[ry, rx]
            colors.append(str(c.tolist()))
    print(f"  {ref_name}: {', '.join(colors)}")
