# -*- coding: utf-8 -*-
"""共享资源预处理：按 atlas_frames.json 把原版图集帧导出为精灵造型 PNG、
背景 PNG、教程文本 PNG，并读取 WAV / 关卡 JSON（中文层）。

按 iPhone 5 全屏尺寸：设计坐标 320x568（y 向下，原点仍为左上角），
舞台统一 480x852（x1.5）：
  舞台 X = (x - 160) * 1.5 ; 舞台 Y = (284 - y) * 1.5
"""
import io
import json
import os
import re
import struct
import wave

from PIL import Image, ImageDraw, ImageFont, ImageChops

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ATLAS = json.load(open(os.path.join(ROOT, "reverse", "atlas_frames.json"), encoding="utf-8"))
ENTRIES = {e["id"]: e for e in ATLAS["entries"]}
BY_NAME = {e["name"]: e for e in ATLAS["entries"]}

DESIGN_W, DESIGN_H = 320, 568  # iPhone 5 全屏逻辑尺寸
WORLD_OFF_Y = 44.0  # 原版 320x480 关卡世界在 568 高屏幕中垂直居中（(568-480)/2）
S = 1.5  # 设计坐标 -> 舞台坐标
STAGE_W, STAGE_H = 480, 852
GOODDOG = os.path.join(ROOT, "assets", "fonts", "GoodDog.TTF")
# 原版包内自带字体：GoodDog.TTF（标题/Logo）与 segoeprb.ttf（教程/手写体 Segoe Print Bold）
TUTORIAL_FONT = os.path.join(ROOT, "assets", "fonts", "segoeprb.ttf")
# 原版包内无中文字体文件，中文由 iOS 系统字体（iOS 6 为黑体-简 Heiti SC）回退显示；
# Windows 上用同为黑体设计的 SimHei 近似（不再使用圆润的微软雅黑粗体）。
CJK_FONT = r"C:\Windows\Fonts\simhei.ttf"
CJK_FALLBACK = r"C:\Windows\Fonts\dengb.ttf"
# macOS 侧同类黑体回退：Windows 路径都取不到时依次尝试（字体缺失会渲染成方块）
CJK_OTHER = [
    "/System/Library/Fonts/PingFang.ttc",
    "/System/Library/Fonts/Hiragino Sans GB.ttc",
    "/System/Library/Fonts/STHeiti Medium.ttc",
    "/Library/Fonts/Arial Unicode.ttf",
]


def to_stage(x, y):
    """关卡世界坐标（320x480）-> 舞台坐标；在 iPhone 5 上整体下移 44 设计像素居中。"""
    return ((x - 160.0) * S, (DESIGN_H / 2.0 - (y + WORLD_OFF_Y)) * S)


def screen_to_stage(x, y):
    """屏幕设计坐标（320x568，含顶部 HUD）-> 舞台坐标。"""
    return ((x - 160.0) * S, (DESIGN_H / 2.0 - y) * S)


_RAW_CACHE = {}


def _unpremul(img):
    """原版贴图是预乘 alpha（RGB 已乘过 alpha）：还原为直通 alpha，
    Canvas2D/PIL 的普通 source-over 混合才等价于原版 GL_ONE/GL_ONE_MINUS_SRC_ALPHA。"""
    import numpy as np
    a = np.asarray(img.convert("RGBA")).copy()
    al = a[..., 3].astype(np.float32)
    rgb = a[..., :3].astype(np.float32)
    k = np.where(al > 0, 255.0 / np.maximum(al, 1.0), 0.0)
    a[..., :3] = np.clip(np.rint(rgb * k[..., None]), 0, 255).astype(np.uint8)
    return Image.fromarray(a, "RGBA")


def _raw_engine_png(path):
    """按原版 ResourceMgr::loadTextureImage 解码 7 字节头的 .raw 贴图。
    format0 为 RGBA8888；format2 为 RGBA4444 小端；两者均为预乘 alpha。"""
    b = open(path, "rb").read()
    w, h = struct.unpack_from("<HH", b, 2)
    fmt = b[6]
    if fmt == 0:
        return _unpremul(Image.frombytes("RGBA", (w, h), b[7:7 + w * h * 4]))
    if fmt == 2:
        import numpy as np
        u = np.frombuffer(b[7:7 + w * h * 2], dtype="<u2").reshape(h, w).astype(np.uint32)
        r = ((u >> 12) & 15) * 17
        g = ((u >> 8) & 15) * 17
        bl = ((u >> 4) & 15) * 17
        a = (u & 15) * 17
        return _unpremul(Image.fromarray(np.dstack([r, g, bl, a]).astype(np.uint8), "RGBA"))
    raise ValueError("unsupported raw format %d: %s" % (fmt, path))


