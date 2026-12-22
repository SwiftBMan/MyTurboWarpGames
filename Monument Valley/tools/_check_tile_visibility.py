import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv
from PIL import Image

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def s2r(sx, sy):
    return int(sx*scale_x), int(sy*scale_y)

# All nav tiles
import json
with open("build/prelude/chapters/Intro_Export/nav.json") as f:
    nav = json.load(f)

img = Image.open("ref/ref1.png").convert("RGB")
arr = np.array(img)

print("Tile visibility in ref1.png (light = visible):")
visible = []
for i, t in enumerate(nav["tiles"]):
    c = t["center"]
    sx, sy, d = mv.stage(c)
    rx, ry = s2r(sx, sy)
    if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
        pixel = arr[ry, rx]
        brightness = int(pixel[0]) + int(pixel[1]) + int(pixel[2])
        is_light = brightness > 200
        if is_light:
            visible.append(i)
        print(f"  tile {i:2d}: ({c[0]:5.1f},{c[1]:4.1f},{c[2]:5.1f}) ref=({rx:3d},{ry:3d}) rgb={pixel.tolist()} bright={brightness} {'VISIBLE' if is_light else ''}")

print(f"\nVisible tiles: {visible}")
