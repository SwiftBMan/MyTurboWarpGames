from PIL import Image
import numpy as np

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def stage_to_ref(sx, sy):
    return int(sx * scale_x), int(sy * scale_y)

# Rotator tile screen positions at different rotations
rot_0deg = [(165,353),(184,363),(202,374),(220,385),(239,374),(257,363),(275,353)]
rot_90deg = [(165,416),(184,406),(202,395),(220,385),(202,374),(184,363),(165,353)]
rot_180deg = [(275,416),(257,406),(239,395),(220,385),(202,395),(184,406),(165,416)]
rot_neg90deg = [(275,353),(257,363),(239,374),(220,385),(239,395),(257,406),(275,416)]

def avg_color(arr, rx, ry, size=2):
    if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
        region = arr[max(0,ry-size):ry+size+1, max(0,rx-size):rx+size+1]
        return region.mean(axis=(0,1)).astype(int)
    return None

for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    print(f"\n{ref_name}:")
    
    print("  0deg positions:")
    for sx, sy in rot_0deg:
        rx, ry = stage_to_ref(sx, sy)
        c = avg_color(arr, rx, ry)
        print(f"    ({rx},{ry}): {c}")
    
    print("  180deg positions:")
    for sx, sy in rot_180deg:
        rx, ry = stage_to_ref(sx, sy)
        c = avg_color(arr, rx, ry)
        print(f"    ({rx},{ry}): {c}")
