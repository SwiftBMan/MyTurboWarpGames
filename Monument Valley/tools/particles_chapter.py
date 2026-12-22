# -*- coding: utf-8 -*-
"""把 Intro 场景的 Petals 粒子系统译成 Simple3D 能画的广告牌圆点。

原版数据（Intro Export.unity，ParticleSystem 'Petals' + ParticleSystemRenderer）：
  发射盒 boxX/boxY/boxZ = 1 / 15 / 7（世界单位）
  startSpeed 0.5~2.0、startSize 0.3、startLifetime 10 s、rateOverTime 1.5 /s
  材质 RoundMote_Mat（Custom/VertexColor + RoundMote.png）
  => 稳态同屏 count = rate * lifetime = 15 个

Simple3D 没有粒子，这里把它拆成：
  * mote.obj —— 一个 0.3 世界单位、始终正对相机的方块（相机是固定正交，
    所以「正对相机」等于四角落在相机基向量 V 的前两行上）；
  * particles.json —— 15 个粒子的确定参数（spawn、速度矢量 k、相位），
    运行时按 pos = spawn + k * age、age = mod(timer + phase, lifetime) 求位置，
    不需要任何状态列表。

用法：.venv\\Scripts\\python.exe tools\\particles_chapter.py
输出：build/prelude/chapters/Intro_Export/{mote.obj, mote.png, particles.json}
"""
import io
import json
import random
import re

import numpy as np
from PIL import Image

import export_chapter as E
import mvgeo
import mvpaths

SCENE = "Intro Export"
DEST = mvpaths.BUILD / "chapters" / "Intro_Export"
PS_NAME = "Petals"
SEED = 20261215


def curve(body, key, default=0.0):
    """minMaxState 0 = 常数 scalar；3 = 两常数（minScalar..maxCurve.scalar）。"""
    m = re.search(key + r":\s*\n\s*serializedVersion: \d+\s*\n\s*minMaxState: (\d+)\s*\n"
                  r"\s*scalar: ([-\d.eE+]+)\s*\n\s*minScalar: ([-\d.eE+]+)", body)
    if not m:
        return default, default
    state, scal, mn = int(m.group(1)), float(m.group(2)), float(m.group(3))
    if state == 3:
        mx = re.search(key + r":\s*\n(?:.*\n){0,40}?maxCurve:\s*\n(?:.*\n){0,6}?"
                       r"\s*scalar: ([-\d.eE+]+)", body)
        return mn, float(mx.group(1)) if mx else scal
    return scal, scal


