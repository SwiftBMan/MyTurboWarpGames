# -*- coding: utf-8 -*-
"""把 Intro 旗子网格烘成多帧行波位移（离线），供 build_chapter 按帧切换绘制。

原版旗面形变在 Shader "Vert/Flag2" 里（导出的 .shader 是占位实现，拿不到公式），
只能按材质参数近似：_Magnitude=0.03、_Wavelength=0.2、_Frequency=100。

关键约束（来自画面核对）：
  * 旗根必须钉死 —— 旗面是挂在小桅杆上的，根部一动不动。所以要把每面旗的
    「根端」认出来：取旗面两端沿长轴的端点，离其它网格（桅杆/圆顶）最近的那端
    就是根，位移按 (1-根部距离) 的幂做渐隐。
  * 褶皱要有明显起伏（原版旗面波动幅度不小），因此振幅在尖端放大，并保留
    1.5～2 个完整波长。

用法：.venv\\Scripts\\python.exe tools/bake_flag_frames.py
输出：build/prelude/chapters/Intro_Export/flag_f0.obj ... flag_f23.obj
"""
import math
from pathlib import Path

import numpy as np

DEST = Path(__file__).resolve().parent.parent / "build" / "prelude" / "chapters" / "Intro_Export"
SRC = DEST / "m08_IntroFlag_Mat.obj"

FRAMES = 24
AMP = 0.075     # 尖端处振幅（世界单位）；根部渐隐到 0
WAVES = 2.5     # 旗长上的完整波数（3.0 时 144 顶点采样不足，尖端出现折角）
TAPER = 1.3     # 位移渐隐指数（越大根部越死）


def load(path):
    vs, others = [], []
    for ln in path.read_text(encoding="utf-8").splitlines():
        if ln.startswith("v "):
            vs.append([float(x) for x in ln.split()[1:4]])
        else:
            others.append(ln)
    return np.array(vs, float), others


def components(V, faces):
    """按位置焊接后，再用面共享做连通分量（网格是逐面拆分顶点的，索引不共享）。"""
    key = {}
    wid = np.zeros(len(V), int)
    for i, p in enumerate(V):
        k = tuple(np.round(p, 4))
        if k not in key:
            key[k] = len(key)
        wid[i] = key[k]
    parent = list(range(len(key)))

    def find(a):
        while parent[a] != a:
            parent[a] = parent[parent[a]]
            a = parent[a]
        return a

    for f in faces:
        ws = [wid[i] for i in f]
        for a, b in zip(ws, ws[1:]):
            ra, rb = find(a), find(b)
            if ra != rb:
                parent[ra] = rb
    groups = {}
    for i in range(len(V)):
        groups.setdefault(find(wid[i]), []).append(i)
    return [np.array(g) for g in groups.values() if len(g) > 8]


def reference_points():
    """其它网格的顶点（桅杆、圆顶都在里面），用来判断旗根朝向。"""
    pts = []
    for p in sorted(DEST.glob("m*.obj")):
        if p.name.startswith("m08_"):
            continue
        for ln in p.read_text(encoding="utf-8").splitlines():
            if ln.startswith("v "):
                pts.append([float(x) for x in ln.split()[1:4]])
    return np.array(pts, float)


def main():
    V, others = load(SRC)
    faces = []
    for ln in Path(SRC).read_text(encoding="utf-8").splitlines():
        if ln.startswith("f "):
            faces.append([int(x.split("/")[0]) - 1 for x in ln.split()[1:]])
    comps = components(V, faces)
    ref = reference_points()
    print("连通分量（旗面数）:", len(comps), [len(c) for c in comps], "| 参考点", len(ref))

    axes = []
    for idx in comps:
        P = V[idx]
        c = P.mean(0)
        _, _, w = np.linalg.svd(P - c, full_matrices=False)
        L, N = w[0], w[2]
        s = (P - c) @ L
        #  两端各取最外侧 15% 的顶点，看哪端离其它网格更近 -> 根
        lo, hi = s.min(), s.max()
        near_lo = P[s < lo + 0.15 * (hi - lo)]
        near_hi = P[s > hi - 0.15 * (hi - lo)]
        d_lo = np.linalg.norm(ref[None, :, :] - near_lo[:, None, :], axis=2).min()
        d_hi = np.linalg.norm(ref[None, :, :] - near_hi[:, None, :], axis=2).min()
        if d_hi < d_lo:
            s, L = -s, -L          # 让「指向尖端」为正
            lo, hi = s.min(), s.max()
        t = (s - s.min()) / max(s.max() - s.min(), 1e-9)
        axes.append((idx, N, t))
        print("  旗 %d 顶点 %d  根端距离 %.3f / 尖端距离 %.3f  长 %.2f"
              % (len(axes), len(idx), min(d_lo, d_hi), max(d_lo, d_hi),
                 float(np.linalg.norm(np.array([1.0]) * 0) + (s.max() - s.min()))))

    for f in range(FRAMES):
        P = V.copy()
        ph = 2 * math.pi * f / FRAMES
        for idx, N, t in axes:
            d = AMP * (t ** TAPER) * np.sin(2 * math.pi * WAVES * t - ph)
            P[idx] = P[idx] + np.outer(d, N)
        out = ["v %.6f %.6f %.6f" % tuple(p) for p in P]
        (DEST / ("flag_f%d.obj" % f)).write_text("\n".join(out + others) + "\n",
                                                 encoding="utf-8")
    print("wrote flag_f0..f%d.obj" % (FRAMES - 1))


if __name__ == "__main__":
    main()
