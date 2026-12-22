"""Bake Ida (Monument Valley Prelude) into a billboard sprite sheet for Simple3D.

Skeleton + skin + animation come straight out of the Unity assets:
  - bone hierarchy / rest local transforms : Prelude Export.unity
  - mesh, bindposes, skin weights           : Mesh/Ida.asset
  - walk / idle pose curves                 : AnimationClip/Walk_2.anim, Idle_6.anim
The clip keyframes are absolute local rotations, so they are sampled onto the
rig and rasterised with the game's iso camera; nothing is hand-animated here.
"""
import os, sys, json, math
import numpy as np
import ida_lib as L
from PIL import Image

from mvpaths import BUILD
OUT = str(BUILD)

# camera, identical to preview.py / build_prelude.py
CAM_PITCH, CAM_YAW = 35.264, 225.0

# material colours (Ida_White / Ida_Black .mat _Colour)
MAT_COL = [(1.000, 0.996, 0.988), (0.290, 0.220, 0.176)]
LIGHT = (0.191, 0.902, 0.386)
SHADE_MIN = 0.85

# frame box in world units (x right, y up), anchored at the feet (0,0,0)
FRAME_H = 1.55
FRAME_W = 1.30
SS = 3                      # supersample factor
FRAME_PX_H = 96             # final px height of one frame
#  一帧要覆盖 1.55 世界单位，在 480x805 舞台上她整个立牌约 72 画布像素高；
#  64 像素出图意味着画布上是 1.26 倍放大 —— 头/裙摆会被插值糊成一团。
#  96 像素刚好让采样接近 1:1，艾达的轮廓和帽子才和原版一样清楚。
FRAME_PX_W = int(round(FRAME_PX_H * FRAME_W / FRAME_H))

HIP_AXIS, KNEE_AXIS, ARM_AXIS = "X", "X", "X"
HIP_SIGN, KNEE_SIGN, ARM_SIGN = 1.0, 1.0, 1.0


