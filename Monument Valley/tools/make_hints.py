"""渲染两段中文操作提示（原版中文 UI 的措辞，两行左对齐）。

舞台改成 480x805 竖屏后，原版截图与舞台是 1:1 的（align.json：s≈0.558=267/480）。
ref/prelude_orig.png 里实测两行墨迹框：x 43.7~105.8、y 330~347（左边缘/底边），
按 k = 480/267 = 1.7978 换算到舞台像素，再折成 Scratch 坐标。
"""
import json, os
from PIL import Image, ImageDraw, ImageFont

from mvpaths import BUILD

SS = 4                                  # 图像素 / 舞台像素（costume 以 1/4 尺寸绘制）
FONT = r"C:\Windows\Fonts\msyhbd.ttc"
COLOR = (214, 223, 229, 255)
INK_H = 13.2                            # 汉字墨迹高（舞台像素，对应原版大写字母 7.5px）
LINE_TOP = 17.4                         # 两行墨迹顶端间距（舞台像素，原版实测 9.5px）
LEFT = -161.4                           # 提示块锚点（Scratch 坐标，左下角）
BOTTOM = -221.3

HINTS = {
    "hint_move": ["点击路径", "以移动艾达"],
    "hint_rotate": ["按住拖动旋转"],
}


def _fit_font(wanted_ink):
    """找字号使「移」字的墨迹高度最接近目标像素高度。"""
    best = (None, 1e9)
    for size in range(8, 120):
        f = ImageFont.truetype(FONT, size)
        img = Image.new("L", (size * 2, size * 3), 0)
        ImageDraw.Draw(img).text((2, 2), "移", font=f, fill=255)
        b = img.getbbox()
        h = 0 if not b else b[3] - b[1]
        if abs(h - wanted_ink) < best[1]:
            best = (f, abs(h - wanted_ink))
    return best[0]


def render_lines(lines):
    font = _fit_font(INK_H * SS)
    probe = ImageDraw.Draw(Image.new("L", (4, 4)))
    rendered = []
    for ln in lines:
        # 逐字摆放，字距取 0（中文 UI 不需要额外字距）
        boxes = [probe.textbbox((0, 0), ch, font=font) for ch in ln]
        W = sum(b[2] - b[0] for b in boxes) + 8
        H = INK_H * SS * 2 + 8
        img = Image.new("L", (int(W), int(H)), 0)
        d = ImageDraw.Draw(img)
        x = 4
        for ch, b in zip(ln, boxes):
            d.text((x - b[0], 4 - b[1]), ch, font=font, fill=255)
            x += b[2] - b[0]
        rendered.append(img.crop(img.getbbox()))
    W = max(im.width for im in rendered)
    H = rendered[0].height + int(round(LINE_TOP * SS)) * (len(rendered) - 1)
    img = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    for k, im in enumerate(rendered):
        layer = Image.new("RGBA", im.size, COLOR)
        layer.putalpha(im)
        img.alpha_composite(layer, (0, int(round(k * LINE_TOP * SS))))
    return img


def main():
    layout = {}
    for name, lines in HINTS.items():
        img = render_lines(lines)
        out = os.path.join(str(BUILD), name + ".png")
        img.save(out)
        w, h = img.width / SS, img.height / SS
        layout[name] = {"w": round(w, 3), "h": round(h, 3)}
        if len(lines) > 1:
            layout[name]["pos"] = [round(LEFT + w / 2, 2), round(BOTTOM + h / 2, 2)]
        print(name, img.size, "stage", layout[name])
    with open(os.path.join(str(BUILD), "hint_layout.json"), "w") as f:
        json.dump({"ss": SS, "inkH": INK_H, "lineTop": LINE_TOP, "sizes": layout}, f, indent=1)


if __name__ == "__main__":
    main()
