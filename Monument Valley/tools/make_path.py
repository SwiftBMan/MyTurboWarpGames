"""Build Ida's walk path over the Prelude geometry.

The route is given as a 2D (x,z) polyline; the height is snapped to the real
level surface, lightly smoothed so the stair climb reads as a stride, and every
sample is verified against a z-buffer of the whole scene.  For each sample the
best matching of the 8 baked yaw views is stored, for both walk directions.
"""
import os, json, math
import numpy as np
from PIL import Image, ImageDraw
import bake_ida as B

BUILD = B.OUT
import mvgeo
W, H = mvgeo.W, mvgeo.H
ASPECT = mvgeo.ASPECT
SCALE = mvgeo.SCALE
CENTER = np.array(mvgeo.CENTER)   # 与 build_prelude.py 完全一致
R = mvgeo.VIEW

STEP = 0.02         # 采样间隔；实际每秒走多少格由运行时的 fps 决定（每帧 1~2 格）
VIEWS = 8
NWALK = 12
SMOOTH = 7          # moving-average window in samples (0.21 world units)
SINK = 0.0          # 脚底绝不能低于真实表面；楼梯只平滑上升，不允许陷入台阶


def load_obj(name):
    V, F = [], []
    for ln in open(os.path.join(BUILD, name)):
        p = ln.split()
        if not p:
            continue
        if p[0] == "v":
            V.append([float(p[1]), float(p[2]), float(p[3])])
        elif p[0] == "f":
            F.append([int(x.split("/")[0]) - 1 for x in p[1:4]])
    return np.array(V), np.array(F)


def raster(V, F):
    cam = (V - CENTER) * SCALE
    cam = cam @ R.T
    sx = (cam[:, 0] / ASPECT + 1) * 0.5 * W
    sy = (1 - cam[:, 1]) * 0.5 * H
    sz = cam[:, 2]
    zb = np.full((H, W), -1e9)
    for tri in F:
        i0, i1, i2 = tri
        X = np.array([sx[i0], sx[i1], sx[i2]])
        Y = np.array([sy[i0], sy[i1], sy[i2]])
        den = (Y[1] - Y[2]) * (X[0] - X[2]) + (X[2] - X[1]) * (Y[0] - Y[2])
        if abs(den) < 1e-9:
            continue
        mnx = max(0, int(X.min())); mxx = min(W - 1, int(X.max()) + 1)
        mny = max(0, int(Y.min())); mxy = min(H - 1, int(Y.max()) + 1)
        if mnx > mxx or mny > mxy:
            continue
        yy, xx = np.mgrid[mny:mxy + 1, mnx:mxx + 1]
        px, py = xx + 0.5, yy + 0.5
        w0 = ((Y[1] - Y[2]) * (px - X[2]) + (X[2] - X[1]) * (py - Y[2])) / den
        w1 = ((Y[2] - Y[0]) * (px - X[2]) + (X[0] - X[2]) * (py - Y[2])) / den
        w2 = 1 - w0 - w1
        m = (w0 >= 0) & (w1 >= 0) & (w2 >= 0)
        if not m.any():
            continue
        z = w0 * sz[i0] + w1 * sz[i1] + w2 * sz[i2]
        sub = zb[mny:mxy + 1, mnx:mxx + 1]
        m &= z > sub
        sub[m] = z[m]
    return zb


def project(p):
    v = R @ ((np.array(p, float) - CENTER) * SCALE)
    return ((v[0] / ASPECT + 1) * 0.5 * W, (1 - v[1]) * 0.5 * H, v[2])


def visible(zb, p, eps=0.008):
    sx, sy, sz = project(p)
    ix, iy = int(round(sx)), int(round(sy))
    if not (1 <= ix < W - 1 and 1 <= iy < H - 1):
        return False
    return bool(zb[iy, ix] <= sz + eps)


# ------------------------------------------------------------------ surface
_TOP = None


def surface_y(x, z):
    """highest standable surface at (x,z), or None."""
    global _TOP
    best = None
    for P in _TOP:
        a, b, c = P
        v0 = b[[0, 2]] - a[[0, 2]]
        v1 = c[[0, 2]] - a[[0, 2]]
        den = v0[0] * v1[1] - v1[0] * v0[1]
        if abs(den) < 1e-12:
            continue
        d = np.array([x, z]) - a[[0, 2]]
        u = (d[0] * v1[1] - v1[0] * d[1]) / den
        w = (v0[0] * d[1] - d[0] * v0[1]) / den
        if u >= -0.02 and w >= -0.02 and u + w <= 1.02:
            y = a[1] + u * (b[1] - a[1]) + w * (c[1] - a[1])
            if best is None or y > best:
                best = y
    return best


