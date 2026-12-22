import sys
sys.path.insert(0, r"c:\Users\kifary\Desktop\MyTurboWarpGames\Monument Valley\tools")
import numpy as np
from PIL import Image
import mvpaths

stage = Image.open(mvpaths.SHOTS / "v2_stage.png").convert("RGB")
ref = Image.open(mvpaths.REF / "prelude_orig.png").convert("RGB")
W, H = ref.size
st = stage.resize((W, H), Image.LANCZOS)
a = np.asarray(st, dtype=np.float64) / 255.0
b = np.asarray(ref, dtype=np.float64) / 255.0

mask = np.ones((H, W), dtype=bool)
mask[int(0.24 * H):int(0.84 * H), int(0.02 * W):int(0.98 * W)] = False
mask[int(0.70 * H):int(0.86 * H), 0:int(0.50 * W)] = False
print("背景区平均绝对误差 %.5f" % float(np.abs(a - b)[mask].mean()))
print("整幅平均绝对误差   %.5f" % float(np.abs(a - b).mean()))

# 背景剖面对照（左右两侧 12% 条带）
for y in range(0, H, 32):
    l1 = np.median(a[y, :int(0.14 * W)], axis=0) * 255
    l2 = np.median(b[y, :int(0.14 * W)], axis=0) * 255
    print("y=%3d 复刻 %5.1f %5.1f %5.1f  原版 %5.1f %5.1f %5.1f  Δ %+5.1f %+5.1f %+5.1f"
          % (y, l1[0], l1[1], l1[2], l2[0], l2[1], l2[2],
             l1[0] - l2[0], l1[1] - l2[1], l1[2] - l2[2]))

gap = 8
out = Image.new("RGB", (W * 2 + gap, H), (0, 0, 0))
out.paste(st, (0, 0))
out.paste(ref, (W + gap, 0))
out.save(mvpaths.SHOTS / "cmp_stage_ref.png")

diff = np.abs(a - b).max(2)
d = Image.fromarray((np.clip(diff * 4.0, 0, 1) * 255).astype(np.uint8))
d.save(mvpaths.SHOTS / "cmp_stage_diff.png")
print("saved", mvpaths.SHOTS / "cmp_stage_ref.png", mvpaths.SHOTS / "cmp_stage_diff.png")
