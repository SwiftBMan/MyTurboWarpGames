"""Prelude 背景：原版资产还原 + 屏幕空间布局拟合。

已核验的事实（scene 模式会重新打印，可复算）：
  * 场景里的背景层（Sky / MountainA-D / Ground / GroundLight / GroundFog /
    GroundInterpolation）是 Logo 演出那一套，父级 LookAt1/Offset 与 ParallaxContainer
    直接绑在 Logo 机位上；用正片相机（mvgeo）投影后，除 Ground 之外全部离开画面。
  * Ground 用 Custom/FlatColour，_Colour=(0.0078,0.1020,0.1255) -> (2,26,32)，铺满画面。
  * GroundLight 用同一 shader，_Colour=(0.0941,0.1255,0.1569) -> (24,32,40)。
  * GroundFog.png(512²) 是「上深下透明」的一维渐变：顶部 (0,26,32) α≈0.97，
    底部 (22,32,39) α≈0.03；Particles/Alpha Blended = 预乘 alpha 混合。
  * 用正片相机投影后 GroundFog 网格退化（容器 Y = 相机 up，平面与视线平行），
    所以原版运行时必然对雾层做了重定向 —— 这部分数据不在导出资产里，
    只能按原版截图同尺度拟合它的屏幕位置，误差单独计量。

输出：
  build/prelude/bg_layout.json     拟合参数
  build/prelude/bg_plate.png       舞台尺寸的背景合成图（原版颜色 + 原版贴图）
  build/shots/bg_scene.png         仅用原版几何投影的结果（对照用）
  build/shots/bg_fit.png           拟合后的结果

用法：
    python bg_fit.py scene     # 只做几何投影核验
    python bg_fit.py fit       # 拟合 + 导出（默认）
"""
import json
import math
import sys

import numpy as np
from PIL import Image

import mvpaths
import mvbg
import mvgeo

REF = mvpaths.REF / "prelude_orig.png"
OUT_JSON = mvpaths.BUILD / "bg_layout.json"
OUT_PLATE = mvpaths.BUILD / "bg_plate.png"
OUT_SCENE = mvpaths.SHOTS / "bg_scene.png"
OUT_FIT = mvpaths.SHOTS / "bg_fit.png"

REF_IMG = Image.open(REF).convert("RGB")
W, H = REF_IMG.size
REF_A = np.asarray(REF_IMG, dtype=np.float64) / 255.0

# 结构（纪念碑）与提示文字所在的区域，不参与背景误差统计
MASK = np.ones((H, W), dtype=bool)
MASK[int(0.24 * H):int(0.84 * H), int(0.02 * W):int(0.98 * W)] = False
MASK[int(0.70 * H):int(0.86 * H), 0:int(0.50 * W)] = False

GROUND = np.array([0.007843138, 0.101960786, 0.1254902])
GROUND_LIGHT = np.array([0.09411765, 0.1254902, 0.15686275])
FOG = mvbg.load_tex("GroundFog")

# ---------------------------------------------------------------- 几何投影核验
FLAT = [("_Combined_VisBackgroundChild_Prelude_Ground_Mat", None, GROUND),
        ("_Combined_VisBackgroundChild_Prelude_GroundLight_Mat", 1, GROUND_LIGHT)]
SPRITE = [("Sky", 1.0), ("MountainD", 1.0), ("MountainC", 1.0),
          ("MountainB", 1.0), ("MountainA", 1.0),
          ("_Combined_VisFogChild_GroundFog_Mat", 0.0),
          ("_Combined_VisFogChild_GroundInterpolation_Mat", 0.0)]


def proj(p):
    """世界点 -> 归一化相机坐标（x 已除宽高比，y 向上）。"""
    v = mvgeo.VIEW @ ((np.asarray(p, dtype=np.float64) - np.array(mvgeo.CENTER)) * mvgeo.SCALE)
    return np.array([v[0] / mvgeo.ASPECT, v[1]])


