"""舞台尺寸 + 相机：全项目唯一的几何来源。

原版 Monument Valley 是竖屏（iPad/iPhone），但 Scratch 默认舞台是 480x360 横屏。
以前的版本把竖屏截图硬塞进 4:3 舞台，再用 align.json 做相似变换去比对 ——
横向视场比原版宽 2.2 倍，构图/占比怎么调都「不对」。

现在直接把舞台改成原版截图的宽高比（480x805 ≈ 267:448），并把相机缩放到
「可见世界高度 = 2/SCALE」，使结构在画面里的占比与原版一致：

    可见世界高度 = 2 / SCALE            ≈ 31.0 单位
    可见世界宽度 = 2 * ASPECT / SCALE   ≈ 18.5 单位
    舞台像素/单位 = 0.5 * H * SCALE     ≈ 25.95 px

这三个数由 ref/prelude_orig.png + align.json 反推得到（见 tools/align_geom.py）：
原版可见 18.49 x 31.02 世界单位，所以 SCALE = 2/31.02。
"""
import math

import numpy as np

# ---------------------------------------------------------------- 舞台
W, H = 480, 805                 # 竖屏舞台（原版截图 267x448 的同宽高比放大 1.8 倍）
ASPECT = W / H

# ---------------------------------------------------------------- 相机
SCALE = 0.064475                # 世界 -> 相机空间（与模型矩阵里的 matScale 同一个值）
CENTER = (1.1602, 0.8512, -2.2387)   # 投影到画面正中的那个世界点
CAM_PITCH = 35.264              # 原版等距相机：atan(1/sqrt(2))
CAM_YAW = 225.0
CAM_Z = -2.0

PPU = 0.5 * H * SCALE           # 舞台像素 / 世界单位（正交投影下两轴相同）


def _rot_x(deg):
    c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))
    return np.array([[1, 0, 0], [0, c, -s], [0, s, c]])


def _rot_y(deg):
    c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))
    return np.array([[c, 0, s], [0, 1, 0], [-s, 0, c]])


VIEW = _rot_x(CAM_PITCH) @ _rot_y(CAM_YAW)


def stage(p):
    """世界坐标 -> 舞台像素（左上原点，y 向下）+ 视深（越大越近）。"""
    q = (np.asarray(p, dtype=np.float64) - np.array(CENTER)) * SCALE
    v = VIEW @ q
    v[2] += CAM_Z
    return (v[0] / ASPECT + 1) * 0.5 * W, (1 - v[1]) * 0.5 * H, v[2]


def stage_xy(p):
    """世界坐标 -> Scratch 舞台坐标（中心原点，y 向上）。"""
    px, py, _ = stage(p)
    return round(px - W / 2, 2), round(H / 2 - py, 2)


def unstage(px, py, depth=0.0):
    """舞台像素 -> 过 CENTER、与视线垂直的平面上的世界点（正交反投影）。"""
    vx = (px / W * 2 - 1) * ASPECT
    vy = 1 - py / H * 2
    return np.array(CENTER) + VIEW.T @ (np.array([vx, vy, depth]) / SCALE)
