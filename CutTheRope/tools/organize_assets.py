# -*- coding: utf-8 -*-
"""把 iOS/extracted 里散落的图片、字体、视频、应用元数据按类别归档到 assets/。"""
import glob
import json
import os
import shutil

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "iOS", "extracted")
ASSETS = os.path.join(ROOT, "assets")


def classify_image(name):
    low = name.lower()
    if low.startswith("bgr_"):
        return "backgrounds"
    if low.startswith("drawing") or low.startswith("menu_drawings") or low.startswith("drawings_"):
        return "drawings"
    if low in {"default.png", "default@2x.png", "default-568h@2x.png"} or low.startswith("zeptolab"):
        return "splash"
    if (low.startswith("icon") or low.startswith("gk-icon") or low in
            {"icon.png", "icon@2x.png", "icon-small.png", "icon-small@2x.png", "icon_80.png",
             "icon-120x120.png", "twittericon.png", "twittericon@2x.png"}):
        return "icons"
    return "ui"


def copy_file(src, dst):
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    shutil.copyfile(src, dst)


def main():
    image_groups = {"backgrounds": [], "drawings": [], "splash": [], "icons": [], "ui": []}
    for p in sorted(glob.glob(os.path.join(SRC, "*"))):
        if not os.path.isfile(p):
            continue
        name = os.path.basename(p)
        ext = os.path.splitext(name)[1].lower()
        if ext in (".png", ".jpeg", ".jpg"):
            cat = classify_image(name)
            dst = os.path.join(ASSETS, "images", cat, name)
            copy_file(p, dst)
            image_groups[cat].append(name)
        elif ext == ".ttf":
            copy_file(p, os.path.join(ASSETS, "fonts", name))
        elif ext == ".mp4":
            copy_file(p, os.path.join(ASSETS, "video", name))
        elif name.endswith(".plist") or name.endswith(".xcent"):
            copy_file(p, os.path.join(ASSETS, "app_meta", name))
    # 动画模型（Core Data migration，仅作归档）
    momd = os.path.join(SRC, "VideoplayerModel.momd")
    if os.path.isdir(momd):
        for f in os.listdir(momd):
            copy_file(os.path.join(momd, f), os.path.join(ASSETS, "app_meta", "VideoplayerModel.momd", f))

    with open(os.path.join(ASSETS, "images", "_manifest.json"), "w", encoding="utf-8") as f:
        json.dump({
            "note": "raw_png/ 为 .raw 解码产物（见 raw_png/_manifest.json）；其余为应用原图直接按类别归档",
            "groups": {k: {"count": len(v), "files": v} for k, v in image_groups.items()},
        }, f, ensure_ascii=False, indent=1)
    print({k: len(v) for k, v in image_groups.items()})


if __name__ == "__main__":
    main()
