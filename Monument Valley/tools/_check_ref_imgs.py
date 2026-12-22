from PIL import Image
import numpy as np

# Load reference screenshots
for name in ["ref1.png", "ref2.png", "ref3.png"]:
    try:
        img = Image.open(f"ref/{name}")
        arr = np.array(img)
        print(f"{name}: size={img.size}, shape={arr.shape}")
        # Analyze color distribution
        if len(arr.shape) == 3:
            # Sample center region
            h, w = arr.shape[:2]
            center = arr[h//4:3*h//4, w//4:3*w//4]
            avg_color = center.mean(axis=(0,1))
            print(f"  avg color: {avg_color}")
    except Exception as e:
        print(f"{name}: {e}")