def _cgbi_png(path):
    """iOS 优化 PNG（CgBI）：IDAT 为裸 deflate、BGRA 预乘 alpha。"""
    import numpy as np, zlib
    b = open(path, "rb").read()
    pos, idat = 8, b""
    w = h = ct = None
    while pos + 8 <= len(b):
        ln = struct.unpack(">I", b[pos:pos + 4])[0]
        typ, data = b[pos + 4:pos + 8], b[pos + 8:pos + 8 + ln]
        pos += 12 + ln
        if typ == b"IHDR":
            w, h, bd, ct, _, _, _ = struct.unpack(">IIBBBBB", data)
        elif typ == b"IDAT":
            idat += data
    if w is None or ct != 6:
        raise ValueError("unsupported CgBI png: %s" % path)
    raw = zlib.decompress(idat, -15)
    bpp, stride = 4, w * 4
    out = bytearray(h * stride)
    prev = bytearray(stride)
    p = 0
    for y in range(h):
        f = raw[p]; p += 1
        line = bytearray(raw[p:p + stride]); p += stride
        if f == 1:
            for i in range(bpp, stride):
                line[i] = (line[i] + line[i - bpp]) & 255
        elif f == 2:
            for i in range(stride):
                line[i] = (line[i] + prev[i]) & 255
        elif f == 3:
            for i in range(stride):
                a = line[i - bpp] if i >= bpp else 0
                line[i] = (line[i] + ((a + prev[i]) >> 1)) & 255
        elif f == 4:
            for i in range(stride):
                a = line[i - bpp] if i >= bpp else 0
                bb = prev[i]
                c = prev[i - bpp] if i >= bpp else 0
                pp = a + bb - c
                pa, pb, pc = abs(pp - a), abs(pp - bb), abs(pp - c)
                pr = a if (pa <= pb and pa <= pc) else (bb if pb <= pc else c)
                line[i] = (line[i] + pr) & 255
        out[y * stride:(y + 1) * stride] = line
        prev = line
    a = np.frombuffer(out, np.uint8).reshape(h, w, 4)[..., [2, 1, 0, 3]].copy()
    return _unpremul(Image.fromarray(a, "RGBA"))


def _atlas_image(entry):
    key = entry.get("asset")
    img = _RAW_CACHE.get(key)
    if img is not None:
        return img
    name = str(entry.get("name", ""))
    raw = os.path.join(ROOT, "iOS", "extracted", name)
    # 旧 raw_png 对 format0 按 +8/BGRA 解码会把颜色解错；format0/2 直接走原版 +7
    # 原始字节并按预乘 alpha 还原。iOS CgBI PNG 也走专用解码（PIL 不支持）。
    if entry.get("fileFormat") == 4 and entry.get("format") in (0, 2) \
            and name.endswith(".raw") and os.path.exists(raw):
        img = _raw_engine_png(raw)
    else:
        path = os.path.join(ROOT, entry["asset"])
        hdr = open(path, "rb").read(16)
        if b"CgBI" in hdr:
            img = _cgbi_png(path)
        else:
            img = Image.open(path).convert("RGBA")
            # 原版黑底 JPEG 图集（星星 obj_star_idle 等）带独立 *_alpha.png 蒙版：
            # 原版按该蒙版作为 alpha 通道，以预乘 alpha（GL_ONE/ONE_MINUS_SRC_ALPHA）绘制。
            if entry.get("fileFormat") == 3:
                # 原版蒙版与 JPEG 图集同目录：xxx_alpha.png
                mp = os.path.splitext(path)[0] + "_alpha.png"
                if os.path.exists(mp):
                    try:
                        m = Image.open(mp).convert("L")
                    except Exception:
                        m = _cgbi_png(mp).convert("L")
                    if m.size != img.size:
                        m = m.resize(img.size, Image.LANCZOS)
                    img.putalpha(m)
                    # 原版对黑底 JPEG 用 GL_ONE/ONE_MINUS_SRC_ALPHA：RGB 直接叠加、
                    # 目标按 (1-alpha) 衰减；转成直通 RGBA (RGB/alpha, alpha) 后普通
                    # source-over 即可等价（低 alpha 处截断误差均值 <0.03/255）。
                    img = _unpremul(img)
    _RAW_CACHE[key] = img
    return img