# ------------------------------------------------------------------ path
# Player 的原始出生点：Unity (-8, 0.5, -7) -> GLB (8, 0.5, -7)（只做 x 取反）
ROUTE = [(8.00, -7.00), (8.00, -4.45), (4.70, -4.45), (1.70, -4.00),
         (1.00, -4.00), (1.00, -0.40), (1.00, 3.00), (-3.95, 3.00)]
ROTOR_DEG = 90.0
GATE_SEG = 2        # (4.70,-4.45)->(1.70,-4.00) 这一段跨过旋转台


def rot_rotor(V, deg):
    """rotate about the rotator pivot, same convention as matRotate Z in simple3D.
    原版机关是「上下翻转」：绕世界 Z 轴转，竖直的右柱倒下来变成水平桥。"""
    a = np.radians(deg)
    c, s = np.cos(a), np.sin(a)
    R = np.array([[c, -s, 0], [s, c, 0], [0, 0, 1]])
    piv = np.array([1.0, 0.0, -4.0])
    return (V - piv) @ R.T + piv
VIEW_NAMES = ["front-left", "front", "front-right", "right",
              "back-right", "back", "back-left", "left"]


def view_base(direction):
    d = np.array(direction, float)[:2]          # (dx, dz)
    n = np.linalg.norm(d)
    if n < 1e-9:
        return 0
    d /= n
    best, bestdot = 0, -9.0
    for k in range(VIEWS):
        a = math.radians(45.0 * k)
        # 台架里 bucket k 是把网格绕 +Y 转 45k。艾达的正面朝 -x（关卡坐标系，
        # bake_ida.py 通过 MX x 镜像补偿），所以 bucket k 的朝向 =
        # Ry(45k)·(-1,0,0) = (-cos, sin)。
        f = np.array([-math.cos(a), math.sin(a)])   # atlas facing at yaw k, (x,z)
        dt = float(f @ d)
        if dt > bestdot:
            best, bestdot = k, dt
    return best