# ------------------------------------------------------------------ rig
class Rig:
    def __init__(self):
        gos, trs = L.parse_scene(L.SCENE)
        r = L.parse_renderer(L.find_ida_renderer(
            L.SCENE, "b25e331eb9c1d6046ada2e06b90dbcad"))
        m = L.parse_mesh(L.MESH)
        self.gos, self.trs = gos, trs
        self.ids = r["bones"]
        self.n = len(self.ids)
        self.names = [L.node_path(trs, gos, b).split("/")[-1] for b in self.ids]
        self.idx = {nm: i for i, nm in enumerate(self.names)}
        self.bind = m["bindposelist"]
        cache = {}
        self.rest_local = []
        for b in self.ids:
            f = trs[b].get("father", 0)
            Pw = L.world_matrix(trs, f, cache) if f in trs else np.eye(4)
            Wb = L.world_matrix(trs, b, cache)
            self.rest_local.append(np.linalg.inv(Pw) @ Wb)
        self.parent = [-1] * self.n
        for i, b in enumerate(self.ids):
            f = trs[b].get("father", 0)
            while f in trs and f != 0:
                g = trs[f].get("go")
                # skip non-bone transforms: climb until we hit a bone
                if f in self.ids:
                    self.parent[i] = self.ids.index(f)
                    break
                f = trs[f].get("father", 0)
        # mesh
        chans = L.decode_streams(m)
        self.pos = None
        for st, off, fmt, dim, a in chans:
            if st == 0 and off == 0:
                self.pos = a.astype(np.float64)
            if st == 0 and off == 12:
                self.nrm = a.astype(np.float64)
        ib = np.frombuffer(bytes.fromhex(m["index_hex"]), dtype=np.uint16)
        self.tris = ib.reshape(-1, 3).astype(np.int64)
        self.tri_mat = np.zeros(len(self.tris), dtype=np.int64)
        for si, sm in enumerate(m["submeshes"]):
            i0 = sm["firstByte"] // 2
            i1 = i0 + sm["indexCount"]
            self.tri_mat[i0 // 3: (i1 + 2) // 3] = si
        w = np.zeros((m["vcount"], 4))
        bi = np.zeros((m["vcount"], 4), dtype=np.int64)
        for k, s in enumerate(m["skin"]):
            for j in range(4):
                w[k, j] = s.get("weight%d" % j, 0.0)
                bi[k, j] = int(s.get("boneIndex%d" % j, 0))
        w[np.abs(w) < 1e-6] = 0
        w /= np.maximum(w.sum(1, keepdims=True), 1e-9)
        self.w, self.bi = w, bi
        # canonical orientation: rest skin matrices = identity, so bake the
        # scene's armature->world conversion (a pure axis permutation) once
        cache = {}
        W0 = L.world_matrix(trs, self.ids[0], cache)
        self.C = W0 @ self.bind[0]
        self.C[0, 3] = self.C[1, 3] = self.C[2, 3] = 0.0   # keep only orientation
        #  关卡几何走的是 AssetRipper 的 GLB，那套坐标是 x = -x_unity
        #  （证据：场景里 Floor/Rotator 在 x=-1，level.obj 里同一件在 x=+1；
        #   Player 在 x=-8，路径起点在 x=+8）。骨骼却直接来自场景 YAML，于是
        #   两边差一次水平镜像。不补这一步，艾达在世界里的朝向恒与场景相反。
        #  镜像 det=-1 会翻面，所以三角形绕序同步反过来，平面着色才不会反。
        self.MX = np.array([[-1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]])
        self.tris = self.tris[:, ::-1].copy()
        self.footz = float(self.pos[:, 2].min())
        names = self.names
        print("rig: %d bones, %d verts, %d tris" % (self.n, len(self.pos), len(self.tris)))
        print("bones:", " ".join(names))

    def world_mats(self, rot=None, pos=None):
        """rot/pos: boneName -> absolute local rotation / local position.

        Both use the same convention as the scene's own m_LocalRotation /
        m_LocalPosition, so a sampled clip pose *replaces* the rest value
        instead of stacking on top of it.
        """
        Ws = [None] * self.n
        order = sorted(range(self.n), key=lambda i: self._depth(i))
        for i in order:
            nm = self.names[i]
            M = self.rest_local[i]
            if rot and nm in rot:
                M = M.copy()
                M[:3, :3] = rot[nm][:3, :3]
            if pos and nm in pos:
                M = M.copy()
                M[:3, 3] = pos[nm]
            p = self.parent[i]
            Ws[i] = (Ws[p] @ M) if p >= 0 else M
        return Ws

    def _depth(self, i):
        d = 0
        while self.parent[i] >= 0:
            i = self.parent[i]
            d += 1
        return d

    def skin(self, rot=None, pos=None):
        Ws = self.world_mats(rot, pos)
        M = np.stack([Ws[i] @ self.bind[i] for i in range(self.n)])   # n,4,4
        # blend: p' = sum w_i * M[bi] * p
        p = self.pos
        out = np.zeros_like(p)
        for j in range(4):
            Mj = M[self.bi[:, j]]                                  # v,4,4
            pj = np.einsum("vij,vj->vi", Mj[:, :3, :3], p) + Mj[:, :3, 3]
            out += self.w[:, j:j + 1] * pj
        # canonical (armature -> world) conversion, including the x mirror that
        # the level's GLB export applied (see Rig.__init__)
        A = self.MX @ self.C[:3, :3]
        out = out @ A.T

        # shadow: the whole rig sits on the level, no per-vertex light mask
        return out


def _rot_xyz(ax, ay, az):
    rx, ry, rz = math.radians(ax), math.radians(ay), math.radians(az)
    cx, sx = math.cos(rx), math.sin(rx)
    cy, sy = math.cos(ry), math.sin(ry)
    cz, sz = math.cos(rz), math.sin(rz)
    Rx = np.array([[1, 0, 0], [0, cx, -sx], [0, sx, cx]])
    Ry = np.array([[cy, 0, sy], [0, 1, 0], [-sy, 0, cy]])
    Rz = np.array([[cz, -sz, 0], [sz, cz, 0], [0, 0, 1]])
    M = np.eye(4)
    M[:3, :3] = Rz @ Ry @ Rx
    return M


def view_rot():
    p, y = math.radians(CAM_PITCH), math.radians(CAM_YAW)
    Rx = np.array([[1, 0, 0], [0, math.cos(p), -math.sin(p)], [0, math.sin(p), math.cos(p)]])
    Ry = np.array([[math.cos(y), 0, math.sin(y)], [0, 1, 0], [-math.sin(y), 0, math.cos(y)]])
    return Rx @ Ry


# ------------------------------------------------------------------ render
def render(rig, verts, R, W=FRAME_PX_W * SS, H=FRAME_PX_H * SS):
    """returns RGBA float array (H,W,4) in 0..1, plus depth for compositing"""
    cam = verts @ R.T
    x0, x1 = -FRAME_W * 0.5, FRAME_W * 0.5
    y0, y1 = -0.02, FRAME_H - 0.02
    sx = (cam[:, 0] - x0) / (x1 - x0) * W
    sy = (y1 - cam[:, 1]) / (y1 - y0) * H
    sz = cam[:, 2]
    img = np.zeros((H, W, 4), dtype=np.float64)
    zb = np.full((H, W), 1e9)
    # world-space face normals via camera-space normal (=view-rotated normal)
    for tri, t in zip(rig.tris, rig.tri_mat):
        i0, i1, i2 = tri
        X = np.array([sx[i0], sx[i1], sx[i2]])
        Y = np.array([sy[i0], sy[i1], sy[i2]])
        den = (Y[1] - Y[2]) * (X[0] - X[2]) + (X[2] - X[1]) * (Y[0] - Y[2])
        if abs(den) < 1e-9:
            continue
        mnx = max(0, int(np.floor(X.min()))); mxx = min(W - 1, int(np.ceil(X.max())) + 1)
        mny = max(0, int(np.floor(Y.min()))); mxy = min(H - 1, int(np.ceil(Y.max())) + 1)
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
        m &= z < sub
        if not m.any():
            continue
        # flat shading from the world normal
        a, b, c = verts[i0], verts[i1], verts[i2]
        nrm = np.cross(b - a, c - a)
        ln = np.linalg.norm(nrm)
        if ln < 1e-12:
            continue
        nrm /= ln
        nd = float(nrm @ np.array(LIGHT))
        shade = SHADE_MIN + (1.0 - SHADE_MIN) * max(0.0, min(1.0, (nd + 1.0) * 0.5))
        col = np.array(MAT_COL[min(t, len(MAT_COL) - 1)]) * shade
        sub[m] = z[m]
        timg = img[mny:mxy + 1, mnx:mxx + 1]
        timg[m, 0] = col[0]
        timg[m, 1] = col[1]
        timg[m, 2] = col[2]
        timg[m, 3] = 1.0
    return img


def to_pil(img):
    h, w, _ = img.shape
    a = (np.clip(img, 0, 1) * 255).astype(np.uint8)
    im = Image.fromarray(a, "RGBA")
    return im.resize((FRAME_PX_W, FRAME_PX_H), Image.LANCZOS)


# ------------------------------------------------------------------ poses
def axis_angle(axis, deg):
    a = np.asarray(axis, dtype=float)
    a = a / (np.linalg.norm(a) or 1.0)
    t = math.radians(deg)
    c, s = math.cos(t), math.sin(t)
    K = np.array([[0, -a[2], a[1]], [a[2], 0, -a[0]], [-a[1], a[0], 0]])
    M = np.eye(4)
    M[:3, :3] = np.eye(3) + s * K + (1 - c) * (K @ K)
    return M


# ------------------------------------------------------------------ clips
class Clip:
    """One exported Unity legacy clip, sampled onto this rig.

    The curves hold absolute local rotations / local positions with exactly the
    same convention as the scene rest pose (every bone the clip does not move
    matches the rest pose to 0.00 degrees), so they are handed to the rig as
    replacements instead of being stacked on top of it.

    span: the part of the clip that forms one loop.  Walk_2 is a single 0.333 s
    stride cycle and uses all of it.  Idle_6 is 9.17 s of head look-around plus
    cloth sway; every track ends exactly on its start pose, so the whole clip is
    the loop (the original plays it at 1x speed, 9.17 s per cycle).
    """

    def __init__(self, rig, name, span=None):
        c = L.parse_clip(os.path.join(L.CLIPS, name))
        self.name = name
        self.dur = max(float(c["duration"]), 1e-6)
        self.span = min(self.dur, span) if span else self.dur
        self.rot, self.pos = {}, {}
        for cv in c["rot"]:
            nm = cv["path"].split("/")[-1]
            if nm in rig.idx:
                self.rot[nm] = [(t, np.array([v["x"], v["y"], v["z"], v["w"]]))
                                for t, v in cv["keys"]]
        for cv in c["pos"]:
            nm = cv["path"].split("/")[-1]
            if nm in rig.idx:
                self.pos[nm] = [(t, np.array([v["x"], v["y"], v["z"]]))
                                for t, v in cv["keys"]]
        print("clip %-12s %5.3fs  span %5.3fs  %d rot / %d pos tracks"
              % (name, self.dur, self.span, len(self.rot), len(self.pos)))

    @staticmethod
    def _at(keys, t):
        if t <= keys[0][0]:
            return keys[0][1]
        if t >= keys[-1][0]:
            return keys[-1][1]
        lo, hi = 0, len(keys) - 1
        while hi - lo > 1:
            mid = (lo + hi) // 2
            if keys[mid][0] <= t:
                lo = mid
            else:
                hi = mid
        t0, v0 = keys[lo]
        t1, v1 = keys[hi]
        a = (t - t0) / (t1 - t0) if t1 > t0 else 0.0
        if v0.shape == (4,) and float(v0 @ v1) < 0.0:
            v1 = -v1                       # shortest arc when nlerping quats
        return v0 + (v1 - v0) * a

    def pose(self, t):
        """t in seconds inside the loop span -> (abs local rot, abs local pos)"""
        t = t % self.span
        rot, pos = {}, {}
        for nm, keys in self.rot.items():
            q = self._at(keys, t)
            q = q / (np.linalg.norm(q) or 1.0)
            M = np.eye(4)
            M[:3, :3] = L.quat_to_mat(q[0], q[1], q[2], q[3])
            rot[nm] = M
        for nm, keys in self.pos.items():
            pos[nm] = self._at(keys, t)
        return rot, pos


# ------------------------------------------------------------------ output
COLS = 12
GAP = 4


def build(frames, info_path, obj_path, flat_starts=None):
    """frames: list of (tag, RGBA PIL image). flat_starts 是可选的
    {kind: start_frame_index} 映射，用于告诉 build_chapter 各段（walk/idle/
    ladder_walk/ladder_idle）在图集里的起始帧号。"""
    n = len(frames)
    rows = (n + COLS - 1) // COLS
    fw, fh = FRAME_PX_W, FRAME_PX_H
    AW = COLS * (fw + GAP) + GAP
    AH = rows * (fh + GAP) + GAP
    atlas = Image.new("RGBA", (AW, AH), (0, 0, 0, 0))
    Rv = view_rot()
    # 所有帧共同的最小不透明区域，裁掉透明边距；透明区不应参与场景深度相交。
    boxes = []
    for _, im in frames:
        alpha = np.array(im.getchannel("A"))
        yy, xx = np.where(alpha > 32)
        if len(xx):
            boxes.append((int(xx.min()), int(yy.min()), int(xx.max()) + 1, int(yy.max()) + 1))
    if boxes:
        cx0 = max(0, min(b[0] for b in boxes) - 2)
        cy0 = max(0, min(b[1] for b in boxes) - 2)
        cx1 = min(fw, max(b[2] for b in boxes) + 2)
        cy1 = min(fh, max(b[3] for b in boxes) + 2)
    else:
        cx0, cy0, cx1, cy1 = 0, 0, fw, fh
    right = Rv[0]
    up = np.array([0.0, 1.0 / math.cos(math.radians(CAM_PITCH)), 0.0])
    ylo = -0.02
    x0 = -FRAME_W * 0.5 + FRAME_W * cx0 / fw
    x1 = -FRAME_W * 0.5 + FRAME_W * cx1 / fw
    yb = ylo + FRAME_H * (1.0 - cy1 / fh)
    yt = ylo + FRAME_H * (1.0 - cy0 / fh)
    quad = [right * x0 + up * yb, right * x1 + up * yb,
            right * x1 + up * yt, right * x0 + up * yt]
    u0, u1 = (GAP + cx0) / AW, (GAP + cx1) / AW
    full_top, full_bottom = 1.0 - GAP / AH, 1.0 - (GAP + fh) / AH
    vt = full_top + (full_bottom - full_top) * cy0 / fh
    vb = full_top + (full_bottom - full_top) * cy1 / fh
    vts = [(u0, vb), (u1, vb), (u1, vt), (u0, vt)]
    lines = ["# ida billboard quad", "o ida"]
    for q in quad:
        lines.append("v %.5f %.5f %.5f 1 1 1" % (q[0], q[1], q[2]))
    for (a, b) in vts:
        lines.append("vt %.6f %.6f" % (a, b))
    lines += ["f 1/1 2/2 3/3", "f 1/1 3/3 4/4"]
    with open(obj_path, "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")

    for k, (tag, im) in enumerate(frames):
        cx, cyy = k % COLS, k // COLS
        atlas.alpha_composite(im, (GAP + cx * (fw + GAP), GAP + cyy * (fh + GAP)))
    atlas.save(os.path.join(OUT, "ida.png"), optimize=True)

    # 默认 flat_starts（只烘 Walk+Idle）
    if flat_starts is None:
        flat_starts = {"v": 0, "i": NVIEW * NWALK}
    meta = {"atlas": [AW, AH], "frame": [fw, fh], "cols": COLS, "gap": GAP,
            "world": [x1 - x0, yt - yb], "anchorUp": (yb + yt) * 0.5,
            "crop": [cx0, cy0, cx1, cy1],
            "stepU": (fw + GAP) / AW, "stepV": (fh + GAP) / AH,
            "walkFrames": NWALK, "idleFrames": NIDLE, "views": NVIEW,
            "idleStart": flat_starts.get("i", NVIEW * NWALK),
            "walkStart": flat_starts.get("v", 0),
            # 上梯（原 lv/li）
            "ladderWalkStart": flat_starts.get("lu"),
            "ladderIdleStart": flat_starts.get("lui"),
            # 下梯（新增）
            "ladderDownWalkStart": flat_starts.get("ld"),
            "ladderDownIdleStart": flat_starts.get("ldi"),
            "idleSpan": IDLE_SPAN,
            "frames": [t for t, _ in frames]}
    with open(info_path, "w") as f:
        json.dump(meta, f, indent=1)
    print("atlas %dx%d, %d frames, quad %s" % (AW, AH, n, os.path.basename(obj_path)))
    print(" stepU=%.6f stepV=%.6f" % (meta["stepU"], meta["stepV"]))
    print(" flat_starts:", flat_starts)


# ------------------------------------------------------------------ main
def main():
    mode = sys.argv[1] if len(sys.argv) > 1 else "bake"
    if mode == "quad":
        # 只重建公告板，不重新渲染帧：从现有图集读回每一帧。
        meta = json.load(open(os.path.join(OUT, "ida_frames.json")))
        atlas = Image.open(os.path.join(OUT, "ida.png")).convert("RGBA")
        fw, fh = meta["frame"]
        gap, cols = meta["gap"], meta["cols"]
        frames = []
        for k, tag in enumerate(meta["frames"]):
            x = gap + (k % cols) * (fw + gap)
            y = gap + (k // cols) * (fh + gap)
            frames.append((tag, atlas.crop((x, y, x + fw, y + fh))))
        build(frames, os.path.join(OUT, "ida_frames.json"),
              os.path.join(OUT, "ida.obj"))
        return
    rig = Rig()
    R = view_rot()
    v0 = rig.skin()
    print("rest bbox world:", np.round(v0.min(0), 3), np.round(v0.max(0), 3))

    # 要烘的 6 套 clip：平地 + 上梯 + 下梯（各 walk/idle）
    # 顺序决定图集里的帧段偏移（build() 内部 frames 数组顺序即帧号）
    clips_to_bake = [
        ("v",  Clip(rig, CLIP_WALK),          NWALK,  False),   # 平地 walk
        ("i",  Clip(rig, CLIP_IDLE, IDLE_SPAN), NIDLE, True),  # 平地 idle
        ("lu", Clip(rig, CLIP_LADDER_UP_WALK),  NWALK,  False), # 向上爬 climb
        ("lui",Clip(rig, CLIP_LADDER_UP_IDLE, IDLE_SPAN), NIDLE, True),  # 向上 idle
        ("ld", Clip(rig, CLIP_LADDER_DN_WALK),  NWALK,  False), # 向下爬 climb
        ("ldi",Clip(rig, CLIP_LADDER_DN_IDLE, IDLE_SPAN), NIDLE, True),  # 向下 idle
    ]

    # 记下每段的起始帧号（帧号 = clip_kind 起始位置，给 build_chapter 用）
    seg_starts = {}
    frames = []
    cur = 0
    for kind, clip, n, is_idle in clips_to_bake:
        seg_starts[kind] = cur
        for vi in range(NVIEW):
            ang = 45.0 * vi
            a = axis_angle((0, 1, 0), ang) if ang else np.eye(4)
            for i in range(n):
                rot, pos = clip.pose(i * clip.span / n)
                v = rig.skin(rot, pos)
                dy = float(v[:, 1].min())
                v = v - np.array([0.0, dy, 0.0])
                if vi == 0 and i < 3:
                    print("  %s%d  min y %+.3f -> 0" % (kind, i, dy))
                if ang:
                    v = v @ a[:3, :3].T
                frames.append(("%s%d_%d" % (kind, vi, i),
                               to_pil(render(rig, v, R))))
            cur += 1   # 每视角一个帧块，方便 build_chapter 按段算偏移
        cur += 0       # 每段内部 NVIEW×N 帧，总段间偏移在下一段开头累加

    # build() 里 frames 是扁平数组，每段长 = NVIEW * NPER 帧
    # seg_starts 记录的是帧组号（每视角 NPER 帧算一组），需要转换为扁平帧起始
    flat_starts = {}
    cur = 0
    for kind, clip, n, _ in clips_to_bake:
        flat_starts[kind] = cur
        cur += NVIEW * n
    print("flat_starts:", flat_starts)

    build(frames, os.path.join(OUT, "ida_frames.json"),
          os.path.join(OUT, "ida.obj"),
          flat_starts=flat_starts)
    print("frames:", len(frames))


CLIP_WALK = "Walk_2.anim"                 # Ida 平地走：0.333s 循环
CLIP_IDLE = "Idle_6.anim"                 # Ida 平地待机：9.17s 环视+衣摆
CLIP_LADDER_UP_WALK = "LadderUpClimb.anim"   # Ida 向上爬走：0.333s 双手抓梯
CLIP_LADDER_UP_IDLE = "LadderUpIdle.anim"    # Ida 上梯待机：9.17s 抓梯姿态
CLIP_LADDER_DN_WALK = "LadderDownClimb.anim" # Ida 向下爬走：0.333s 转身朝下
CLIP_LADDER_DN_IDLE = "LadderDownIdle.anim"  # Ida 下梯待机：9.17s
IDLE_SPAN = 9.1666667
NWALK, NIDLE = 12, 28
NVIEW = 8

if __name__ == "__main__":
    main()
