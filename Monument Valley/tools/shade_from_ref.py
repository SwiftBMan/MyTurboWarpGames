"""从原版截图（ref/prelude_orig.png）里逐面采样颜色，替代一切「猜光照」的做法。

原理：原版 Prelude 是固定正交相机 + 平面分色的低模，每个三角面在原版里就是一块纯色。
      我们拥有完全相同的几何（GLB 静态合批网格）和已经校准好的相机（stage_xy），
      只要解出「舞台像素 -> 原版像素」的相似变换，就能逐面取到原版真实颜色。

变换由 probe_align.py 用结构掩码拟合得到（纯缩放 + 平移，无旋转），存在 align.json。

对外只暴露 bake(tris_by_group) -> {group: [(r,g,b), ...]}，颜色 0..1。
"""
import json
import math
import os

import numpy as np
from PIL import Image

from mvpaths import ROOT, SHOTS
from mvgeo import W, H, ASPECT, SCALE, CENTER, VIEW, stage

REF_PNG = ROOT / "ref" / "prelude_orig.png"
ALIGN_JSON = SHOTS / "align.json"

_load = {}


def _ref():
    if "ref" not in _load:
        _load["ref"] = np.asarray(Image.open(REF_PNG).convert("RGB")).astype(np.float64)
        _load["align"] = json.load(open(ALIGN_JSON))
    return _load["ref"], _load["align"]


def stage_to_ref(px, py):
    """舞台像素（左上原点）-> 原版截图像素。align.json 直接存这层相似变换。"""
    a = _ref()[1]
    return a["s"] * px + a["tx"], a["s"] * py + a["ty"]



def project(p):
    px, py, depth = stage(p)
    x, y = stage_to_ref(px, py)
    return x, y, depth