def frame_canvas(res_id, frame_idx=0, k=2, additive=False, crop=None):
    """导出整张 precut 逻辑画布（preCutW*k x preCutH*k），帧按 (ox,oy) 放入；
    这样造型旋转中心=画布中心=逻辑中心，与实体的 x,y 语义一致。
    crop 可裁剪画布为 (x0,y0,x1,y1)（设计像素）。"""
    e = ENTRIES[res_id]
    if frame_idx >= len(e["frames"]):
        frame_idx = 0
    f = e["frames"][frame_idx]
    atlas = _atlas_image(e)
    fr = atlas.crop((f["x"], f["y"], f["x"] + f["w"], f["y"] + f["h"]))
    pw, ph = e.get("preCutWidth"), e.get("preCutHeight")
    if not pw or not ph:
        # 原版 obj_bubble_flight(SD) 图集未记录 preCut，帧本身为 80x80 整幅
        pw = max(fr_["x"] + fr_["w"] for fr_ in e["frames"])
        ph = max(fr_["y"] + fr_["h"] for fr_ in e["frames"])
    canvas = Image.new("RGBA", (int(pw * k), int(ph * k)), (0, 0, 0, 0))
    tw, th = max(1, int(round(f["w"] * k))), max(1, int(round(f["h"] * k)))
    fr = fr.resize((tw, th), Image.LANCZOS)
    canvas.alpha_composite(fr, (int(round(f["ox"] * k)), int(round(f["oy"] * k))))
    if additive:
        r, g, b, a = canvas.split()
        m = ImageChops.lighter(ImageChops.lighter(r, g), b)
        canvas = Image.merge("RGBA", (r, g, b, m))
    if crop:
        x0, y0, x1, y1 = crop
        canvas = canvas.crop((int(x0 * k), int(y0 * k), int(x1 * k), int(y1 * k)))
    return canvas


def hook_canvas(variant=1, k=1):
    """原版固定锚点（Grab.c setRadius: radius==-1）：
    随机 obj_hook_01(0xf5)/obj_hook_02(0xf6) 高清资源；
    底 frame0（蓝色外圈+阴影）之上叠 front frame1（青蓝色内芯高光）。"""
    rid = 0xF5 if variant == 1 else 0xF6
    cv = frame_canvas(rid, 0, k)
    cv.alpha_composite(frame_canvas(rid, 1, k))
    return cv


def rope_chunk_rgb(k):
    """原版绳身按 20 设计像素分段着色：奇偶段两套由深到浅的棕色渐变（实测原版截图）。"""
    if k % 2 == 0:
        m = k // 2
        c = (77 + 35 * m, 50 + 23 * m, 31 + 14 * m)
    else:
        m = (k - 1) // 2
        c = (61 + 27 * m, 39 + 17 * m, 24 + 10 * m)
    return tuple(max(0, min(255, v)) for v in c)


def _star_layers(e, k, frame_indices):
    """按原版 JPEG RGB + *_alpha.png 蒙版取星星帧；RGB 为直通颜色、A 为蒙版。"""
    atlas = _atlas_image(e)  # 已由 _atlas_image 合并 alpha 蒙版，RGBA
    pw, ph = e["preCutWidth"] * k, e["preCutHeight"] * k
    out = []
    for fi in frame_indices:
        f = e["frames"][fi]
        fr = atlas.crop((f["x"], f["y"], f["x"] + f["w"], f["y"] + f["h"]))
        if k != 1:
            fr = fr.resize((max(1, int(round(f["w"] * k))),
                            max(1, int(round(f["h"] * k)))), Image.LANCZOS)
        cv = Image.new("RGBA", (pw, ph), (0, 0, 0, 0))
        cv.alpha_composite(fr, (int(round(f["ox"] * k)), int(round(f["oy"] * k))))
        out.append(cv)
    return out


