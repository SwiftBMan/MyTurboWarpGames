from PIL import Image
import numpy as np

# Check rotator-related screenshots
for name in ["cmp_c_rotor.png", "after_rot.png", "full_rot.png", "hd2_c_rotor.png"]:
    try:
        img = Image.open(f"build/shots/{name}")
        arr = np.array(img)
        print(f"{name}: size={img.size}, shape={arr.shape}, dtype={arr.dtype}")
        if len(arr.shape) == 3:
            # Get unique colors
            colors = arr.reshape(-1, arr.shape[2])
            unique = np.unique(colors, axis=0)
            print(f"  unique colors: {len(unique)}")
            # Print most common colors
            from collections import Counter
            cnt = Counter(map(tuple, colors))
            for color, count in cnt.most_common(5):
                print(f"    {color}: {count}")
    except Exception as e:
        print(f"{name}: {e}")
