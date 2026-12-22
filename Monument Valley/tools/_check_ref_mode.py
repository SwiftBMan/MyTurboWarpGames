from PIL import Image
import numpy as np

for name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{name}")
    print(f"{name}: mode={img.mode}, size={img.size}")
    arr = np.array(img)
    print(f"  shape={arr.shape}, dtype={arr.dtype}")
    if len(arr.shape) == 2:
        print(f"  gray range: [{arr.min()}, {arr.max()}], mean={arr.mean():.1f}")
    elif len(arr.shape) == 3:
        print(f"  channels={arr.shape[2]}")