def star_canvas(halo_frame=0, body_frame=18, k=2):
    """星星单帧：原版 obj_star_idle(0xd7) 为 JPEG RGB + obj_star_idle_alpha.png 蒙版；
    底层静态光晕帧0（halo），上层旋转星体帧（body），普通 source-over 叠加。"""
    e = ENTRIES[0xD7]
    halo, body = _star_layers(e, k, [halo_frame, body_frame])
    halo.alpha_composite(body)
    return halo


def star_anim_canvases(k=1, rid=0xF9, count=18):
    """高清星星 idle 动画帧（原版 obj_star_idle 0xF9）：每帧 = 底层光晕帧0 +
    上层旋转星体帧 1..18，使用 JPEG RGB + 原版 alpha 蒙版（普通 source-over，
    等价于原版预乘 alpha 的 GL_ONE/GL_ONE_MINUS_SRC_ALPHA 绘制）。"""
    e = ENTRIES[rid]
    layers = _star_layers(e, k, [0] + list(range(1, count + 1)))
    halo = layers[0]
    out = []
    for body in layers[1:]:
        cv = halo.copy()
        cv.alpha_composite(body)
        out.append(cv)
    return out


def png_bytes(img):
    buf = io.BytesIO()
    img.save(buf, "PNG", optimize=True)
    return buf.getvalue()


def bg_png(chapter=1, w=STAGE_W, h=STAGE_H):
    """章节背景：原版 bgr_XX 的 frame0 是 320x480 完整场景底图。
    iPhone 5 (320x568) 原版是把 frame0 纵向拉伸铺满整屏（实测与真机截图背景
    相关系数 0.9935），不使用纵向延伸帧 frame1（那是给更高屏幕的延伸，直接
    拼到 568 会把底部地板切掉）。"""
    rid = 0x142 + (chapter - 1) * 2
    e = ENTRIES.get(rid)
    if e is None:
        raise KeyError("no hd bg for chapter %d" % chapter)
    atlas = _atlas_image(e).convert("RGB")
    f = e["frames"][0]
    fr = atlas.crop((f["x"], f["y"], f["x"] + f["w"], f["y"] + f["h"]))
    return fr.resize((w, h), Image.LANCZOS)


def support_png(chapter=1):
    """原版主角站立平台 char_support_XX_hd.raw（format0 RGBA8888）。

    原版 ResourceMgr::loadTextureImage 对 format0 跳过 7 字节头，从 +7 起按
    RGBA8888 直接上传（文件尾补 1 字节对齐）；不能走 raw_png 那条按 +8/BGRA
    解码的旧路径，否则第一章的纸板平台会被错解成粉红色。
    """
    raw = os.path.join(ROOT, "iOS", "extracted", "char_support_%02d_hd.raw" % chapter)
    if os.path.exists(raw):
        b = open(raw, "rb").read()
        w, h = struct.unpack_from("<HH", b, 2)
        if b[6] == 0:
            return _unpremul(Image.frombytes("RGBA", (w, h), b[7:7 + w * h * 4]))
    path = os.path.join(ROOT, "assets", "images", "raw_png",
                        "char_support_%02d_hd.png" % chapter)
    return Image.open(path).convert("RGBA")


def atlas_frame_png(rid, frame_idx):
    """原版图集单帧裁剪（HD 原始像素；设计尺寸 = 像素 / 2）。"""
    e = ENTRIES[rid]
    if frame_idx < 0 or frame_idx >= len(e["frames"]):
        return None
    f = e["frames"][frame_idx]
    atlas = _atlas_image(e)
    return atlas.crop((f["x"], f["y"], f["x"] + f["w"], f["y"] + f["h"]))


def sign_hd_png(frame_idx, rid=0x102):
    """原版 tutorial_signs_hd(.raw) 单帧（HD 像素；设计尺寸 = 像素 / 2）。"""
    return atlas_frame_png(rid, frame_idx)


