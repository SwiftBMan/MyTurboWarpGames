from PIL import Image
import numpy as np

# Handle is at ref (144, 215)
handle_pos = (144, 215)

for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    img = Image.open(f"ref/{ref_name}").convert("RGB")
    arr = np.array(img)
    print(f"\n{ref_name}:")
    # Check 11x11 region around handle
    for dy in range(-10, 11, 4):
        row = []
        for dx in range(-10, 11, 4):
            rx, ry = handle_pos[0]+dx, handle_pos[1]+dy
            if 0 <= rx < arr.shape[1] and 0 <= ry < arr.shape[0]:
                c = arr[ry, rx]
                row.append(f"({dx},{dy}):{c.tolist()}")
        print("  " + "  ".join(row))