def main():
    docs, gos, tfs = E.parse_scene(E.SCENES[SCENE])
    tf_of_go = {t["go"]: f for f, t in tfs.items()}
    ps = None
    for fid, (cls, body) in docs.items():
        if cls != 198:
            continue
        go = int(re.search(r"m_GameObject: \{fileID: (\d+)\}", body).group(1))
        if gos.get(go, {}).get("name") == PS_NAME:
            ps = (go, body)
    if ps is None:
        raise SystemExit("找不到粒子系统 " + PS_NAME)
    go, body = ps
    W = E.world(tfs, tf_of_go[go])
    pos = (W[:3, 3] * np.array([-1.0, 1.0, 1.0]))          # 关卡空间（x 取反）
    axes = W[:3, :3].copy()
    #  Unity -> 关卡空间是 p' = S·p（S = diag(-1,1,1)），所以局部轴矩阵
    #  必须左乘 S：翻世界矩阵的第 0 行；误翻第 0 列会把局部 +Z 的方向弄反。
    axes[0, :] *= -1.0
    box = re.search(r"boxX: ([\d.]+)\s*\n\s*boxY: ([\d.]+)\s*\n\s*boxZ: ([\d.]+)", body)
    bx, by, bz = [float(x) for x in box.groups()]
    smin, smax = curve(body, "startSpeed", 0.0)
    size, _ = curve(body, "startSize", 0.3)
    life, _ = curve(body, "startLifetime", 10.0)
    rate, _ = curve(body, "rateOverTime", 1.0)
    count = max(1, int(round(rate * life)))
    fwd = axes[:, 2] / max(np.linalg.norm(axes[:, 2]), 1e-9)   # Unity 前向 = 局部 +Z

    rnd = random.Random(SEED)
    slots = []
    for i in range(count):
        ox, oy, oz = rnd.uniform(-0.5, 0.5) * bx, rnd.uniform(-0.5, 0.5) * by, \
            rnd.uniform(-0.5, 0.5) * bz
        p = pos + axes @ np.array([ox, oy, oz])
        sp = rnd.uniform(smin, smax)
        slots.append({"spawn": [round(float(v), 4) for v in p],
                      "k": [round(float(v * sp), 4) for v in fwd],
                      "phase": round(rnd.uniform(0, life), 3)})

    # 广告牌方块：四角沿相机基向量（V 的前两行）
    V = np.asarray(mvgeo.VIEW, float)
    u, w = V[0], V[1]
    h = size / 2.0
    corners = [(-1, -1), (1, -1), (1, 1), (-1, 1)]
    lines = ["# mote %.3f" % size, "o mote"]
    for su, sw in corners:
        p = u * su * h + w * sw * h
        #  Simple3D 的 OBJ 顶点必须带顶点色（与关卡网格同格式：v x y z r g b）
        lines.append("v %.6f %.6f %.6f 1 1 1" % tuple(p))
    for su, sw in corners:
        lines.append("vt %.1f %.1f" % ((1 + su) / 2, (1 + sw) / 2))
    for f in ((1, 2, 3), (1, 3, 4)):
        lines.append("f %d/%d %d/%d %d/%d" % (f[0], f[0], f[1], f[1], f[2], f[2]))
    lines.append("")
    (DEST / "mote.obj").write_text("\n".join(lines), encoding="utf-8")

    tex = E.ASSET_ROOT / "Texture2D" / "RoundMote.png"
    if tex.exists():
        #  原 PNG 的有效圆点只有右下 17x17，四周还有 alpha 8~40 的低值残留。
        #  粒子在舞台上只有 16~18 像素宽，这些残留会被放大成整块方形的淡色。
        #  这里只做三件事：裁外接矩形、缩到 24x24、把 alpha<48 的残留清零
        #  （圆外四角因此完全透明）。图案、颜色和世界尺寸都来自原版，不新增内容。
        src = Image.open(tex).convert("RGBA")
        alpha = np.asarray(src)[:, :, 3]
        ys, xs = np.where(alpha > 0)
        crop = src.crop((int(xs.min()), int(ys.min()),
                         int(xs.max()) + 1, int(ys.max()) + 1))
        content = crop.resize((24, 24), Image.Resampling.LANCZOS)
        arr = np.asarray(content).astype(np.float32)
        a = arr[:, :, 3]
        a[a < 48] = 0.0                       # 清掉圆外的低 alpha 残留
        arr[:, :, 3] = a
        #  透明处 RGB 一并清零：Simple3D 的 alpha 混合会带进 RGB，白色底会泛白框
        arr[:, :, :3] *= (a > 0)[:, :, None]
        Image.fromarray(np.uint8(np.clip(arr + 0.5, 0, 255)), "RGBA").save(DEST / "mote.png")
    data = {
        "note": "Petals 粒子（原版 ParticleSystem）-> 广告牌圆点。count=rate*lifetime，"
                "pos = spawn + k*age，age = mod(timer + phase, lifetime)。"
                "方向取发射器局部 +Z（Unity 形态模块约定），发射盒按世界轴采样。"
                "RoundMote 有效区裁切后居中留白并做 5 像素边缘渐隐，避免方框。",
        "mesh": "mote", "texture": "mote", "size": size, "life": life,
        "emitter": [round(float(v), 3) for v in pos],
        "box": [bx, by, bz], "speed": [smin, smax], "rate": rate,
        "count": count, "slots": slots,
    }
    (DEST / "particles.json").write_text(
        json.dumps(data, ensure_ascii=False, indent=1), encoding="utf-8")
    print("emitter", data["emitter"], "box", [bx, by, bz], "speed", [smin, smax],
          "size", size, "life", life, "count", count)
    print("wrote mote.obj / mote.png / particles.json")


if __name__ == "__main__":
    main()
