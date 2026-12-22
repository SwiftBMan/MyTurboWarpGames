# -*- coding: utf-8 -*-
"""将 Cut the Rope iOS 的 .raw 贴图解码为 PNG。

文件格式（对全部 254 个文件逐一验证）：
    0..1  u16 LE  magic = 0x07BC
    2..3  u16 LE  width
    4..5  u16 LE  height
    6..7  u16 LE  格式标记（仅 0x0002 用于区分 16 位图，其余值不影响解码）
    8..   像素数据，按 (文件长度-8)/(width*height) 判断每像素字节数：

    2 字节/像素（16 位，大端 u16）：
        header 标记 == 0x0002 : RGBA4444  (R=高4位, G, B, A=低4位)
        其他                   : RGB565    (R=高5位, G=中6位, B=低5位)
    4 字节/像素：
        BGRA8888  (字节序 B,G,R,A，即小端 32 位 premultiplied BGRA；输出时交换为 RGBA)

注意：4 字节贴图的原始字节序是 BGRA 而不是 RGBA；直接用 RGBA 读取会红蓝互换
（例如 Om Nom 变紫、糖果变蓝）。可通过原版 menu_banners / obj_candy_01 着色验证。
"""
import glob
import json
import os
import struct

import numpy as np
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "iOS", "extracted")
DST = os.path.join(ROOT, "assets", "images", "raw_png")


def decode(path):
    b = open(path, "rb").read()
    if len(b) < 8:
        raise ValueError("文件过短")
    magic, w, h, extra = struct.unpack("<HHHH", b[:8])
    if magic != 0x07BC:
        raise ValueError("magic 不符: 0x%04X" % magic)
    n = w * h
    bpp = (len(b) - 8) / n
    if bpp == 4:
        arr = np.frombuffer(b[8:8 + n * 4], dtype=np.uint8).reshape(h, w, 4)
        rgba = arr[:, :, [2, 1, 0, 3]]
        img = Image.fromarray(np.ascontiguousarray(rgba), "RGBA")
        fmt = "BGRA8888"
    elif bpp == 2:
        u = np.frombuffer(b[8:8 + n * 2], dtype=">u2").reshape(h, w).astype(np.uint32)
        if extra == 0x0002:
            r = ((u >> 12) & 15) * 17
            g = ((u >> 8) & 15) * 17
            bl = ((u >> 4) & 15) * 17
            a = (u & 15) * 17
            arr = np.dstack([r, g, bl, a]).astype(np.uint8)
            img = Image.fromarray(arr, "RGBA")
            fmt = "RGBA4444"
        else:
            r = ((u >> 11) & 31) * 255 // 31
            g = ((u >> 5) & 63) * 255 // 63
            bl = (u & 31) * 255 // 31
            arr = np.dstack([r, g, bl]).astype(np.uint8)
            img = Image.fromarray(arr, "RGB")
            fmt = "RGB565BE"
    else:
        raise ValueError("未知 bpp=%s (w=%d h=%d size=%d)" % (bpp, w, h, len(b)))
    return img, w, h, fmt, extra


def main():
    os.makedirs(DST, exist_ok=True)
    items = []
    errors = []
    for p in sorted(glob.glob(os.path.join(SRC, "*.raw"))):
        name = os.path.basename(p)
        try:
            img, w, h, fmt, extra = decode(p)
            out = os.path.join(DST, os.path.splitext(name)[0] + ".png")
            img.save(out)
            items.append({
                "source": name,
                "output": os.path.relpath(out, ROOT).replace("\\", "/"),
                "width": w,
                "height": h,
                "format": fmt,
                "header_extra": extra,
                "has_alpha": img.mode == "RGBA",
            })
        except Exception as e:
            errors.append({"source": name, "error": str(e)})
    meta = {"count": len(items), "errors": errors, "items": items}
    with open(os.path.join(DST, "_manifest.json"), "w", encoding="utf-8") as f:
        json.dump(meta, f, ensure_ascii=False, indent=1)
    print("raw -> png:", len(items), "errors:", len(errors))
    for e in errors:
        print("  ", e)


if __name__ == "__main__":
    main()
