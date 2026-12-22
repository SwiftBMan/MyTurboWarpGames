from PIL import Image
import numpy as np

# Ref screenshots are 315x560, stage is 480x805
scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def stage_to_ref(sx, sy):
    return int(sx * scale_x), int(sy * scale_y)

# Key positions
positions = {
    "rot_0deg_tile": (165, 353),      # (6,6,-3) at 0 deg
    "rot_180deg_tile": (275, 416),    # (6,6,-9) at 180 deg
    "rot_90deg_tile": (165, 353),     # (6,6,-3) at 90 deg (same as 0 deg)
    "exit_6_2": (147, 342),           # exit (6,6,-2)
    "exit_0_1": (239, 268),           # exit (0,6,-1)
}

for name, (sx, sy) in positions.items():
    rx, ry = stage_to_ref(sx, sy)
    print(f"{name}: stage=({sx},{sy}) -> ref=({rx},{ry})")

print("\nChecking ref screenshots:")
for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    print(f"\n{ref_name}:")
    for name, (sx, sy) in positions.items():
        rx, ry = stage_to_ref(sx, sy)
        if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
            # Sample 3x3 region
            region = arr[max(0,ry-2):ry+3, max(0,rx-2):rx+3]
            avg = region.mean(axis=(0,1))
            print(f"  {name} at ({rx},{ry}): color={avg.astype(int)}")
