from PIL import Image
import numpy as np

# Check Rotator texture
img = Image.open("build/prelude/chapters/Intro_Export/m21_Intro_Mat_Rotator.png")
arr = np.array(img)
print(f"Rotator texture: size={img.size}, shape={arr.shape}")
if len(arr.shape) == 3:
    avg = arr.mean(axis=(0,1))
    print(f"avg color: {avg}")
    # Check unique colors
    colors = arr.reshape(-1, arr.shape[2])
    unique = np.unique(colors, axis=0)
    print(f"unique colors: {len(unique)}")
    for c in unique[:10]:
        print(f"  {c}")

# Now check ref screenshots for Rotator-colored pixels
print("\nChecking ref screenshots for Rotator color...")
target_color = avg[:3].astype(int)
print(f"Target color: {target_color}")

for ref_name in ["ref1.png", "ref2.png", "ref3.png"]:
    try:
        ref = Image.open(f"ref/{ref_name}")
        ref_arr = np.array(ref)
        if len(ref_arr.shape) == 2:
            ref_arr = np.stack([ref_arr]*3, axis=-1)
        # Find pixels close to target color
        dist = np.abs(ref_arr[:,:,:3].astype(int) - target_color).sum(axis=2)
        mask = dist < 30
        ys, xs = np.where(mask)
        if len(xs) > 0:
            print(f"{ref_name}: {len(xs)} rotator-colored pixels at x=[{xs.min()},{xs.max()}], y=[{ys.min()},{ys.max()}]")
        else:
            print(f"{ref_name}: no rotator-colored pixels found")
    except Exception as e:
        print(f"{ref_name}: {e}")
