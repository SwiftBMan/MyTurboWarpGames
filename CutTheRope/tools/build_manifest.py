# -*- coding: utf-8 -*-
"""汇总 assets/ 与 reverse/ 的产物，生成 CutTheRope/assets/manifest.json。"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "assets")


def dir_stat(rel):
    p = os.path.join(ROOT, rel)
    files = 0
    total = 0
    for base, _, names in os.walk(p):
        for n in names:
            files += 1
            total += os.path.getsize(os.path.join(base, n))
    return {"files": files, "bytes": total}


def main():
    with open(os.path.join(ASSETS, "levels", "index.json"), encoding="utf-8") as f:
        lv_idx = json.load(f)
    with open(os.path.join(ASSETS, "levels", "schema.json"), encoding="utf-8") as f:
        schema = json.load(f)
    with open(os.path.join(ASSETS, "images", "raw_png", "_manifest.json"), encoding="utf-8") as f:
        rawm = json.load(f)
    with open(os.path.join(ASSETS, "audio", "_manifest.json"), encoding="utf-8") as f:
        audm = json.load(f)
    with open(os.path.join(ASSETS, "hints", "index.json"), encoding="utf-8") as f:
        hintm = json.load(f)
    with open(os.path.join(ASSETS, "images", "_manifest.json"), encoding="utf-8") as f:
        imgm = json.load(f)
    with open(os.path.join(ASSETS, "strings", "strings.json"), encoding="utf-8") as f:
        strm = json.load(f)
    rev = os.path.join(ROOT, "reverse")
    with open(os.path.join(rev, "macho_summary.json"), encoding="utf-8") as f:
        macho = json.load(f)
    with open(os.path.join(rev, "game_classes.json"), encoding="utf-8") as f:
        gcls = json.load(f)

    fmt_counts = {}
    for it in rawm["items"]:
        fmt_counts[it["format"]] = fmt_counts.get(it["format"], 0) + 1

    chapters = []
    for ch in lv_idx["chapters"]:
        types = set()
        for lv in ch["levels"]:
            types.update(lv["objectTypes"].keys())
        chapters.append({
            "chapter": ch["index"], "box": ch["box"], "name": ch["name"],
            "labelKey": ch["labelKey"], "levels": len(ch["levels"]),
            "firstLevelSource": ch["levels"][0]["source"],
            "lastLevelSource": ch["levels"][-1]["source"],
            "objectTypes": sorted(types),
        })

    manifest = {
        "game": "Cut the Rope 2.6 (iOS 6.0)",
        "bundleId": "com.chillingo.cuttherope",
        "sourceIpa": "CutTheRope/iOS/Cut the Rope 2.6 [iOS6.0].ipa",
        "rawDump": "CutTheRope/iOS/extracted/（IPA 原样解包，2338 个文件）",
        "engine": {
            "summary": "ZeptoLab 自研 2D 引擎 iframework（Objective-C + OpenGL ES 1.x）+ sfe 约束/质点绳物理 + 全部玩法代码编译进 32 位 ARM 单二进制 CutTheRope；没有独立脚本文件（无 Lua/JS）。",
            "gameScriptLikeFiles": "无独立脚本；逻辑位于 iOS/extracted/CutTheRope 的 Objective-C 类中，已导出到 reverse/（类/方法/ivar/IMP/选择器/字符串/资源引用）。",
            "coreGameClasses": ["GameScene", "GameController", "BaseElement", "CTRGameObject",
                                "GameObject", "Grab", "Bouncer", "Bubble", "Spikes", "Sock", "Pump",
                                "SteamTube", "Transporter", "RotatedCircle", "Ghost", "Lantern",
                                "LightBulb", "BoxGap", "Star", "Bungee", "Razor", "ConstraintSystem",
                                "MaterialPoint", "ElementFactory"],
        },
        "formats": {
            "rawTexture": "8 字节头(LE: magic=0x07BC, width, height, extra) + 像素；2B/px 且 extra==0x0002 → RGBA4444(BE u16)；2B/px 其他 → RGB565(BE)；4B/px → BGRA8888 字节序(B,G,R,A)。已全部转为 PNG。",
            "audio": "CAF/IMA4 22050Hz 单声道（pakt.numPackets 原文件写 0，需修补后 ffmpeg 解码）→ WAV PCM s16le 单声道 22050Hz。",
            "level": "XML，320x480 设计坐标(gridSize=32)，Objects 层为机关/糖果/目标/星星，其余层为各语言教程文本元素。",
            "hint": "NSKeyedArchiver bplist：TouchRecord 触摸轨迹(type 0=按下 1=移动 2=抬起)与 CandyRecord 逐帧糖果位置字典。",
            "strings": "strings.xml：312 个唯一键（316 条，含重复键），11 个语言 en,ru,fr,de,ko,zh,ja,es,it,nl,br。",
        },
        "counts": {
            "rawTextures": rawm["count"],
            "rawTextureFormats": fmt_counts,
            "imagesOriginal": {k: v["count"] for k, v in imgm["groups"].items()},
            "audio": audm["count"],
            "levels": lv_idx["levelCount"],
            "chapters": lv_idx["chapterCount"],
            "levelObjectTypes": len([k for k in schema if not k.startswith("settings.")]),
            "hints": hintm["count"],
            "hintsByKind": hintm["byKind"],
            "strings": len(strm["strings"]),
            "locales": len(strm["locales"]),
            "objcClassesAll": macho["objc_class_count"],
            "objcMethodsAll": macho["objc_method_count"],
            "gameClasses": len(gcls),
            "cstrings": macho["cstring_count"],
            "cfstrings": macho["cfstring_count"],
            "selectors": macho["selector_count"],
            "symbols": macho["symbol_count"],
        },
        "directories": {
            "assets/images/raw_png": {"desc": ".raw 解码后的全部 254 张贴图(含高清 _hd 与标清)", **dir_stat("assets/images/raw_png")},
            "assets/images/backgrounds": {"desc": "17 章背景原图 bgr_*.jpeg/png", **dir_stat("assets/images/backgrounds")},
            "assets/images/drawings": {"desc": "收藏画 drawing_*.png 与菜单画册缩略图", **dir_stat("assets/images/drawings")},
            "assets/images/ui": {"desc": "菜单/弹窗/按钮/HUD 等 UI 原图", **dir_stat("assets/images/ui")},
            "assets/images/icons": {"desc": "应用图标、GameCenter、Twitter 图标", **dir_stat("assets/images/icons")},
            "assets/images/splash": {"desc": "启动图与开发商 Logo", **dir_stat("assets/images/splash")},
            "assets/audio/sfx": {"desc": "67 个音效中的 65 个（WAV）", **dir_stat("assets/audio/sfx")},
            "assets/audio/music": {"desc": "游戏/菜单音乐 game_music.wav、menu_music.wav", **dir_stat("assets/audio/music")},
            "assets/levels/json": {"desc": "425 个关卡的结构化 JSON（按 p00..p16 分章）", **dir_stat("assets/levels/json")},
            "assets/levels/xml": {"desc": "425 个关卡 XML 原件副本", **dir_stat("assets/levels/xml")},
            "assets/hints/json": {"desc": "顶层 850 条触摸提示轨迹 JSON", **dir_stat("assets/hints/json")},
            "assets/hints/alt5/json": {"desc": "extracted/5 下的 425 条另一版 _2 触摸提示", **dir_stat("assets/hints/alt5/json")},
            "assets/hints/candy": {"desc": "顶层 61 条 CandyRecord 逐帧轨迹", **dir_stat("assets/hints/candy")},
            "assets/hints/lamp": {"desc": "顶层 4 条 lamp 逐帧轨迹", **dir_stat("assets/hints/lamp")},
            "assets/hints/alt5/candy": {"desc": "alt5 13 条 candy 轨迹", **dir_stat("assets/hints/alt5/candy")},
            "assets/strings": {"desc": "strings.json（分语言）+ 原 strings.xml", **dir_stat("assets/strings")},
            "assets/fonts": {"desc": "GoodDog.TTF、segoeprb.ttf", **dir_stat("assets/fonts")},
            "assets/video": {"desc": "intro.mp4、outro.mp4", **dir_stat("assets/video")},
            "reverse": {"desc": "Mach-O 逆向元数据：类/方法/符号/字符串/资源引用", **dir_stat("reverse")},
            "tools": {"desc": "全部可重跑转换脚本", **dir_stat("tools")},
        },
        "chapters": chapters,
        "objectTypes": sorted(k for k in schema if not k.startswith("settings.")),
        "notes": [
            "章节对应：XML 文件名 N_M.xml 的 N=1..17 对应 p(N-1) 与 BOX{N}_LABEL（已用机关分布验证：10=Buzz(electro)、12=Spooky(ghost)、13=Steam(steamTube)、14=Lantern(lantern)、15=Cheese(gap)、16=Pillow(lightBulb)、17=Mechanical(transporter)）。",
            "RGB565 贴图(46 个)无 alpha 通道，底色为纯黑；RGBA4444(24 个：Om Nom 动画表/字体/教程牌/super_powers 等)与 BGRA8888(184 个：大部分 obj_* 与 UI 精灵)自带 alpha。",
            "关卡 path 属性格式：逗号分隔的相对位移序列(可带尾逗号) + 特殊指令 RW<角度>/RC<角度>（旋转）。示例：\"0,-200\"、\"100,0\"、\"RW100\"。",
            "hint 触摸轨迹坐标 x,y ∈ [0,320]x[0,480]，time 为秒；CandyRecord 为物理世界坐标(约 2× 屏幕像素，y 向下，范围约 x 0..640 / y -400..960)，键 1..N 为帧序。",
            "部分关卡 XML 存在脏数据（如个别 pump 的 angle 属性混入 URL 文本、grab spider=\"flase\"），已原样保留以便排查。",
            "extracted/5/ 子目录是另一套 hint 录制（全部 425 关的 _2 轨迹 + 14 条 candy/lamp），已单独导出到 assets/hints/alt5/。",
            "顶层的 .raw 只有贴图；.dat 只有 hint；关卡数据只在 .xml；字符串只在 strings.xml；应用元数据见 assets/app_meta。",
            "reverse/game_methods.txt 中每个方法带 IMP 地址(0x...)与类型编码，可用已部署的 ReverseEngineeringTools/ghidra 对照反编译具体逻辑。",
        ],
    }
    with open(os.path.join(ASSETS, "manifest.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, ensure_ascii=False, indent=1)
    total = 0
    for base, _, names in os.walk(ROOT):
        if "iOS" in base.split(os.sep):
            continue
        for n in names:
            total += os.path.getsize(os.path.join(base, n))
    print("manifest written. assets+reverse+tools bytes ~", round(total / 1024 / 1024, 1), "MB")
    print(json.dumps(manifest["counts"], ensure_ascii=False))


if __name__ == "__main__":
    main()
