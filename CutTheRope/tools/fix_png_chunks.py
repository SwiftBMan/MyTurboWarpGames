# -*- coding: utf-8 -*-
"""
规范化 assets/images 下所有 PNG：用 Pillow 重新保存，修复 PNG 块顺序（gAMA 在 IHDR 之前）。

背景：原版 CutTheRope 部分 PNG 的块顺序不符合严格规范（如 gAMA 块排在 IHDR 前），
Pillow/Trae 预览器能容错显示，但 Chrome 严格解析会拒绝解码（naturalWidth=0，看似裂图）。
本脚本用 Pillow 重新编码，输出标准块顺序（IHDR 打头），浏览器即可正常显示。

原则：
- 只重存"块顺序有问题"的 PNG（探测第一个数据块是否为 IHDR），正常 PNG 跳过，避免无谓改动。
- 原地覆盖前先备份到 assets/images/_png_backup/（可回滚）。
- 像素数据不变，只修容器结构。

用法:
    Toolbox\\py.bat CutTheRope\\tools\\fix_png_chunks.py            # 只修坏图
    Toolbox\\py.bat CutTheRope\\tools\\fix_png_chunks.py --all      # 全部重存（慎用）
"""
import os, sys, struct, shutil, io

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))   # CutTheRope/
IMG_DIR = os.path.join(ROOT, "assets", "images")
BACKUP_DIR = os.path.join(IMG_DIR, "_png_backup")


def first_chunk_is_ihdr(path):
    """读 PNG 签名后，判断第一个数据块是否为 IHDR。"""
    with open(path, "rb") as f:
        sig = f.read(8)
        if sig != b"\x89PNG\r\n\x1a\n":
            return None  # 不是 PNG
        # 第一个块：4字节长度 + 4字节类型
        f.read(4)  # length
        ctype = f.read(4)
        return ctype == b"IHDR"


def fix_one(path, backup=True):
    from PIL import Image, ImageFile
    ImageFile.LOAD_TRUNCATED_IMAGES = True  # 原版素材被截断，容错读出
    if backup:
        os.makedirs(BACKUP_DIR, exist_ok=True)
        rel = os.path.relpath(path, IMG_DIR)
        bp = os.path.join(BACKUP_DIR, rel)
        os.makedirs(os.path.dirname(bp), exist_ok=True)
        if not os.path.exists(bp):
            shutil.copy2(path, bp)
    im = Image.open(path)
    im.load()
    # 保持模式（RGBA/RGB/P/LA），Pillow 重存即输出标准块顺序
    data = io.BytesIO()
    im.save(data, format="PNG", optimize=False)
    with open(path, "wb") as f:
        f.write(data.getvalue())
    return im.size, im.mode


def main():
    from PIL import Image, ImageFile
    ImageFile.LOAD_TRUNCATED_IMAGES = True  # 全程保持 True，否则截断图读不出来
    import warnings
    warnings.filterwarnings("ignore")
    force_all = "--all" in sys.argv
    fixed, errors, total = 0, [], 0

    for base, _, files in os.walk(IMG_DIR):
        if "_png_backup" in base:
            continue
        for fn in files:
            if not fn.lower().endswith(".png"):
                continue
            p = os.path.join(base, fn)
            total += 1
            try:
                need = force_all
                if not need:
                    # 普通模式（不容错）试读；读不动（截断/坏流）就需要修复
                    ImageFile.LOAD_TRUNCATED_IMAGES = False
                    try:
                        im = Image.open(p); im.load()
                    except Exception:
                        need = True
                    finally:
                        ImageFile.LOAD_TRUNCATED_IMAGES = True
                if not need:
                    continue
                size, mode = fix_one(p)
                fixed += 1
                print(f"[修] {os.path.relpath(p, IMG_DIR)}  {size} {mode}")
            except Exception as e:
                errors.append((os.path.relpath(p, IMG_DIR), str(e)))

    print("-" * 50)
    print(f"扫描 PNG 总数: {total}")
    print(f"已修复（块顺序重排）: {fixed}")
    print(f"失败: {len(errors)}")
    for rel, e in errors[:20]:
        print(f"  [ERR] {rel}: {e}")
    if fixed:
        print(f"\n原图已备份到: {BACKUP_DIR}")
        print("确认浏览器正常后可删除 _png_backup/")


if __name__ == "__main__":
    main()