def hud_power_png(kind):
    """左上角三个道具按钮（原版 CgBI PNG 图集）：
    hint=OmNom 头像（无限提示，无数字），sp=闪电，magnet=磁铁；sp/magnet 右下角
    叠加原版 small_font_hd 的计数数字 2。返回 103x101 HD 图，几何中心=圆形按钮中心。"""
    cfg = {
        "hint": (0x106, None),
        "sp": (0x10c, "2"),
        "magnet": (0x10b, "2"),
    }
    rid, count = cfg[kind]
    e = ENTRIES[rid]
    atlas = _atlas_image(e).convert("RGBA")
    f0 = e["frames"][0]
    src = atlas.crop((f0["x"], f0["y"], f0["x"] + f0["w"], f0["y"] + f0["h"]))
    pw, ph = e["preCutWidth"], e["preCutHeight"]
    cv = Image.new("RGBA", (pw, ph), (0, 0, 0, 0))
    cv.alpha_composite(src, (max(0, f0["ox"]), max(0, f0["oy"])))
    # 圆形按钮中心（frame0 可见像素 bbox 中心）
    bb = src.split()[3].getbbox()
    if bb:
        ccx = f0["ox"] + (bb[0] + bb[2]) / 2.0
        ccy = f0["oy"] + (bb[1] + bb[3]) / 2.0
    else:
        ccx, ccy = pw / 2.0, ph / 2.0
    if count:
        # 原版 big_font_hd.raw（白字棕描边），帧 15='0'、17='2'；按钮角标缩放 0.75
        fe = ENTRIES[0x1C]
        fi = 15 + int(count)
        gf = fe["frames"][fi]
        ga = _atlas_image(fe).convert("RGBA")
        g = ga.crop((gf["x"], gf["y"], gf["x"] + gf["w"], gf["y"] + gf["h"]))
        g = g.resize((max(1, int(round(g.width * 0.75))),
                      max(1, int(round(g.height * 0.75)))), Image.LANCZOS)
        gb = g.split()[3].getbbox()
        if gb:
            gx0 = int(round(ccx + 25 - (gb[0] + gb[2]) / 2.0))
            gy0 = int(round(ccy + 20 - (gb[1] + gb[3]) / 2.0))
            cv.alpha_composite(g, (max(0, gx0), max(0, gy0)))
    # 重新居中：让 103x101 画布中心 = 圆形按钮中心
    out = Image.new("RGBA", (pw, ph), (0, 0, 0, 0))
    dx = int(round(pw / 2.0 - ccx))
    dy = int(round(ph / 2.0 - ccy))
    sx, sy = max(0, -dx), max(0, -dy)
    out.alpha_composite(cv.crop((sx, sy, cv.width, cv.height)), (max(0, dx), max(0, dy)))
    return out


def candy_png(skin=1):
    """原版糖果贴图（HD 预乘 alpha 原始像素，preCut 画布 252x268）。
    原版 GameScene 用三层叠合：frame0 底色 + frame1 花纹层(quad1) + frame2 高光层(quad2)，
    全部按 0.71 缩放。只画 frame0 会丢失红白旋涡花纹与高光。
    skin=1 经典糖果(obj_candy_01)；skin=2 粉色甜甜圈(obj_candy_02)。"""
    rid = 0xFB if skin == 1 else 0x191
    e = ENTRIES[rid]
    atlas = _atlas_image(e).convert("RGBA")
    cv = Image.new("RGBA", (int(e["preCutWidth"]), int(e["preCutHeight"])), (0, 0, 0, 0))
    layers = [0, 1, 2]
    for fi in layers:
        f = e["frames"][fi]
        fr = atlas.crop((f["x"], f["y"], f["x"] + f["w"], f["y"] + f["h"]))
        cv.alpha_composite(fr, (int(f["ox"]), int(f["oy"])))
    return cv


def hud_label_png(level_name):
    """左下角关卡标签：原版 LEVEL 字样 + '1 - 1'，白字棕描边（中文层：关卡 / 1 - 1）。"""
    parts = str(level_name).split("_")
    if len(parts) >= 2:
        sub = "%s - %s" % (parts[0], parts[1])
    else:
        sub = str(level_name)
    img, pad = render_text("关卡*" + sub, 110.0, px=2, size_design=20,
                           color=(255, 255, 255, 255), stroke=(55, 32, 16, 255))
    return img, pad


