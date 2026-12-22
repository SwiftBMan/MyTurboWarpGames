import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv
from PIL import Image

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def s2r(sx, sy):
    return int(sx*scale_x), int(sy*scale_y)

# Actual exit tiles
exit_tiles = [(1,6,0), (0,6,-1)]
# Also check the exit GO position
exit_go = (0,6,0)

points = {
    "exit_tile (1,6,0)": (1,6,0),
    "exit_tile (0,6,-1)": (0,6,-1),
    "exit_go (0,6,0)": (0,6,0),
}

for name, (x,y,z) in points.items():
    sx, sy, d = mv.stage((x,y,z))
    rx, ry = s2r(sx, sy)
    print(f"{name}: stage=({sx:.0f},{sy:.0f}) ref=({rx},{ry})")

print("\nRef colors:")
for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    print(f"\n{ref_name}:")
    for name, (x,y,z) in points.items():
        sx, sy, d = mv.stage((x,y,z))
        rx, ry = s2r(sx, sy)
        if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
            region = arr[max(0,ry-3):ry+4, max(0,rx-3):rx+4]
            c = region.mean(axis=(0,1)).astype(int)
            print(f"  {name}: {c.tolist()}")