def to_px(xy):
    return np.stack([(xy[:, 0] + 1.0) * 0.5 * W, (1.0 - xy[:, 1]) * 0.5 * H], 1)


def bbox_of(name, sub):
    xs, ys = [], []
    for go in mvbg.find(name):
        mesh, _ = mvbg.load_mesh(go)
        M = mvbg.go_matrix(go)
        if sub is not None:
            fb, ic, _, fv, vc = mesh['submeshes'][sub]
            verts = mesh['verts'][fv:fv + vc]
        else:
            verts = mesh['verts']
        px = to_px(np.array([proj(mvbg.xf(M, v['pos'])) for v in verts]))
        xs.extend(px[:, 0]); ys.extend(px[:, 1])
    return min(xs), max(xs), min(ys), max(ys)


def scene_check():
    print("画面 %dx%d，相机 mvgeo（可见世界高度 %.2f 单位）" % (W, H, 2.0 / mvgeo.SCALE))
    on = []
    for name, sub, _ in FLAT:
        b = bbox_of(name, sub)
        print("  %-22s px %8.1f..%8.1f  py %8.1f..%8.1f"
              % (name.split("_")[-2], b[0], b[1], b[2], b[3]))
        if b[0] < W and b[1] > 0 and b[2] < H and b[3] > 0:
            on.append(name.split("_")[-2])
    for name, alpha in SPRITE:
        b = bbox_of(name, 2 if "GroundFog" in name and "Interp" not in name else
                    (3 if "Interp" in name else None))
        tag = "画面内" if (b[0] < W and b[1] > 0 and b[2] < H and b[3] > 0) else "画面外"
        print("  %-22s px %8.1f..%8.1f  py %8.1f..%8.1f  %s  顶点alpha=%.1f"
              % (name.split("_")[-2] if name.startswith("_") else name, b[0], b[1], b[2], b[3], tag, alpha))
        if tag == "画面内" and alpha == 0.0:
            on.append(name + "(alpha=0)")
    print("  与画面相交的层：%s" % ", ".join(on))


