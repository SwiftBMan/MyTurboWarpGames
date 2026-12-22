import sys
sys.path.insert(0, "tools")
import numpy as np
import mvgeo as mv
from PIL import Image

scale_x = 315.0 / 480.0
scale_y = 560.0 / 805.0

def s2r(sx, sy):
    return int(sx*scale_x), int(sy*scale_y)

# Check broader area to understand ref screenshot
# Scan a grid and find light-colored pixels (potential tiles)
for ref_name in ["ref1.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    print(f"{ref_name} shape: {arr.shape}")
    
    # Find all pixels that are light (likely tiles)
    # Light = R+G+B > 300
    light_mask = (arr[:,:,0].astype(int) + arr[:,:,1].astype(int) + arr[:,:,2].astype(int)) > 300
    light_coords = np.argwhere(light_mask)
    print(f"Light pixels: {len(light_coords)}")
    
    if len(light_coords) > 0:
        # Print bounding box
        y_min, x_min = light_coords.min(axis=0)
        y_max, x_max = light_coords.max(axis=0)
        print(f"Light region: x=[{x_min},{x_max}], y=[{y_min},{y_max}]")
        
        # Print some sample light pixels
        print("Sample light pixels (y,x):")
        for i in range(0, len(light_coords), max(1, len(light_coords)//20)):
            y, x = light_coords[i]
            c = arr[y, x]
            print(f"  ({x},{y}): {c.tolist()}")
