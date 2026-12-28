# -*- coding: utf-8 -*-
"""
去除 iOS CgBI 私有 PNG 变换，转成标准 PNG。

背景：Xcode 打包 IPA 时对 PNG 做了 CgBI 优化（BGRA + 预乘alpha + raw deflate），
iOS 看图工具能反变换显示，但 Chrome/标准解码器不认识，网页预览/站点裂图。

本脚本手动解析 CgBI：
  1) 跳过 CgBI 块（在 IHDR 前）
  2) raw deflate 解 IDAT（zlib wbits=-15）
  3) 反 PNG 行滤波
  4) BGRA -> RGBA，并撤销预乘 alpha
  5) Pillow 重存为标准 PNG

用法:
    单张试验（输出到 TEMP，不覆盖）:
        Toolbox\\py.bat CutTheRope\\tools\\fix_cgbi_png.py --test splash\\zeptolab_hd.png
    批量（原地覆盖，先备份到 _cgbi_backup/）:
        Toolbox\\py.bat CutTheRope\\tools\\fix_cgbi_png.py
"""
import os, sys, struct, zlib, shutil, io

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMG_DIR = os.path.join(ROOT, "assets", "images")
BACKUP_DIR = os.path.join(IMG_DIR, "_cgbi_backup")


def read_png_chunks(data):
    """返回 (ihdr_dict, idat_bytes, has_cgbi)。"""
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        return None, None, False
    off = 8
    ihdr = None
    idat = b""
    has_cgbi = False
    while off + 8 <= len(data):
        length = struct.unpack(">I", data[off:off+4])[0]
        ctype = data[off+4:off+8]
        body = data[off+8:off+8+length]
        if ctype == b"CgBI":
            has_cgbi = True
        elif ctype == b"IHDR":
            w, h, bitd, ctype_col, comp, filt, interlace = struct.unpack(">IIBBBBB", body)
            ihdr = dict(w=w, h=h, bitd=bitd, color=ctype_col)
        elif ctype == b"IDAT":
            idat += body
        elif ctype == b"IEND":
            break
        off += 12 + length
    return ihdr, idat, has_cgbi


def paeth(a, b, c):
    p = a + b - c
    pa, pb, pc = abs(p-a), abs(p-b), abs(p-c)
    return a if (pa <= pb and pa <= pc) else (b if pb <= pc else c)


def reverse_filter(raw, w, h, bpp):
    """raw: 每行 [filter字节][像素数据]。返回解滤波后的字节串。"""
    stride = w * bpp
    out = bytearray()
    prev = bytearray(stride)
    pos = 0
    for _ in range(h):
        f = raw[pos]; pos += 1
        line = bytearray(raw[pos:pos+stride]); pos += stride
        if f == 0:
            pass
        elif f == 1:  # Sub
            for i in range(bpp, stride):
                line[i] = (line[i] + line[i-bpp]) & 0xFF
        elif f == 2:  # Up
            for i in range(stride):
                line[i] = (line[i] + prev[i]) & 0xFF
        elif f == 3:  # Average
            for i in range(stride):
                a = line[i-bpp] if i >= bpp else 0
                line[i] = (line[i] + (a + prev[i]) // 2) & 0xFF
        elif f == 4:  # Paeth
            for i in range(stride):
                a = line[i-bpp] if i >= bpp else 0
                c = prev[i-bpp] if i >= bpp else 0
                line[i] = (line[i] + paeth(a, prev[i], c)) & 0xFF
        out += line
        prev = line
    return bytes(out)


def cgbi_to_standard(path):
    """把 CgBI PNG 转成标准 RGBA 像素，返回 PIL Image。"""
    from PIL import Image
    data = open(path, "rb").read()
    ihdr, idat, has_cgbi = read_png_chunks(data)
    if not has_cgbi:
        return None, "no CgBI"
    if ihdr is None:
        return None, "no IHDR"
    w, h = ihdr["w"], ihdr["h"]
    # CgBI 的 IDAT 是 raw deflate（无 zlib 头）
    try:
        raw = zlib.decompressobj(-15).decompress(idat)
    except Exception as e:
        # 兜底：试普通 zlib
        try:
            raw = zlib.decompress(idat)
        except Exception:
            return None, f"deflate fail: {e}"
    bpp = 4  # CgBI 总是 RGBA 8bit
    pix = reverse_filter(raw, w, h, bpp)
    # BGRA -> RGBA，并撤销预乘 alpha
    px = bytearray(w * h * 4)
    for i in range(w * h):
        b, g, r, a = pix[i*4], pix[i*4+1], pix[i*4+2], pix[i*4+3]
        if a == 0:
            r = g = b = 0
        elif a < 255:
            # 撤销预乘：原值 = 预乘值 * 255 / a
            r = min(255, r * 255 // a)
            g = min(255, g * 255 // a)
            b = min(255, b * 255 // a)
        px[i*4] = r; px[i*4+1] = g; px[i*4+2] = b; px[i*4+3] = a
    im = Image.frombytes("RGBA", (w, h), bytes(px))
    return im, "ok"


def main():
    test_mode = "--test" in sys.argv
    rel_arg = None
    if test_mode:
        for a in sys.argv[1:]:
            if not a.startswith("--"):
                rel_arg = a
                break

    if test_mode and rel_arg:
        p = os.path.join(IMG_DIR, rel_arg.replace("/", os.sep))
        im, msg = cgbi_to_standard(p)
        if im is None:
            print(f"试验失败: {msg}")
            return
        # 统计非透明像素
        nt = sum(1 for r, g, b, a in im.getdata() if a > 10)
        pct = nt / (im.size[0] * im.size[1]) * 100
        out = os.path.join(os.environ.get("TEMP", "."), "cgbi_test_out.png")
        im.save(out)
        print(f"试验成功: {rel_arg} {im.size} 非透明={pct:.1f}%")
        print(f"输出: {out}")
        return

    # 批量
    fixed, skipped, errors = 0, 0, []
    for base, _, files in os.walk(IMG_DIR):
        if "_cgbi_backup" in base or "_png_backup" in base:
            continue
        for fn in files:
            if not fn.lower().endswith(".png"):
                continue
            p = os.path.join(base, fn)
            try:
                im, msg = cgbi_to_standard(p)
                if im is None:
                    skipped += 1
                    continue
                # 备份
                rel = os.path.relpath(p, IMG_DIR)
                bp = os.path.join(BACKUP_DIR, rel)
                os.makedirs(os.path.dirname(bp), exist_ok=True)
                if not os.path.exists(bp):
                    shutil.copy2(p, bp)
                buf = io.BytesIO()
                im.save(buf, "PNG")
                with open(p, "wb") as f:
                    f.write(buf.getvalue())
                fixed += 1
                nt = sum(1 for r, g, b, a in im.getdata() if a > 10)
                pct = nt / (im.size[0] * im.size[1]) * 100
                print(f"[修] {rel} {im.size} 非透明={pct:.1f}%")
            except Exception as e:
                errors.append((os.path.relpath(p, IMG_DIR), str(e)[:50]))

    print("-" * 50)
    print(f"CgBI 转换: {fixed} 张")
    print(f"非 CgBI 跳过: {skipped}")
    print(f"失败: {len(errors)}")
    for rel, e in errors[:20]:
        print(f"  [ERR] {rel}: {e}")


if __name__ == "__main__":
    main()
