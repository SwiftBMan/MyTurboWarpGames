"""用几何折边（crease）对齐原版截图。

外轮廓太稀疏（楼梯与背景对比太弱时还会丢），改成用网格里「法线突变」的所有折边：
投射到原版图上，最大化落点处的图像梯度。折边就是原版里看得见的所有棱线，
框体、台阶、轮盘都在内，约束比外轮廓强得多。
"""
import json, struct, math
import numpy as np
from PIL import Image

from mvpaths import GLB, SHOTS
import shade_from_ref as SFR


def load_glb(path):
    data = open(path, 'rb').read()
    _, _, length = struct.unpack_from('<III', data, 0)
    off, js, bn = 12, None, None
    while off < length:
        clen, ctype = struct.unpack_from('<II', data, off)
        chunk = data[off + 8:off + 8 + clen]
        if ctype == 0x4E4F534A:
            js = json.loads(chunk.decode('utf-8'))
        elif ctype == 0x004E4942:
            bn = chunk
        off += 8 + clen
    return js, bn


G, BIN = load_glb(str(GLB))
ACC, BV = G['accessors'], G['bufferViews']
CT = {5120: ('b', 1), 5121: ('B', 1), 5122: ('h', 2), 5123: ('H', 2), 5125: ('I', 4), 5126: ('f', 4)}
NC = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}


def read_accessor(i):
    a = ACC[i]; bv = BV[a['bufferView']]
    fmt, sz = CT[a['componentType']]; n = NC[a['type']]
    stride = bv.get('byteStride') or sz * n
    base = bv.get('byteOffset', 0) + a.get('byteOffset', 0)
    return np.array([struct.unpack_from('<' + fmt * n, BIN, base + k * stride)
                     for k in range(a['count'])], dtype=np.float64)


def qmat(q):
    x, y, z, w = q
    return np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
                     [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
                     [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])


def local_mat(n):
    if 'matrix' in n:
        m = n['matrix']
        return np.array([[m[0], m[4], m[8], m[12]], [m[1], m[5], m[9], m[13]],
                         [m[2], m[6], m[10], m[14]], [0, 0, 0, 1]], dtype=np.float64)
    t = n.get('translation', [0, 0, 0]); r = n.get('rotation', [0, 0, 0, 1]); s = n.get('scale', [1, 1, 1])
    M = np.eye(4)
    M[:3, :3] = qmat(r) * np.array(s)[None, :]
    M[:3, 3] = t
    return M


PARENT = {}
for i, n in enumerate(G['nodes']):
    for c in n.get('children', []):
        PARENT[c] = i


def path(i):
    p = []
    while i is not None:
        p.append(G['nodes'][i].get('name', '#%d' % i))
        i = PARENT.get(i)
    return '/'.join(reversed(p))


def group_of(p):
    if p.startswith('Floor/Rotator/Handle/'):
        return 'handle'
    if p.startswith('Floor/Rotator/') and 'Handle' not in p:
        return 'rotor'
    if p == 'Floor/_Vis/_Combined_VisChild_Prelude_Mat':
        return 'level'
    return None


items = []


def walk(idx, P):
    n = G['nodes'][idx]
    W = P @ local_mat(n)
    if 'mesh' in n:
        g = group_of(path(idx))
        if g:
            items.append((g, n['mesh'], W))
    for c in n.get('children', []):
        walk(c, W)


for r in G['scenes'][G.get('scene', 0)]['nodes']:
    walk(r, np.eye(4))

tris = []
for g, mi, W in items:
    for prim in G['meshes'][mi]['primitives']:
        pos = read_accessor(prim['attributes']['POSITION'])
        idx = read_accessor(prim['indices']).reshape(-1).astype(np.int64)
        for t in range(0, len(idx), 3):
            tris.append(np.array([(W @ np.array([*pos[ii], 1.0]))[:3]
                                  for ii in (idx[t], idx[t + 1], idx[t + 2])]))
print('tris', len(tris))

# 折边：共享边的两个三角形法线夹角 > 18°
def key(p):
    return tuple(np.round(p, 4))