def build_path():
    global _TOP
    V = []; F = []; off = 0
    for nm in ("level.obj", "pool.obj", "rotor.obj", "handle.obj"):
        a, b = load_obj(nm)
        if nm in ("rotor.obj", "handle.obj"):
            a = rot_rotor(a, ROTOR_DEG)
        V.append(a); F.append(b + off); off += len(a)
    V = np.vstack(V); F = np.vstack(F)
    zb = raster(V, F)

    LV, LF = load_obj("level.obj")
    N = np.cross(LV[LF[:, 1]] - LV[LF[:, 0]], LV[LF[:, 2]] - LV[LF[:, 0]])
    N /= np.maximum(np.linalg.norm(N, axis=1), 1e-9)[:, None]
    RV, RF = load_obj("rotor.obj")
    RV = rot_rotor(RV, ROTOR_DEG)
    RN = np.cross(RV[RF[:, 1]] - RV[RF[:, 0]], RV[RF[:, 2]] - RV[RF[:, 0]])
    RN /= np.maximum(np.linalg.norm(RN, axis=1), 1e-9)[:, None]
    _TOP = [LV[t] for t in LF[N[:, 1] > 0.7]] + [RV[t] for t in RF[RN[:, 1] > 0.7]]
    if os.path.exists(os.path.join(BUILD, "plate.obj")):
        PV, PF = load_obj("plate.obj")
        PN = np.cross(PV[PF[:, 1]] - PV[PF[:, 0]], PV[PF[:, 2]] - PV[PF[:, 0]])
        PN /= np.maximum(np.linalg.norm(PN, axis=1), 1e-9)[:, None]
        _TOP += [PV[t] for t in PF[PN[:, 1] > 0.7]]

    pts = np.array(ROUTE, float)
    seg_len = np.linalg.norm(np.diff(pts, axis=0), axis=1)
    total = float(seg_len.sum())
    n = int(round(total / STEP))
    print("route %.2f units -> %d samples" % (total, n))

    # ---- 2D samples + height snap
    xs, zs, ys, dirs, gates, segs = [], [], [], [], [], []
    for i in range(n):
        s = i * STEP
        acc = 0.0
        for k in range(len(seg_len)):
            if s <= acc + seg_len[k] or k == len(seg_len) - 1:
                t = min(max((s - acc) / seg_len[k], 0.0), 1.0)
                p = pts[k] + t * (pts[k + 1] - pts[k])
                dv = pts[k + 1] - pts[k]
                break
            acc += seg_len[k]
        xs.append(float(p[0])); zs.append(float(p[1])); dirs.append(dv)
        gates.append(1 if k == GATE_SEG else 0)   # 跨旋转台的那一段
        segs.append(k)                           # 原版 characterVel=3，stairSpeed=1
        ys.append(surface_y(p[0], p[1]))

    # fill any gap, then smooth
    for i, y in enumerate(ys):
        if y is None:
            ys[i] = ys[i - 1] if i else 0.5
    raw = np.array(ys, float)
    k = SMOOTH // 2
    sm = np.array([raw[max(0, i - k):i + k + 1].mean() for i in range(len(raw))])
    sm = np.maximum(sm, raw - SINK)

    out = []
    hidden = []
    for i in range(n):
        p = np.array([xs[i], sm[i], zs[i]])
        vb = view_base(dirs[i])
        ok = visible(zb, p + np.array([0, 0.02, 0])) and \
             visible(zb, p + np.array([0, 0.80, 0]))
        if not ok:
            hidden.append(i)
        out.append({"p": [round(float(v), 4) for v in p],
                    "vf": int(vb), "vb": int((vb + 4) % VIEWS),
                    "g": int(gates[i]), "seg": int(segs[i]),
                    "surf": round(float(raw[i]), 3),
                    "vis": bool(ok)})
    print("samples", len(out), "hidden", len(hidden))
    if hidden:
        print("  hidden steps:", hidden[:40])

    # dwell + turn at both ends: repeating the end sample keeps her position
    # frozen for H frames while the view bucket flips halfway through, so she
    # stops and pivots instead of snapping 180 degrees in a single frame.
    H = 10
    up0, dn0 = out[0]["vf"], (out[0]["vf"] + 4) % VIEWS
    upN, dnN = out[-1]["vf"], (out[-1]["vf"] + 4) % VIEWS
    head = [dict(out[0], p=list(out[0]["p"]), vf=up0,
                 vb=(dn0 if k >= H // 2 else up0)) for k in range(H)]
    tail = [dict(out[-1], p=list(out[-1]["p"]), vb=dnN,
                 vf=(upN if k < H // 2 else dnN)) for k in range(H)]
    out = head + out + tail
    print("with dwell: %d samples (%d + %d + %d)" % (len(out), H, len(out) - 2 * H, H))

    # ---- 横向自由度 ------------------------------------------------------
    #  原版可以走在整块刷子面上（不是只有一条中心线）。给每个采样点算一个
    #  垂直于路线的单位向量 + 可走的半宽，运行时用「采样点 + 横向偏移」定位。
    def surf_ok(x, z, y, tol=0.28):
        yy = surface_y(x, z)
        return yy is not None and abs(yy - y) <= tol

    _n = len(out)
    for _i in range(_n):
        _j = _i
        while True:                     # 首尾的驻留帧没有方向，借用最近的有效方向
            _p0 = out[max(0, _j - 1)]["p"]
            _p1 = out[min(_n - 1, _j + 1)]["p"]
            _dx, _dz = _p1[0] - _p0[0], _p1[2] - _p0[2]
            if math.hypot(_dx, _dz) > 1e-6:
                break
            if _j <= 0 or _j >= _n - 1:
                _dx = _dz = 0.0
                break
            _j += 1
        _L = math.hypot(_dx, _dz)
        if _L < 1e-6:
            out[_i]["ptx"], out[_i]["ptz"], out[_i]["tmax"] = 0.0, 0.0, 0.0
            continue
        _nx, _nz = -_dz / _L, _dx / _L
        _px, _py, _pz = out[_i]["p"]
        _t = 0.0
        while _t < 1.2:
            _nt = _t + 0.02
            if not surf_ok(_px + _nx * _nt, _pz + _nz * _nt, _py) or \
               not surf_ok(_px - _nx * _nt, _pz - _nz * _nt, _py):
                break
            _t = _nt
        out[_i]["ptx"] = round(_nx, 5)
        out[_i]["ptz"] = round(_nz, 5)
        out[_i]["tmax"] = round(_t, 3)
    print("lateral half-width: min %.2f max %.2f"
          % (min(o["tmax"] for o in out), max(o["tmax"] for o in out)))

    # ---- 屏幕 -> 可走面 拾取表 -------------------------------------------
    #  把 level/plate/rotor 的朝上三角面投影到舞台像素，反解每个像素对应的
    #  世界点，再折算成 (最近路线采样点, 横向偏移)。
    #  注意：build_path 里 H 被「驻留帧数 H = 10」占用，这里必须取模块级的 mvgeo 值。
    SPW, SPH = mvgeo.W, mvgeo.H
    SGRID = 3
    sgw, sgh = SPW // SGRID, SPH // SGRID

    def proj_s(p):
        v = R @ ((np.array(p, float) - CENTER) * SCALE)
        return ((v[0] / (SPW / SPH) + 1) * 0.5 * SPW,
                (1 - v[1]) * 0.5 * SPH, v[2])

    wtri = []
    for nm, rz in (("level.obj", 0.0), ("plate.obj", 0.0), ("rotor.obj", ROTOR_DEG)):
        if not os.path.exists(os.path.join(BUILD, nm)):
            continue
        V, F = load_obj(nm)
        if rz:
            V = rot_rotor(V, rz)
        Nn = np.cross(V[F[:, 1]] - V[F[:, 0]], V[F[:, 2]] - V[F[:, 0]])
        Ln = np.linalg.norm(Nn, axis=1)
        Ln[Ln < 1e-9] = 1.0
        Nn = Nn / Ln[:, None]
        for k, tri in enumerate(F):
            # 原版点的是「刷子的碰撞体」，不只是顶面：台阶的立面、侧面都算。
            # 只排除朝下的面（底面），否则会从底部穿透点到。
            if Nn[k, 1] > -0.5 and V[tri[0]][1] > -1.0:
                wtri.append((V[tri[0]], V[tri[1]], V[tri[2]]))

    wpos = np.full((SPH, SPW, 3), np.nan)
    wdep = np.full((SPH, SPW), -1e9)
    for a, b, c in wtri:
        X = np.array([proj_s(a)[0], proj_s(b)[0], proj_s(c)[0]])
        Y = np.array([proj_s(a)[1], proj_s(b)[1], proj_s(c)[1]])
        Z = np.array([proj_s(a)[2], proj_s(b)[2], proj_s(c)[2]])
        den = (Y[1] - Y[2]) * (X[0] - X[2]) + (X[2] - X[1]) * (Y[0] - Y[2])
        if abs(den) < 1e-9:
            continue
        mnx = max(0, int(X.min())); mxx = min(SPW - 1, int(X.max()) + 1)
        mny = max(0, int(Y.min())); mxy = min(SPH - 1, int(Y.max()) + 1)
        if mnx > mxx or mny > mxy:
            continue
        yy, xx = np.mgrid[mny:mxy + 1, mnx:mxx + 1]
        px_, py_ = xx + 0.5, yy + 0.5
        w0 = ((Y[1] - Y[2]) * (px_ - X[2]) + (X[2] - X[1]) * (py_ - Y[2])) / den
        w1 = ((Y[2] - Y[0]) * (px_ - X[2]) + (X[0] - X[2]) * (py_ - Y[2])) / den
        w2 = 1 - w0 - w1
        m = (w0 >= -0.001) & (w1 >= -0.001) & (w2 >= -0.001)
        if not m.any():
            continue
        zz = w0 * Z[0] + w1 * Z[1] + w2 * Z[2]
        sub = wdep[mny:mxy + 1, mnx:mxx + 1]
        m &= zz > sub
        if not m.any():
            continue
        sub[m] = zz[m]
        P = (w0[..., None] * a + w1[..., None] * b + w2[..., None] * c)
        dst = wpos[mny:mxy + 1, mnx:mxx + 1]
        dst[m] = P[m]

    # 采样点表
    SP = np.array([o["p"] for o in out], float)
    SPXZ = SP[:, [0, 2]]
    PTX = np.array([o.get("ptx", 0.0) for o in out], float)
    PTZ = np.array([o.get("ptz", 0.0) for o in out], float)
    TMAX = np.array([o.get("tmax", 0.0) for o in out], float)

    pickI = [0] * (sgw * sgh)
    pickT = [0.0] * (sgw * sgh)
    #  只认「真的踩在那块刷子面上」的点击。
    #  以前只按 (x,z) 找最近采样点，于是墙体、拱顶横梁、立柱只要俯视位置压在
    #  路线附近就都能点 —— 艾达会走到墙根上，看起来像「随便哪都能走」。
    #  原版点的是刷子的碰撞面：点到的那一点必须和该采样点在同一高度（±0.45）。
    YTOL = 0.45
    stat = dict(ok=0, far=0, d2=0, t=0)
    for gy in range(sgh):
        pyy = int((gy + 0.5) * SGRID)
        #  表按舞台坐标存（Scratch 的 y 向上）：像素行 gy 对应舞台行 sgh-1-gy
        srow = sgh - 1 - gy
        for gx in range(sgw):
            pxx = int((gx + 0.5) * SGRID)
            q = wpos[pyy, pxx]
            if not np.isfinite(q[0]):
                continue
            d2 = ((SPXZ - q[[0, 2]]) ** 2).sum(1)
            # 首尾有驻留帧（位置相同），同距离时取最大的下标：
            # 点在终点平台上时要走到最后一个采样点，才会播收尾的转身。
            i0 = int(np.flatnonzero(d2 <= d2.min() + 1e-6)[-1])
            if d2[i0] > 1.8 ** 2:
                stat['far'] += 1
                continue
            if abs(q[1] - SP[i0, 1]) > YTOL:
                stat['d2'] += 1
                continue
            t = float((q[0] - SPXZ[i0, 0]) * PTX[i0] + (q[2] - SPXZ[i0, 1]) * PTZ[i0])
            if abs(t) > TMAX[i0] + 0.06:
                stat['t'] += 1
                continue
            pickI[srow * sgw + gx] = i0 + 1
            pickT[srow * sgw + gx] = round(t, 3)
            stat['ok'] += 1
    print("pick cells: %d 个可点（离路线太远丢 %d / 高度不在刷子面丢 %d / 横向超出丢 %d）"
          % (stat['ok'], stat['far'], stat['d2'], stat['t']))

    json.dump({"step": STEP, "walkFrames": NWALK, "views": VIEWS,
               "points": out,
               "pick": {"grid": SGRID, "gw": sgw, "gh": sgh,
                        "i": pickI, "t": pickT}},
              open(os.path.join(BUILD, "ida_path.json"), "w"), indent=0)
    print("wrote ida_path.json")

    # ---- 可点面叠加图：每种颜色 = 一个路线段，一眼能看出「只有这一条路能走」
    _pal = [(255, 80, 80), (255, 190, 60), (190, 255, 70), (80, 255, 160),
            (80, 220, 255), (140, 160, 255), (230, 120, 255), (255, 255, 255)]
    _ov = np.zeros((sgh, sgw, 3), np.uint8)
    for _r in range(sgh):
        for _gx in range(sgw):
            _v = pickI[_r * sgw + _gx]
            if _v:
                _ov[_r, _gx] = _pal[out[_v - 1]["seg"] % len(_pal)]
    _base = Image.open(os.path.join(BUILD, "preview.png")).convert("RGB") \
        .resize((sgw, sgh), Image.LANCZOS)
    _mix = np.asarray(_base).astype(np.int32)
    _mm = (_ov.sum(2) > 0)
    _mix[_mm] = (_mix[_mm] * 0.25 + _ov[_mm] * 0.75).astype(np.int32)
    Image.fromarray(np.clip(_mix, 0, 255).astype(np.uint8)) \
        .resize((sgw * SGRID, sgh * SGRID), Image.NEAREST) \
        .save(os.path.join(BUILD, "pick_overlay.png"))
    print("wrote pick_overlay.png")

    # ---- overlay
    img = Image.open(os.path.join(BUILD, "preview.png")).convert("RGB")
    d = ImageDraw.Draw(img)
    prev = None
    for i, o in enumerate(out):
        sx, sy, _ = project(o["p"])
        d.ellipse([sx - 1.5, sy - 1.5, sx + 1.5, sy + 1.5],
                  fill=(110, 255, 130) if o["vis"] else (255, 60, 60))
        if prev:
            d.line([prev[0], prev[1], sx, sy], fill=(60, 150, 255))
        prev = (sx, sy)
        if i % 40 == 0:
            d.text((sx + 4, sy - 12), "v%d" % o["vf"], fill=(255, 230, 120))
    for i, p in enumerate(ROUTE):
        sx, sy, _ = project((p[0], 0.5, p[1]))
        d.rectangle([sx - 3, sy - 3, sx + 3, sy + 3], outline=(255, 255, 0))
    img.save(os.path.join(BUILD, "path_overlay.png"))
    print("wrote path_overlay.png")
    print("view buckets:", sorted({(o["vf"], VIEW_NAMES[o["vf"]]) for o in out}))


if __name__ == "__main__":
    build_path()
