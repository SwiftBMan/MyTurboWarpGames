# -*- coding: utf-8 -*-
"""章节导出的离屏预览：不启 TurboWarp，按 Simple3D 的语义直接光栅化。

用途：export_chapter.py 的产物（OBJ + 图集 + manifest）在接进 sb3 之前先肉眼验一遍
几何是否成景、贴图是否对上、取景是否离谱。着色只有「顶点色 × 贴图」加 z-buffer，
与 Simple3D 的片元一致；混合模式只做近似（半透明按 alpha 混合、不写深度）。

用法：
  .venv\\Scripts\\python.exe tools\\preview_chapter.py "Intro Export"
  .venv\\Scripts\\python.exe tools\\preview_chapter.py --all
输出：build/shots/chapter_<slug>.png
"""
import json
import sys
from pathlib import Path

import numpy as np
from PIL import Image

import mvpaths
import mvgeo

CH = mvpaths.BUILD / "chapters"
SHOTS = mvpaths.SHOTS
SHOTS.mkdir(parents=True, exist_ok=True)
SCALE_DOWN = 2                       # 预览按舞台 1/2 分辨率出图，够看结构
W = mvgeo.W // SCALE_DOWN
H = mvgeo.H // SCALE_DOWN


def slug(name):
    import re
    return re.sub(r"[^0-9A-Za-z_]+", "_", name).strip("_") or "obj"


def load_obj(path):
    pos, col, uv, faces = [], [], [], []
    for ln in path.read_text(encoding="utf-8").splitlines():
        if ln.startswith("v "):
            f = [float(x) for x in ln.split()[1:]]
            pos.append(f[:3])
            col.append(f[3:6] if len(f) >= 6 else [1, 1, 1])
        elif ln.startswith("vt "):
            uv.append([float(x) for x in ln.split()[1:3]])
        elif ln.startswith("f "):
            f = []
            for tok in ln.split()[1:]:
                a = tok.split("/")
                f.append((int(a[0]) - 1, int(a[1]) - 1 if len(a) > 1 and a[1] else int(a[0]) - 1))
            faces.append(f)
    return (np.asarray(pos, dtype=np.float64), np.asarray(col, dtype=np.float64),
            np.asarray(uv, dtype=np.float64) if uv else np.zeros((len(pos), 2)),
            np.asarray(faces, dtype=np.int64))


def render(manifest, backdrops=False):
    cam = manifest["camera"]
    af = cam.get("autoframe") or {}
    V = np.asarray(cam["view"], dtype=np.float64)
    scale = af.get("scale", cam["scale"])
    center = np.asarray(af.get("center", cam["center_glb"]), dtype=np.float64)

    img = np.full((H, W, 3), 0.09)
    zbuf = np.full((H, W), 1e9)          # 视深 = VIEW 第三行点乘，越小越近
    root = CH / slug(manifest["scene"])

    mats = {k: v for k, v in manifest["materials"].items()
            if backdrops or not v.get("backdrop")}
    for mname, m in sorted(mats.items(),
                           key=lambda kv: (0 if kv[1].get("backdrop") else
                                           1 if kv[1]["blend"] == "opaque" else 2)):
        obj = root / m["obj"]
        if not obj.exists():
            continue
        pos, col, uv, faces = load_obj(obj)
        if not len(pos):
            continue
        teximg = (Image.open(root / m["texture"]).convert("RGBA")
                  if m.get("texture") else None)
        tex = (np.asarray(teximg, dtype=np.float64) / 255.0) if teximg else None
        q = (V @ (pos - center).T).T * scale
        px = (q[:, 0] / mvgeo.ASPECT + 1.0) * 0.5 * W
        py = (1.0 - q[:, 1]) * 0.5 * H
        alpha_test = m["blend"] != "opaque"
        for face in faces:
            (i0, t0), (i1, t1), (i2, t2) = face
            x = np.array([px[i0], px[i1], px[i2]])
            y = np.array([py[i0], py[i1], py[i2]])
            z = np.array([q[i0, 2], q[i1, 2], q[i2, 2]])
            x0, x1 = int(max(x.min(), 0)), int(min(x.max(), W - 1))
            y0, y1 = int(max(y.min(), 0)), int(min(y.max(), H - 1))
            if x1 < x0 or y1 < y0:
                continue
            den = (y[1] - y[2]) * (x[0] - x[2]) + (x[2] - x[1]) * (y[0] - y[2])
            if abs(den) < 1e-9:
                continue
            ys, xs = np.mgrid[y0:y1 + 1, x0:x1 + 1]
            xs = xs + 0.5
            ys = ys + 0.5
            w0 = ((y[1] - y[2]) * (xs - x[2]) + (x[2] - x[1]) * (ys - y[2])) / den
            w1 = ((y[2] - y[0]) * (xs - x[2]) + (x[0] - x[2]) * (ys - y[2])) / den
            w2 = 1.0 - w0 - w1
            inside = (w0 >= -1e-6) & (w1 >= -1e-6) & (w2 >= -1e-6)
            if not inside.any():
                continue
            dz = w0 * z[0] + w1 * z[1] + w2 * z[2]
            sub = zbuf[y0:y1 + 1, x0:x1 + 1]
            if m.get("backdrop"):
                #  背景层最先画、不参与深度：大平面（远山/白底）的近角本来就
                #  会压过关卡，原版靠渲染队列把它们放在最底层。
                upd = inside
            elif alpha_test:
                #  半透明只做混合、不写深度；但仍要过深度测试，否则背景层会把
                #  已经画好的关卡盖掉。
                upd = inside & (dz <= sub + 1e-6)
            else:
                upd = inside & (dz < sub)
            if not upd.any():
                continue
            u = w0 * uv[t0, 0] + w1 * uv[t1, 0] + w2 * uv[t2, 0]
            v = w0 * uv[t0, 1] + w1 * uv[t1, 1] + w2 * uv[t2, 1]
            c = (w0[..., None] * col[i0] + w1[..., None] * col[i1] + w2[..., None] * col[i2])
            if tex is not None:
                th, tw = tex.shape[:2]
                xi = np.clip((u % 1.0 * tw).astype(int), 0, tw - 1)
                yi = np.clip(((1.0 - v) % 1.0 * th).astype(int), 0, th - 1)
                t = tex[yi, xi]
                c = c * t[..., :3]
                a = t[..., 3]
            else:
                a = np.ones_like(u)
            dst = img[y0:y1 + 1, x0:x1 + 1]
            if alpha_test:
                m3 = upd[..., None]
                dst[...] = np.where(m3, c * a[..., None] + dst * (1 - a[..., None]), dst)
            else:
                dst[upd] = c[upd]
                sub[upd] = dz[upd]
    return np.clip(img, 0.0, 1.0)


def main():
    names = [a for a in sys.argv[1:] if not a.startswith("--")]
    files = sorted(CH.glob("*/manifest.json"))
    if "--all" not in sys.argv and names:
        files = [CH / slug(n) / "manifest.json" for n in names]
    for f in files:
        if not f.exists():
            print("missing", f)
            continue
        man = json.loads(f.read_text(encoding="utf-8"))
        if not man.get("camera"):
            print("%-22s no camera" % man["scene"])
            continue
        img = render(man, backdrops="--backdrop" in sys.argv)
        out = SHOTS / ("chapter_%s.png" % slug(man["scene"]))
        Image.fromarray((img * 255).astype(np.uint8)).save(out)
        print("%-22s -> %s" % (man["scene"], out.name))


if __name__ == "__main__":
    main()
