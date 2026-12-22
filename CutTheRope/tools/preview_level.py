# -*- coding: utf-8 -*-
"""用 atlas_frames.json + 关卡 JSON 做 2D 静态预览（复刻 BaseElement/Image 绘制规则）。

用法：python tools/preview_level.py [p00/1_1.json] [输出 PNG]
仅实现第一章静态元素（背景/candy/grab/target/star/tutorialText），用于验证坐标与图集帧。
"""
import json
import math
import os
import sys
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ATLAS = json.load(open(os.path.join(ROOT, "reverse", "atlas_frames.json"), encoding="utf-8"))
ENTRIES = {e["id"]: e for e in ATLAS["entries"]}
S = 2  # 超采样倍数


def load_res(res_id):
    e = ENTRIES[res_id]
    im = Image.open(os.path.join(ROOT, e["asset"])).convert("RGBA")
    return e, im


def draw_clipped(canvas, res_id, frame_idx, cx, cy, scale=1.0, rot=0.0, blend="over"):
    """按原版 Image::drawQuad 规则：preCut 逻辑画布以 (cx,cy) 为锚点中心，
    帧图绘制在 (逻辑左上 + (ox,oy))，宽高取 quad w/h，整体缩放 scale、绕逻辑中心旋转 rot 度（屏幕顺时针为正）。
    blend="add" 对应原版 blendingMode=2（SRC_ALPHA, ONE）叠加发光。"""
    e, atlas = load_res(res_id)
    if frame_idx >= len(e["frames"]):
        frame_idx = 0
    f = e["frames"][frame_idx]
    pw, ph = e["preCutWidth"], e["preCutHeight"]
    # 逻辑画布局部坐标（以逻辑画布中心为原点），再缩放
    lx = (-pw / 2 + f["ox"]) * scale * S
    ly = (-ph / 2 + f["oy"]) * scale * S
    w = max(1, int(round(f["w"] * scale * S)))
    h = max(1, int(round(f["h"] * scale * S)))
    sprite = atlas.crop((f["x"], f["y"], f["x"] + f["w"], f["y"] + f["h"])).resize((w, h), Image.LANCZOS)
    if rot:
        sprite = sprite.rotate(-rot, expand=True, resample=Image.BICUBIC)
        # 旋转后 expand 导致中心偏移，按局部中心重新定位
        px = cx * S + lx + f["w"] * scale * S / 2
        py = cy * S + ly + f["h"] * scale * S / 2  # lx/ly 已含 S
        pos = (int(round(px - sprite.width / 2)), int(round(py - sprite.height / 2)))
    else:
        pos = (int(round(cx * S + lx)), int(round(cy * S + ly)))
    if blend == "add":
        from PIL import ImageChops
        box = (pos[0], pos[1], pos[0] + sprite.width, pos[1] + sprite.height)
        base = canvas.crop(box).convert("RGB")
        add = ImageChops.add(base, sprite.convert("RGB"), scale=1.0, offset=0)
        canvas.paste(add.convert("RGBA"), box)
    else:
        canvas.alpha_composite(sprite, pos)


def draw_rope(canvas, p1, p2, width=3.5, color=(48, 31, 19, 255)):
    d = ImageDraw.Draw(canvas)
    d.line([(p1[0] * S, p1[1] * S), (p2[0] * S, p2[1] * S)], fill=color, width=max(1, int(round(width * S))))


def wrap_text(text, font, max_w):
    words = text.split()
    lines, cur = [], ""
    for w in words:
        test = (cur + " " + w).strip()
        if font.getlength(test) <= max_w or not cur:
            cur = test
        else:
            lines.append(cur)
            cur = w
    if cur:
        lines.append(cur)
    return lines


def render(level_json, out_png):
    lv = json.load(open(level_json, encoding="utf-8"))
    canvas = Image.new("RGBA", (320 * S, 480 * S), (0, 0, 0, 255))

    # 背景：bgr_01 preCut 320x682、frame0 为 (0,0,320,480)；按左上锚点摆放，逻辑画布左上对齐屏幕 (0,0)
    draw_clipped(canvas, 0x10F, 0, 160, 341, 1.0, 0.0)

    objs = lv.get("objects", [])
    candy = next((o for o in objs if o["type"] == "candy"), None)
    # 绳索在糖果之后绘制
    for o in objs:
        t, a = o["type"], o["attrs"]
        x, y = float(a.get("x", 0)), float(a.get("y", 0))
        if t == "target":
            draw_clipped(canvas, 0xD9, 0, x, y, 1.0)
        elif t == "star":
            draw_clipped(canvas, 0xD7, 0, x, y, 1.0, blend="add")
        elif t == "candy":
            draw_clipped(canvas, 0xDB, 0, x, y, 0.71)
        elif t == "grab":
            if candy:
                draw_rope(canvas, (x, y), (float(candy["attrs"]["x"]), float(candy["attrs"]["y"])))
            draw_clipped(canvas, 0xD4, 0, x, y, 1.0)
        elif t == "tutorialText":
            dr = ImageDraw.Draw(canvas)
            font = ImageFont.truetype(os.path.join(ROOT, "assets", "fonts", "GoodDog.TTF"), int(15 * S))
            lines = wrap_text(a.get("text", ""), font, float(a.get("width", 130)) * S)
            for i, ln in enumerate(lines):
                dr.text((x * S, (y + i * 19) * S), ln, font=font, fill=(255, 255, 255, 255), stroke_width=int(1.2 * S), stroke_fill=(60, 40, 20, 255))
        # tutorial01/04/10 手势图暂略

    out = canvas.resize((320, 480), Image.LANCZOS)
    os.makedirs(os.path.dirname(out_png), exist_ok=True)
    out.save(out_png)
    print("saved", out_png, out.size)


if __name__ == "__main__":
    rel = sys.argv[1] if len(sys.argv) > 1 else "p00/1_1.json"
    lvl = os.path.join(ROOT, "assets", "levels", "json", rel)
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join(ROOT, "build", "preview", os.path.basename(rel).replace(".json", ".png"))
    render(lvl, out)
