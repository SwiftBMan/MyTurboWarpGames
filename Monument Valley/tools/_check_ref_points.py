import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv
from PIL import Image

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def s2r(sx, sy):
    return int(sx*scale_x), int(sy*scale_y)

# Intro Garden key positions
points = {
    "spawn (6,0,-1)": (6, 0, -1),
    "exit (6,6,-1)": (6, 6, -1),
    "exit (0,6,-1)": (0, 6, -1),
    "rot_pivot (6,9.5,-6)": (6, 9.5, -6),
    "ascender_top (3,6,0)": (3, 6, 0),
    "automover (3,0,0)": (3, 0, 0),
    "tower (9,6,0)": (9, 6, 0),
}

for name, (x,y,z) in points.items():
    sx, sy, d = mv.stage((x,y,z))
    rx, ry = s2r(sx, sy)
    print(f"{name}: level=({x},{y},{z}) -> stage=({sx:.0f},{sy:.0f}) -> ref=({rx},{ry})")

print("\nRef colors:")
for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    print(f"\n{ref_name}:")
    for name, (x,y,z) in points.items():
        sx, sy, d = mv.stage((x,y,z))
        rx, ry = s2r(sx, sy)
        if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
            c = arr[ry, rx]
            print(f"  {name}: {c.tolist()}")