def bake(groups, dilate=1):
    """groups: {name: [(v0, v1, v2), ...]} 世界坐标三角形。

    返回 {name: [(r, g, b), ...]}，每面一个颜色（0..1）。
    """
    ref, align = _ref()
    RH, RW = ref.shape[:2]
    zbuf = np.full((RH, RW), -1e9)
    owner = np.full((RH, RW), -1, dtype=np.int64)
    flat = []      # (group, tri_index)
    scr = []       # (3,2) 原版像素坐标
    depths = []
    #  只让真正挡视线的实体参与深度测试。背景板和地面光池是「贴花」：
    #  光池那张大平面在正交投影下盖住了框体下半部，若参与深度会把框体前脸
    #  全判成「被挡住」，采到的是背景色 —— 表现为框体下半截发黑。
    for gname in ("level", "plate", "rotor", "handle"):
        for ti, tri in enumerate(groups.get(gname, [])):
            pts = np.array([project(v) for v in tri])
            flat.append((gname, ti))
            scr.append(pts[:, :2])
            depths.append(pts[:, 2])

    for k in range(len(flat)):
        (x0, y0), (x1, y1), (x2, y2) = scr[k]
        xa = max(0, int(math.floor(min(x0, x1, x2))))
        xb = min(RW - 1, int(math.ceil(max(x0, x1, x2))))
        ya = max(0, int(math.floor(min(y0, y1, y2))))
        yb = min(RH - 1, int(math.ceil(max(y0, y1, y2))))
        if xb < xa or yb < ya:
            continue
        yy, xx = np.mgrid[ya:yb + 1, xa:xb + 1]
        d = (y1 - y2) * (x0 - x2) + (x2 - x1) * (y0 - y2)
        if abs(d) < 1e-9:
            continue
        w0 = ((y1 - y2) * (xx - x2) + (x2 - x1) * (yy - y2)) / d
        w1 = ((y2 - y0) * (xx - x2) + (x0 - x2) * (yy - y2)) / d
        w2 = 1 - w0 - w1
        ins = (w0 >= 0) & (w1 >= 0) & (w2 >= 0)
        if not ins.any():
            continue
        dd = depths[k][0] * w0 + depths[k][1] * w1 + depths[k][2] * w2
        sub_z = zbuf[ya:yb + 1, xa:xb + 1]
        sub_o = owner[ya:yb + 1, xa:xb + 1]
        win = ins & (dd > sub_z)
        sub_z[win] = dd[win]
        sub_o[win] = k

    colors = {}
    known = {}
    for gname in groups:
        colors[gname] = [None] * len(groups[gname])
        known[gname] = [False] * len(groups[gname])

    #  轮盘/把手在原版里的姿态与游戏初始档位不同（截图那一帧的十字是斜的），
    #  位置对不上就会把「把手压在框体前脸上」的那几个像素当成框体的颜色，
    #  表现为框体右侧竖梁上半截突然发亮、下半截发暗。所以：
    #  采静物（level/plate）的颜色时，把这些动态件覆盖的像素整片作废。
    poison = np.zeros_like(owner, dtype=bool)
    for k, (gname, ti) in enumerate(flat):
        if gname in ("handle", "rotor"):
            poison |= (owner == k)
    if poison.any():
        p2 = poison.copy()
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                if dx or dy:
                    p2 |= np.roll(np.roll(poison, dy, 0), dx, 1)
        poison = p2

    for k, (gname, ti) in enumerate(flat):
        (x0, y0), (x1, y1), (x2, y2) = scr[k]
        xa = max(0, int(math.floor(min(x0, x1, x2))))
        xb = min(RW - 1, int(math.ceil(max(x0, x1, x2))))
        ya = max(0, int(math.floor(min(y0, y1, y2))))
        yb = min(RH - 1, int(math.ceil(max(y0, y1, y2))))
        if xb < xa or yb < ya:
            continue
        sub = owner[ya:yb + 1, xa:xb + 1]
        m = sub == k
        if gname in ("level", "plate"):
            m &= ~poison[ya:yb + 1, xa:xb + 1]
        if dilate:
            # 去掉紧贴三角形边的像素，避免采到邻面的颜色
            er = m.copy()
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    if dx == 0 and dy == 0:
                        continue
                    er &= np.roll(np.roll(m, dy, 0), dx, 1)
            if er.sum() >= 3:
                m = er
        n = int(m.sum())
        if n < 3:
            continue
        px = ref[ya:yb + 1, xa:xb + 1][m]
        c = np.median(px, axis=0)
        colors[gname][ti] = c / 255.0
        known[gname][ti] = True

    # ---- 不可见面：按（法线主导轴, 高度段）分桶，用同桶已知面的中位数补 ----
    buckets = {}
    infos = {}
    for gname, tris in groups.items():
        for ti, tri in enumerate(tris):
            a, b, c = [np.asarray(v, dtype=np.float64) for v in tri]
            n = np.cross(b - a, c - a)
            L = np.linalg.norm(n)
            if L < 1e-12:
                infos[(gname, ti)] = (np.array([0, 1, 0.0]), a[1])
                continue
            n /= L
            infos[(gname, ti)] = (n, (a[1] + b[1] + c[1]) / 3.0)
            key = (gname, _bucket(n, a[1]))
            buckets.setdefault(key, []).append(colors[gname][ti])

    def fill(gname, ti):
        n, y = infos[(gname, ti)]
        key = (gname, _bucket(n, y))
        vals = [v for v in buckets.get(key, []) if v is not None]
        if not vals:
            # 退一步：同组内所有已知面
            vals = [v for v in colors[gname] if v is not None]
        if not vals:
            return np.array([0.5, 0.5, 0.5])
        return np.median(np.array(vals), axis=0)

    #  有像素归属但太薄（<3）的面：用同法线同高度的中位色；
    #  完全没像素归属（原版里根本看不见，比如结构下方的悬空墙）：
    #  取同组已知色的低分位（≈ 环境暗部），这样它们会自然融进背景，
    #  而不是被同朝向亮面拉亮、在画面里多出一块灰板。
    npx = np.bincount(owner.ravel()[owner.ravel() >= 0], minlength=len(flat))
    dark = {}
    for gname in groups:
        vals = [v for v in colors[gname] if v is not None]
        dark[gname] = tuple(np.percentile(np.array(vals), 20, axis=0)) if vals \
            else (0.1, 0.12, 0.14)

    kid = {key: k for k, key in enumerate(flat)}

    #  完全没被原版拍到的面（被轮盘/把手压住、或结构背面的重复面）：
    #  就近取**同组已知面**的颜色。同一块平面上的颜色几乎一致，比整组统一的
    #  暗灰兜底准得多 —— 否则被把手挡住的横梁会变成一块黑板。
    cents = {key: scr[k].mean(0) for k, key in enumerate(flat)}
    fallback = {}
    for gname in groups:
        keys = [q for q in cents if q[0] == gname]
        kn = [q for q in keys if known[gname][q[1]]]
        if not kn:
            continue
        KC = np.array([cents[q] for q in kn])
        for q in keys:
            if known[gname][q[1]]:
                continue
            d = ((KC - cents[q]) ** 2).sum(1)
            fallback[q] = colors[gname][kn[int(np.argmin(d))][1]]

    for gname, tris in groups.items():
        for ti in range(len(tris)):
            if colors[gname][ti] is not None:
                continue
            k = kid.get((gname, ti), -1)
            if k < 0 or npx[k] == 0:
                colors[gname][ti] = fallback.get((gname, ti), dark[gname])
            else:
                colors[gname][ti] = fill(gname, ti)
        colors[gname] = [tuple(float(c) for c in v) for v in colors[gname]]
    _load["owner"] = owner
    _load["flat"] = flat
    return colors, known