def tutorial_overlay_png(signs, w_design=DESIGN_W, h_design=DESIGN_H, k=2):
    """把关卡 tutorial01..09 图形按原版 XML 中心坐标合成整幅覆盖层（design*k 像素）。
    原版 GameObjectSpecial 对教程图形以帧 quad 中心对齐 XML x/y（不含 preCut 偏移）。"""
    img = Image.new("RGBA", (int(w_design * k), int(h_design * k)), (0, 0, 0, 0))
    for typ, a in signs:
        m = re.match(r"^tutorial(\d+)$", str(typ))
        if not m:
            continue
        num = int(m.group(1))
        if num == 10:
            continue
        fr = sign_hd_png(num - 1)
        if fr is None:
            continue
        cx = float(a["x"]) * k
        # 教程图形属于关卡世界层，随世界整体下移 44 设计像素居中
        cy = (float(a["y"]) + WORLD_OFF_Y) * k
        px = int(round(cx - fr.width / 2.0))
        py = int(round(cy - fr.height / 2.0))
        x0 = max(0, px); y0 = max(0, py)
        x1 = min(img.width, px + fr.width); y1 = min(img.height, py + fr.height)
        if x1 <= x0 or y1 <= y0:
            continue
        part = fr.crop((x0 - px, y0 - py, x1 - px, y1 - py))
        img.alpha_composite(part, (x0, y0))
    return img


