"""Probe: 用 shade_from_ref 逐面采样原版颜色，输出预览图核对。

分组规则与 export_obj.py 保持一致（level / plate / rotor / handle / pool）。
"""
import json, struct, math, os
import numpy as np

from mvpaths import GLB, SHOTS, BUILD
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
    out = []
    for k in range(a['count']):
        v = struct.unpack_from('<' + fmt * n, BIN, base + k * stride)
        out.append(v)
    return np.array(out, dtype=np.float64)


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
    if p == 'Floor/_Vis/_Combined_VisChild_PreludeLightPool_Mat':
        return 'pool'
    return None


groups = {'level': [], 'plate': [], 'rotor': [], 'handle': [], 'pool': [], 'bg': []}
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

for g, mi, W in items:
    for prim in G['meshes'][mi]['primitives']:
        pos = read_accessor(prim['attributes']['POSITION'])
        idx = read_accessor(prim['indices']).reshape(-1).astype(np.int64)
        for t in range(0, len(idx), 3):
            tri = []
            for ii in (idx[t], idx[t + 1], idx[t + 2]):
                tri.append((W @ np.array([*pos[ii], 1.0]))[:3])
            groups[g].append(tuple(tri))

# 终点平台：level 里朝上且 y>3 的面
lv = groups['level']


def _up(tri):
    a, b, c = [np.array(v) for v in tri]
    n = np.cross(b - a, c - a)
    L = np.linalg.norm(n)
    return L > 1e-12 and n[1] / L > 0.9


plate = [f for f in lv if _up(f) and all(v[1] > 3.0 for v in f)]
if plate:
    pset = set(map(id, plate))
    groups['level'] = [f for f in lv if id(f) not in pset]
    groups['plate'] = plate

if __name__ == "__main__":
    print({k: len(v) for k, v in groups.items()})

    colors, known = SFR.bake(groups)
    SFR.preview(groups, colors, str(SHOTS / 'bake_preview.png'))

    for g in ('level', 'plate', 'rotor', 'handle', 'pool'):
        cs = np.array(colors[g])
        if len(cs) == 0:
            continue
        kn = sum(1 for x in known[g] if x)
        print('%-7s tris=%-4d 已知=%-4d 中位色 #%02x%02x%02x  范围 %.2f~%.2f' % (
            g, len(cs), kn, *(cs.mean(0) * 255).round().astype(int), cs.min(), cs.max()))
