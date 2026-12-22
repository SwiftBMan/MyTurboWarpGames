import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv
from PIL import Image

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def s2r(sx, sy):
    return int(sx*scale_x), int(sy*scale_y)

# _WhiteBox tiles near exit
wb_tiles = [(6,6,0), (6,6,-1), (6,6,-2), (0,6,-2), (0,6,-3), (0,6,-4), (0,6,-5), (0,6,-6)]

print("Ref colors for _WhiteBox tiles:")
for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    print(f"\n{ref_name}:")
    for t in wb_tiles:
        sx, sy, d = mv.stage(t)
        rx, ry = s2r(sx, sy)
        if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
            c = arr[ry, rx]
            print(f"  ({t[0]},{t[1]},{t[2]}) ref=({rx},{ry}): {c.tolist()}")