emap = {}
norms = []
for ti, tri in enumerate(tris):
    n = np.cross(tri[1] - tri[0], tri[2] - tri[0])
    L = np.linalg.norm(n)
    norms.append(n / L if L > 1e-12 else np.array([0.0, 1.0, 0.0]))
    for a, b in ((0, 1), (1, 2), (2, 0)):
        ka, kb = key(tri[a]), key(tri[b])
        emap.setdefault((ka, kb) if ka <= kb else (kb, ka), []).append(ti)

COS = math.cos(math.radians(18))
segs = []
for e, lst in emap.items():
    if len(lst) != 2:
        continue
    if float(np.dot(norms[lst[0]], norms[lst[1]])) < COS:
        segs.append((np.array(e[0]), np.array(e[1])))
print('折边', len(segs))

# 每条折边采样若干点（世界坐标）
samples = []
for a, b in segs:
    for t in (0.15, 0.38, 0.5, 0.62, 0.85):
        samples.append(a + (b - a) * t)
samples = np.array(samples)
print('采样点', len(samples))

ref = np.asarray(Image.open(SFR.REF_PNG).convert("RGB")).astype(np.float64)
L = ref[..., 0] * 0.299 + ref[..., 1] * 0.587 + ref[..., 2] * 0.114
RH, RW = L.shape
gy, gx = np.gradient(L)
grad = np.hypot(gx, gy)
grad[int(RH * 0.70):, :int(RW * 0.55)] = 0.0     # 排除提示文字

# 沿用 shade_from_ref 的舞台投影，再按候选相似变换落到原版像素。
# align.json 直接存「舞台像素 -> 原版像素」的 缩放+平移：理想值是
# s = 267/W（原版整幅恰好铺满舞台）、tx = ty = 0。
px = np.empty(len(samples)); py = np.empty(len(samples))
for i, p in enumerate(samples):
    px[i], py[i], _ = SFR.stage(p)
S_IDEAL = RW / float(SFR.W)


def score(s, tx, ty):
    X = s * px + tx
    Y = s * py + ty
    xi = np.round(X).astype(int); yi = np.round(Y).astype(int)
    ok = (xi >= 0) & (xi < RW) & (yi >= 0) & (yi < RH)
    if ok.sum() < 100:
        return -1
    return float(grad[yi[ok], xi[ok]].mean())


S0, TX0, TY0 = S_IDEAL, 0.0, 0.0
best = (score(S0, TX0, TY0), (S0, TX0, TY0))
print('理想 %s  score=%.2f' % (best[1], best[0]))
for s in np.arange(S0 * 0.96, S0 * 1.04, S0 * 0.004):
    for dx in np.arange(-8, 8.1, 1.0):
        for dy in np.arange(-8, 8.1, 1.0):
            v = score(s, TX0 + dx, TY0 + dy)
            if v > best[0]:
                best = (v, (float(s), float(TX0 + dx), float(TY0 + dy)))
print('粗对齐', best)
S1, TX1, TY1 = best[1]
for s in np.arange(S1 * 0.99, S1 * 1.005, 0.0005):
    for dx in np.arange(-1.5, 1.55, 0.25):
        for dy in np.arange(-1.5, 1.55, 0.25):
            v = score(s, TX1 + dx, TY1 + dy)
            if v > best[0]:
                best = (v, (float(s), float(TX1 + dx), float(TY1 + dy)))
print('精对齐', best)
s, tx, ty = best[1]
print('相对理想: s %+.2f%%, tx %+.2f px, ty %+.2f px'
      % (100 * (s / S_IDEAL - 1), tx, ty))
json.dump({"s": s, "tx": tx, "ty": ty, "edgeScore": best[0]},
          open(SHOTS / "align.json", "w"), indent=1)

ov = ref.copy().astype(np.uint8)
X = s * px + tx
Y = s * py + ty
xi = np.round(X).astype(int); yi = np.round(Y).astype(int)
ok = (xi >= 0) & (xi < RW) & (yi >= 0) & (yi < RH)
ov[yi[ok], xi[ok]] = (255, 40, 40)
Image.fromarray(ov).resize((RW * 2, RH * 2), Image.NEAREST).save(str(SHOTS / "align_edges.png"))
print('saved align_edges.png  score=%.2f' % best[0])