def rope_line_png(anchor="center", width=12, length=150, thickness=5,
                  color=(77, 50, 31, 255)):
    """绳索直线造型（原版 FUN_00072cd8 顶点色常量 0.304/0.198/0.1237 ×255 截断
    即 (77,50,31) 原版棕色；alternateColors=0）。）
    anchor='center'：旋转中心在画布中心，向两端各延伸 length/2（用于线段克隆）；
    anchor='bottom'：旋转中心在底端中心，向上延伸 length（用于单摆整根绳）。"""
    img = Image.new("RGBA", (width, length), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    x0 = width // 2 - thickness // 2
    d.rounded_rectangle([x0, 0, x0 + thickness - 1, length - 1], radius=thickness // 2,
                        fill=color)
    return img


def _font_for(ch, px):
    if ord(ch) < 128:
        # 原版教程/正文拉丁字母使用包内 segoeprb.ttf（Segoe Print Bold）；
        # 缺失时退回包内 GoodDog.TTF。
        for path, k in ((TUTORIAL_FONT, 0.98), (GOODDOG, 1.12)):
            try:
                return ImageFont.truetype(path, int(round(px * k)))
            except Exception:
                continue
    for path in (CJK_FONT, CJK_FALLBACK) + tuple(CJK_OTHER):
        try:
            return ImageFont.truetype(path, int(round(px * 0.95)))
        except Exception:
            continue
    return ImageFont.load_default()


_TOKEN = re.compile(r"[A-Za-z0-9'\"\-]+|\s+|.", re.S)


def _tokenize(hl, size_px, max_w):
    """切行 token：中文逐字、拉丁词按整词；相邻的拉丁词组（如 'Om Nom'）若自身
    不超行宽则绑成一个不可拆 token，避免把 'Om Nom' 拆成两行。"""
    raw = _TOKEN.findall(hl)
    merged = []
    i = 0
    while i < len(raw):
        t = raw[i]
        if t.strip() and re.match(r"[A-Za-z0-9'\"\-]", t):
            grp = t
            j = i + 1
            while j + 1 < len(raw) and raw[j].strip() == "" and \
                    re.match(r"[A-Za-z0-9'\"\-]", raw[j + 1]):
                cand = grp + raw[j] + raw[j + 1]
                cw = sum(_font_for(c, size_px).getlength(c) for c in cand)
                if cw <= max_w * 0.7:
                    grp = cand
                    j += 2
                else:
                    break
            merged.append(grp)
            i = j
        else:
            merged.append(t)
            i += 1
    return merged


def render_text(text, width_design, px=2, size_design=15, color=(255, 255, 255, 255),
                stroke=(70, 45, 20, 255)):
    """渲染教程文本 PNG（原版 tutorialText：15px、白色字+棕色描边、按 width 换行，
    '*' 为强制换行）。返回 (img, pad_px)。
    拉丁字母用原版包内 segoeprb.ttf；中文用 iOS 6 黑体-简（Heiti SC）同风格的
    Windows SimHei 近似（原版包内无 CJK 字体文件，中文由系统字体回退）。"""
    size_px = size_design * px
    max_w = width_design * px
    sw = max(1, int(round(size_px * 0.10)))
    pad = sw + 2
    hard_lines = text.replace("*", "\n").split("\n")
    lines = []
    for hl in hard_lines:
        tokens = _tokenize(hl, size_px, max_w)
        cur = ""
        cur_w = 0.0
        for tok in tokens:
            if tok == "\n":
                continue
            tw = sum(_font_for(c, size_px).getlength(c) for c in tok)
            if cur and cur_w + tw > max_w:
                lines.append(cur)
                cur = ""
                cur_w = 0.0
            if tok.strip() == "" and not cur:
                continue
            cur += tok
            cur_w += tw
        if cur.strip():
            lines.append(cur.rstrip())
    if not lines:
        lines = [""]

    def measure(s):
        return sum(_font_for(c, size_px).getlength(c) for c in s)

    # 避免中文末行只剩 1-2 个字（孤字），允许略超宽度合并到上一行
    if len(lines) > 1 and len(lines[-1].strip()) <= 2:
        merged = lines[-2].rstrip() + lines[-1]
        if measure(merged) <= max_w * 1.22:
            lines = lines[:-2] + [merged]
    line_h = int(round(size_px * 1.32))
    img_w = int(max(measure(ln) for ln in lines)) + pad * 2
    img_h = line_h * len(lines) + pad * 2
    img = Image.new("RGBA", (img_w, img_h), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    y = pad
    for ln in lines:
        x = float(pad)
        for ch in ln:
            f = _font_for(ch, size_px)
            d.text((x, y), ch, font=f, fill=color, stroke_width=sw,
                   stroke_fill=stroke, anchor="la")
            x += f.getlength(ch)
        y += line_h
    return img, pad


def button_png(label, w_design=52, h_design=22, px=2, bg=(255, 246, 224, 235),
               fg=(110, 62, 24, 255), border=(150, 92, 42, 255)):
    if w_design < 2 and h_design < 2:
        return Image.new("RGBA", (2, 2), (0, 0, 0, 0))
    w, h = int(w_design * px), int(h_design * px)
    img = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle([1, 1, w - 2, h - 2], radius=h // 3, fill=bg,
                        outline=border, width=max(1, px))
    size_px = int(h_design * 0.52 * px)
    font = _font_for("重", size_px)
    tw = sum(font.getlength(c) for c in label)
    x = (w - tw) / 2.0
    y = (h - size_px * 1.05) / 2.0
    for ch in label:
        f = _font_for(ch, size_px)
        d.text((x, y), ch, font=f, fill=fg, anchor="la")
        x += f.getlength(ch)
    return img


def load_wav(rel):
    path = os.path.join(ROOT, rel)
    data = open(path, "rb").read()
    with wave.open(io.BytesIO(data), "rb") as w:
        rate = w.getframerate()
        samples = w.getnframes()
    return data, rate, samples


def load_level(chapter, name):
    cdir = chapter if isinstance(chapter, str) else "p%02d" % chapter
    p = os.path.join(ROOT, "assets", "levels", "json", cdir, name + ".json")
    lv = json.load(open(p, encoding="utf-8"))
    objs = [o for o in lv["objects"] if o["type"] != "hiddenElement"]
    zh = lv.get("layers", {}).get("Zh", [])
    texts = [o["attrs"] for o in zh if o["type"] == "tutorialText"]
    if not texts:
        texts = [o["attrs"] for o in objs if o["type"] == "tutorialText"]
    # 教程图形（虚线/箭头/手指）：与中文文本一致优先取中文层坐标
    sign_src = zh if any(o["type"].startswith("tutorial") and o["type"] != "tutorialText"
                         for o in zh) else objs
    signs = [(o["type"], o["attrs"]) for o in sign_src
             if re.match(r"^tutorial\d+$", str(o["type"]))]
    candy = next((o["attrs"] for o in objs if o["type"] == "candy"), None)
    grabs = [o["attrs"] for o in objs if o["type"] == "grab"]
    stars = [o["attrs"] for o in objs if o["type"] == "star"]
    # 1-1 保持原版 XML 的 candy (156,139) / grab.length 90（原版 Bungee 模型下
    # 绳总长 120、初始松弛，开场糖果会从该位置掉落并被绳接住）。
    # 星星坐标直接使用原版 XML（162,236 / 161,301 / 161,367），
    # 上下浮动由 Star 位置时间线在运行时叠加，不再覆盖基准坐标。
    return {
        "raw": lv,
        "candy": candy,
        "grabs": grabs,
        "target": next((o["attrs"] for o in objs if o["type"] == "target"), None),
        "bubbles": [o["attrs"] for o in objs if o["type"] == "bubble"],
        "stars": stars,
        "texts": texts,
        "signs": signs,
        "objects": objs,
    }