def _bucket(n, y):
    ax = int(np.argmax(np.abs(n)))
    sgn = "+" if n[ax] > 0 else "-"
    hb = 0 if y < -1 else 1 if y < 1 else 2 if y < 3 else 3
    return "%s%s%d" % (sgn, "XYZ"[ax], hb)


def preview(groups, colors, out):
    """按深度缓冲把「每面颜色」画出来 —— 这就是复刻版应该呈现的画面。"""
    ref, _ = _ref()
    RH, RW = ref.shape[:2]
    img = ref.copy()
    owner = _load.get("owner")
    flat = _load.get("flat")
    if owner is None:
        return
    lut = np.zeros((len(flat), 3))
    for k, (gname, ti) in enumerate(flat):
        lut[k] = np.array(colors[gname][ti]) * 255.0
    img[owner >= 0] = lut[owner[owner >= 0]]
    Image.fromarray(img.astype(np.uint8)).resize((RW * 2, RH * 2), Image.NEAREST).save(out)


def _fill_tri(img, p, col):
    RH, RW = img.shape[:2]
    (x0, y0), (x1, y1), (x2, y2) = p
    xa = max(0, int(math.floor(min(x0, x1, x2))))
    xb = min(RW - 1, int(math.ceil(max(x0, x1, x2))))
    ya = max(0, int(math.floor(min(y0, y1, y2))))
    yb = min(RH - 1, int(math.ceil(max(y0, y1, y2))))
    if xb < xa or yb < ya:
        return
    yy, xx = np.mgrid[ya:yb + 1, xa:xb + 1]
    d = (y1 - y2) * (x0 - x2) + (x2 - x1) * (y0 - y2)
    if abs(d) < 1e-9:
        return
    w0 = ((y1 - y2) * (xx - x2) + (x2 - x1) * (yy - y2)) / d
    w1 = ((y2 - y0) * (xx - x2) + (x0 - x2) * (yy - y2)) / d
    w2 = 1 - w0 - w1
    ins = (w0 >= 0) & (w1 >= 0) & (w2 >= 0)
    img[ya:yb + 1, xa:xb + 1][ins] = col