# ---------------------------------------------------------------- 屏幕空间模型
def render_screen(params, scale=1.0, base=None):
    """base 纯色 + GroundFog 贴图四边形。params = (y_top, y_bottom) 以画面像素计。"""
    w, h = int(round(W * scale)), int(round(H * scale))
    canvas = np.empty((h, w, 3))
    canvas[:] = (GROUND_LIGHT if base is None else base)
    if params is None:
        return canvas
    ya, yb = params[0] * scale, params[1] * scale
    ys = np.arange(h)
    v = (yb - ys) / max(1e-6, yb - ya)
    inside = (v >= 0.0) & (v <= 1.0)
    if not inside.any():
        return canvas
    vv = np.clip(v, 0, 1)
    th, tw = FOG.shape[:2]
    ty = np.clip((1.0 - vv) * th - 0.5, 0, th - 1.001)
    y0 = np.floor(ty).astype(int)
    y1 = np.minimum(y0 + 1, th - 1)
    fy = (ty - y0)[:, None]
    row = FOG[y0, tw // 2] * (1 - fy) + FOG[y1, tw // 2] * fy
    c = row[:, :3]
    a = row[:, 3:4]
    blend = c * a + (GROUND_LIGHT if base is None else base) * (1 - a)
    canvas[inside] = blend[inside][:, None, :]
    return canvas


def err_screen(params, base, scale=1.0):
    img = render_screen(params, scale, base)
    ref = np.asarray(REF_IMG.resize((int(round(W * scale)), int(round(H * scale))),
                                   Image.LANCZOS), dtype=np.float64) / 255.0
    m = np.asarray(Image.fromarray(MASK.astype(np.uint8) * 255).resize(
        (int(round(W * scale)), int(round(H * scale))), Image.NEAREST)) > 127
    return float(np.abs(img - ref)[m].mean())


def save(img, path):
    Image.fromarray((np.clip(img, 0, 1) * 255).astype(np.uint8)).save(path)
    print("  saved", path)


def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "fit"
    scene_check()
    if mode == "scene":
        return

    # 1) 先在 base 纯色的两种原版色里选，2) 再粗搜雾层的上下边
    base, best = None, 9.0
    for cand in (GROUND_LIGHT, GROUND):
        for ya in range(-160, 161, 40):
            for yb in range(120, 641, 40):
                e = err_screen((ya, yb), cand, 0.5)
                if e < best:
                    base, best, bestp = cand, e, (ya, yb)
    print("粗搜：base=%s  y=(%d,%d)  err(½分辨率)=%.5f" %
          ("GroundLight" if (base == GROUND_LIGHT).all() else "Ground", bestp[0], bestp[1], best))

    # 细化
    ya, yb = map(float, bestp)
    step = 20.0
    for _ in range(6):
        improved = False
        for dy in (-step, step):
            for tgt in (0, 1):
                cand = [ya, yb]
                cand[tgt] += dy
                e = err_screen(tuple(cand), base, 1.0)
                if e < err_screen((ya, yb), base, 1.0) - 1e-7:
                    ya, yb = cand
                    improved = True
        if not improved:
            step *= 0.5
            if step < 0.75:
                break
    e_full = err_screen((ya, yb), base, 1.0)
    print("细化：y=(%.0f,%.0f)  全分辨率误差 %.5f" % (ya, yb, e_full))

    img = render_screen((ya, yb), 1.0, base)
    save(img, OUT_FIT)
    save(render_screen(None, 1.0, base), OUT_SCENE)

    # 残差：逐行列出（不含结构区）
    ref = REF_A
    for y in range(0, H, 32):
        r = np.median(ref[y, :int(0.14 * W)], axis=0) * 255
        g = np.median(img[y, :int(0.14 * W)], axis=0) * 255
        print("  y=%3d ref %5.1f %5.1f %5.1f  render %5.1f %5.1f %5.1f  Δ %+5.1f %+5.1f %+5.1f"
              % (y, r[0], r[1], r[2], g[0], g[1], g[2], g[0] - r[0], g[1] - r[1], g[2] - r[2]))

    # 舞台尺寸的成品背景（原版颜色 + 原版贴图，按拟合位置铺满）
    #  出图按原版截图的 2 倍（534x896），与旧 bg_plate 分辨率一致，只在 UV 上铺满舞台。
    sw, sh = 2 * W, 2 * H
    plate = np.empty((sh, sw, 3))
    plate[:] = base
    ya2, yb2 = ya * sh / H, yb * sh / H
    ys = np.arange(sh)
    v = (yb2 - ys) / (yb2 - ya2)
    inside = (v >= 0) & (v <= 1)
    vv = np.clip(v, 0, 1)
    th, tw = FOG.shape[:2]
    ty = np.clip((1.0 - vv) * th - 0.5, 0, th - 1.001)
    y0 = np.floor(ty).astype(int)
    y1 = np.minimum(y0 + 1, th - 1)
    fy = (ty - y0)[:, None]
    row = FOG[y0, tw // 2] * (1 - fy) + FOG[y1, tw // 2] * fy
    blend = row[:, :3] * row[:, 3:4] + base * (1 - row[:, 3:4])
    plate[inside] = blend[inside][:, None, :]
    Image.fromarray((np.clip(plate, 0, 1) * 255).astype(np.uint8)).save(OUT_PLATE)
    print("  saved", OUT_PLATE, (sw, sh))

    layout = {
        "_note": "背景 = 原版纯色底 + 原版 GroundFog.png 贴图；y_top/y_bottom 为屏幕像素（448 高基准），属拟合近似",
        "base": "GroundLight" if (base == GROUND_LIGHT).all() else "Ground",
        "base_rgb": [round(float(x), 6) for x in base],
        "fog_y_top": round(float(ya), 2),
        "fog_y_bottom": round(float(yb), 2),
        "ref_error": round(e_full, 5),
    }
    json.dump(layout, open(OUT_JSON, "w", encoding="utf-8"), indent=1, ensure_ascii=False)


if __name__ == "__main__":
    main()
