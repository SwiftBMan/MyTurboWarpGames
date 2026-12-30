# -*- coding: utf-8 -*-
"""高档：原版级复刻版（自研 cr2d.js Canvas2D 渲染扩展 + 积木逻辑）。
- iPhone 5 世界坐标 320x568（y 向下，顶对齐）设计坐标，HD 2x 图集（0xfb/0xef/0xf5/0xf9/0x142）
- 原版 Image::drawQuad 规则（precut 中心锚点 + 帧偏移 + 旋转 + 加色混合）
- 原版 Verlet 绳物理（重力 784、Bungee relax 30 轮、锚点径向约束、切点任意分段），多绳共享糖果尾点
- 关卡：第一章 1_1 ~ 1_10（整包 10 关；--split 追加逐关独立 sb3）
- 教程/标题使用原版中文层（Zh）文本预渲染 PNG（拉丁用原版 segoeprb.ttf，中文用 iOS 6 黑体近似），图集只打包用到的帧
- 图集与扩展代码内嵌进 ext bundle（data URL），积木里不再放超大文本输入
输出：build/high/ctr_high.sb3 + build/high/{atlas.json,images/} + build/ext/cr2d.js
      单关版：build/high/levels/ctr_high_1_1.sb3 … ctr_high_1_10.sb3
"""
import base64
import json
import math
import os
import shutil
import sys

from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ctr_assets as A
import scratch_builder as SB
from scratch_builder import (
    ex, add, sub, mul, div, mod, eq, lt, gt, and_, or_, not_, sqrt, atan, rand,
    absv, join, num, txt, var, mdown, floorv,
    setv, chgv, gotoxy, show, hide,
    if_, ifelse, forever, repeat, wait, wait_until, broadcast, play_sound, play_sound_wait,
    replace_list, item, when_flag, when_broadcast, when_key, proc_call, Cmd,
)

ROOT = A.ROOT
HIGH = os.path.join(ROOT, "build", "high")
EXTD = os.path.join(ROOT, "build", "ext")
OUT = os.path.join(HIGH, "ctr_high.sb3")
SPLIT_DIR = os.path.join(HIGH, "levels")
# 第一章 1_1 ~ 1_10：一关一节课，整包 10 关连打；单关版按需拆分
LEVELS = ["1_1", "1_2", "1_3", "1_4", "1_5",
          "1_6", "1_7", "1_8", "1_9", "1_10"]
# 原版物理帧率约 60Hz（每帧 dt≈0.016s）；Scratch 30fps 下每帧跑 2 个物理子步，
# 每个子步 30 轮松弛，保持每秒约束求解次数与原版一致，开场回弹幅度才不会丢失。
SUBSTEPS = 2
DT = 1.0 / 60.0
# 原版 HD 内部坐标是设计坐标的 2 倍：内部重力 784 换算到设计坐标 = 392 设计px/s²
G = 392.0
GDT2 = G * DT * DT
SPACING = 33.0
ANCHOR_SPACING = 33.0
RELAX = 30
STAR_R = 32.0
# 原版 GameScene 泡泡判定：以泡泡中心为心的方形 AABB，半边长 30 设计px
# （反编译常量 0x41f00000=30.0；吸附与点击戳破共用同一尺寸）
BUB_HALF = 30.0
# 原版 GameScene 泡泡冲量（GameScene.c 4971-5005，每 60Hz 物理步对糖果 matPoint 调
# applyImpulse:Delta:）：impulse = (-vx/20, -18 - vy/20)（HD 内部坐标 = 2×设计）。
# 换算到设计坐标：Δv = (-vx/20, -9 - vy/20)，即每步速度阻尼 5% 并叠加 -9 设计px/s 向上，
# 与重力 392 平衡后终端上升约 49 设计px/s；刚入泡时保留下落动量，先减速缓冲再缓慢上浮。
BUB_DRAG = 0.05     # 每 60Hz 子步速度衰减 1/20
BUB_UP = 9.0        # 每 60Hz 子步向上速度增量（设计px/s）
# 原版自动绳（Grab radius != -1）：糖果进入 radius + 15 设计px 内生成绳，
# 绳长参数 = radius + 15（0x402e000000000000=15.0）
AUTO_DELTA = 15.0
AUTO_ALPHA = 0.4    # Grab::setRadius 初始 radiusAlpha (0x3ecccccd)
AUTO_FADE = 0.05    # 原版 radiusAlpha -= 1.5*dt；30fps 每帧两个 1/60 子步 ≈ 0.05/帧
WOFF = A.WORLD_OFF_Y  # iPhone 5：320x480 关卡世界在 568 高屏幕中垂直居中(+44)
# key: (原版图集 id, 需要的帧序号, 打包格式)
HD_SPECS = {

    # 原版 char_animations_hd 全部 0..179 帧（180 为多余帧，未在原版时间线引用）
    "omnom": (0xEF, list(range(0, 180)), "png"),
    # 原版固定锚点：随机 obj_hook_01/02（0xf5/0xf6），底 frame0 + 高光内芯 frame1
    "hook": (0xF5, [0, 1], "png"),
    "hook2": (0xF6, [0, 1], "png"),
    # 原版自动绳挂钩 obj_hook_auto_hd 0xF7（Grab radius != -1，底 frame0 + 高光内芯 frame1）
    "hookA": (0xF7, [0, 1], "png"),
    "star": (0xF9, list(range(0, 19)), "png"),
    # 原版吃星特效 obj_star_disappear_hd 0xf8 帧 0..12，0.05s/帧（20fps）
    "star_fx": (0xF8, list(range(0, 13)), "png"),
    "bub_idle": (0xF2, list(range(0, 4)), "png"),
    "bub_fly": (0xF3, list(range(0, 14)), "png"),
    "bub_pop": (0xF4, list(range(0, 12)), "png"),
    # 原版 doCandyBlink（obj_candy_fx_hd 0xFF）：开场 1s 后糖果闪烁提示，帧 5..14 旋转高光 + 15 闪光
    "candy_fx": (0xFF, list(range(5, 16)), "png"),
    # HUD：左上星槽 0..10 帧（0=空槽，10=收集完成），右上重玩/暂停 0/1、4/5 帧
    "hud_star": (0xF1, list(range(0, 11)), "png"),
    "hud_btn": (0xFA, [0, 1, 4, 5], "png"),
}


def dist2(ex1, ey1, ex2, ey2):
    dx = sub(ex1, ex2)
    dy = sub(ey1, ey2)
    return add(mul(dx, dx), mul(dy, dy))


def _minv(a, b):
    return div(sub(add(a, b), absv(sub(a, b))), 2)


def _maxv(a, b):
    return div(add(add(a, b), absv(sub(a, b))), 2)


def _seg_prep(ax, ay, bx, by, fx1, fy1, fx2, fy2):
    """手指轨迹线段与绳段相交测试的四个叉积（原版 FUN_000b82f0 同思路）。"""
    return [
        setv("dx", sub(bx, ax)),
        setv("dy", sub(by, ay)),
        setv("amx", sub(mul(var("dx"), sub(fy1, ay)), mul(var("dy"), sub(fx1, ax)))),
        setv("amy", sub(mul(var("dx"), sub(fy2, ay)), mul(var("dy"), sub(fx2, ax)))),
        setv("ct", sub(mul(var("swdx"), sub(ay, fy1)), mul(var("swdy"), sub(ax, fx1)))),
        setv("cd2", sub(mul(var("swdx"), sub(by, fy1)), mul(var("swdy"), sub(bx, fx1)))),
    ]


def _seg_hit(ax, ay, bx, by, fx1, fy1, fx2, fy2):
    cond = and_(not_(gt(mul(var("amx"), var("amy")), 0)),
                not_(gt(mul(var("ct"), var("cd2")), 0)))
    cond = and_(cond, not_(gt(_minv(fx1, fx2), _maxv(ax, bx))))
    cond = and_(cond, not_(gt(_minv(ax, bx), _maxv(fx1, fx2))))
    cond = and_(cond, not_(gt(_minv(fy1, fy2), _maxv(ay, by))))
    return and_(cond, not_(gt(_minv(ay, by), _maxv(fy1, fy2))))


def arg(v):
    if isinstance(v, (int, float)):
        return num(v)
    return v


# cr2d「绘制」积木 KEY 槽挂的 keyMenu 在工程 JSON 里对应的影子块类型与字段名
# （从 TurboWarp 运行时 getBlocksXML 实测：<shadow type="cr2d_menu_keyMenu">
#   <field name="keyMenu">candy</field></shadow>）。
KEY_MENU_OP = "cr2d_menu_keyMenu"
KEY_MENU_FIELD = "keyMenu"


def key_input(key):
    """构造 cr2d_draw 的 KEY 输入。

    字面量 -> [1, 菜单影子块]，编辑器里直接显示成可点下拉（旧版序列化成
    [1,[10,"bg_screen"]] 文本框，只能打字不能选）；
    表达式（如 item("TxtK1", level)）-> [3, 表达式块, 菜单影子块]，
    变量/列表取值遮挡菜单时仍保留下拉影子。
    """
    if isinstance(key, str):
        return SB.menu(KEY_MENU_OP, {KEY_MENU_FIELD: [key, None]})
    return SB.ObscuredMenu(arg(key), KEY_MENU_OP,
                           {KEY_MENU_FIELD: ["candy", None]})


def ext_cmd(opcode, inputs):
    return Cmd(opcode, {k: arg(v) for k, v in inputs.items()})


def _b64file(path, mime):
    data = open(path, "rb").read()
    return "data:%s;base64,%s" % (mime, base64.b64encode(data).decode("ascii"))


def _pack_entry(rid, needed, fmt):
    """把原版大图集里实际用到的帧重排成小图集；preCut/ox/oy 保持不变，
    这样扩展的绘制公式完全不变，帧序号也与原版一致。"""
    e = A.ENTRIES[rid]
    src = A._atlas_image(e)
    src = src.convert("RGBA" if fmt == "png" else "RGB")
    crops = {}
    for idx in needed:
        f = e["frames"][idx]
        crops[idx] = src.crop((f["x"], f["y"], f["x"] + f["w"], f["y"] + f["h"]))
    max_w = max(c.size[0] for c in crops.values())
    max_h = max(c.size[1] for c in crops.values())
    cols = int(math.ceil(math.sqrt(len(needed))))
    rows = int(math.ceil(len(needed) / float(cols)))
    cw, ch = max_w + 2, max_h + 2
    bg = (0, 0, 0, 0) if fmt == "png" else (0, 0, 0)
    sheet = Image.new("RGBA" if fmt == "png" else "RGB", (cols * cw, rows * ch), bg)
    pos = {}
    for j, idx in enumerate(needed):
        x = (j % cols) * cw + 1
        y = (j // cols) * ch + 1
        sheet.paste(crops[idx], (x, y))
        pos[idx] = (x, y)
    fn = "pack_" + str(rid) + ("_hd.png" if fmt == "png" else "_hd.jpg")
    path = os.path.join(HIGH, "images", fn)
    if fmt == "png":
        sheet.save(path, "PNG", optimize=True)
    else:
        sheet.save(path, "JPEG", quality=90, optimize=True)
    f0 = e["frames"][needed[0]]
    x0, y0 = pos[needed[0]]
    frames = []
    for i in range(max(needed) + 1):
        if i in pos:
            f = e["frames"][i]
            frames.append({"x": pos[i][0], "y": pos[i][1], "w": f["w"], "h": f["h"],
                           "ox": f["ox"], "oy": f["oy"]})
        else:
            frames.append({"x": x0, "y": y0, "w": f0["w"], "h": f0["h"],
                           "ox": f0["ox"], "oy": f0["oy"]})
    entry = {"k": 2, "preCutW": e["preCutWidth"], "preCutH": e["preCutHeight"],
             "frames": frames}
    return entry, (path, "image/png" if fmt == "png" else "image/jpeg")


def _text_entry(img):
    w, h = img.size
    return {"k": 2, "preCutW": w, "preCutH": h,
            "frames": [{"x": 0, "y": 0, "w": w, "h": h, "ox": 0, "oy": 0}]}


def export_hd_entries():
    os.makedirs(os.path.join(HIGH, "images"), exist_ok=True)
    entries, images = {}, {}
    for key, (rid, needed, fmt) in HD_SPECS.items():
        entries[key], images[key] = _pack_entry(rid, needed, fmt)
    # 原版经典糖果（obj_candy_01，不是甜甜圈）
    cdy = A.candy_png(1)
    cdpath = os.path.join(HIGH, "images", "candy_01_hd.png")
    cdy.save(cdpath, "PNG", optimize=True)
    entries["candy"] = {
        "k": 2, "preCutW": cdy.width, "preCutH": cdy.height,
        "frames": [{"x": 0, "y": 0, "w": cdy.width, "h": cdy.height, "ox": 0, "oy": 0}],
    }
    images["candy"] = (cdpath, "image/png")
    # iPhone 5 全屏背景：原版 bgr_01 的 frame0(320x480) 纵向拉伸到 320x568
    bgim = A.bg_png(1, int(A.DESIGN_W * 2), int(A.DESIGN_H * 2))
    bg_path = os.path.join(HIGH, "images", "bg_screen_hd.png")
    bgim.save(bg_path, "PNG", optimize=True)
    entries["bg_screen"] = {
        "k": 2, "preCutW": bgim.width, "preCutH": bgim.height,
        "frames": [{"x": 0, "y": 0, "w": bgim.width, "h": bgim.height, "ox": 0, "oy": 0}],
    }
    images["bg_screen"] = (bg_path, "image/png")
    # 原版 17 章全屏背景：统一用 bg_png 裁 bgr_XX 的 frame0 并缩放到 640x1136
    # （设计 320x568 @2x，与 bg_screen 同一几何），以 JPEG 入图集。
    # KEY 为 bg_01…bg_17，供 cr2d「绘制」积木的 KEY 下拉直接切换；
    # 游戏默认仍使用上面的 bg_screen（= 第 1 章 PNG），默认画面不变。
    for ch in range(1, 18):
        chbg = A.bg_png(ch, int(A.DESIGN_W * 2), int(A.DESIGN_H * 2))
        chfn = "bg_%02d_hd.jpg" % ch
        chpath = os.path.join(HIGH, "images", chfn)
        chbg.save(chpath, "JPEG", quality=88, optimize=True)
        chkey = "bg_%02d" % ch
        entries[chkey] = {
            "k": 2, "preCutW": chbg.width, "preCutH": chbg.height,
            "frames": [{"x": 0, "y": 0, "w": chbg.width, "h": chbg.height, "ox": 0, "oy": 0}],
        }
        images[chkey] = (chpath, "image/jpeg")
    # 原版第一章主角站立平台（独立 PNG，逻辑尺寸 98x102 设计像素，中心坐标与 target 相同）
    sp = A.support_png(1)
    sp_path = os.path.join(HIGH, "images", "char_support_01_hd.png")
    sp.save(sp_path, "PNG", optimize=True)
    # 与原版 atlas_frames 一致：preCut 410x410，quad 196x204，偏移 (106,170)
    # 原版 Image 中心锚点 + drawQuad 叠加 quad 偏移 => 实际画布左上角在设计坐标
    # (target.x-49.5, target.y-17.5)，即平台中心在 target 下方 33.5 设计像素
    entries["support"] = {
        "k": 2, "preCutW": 410, "preCutH": 410,
        "frames": [{"x": 0, "y": 0, "w": sp.width, "h": sp.height, "ox": 106, "oy": 170}],
    }
    images["support"] = (sp_path, "image/png")
    # 原版教程手指（tutorial_signs_hd frame9）：preCut=quad 尺寸，画布中心即手指对象中心
    hand = A.sign_hd_png(9)
    hand_path = os.path.join(HIGH, "images", "tut_hand_hd.png")
    hand.save(hand_path, "PNG", optimize=True)
    entries["tut_hand"] = {
        "k": 2, "preCutW": hand.width, "preCutH": hand.height,
        "frames": [{"x": 0, "y": 0, "w": hand.width, "h": hand.height, "ox": 0, "oy": 0}],
    }
    images["tut_hand"] = (hand_path, "image/png")
    # 左上角三个原版道具按钮（hint/sp/magnet，CgBI PNG 解码后合成计数）
    for pk in ("hint", "sp", "magnet"):
        pim = A.hud_power_png(pk)
        ppath = os.path.join(HIGH, "images", "hud_power_%s_hd.png" % pk)
        pim.save(ppath, "PNG", optimize=True)
        entries["hud_power_" + pk] = {
            "k": 2, "preCutW": pim.width, "preCutH": pim.height,
            "frames": [{"x": 0, "y": 0, "w": pim.width, "h": pim.height, "ox": 0, "oy": 0}],
        }
        images["hud_power_" + pk] = (ppath, "image/png")
    return entries, images


def finalize_atlas(entries, images):
    atlas_ref = {"entries": {}}
    atlas_emb = {"entries": {}}
    for key, entry in entries.items():
        path, mime = images[key]
        fn = os.path.basename(path)
        atlas_ref["entries"][key] = dict(entry, image="images/" + fn)
        atlas_emb["entries"][key] = dict(entry, image=_b64file(path, mime))
    # 原版 IPA 包内字体：GoodDog.TTF（标题/英文）与 segoeprb.ttf（教程拉丁手写体）。
    # 复制到 build/high/fonts/，并在 atlas.json 声明 font 字段，cr2d.js 会用 FontFace 加载。
    font_dir = os.path.join(HIGH, "fonts")
    os.makedirs(font_dir, exist_ok=True)
    for src_font in (A.GOODDOG, A.TUTORIAL_FONT):
        if os.path.exists(src_font):
            shutil.copyfile(src_font, os.path.join(font_dir, os.path.basename(src_font)))
    atlas_ref["font"] = "fonts/GoodDog.TTF"
    atlas_emb["font"] = "fonts/GoodDog.TTF"
    with open(os.path.join(HIGH, "atlas.json"), "w", encoding="utf-8") as f:
        json.dump(atlas_ref, f, ensure_ascii=False)
    src = open(os.path.join(ROOT, "ext", "cr2d.js"), encoding="utf-8").read()
    atlas_marker = "const EMBEDDED_ATLAS = null;"
    menu_marker = "const INJECTED_KEY_MENU = null;"
    assert atlas_marker in src, "cr2d.js atlas marker missing"
    assert menu_marker in src, "cr2d.js menu marker missing"
    # 「绘制」积木 KEY 下拉项：18 个背景 KEY 置顶（bg_screen + bg_01..17），
    # 其余图集 KEY 按 entries 插入序跟随。
    bg_keys = ["bg_screen"] + ["bg_%02d" % i for i in range(1, 18)]
    menu_keys = bg_keys + [k for k in entries.keys() if k not in set(bg_keys)]
    menu_js = "const INJECTED_KEY_MENU = " + json.dumps(
        menu_keys, ensure_ascii=False, separators=(",", ":")) + ";"
    served = src.replace(menu_marker, menu_js)
    bundle = served.replace(atlas_marker, "const EMBEDDED_ATLAS = "
                         + json.dumps(atlas_emb, ensure_ascii=False, separators=(",", ":"))
                         + ";")
    os.makedirs(EXTD, exist_ok=True)
    # 外部加载版（build/ext/cr2d.js）：注入 KEY 菜单，但图集保持 null，
    # 运行时由「加载图集」积木 fetch atlas.json。
    with open(os.path.join(EXTD, "cr2d.js"), "w", encoding="utf-8", newline="") as f:
        f.write(served)
    ext_url = "data:text/javascript;base64," + base64.b64encode(bundle.encode("utf-8")).decode("ascii")
    return ext_url, len(bundle)


def build(levels=None, out=None, img_dir=None):
    """levels/out 省略时打整包 10 关；传入单关列表即生成该关的独立工程。"""
    global LEVELS, OUT, HIGH
    if levels is not None:
        LEVELS = list(levels)
    if out is not None:
        OUT = out
    if img_dir is not None:
        HIGH = img_dir
    elif out is not None:
        HIGH = os.path.dirname(os.path.abspath(out))
    entries, images = export_hd_entries()
    # ---------------------------------------------- 关卡数据（设计坐标）
    initPX, initPY, initInv = [], [], []
    cA, cB, cRest = [], [], []
    rStart, rN, rC0, rConLast, rCut, rRest = [], [], [], [], [], []
    hookX, hookY = [], []
    autoRad, autoAlpha, rDiv = [], [], []
    starX, starY, starPhase = [], [], []
    targetX, targetY = [], []
    bubX, bubY = [], []
    L_p0, L_pc, L_c0, L_cc, L_r0, L_rc, L_tail = [], [], [], [], [], [], []
    TxtK1, TxtCx1, TxtCy1 = [], [], []
    TxtK2, TxtCx2, TxtCy2 = [], [], []
    # special=1 的教程元素是「第二阶段提示」：原版 1_5 里只有泡泡把糖果托到位时才该出现
    TxtSp1, TxtSp2 = [], []
    Sg2K, Sg2X, Sg2Y = [], [], []
    SgK, HandOn, HandX, HandY, TutHold = [], [], [], [], []
    LabK, LabCx, LabCy = [], [], []
    for li, name in enumerate(LEVELS):
        lv = A.load_level("p00", name)
        cand = lv["candy"]
        cx0, cy0 = float(cand["x"]), float(cand["y"])
        p0 = len(initPX) + 1
        c0 = len(cA) + 1
        r0 = len(rStart) + 1
        chains = []
        for grab in lv["grabs"]:
            hx, hy = float(grab["x"]), float(grab["y"])
            # 原版 Grab radius != -1 是「自动绳」锚点：开局不挂绳，糖果进入
            # radius+15 设计px 内才新建 Bungee，andLength = radius+15（忽略 XML length）
            gr = float(grab.get("radius", -1))
            is_auto = gr > 0
            ld = (gr + AUTO_DELTA) if is_auto else float(grab["length"])
            # 原版 Bungee::initWithHead + roll:placingWithOffset:
            # count=int(length/30+2)，按 step=(tail-head)/count 从锚点插入中间节点；
            # 每满 30px 插入一个中间点，余数作为末端链段 restLength（整除时末端仍为30）。
            steps = int(ld // 30.0)
            rem = ld - steps * 30.0
            # 余数非 0 时 roll 会再插入一个节点并把末端约束 restLength 设为余数；总绳长恒为 length+30
            interior = steps + (1 if rem > 1e-6 else 0)
            n = interior + 1
            count = steps + 2
            anchor = len(initPX) + 1
            initPX.append(round(hx, 3)); initPY.append(round(hy, 3)); initInv.append(0)
            chain = [anchor]
            for j in range(1, n):
                f = j / float(count)
                x = hx + (cx0 - hx) * f
                y = hy + (cy0 - hy) * f
                idx = len(initPX) + 1
                # 原版 roll 对中间点 setWeight:0.02 → invWeight=50（绳节近乎无质量，靠约束追随）
                initPX.append(round(x, 3)); initPY.append(round(y, 3)); initInv.append(50)
                chain.append(idx)
            chains.append((chain, n, rem if rem > 1e-6 else 30.0))
            hookX.append(round(hx, 3)); hookY.append(round(hy, 3))
            autoRad.append(round(gr, 3) if is_auto else 0.0)
            autoAlpha.append(AUTO_ALPHA if is_auto else 0.0)
            rDiv.append(float(count))
        tail = len(initPX) + 1
        initPX.append(round(cx0, 3)); initPY.append(round(cy0, 3)); initInv.append(1)
        for chain, n, last_rest in chains:
            pts = chain + [tail]
            last = None
            con_start = len(cA) + 1
            for j in range(n):
                rest = last_rest if j == n - 1 else 30.0
                cA.append(pts[j]); cB.append(pts[j + 1]); cRest.append(round(rest, 3))
                last = len(cA)
            rStart.append(chain[0]); rN.append(n); rC0.append(con_start)
            rConLast.append(last); rCut.append(0); rRest.append(31.5)
        tgt = lv["target"]
        bub = lv["bubbles"][0] if lv.get("bubbles") else None
        if bub:
            bubX.append(round(float(bub["x"]), 3)); bubY.append(round(float(bub["y"]), 3))
        else:
            bubX.append(9999); bubY.append(9999)
        targetX.append(round(float(tgt["x"]), 3)); targetY.append(round(float(tgt["y"]), 3))
        st = lv["stars"][:3]
        for k in range(3):
            # 星星上下浮动相位在每次载入关卡时随机（原版 arc4random()%21 / 10.0 秒 = 0..60 帧）
            starPhase.append(0)
            if k < len(st):
                starX.append(round(float(st[k]["x"]), 3)); starY.append(round(float(st[k]["y"]), 3))
            else:
                starX.append(0); starY.append(0)
        L_p0.append(p0); L_pc.append(len(initPX) - p0 + 1)
        L_c0.append(c0); L_cc.append(len(cA) - c0 + 1)
        L_r0.append(r0); L_rc.append(len(rStart) - r0 + 1)
        L_tail.append(tail)
        # 教程文本：原版中文层（Zh）文本，拉丁用原版 segoeprb.ttf，中文用 iOS 6 黑体近似
        texts = lv["texts"]
        # 中文层文字与灯泡图标重叠时的人工避让偏移（设计像素，右移为正）。
        # 原版 1_2 中文 x=89 导致「尽」字压在 tutorial09 灯泡上（灯泡中心 x=94，
        # 半宽 16.5，文字左缘 x=89 落入灯泡 x 范围 77.5..110.5）。
        # 原版 En/Fr 等语言 x=133+ 不重叠，仅中文层需要右移避让。
        TEXT_X_OVERRIDE = {
            "1_2": 50.0,  # 1_2「尽可能多地收集星星」右移 50px 到灯泡右侧
        }
        for slot, (keys, cxs, cys) in enumerate(
                ((TxtK1, TxtCx1, TxtCy1), (TxtK2, TxtCx2, TxtCy2))):
            key, cx, cy = "", 0.0, 0.0
            if slot < len(texts):
                a = texts[slot]
                img, pad = A.render_text(a["text"], float(a.get("width", 130)), px=2)
                w, h = img.size
                key = "txt_%d_%d" % (li, slot)
                path = os.path.join(HIGH, "images", key + ".png")
                img.save(path, "PNG", optimize=True)
                entries[key] = _text_entry(img)
                images[key] = (path, "image/png")
                # 原版 XML x/y 是文字左上锚点（tutorialText 在原版中由
                # CCTextField 的 position 锚定左上方），cr2d draw() 的 X/Y
                # 是图片中心。换算：中心 = 左上 + 图片宽/高（除以 px=2 得设计像素）
                # 偏移表按关卡名（不是枚举索引 li），否则 build_split 单关导出时
                # li=0 永远匹配不到 1_2 的偏移
                x_adj = float(a["x"]) + TEXT_X_OVERRIDE.get(name, 0.0)
                cx = x_adj + (w / 2.0) / 2.0
                cy = float(a["y"]) + (h / 2.0) / 2.0
            keys.append(key); cxs.append(round(cx, 2)); cys.append(round(cy, 2))
            (TxtSp1 if slot == 0 else TxtSp2).append(
                1 if (slot < len(texts) and int(texts[slot].get("special", 0)) == 1) else 0)
        # 教程图形（虚线/箭头）整幅覆盖层 + 手指初始坐标（special=2 横向滑动）
        signs = lv["signs"]
        signs = [(t, a) for t, a in signs if t != "tutorial10"]
        signs1 = [(t, a) for t, a in signs if int(a.get("special", 0)) != 1]
        signs2 = [(t, a) for t, a in signs if int(a.get("special", 0)) == 1]

        def _overlay(sg, sgkey):
            if not sg:
                return ""
            ov = A.tutorial_overlay_png(sg)
            pp = os.path.join(HIGH, "images", sgkey + ".png")
            ov.save(pp, "PNG", optimize=True)
            entries[sgkey] = {
                "k": 2, "preCutW": ov.width, "preCutH": ov.height,
                "frames": [{"x": 0, "y": 0, "w": ov.width, "h": ov.height, "ox": 0, "oy": 0}],
            }
            images[sgkey] = (pp, "image/png")
            return sgkey

        sgkey = _overlay(signs1, "signs_%d" % li)
        sg2key = _overlay(signs2, "signs2_%d" % li)
        SgK.append(sgkey)
        Sg2K.append(sg2key)
        Sg2X.append(round(float(signs2[0][1]["x"]), 3) if signs2 else 0)
        Sg2Y.append(round(float(signs2[0][1]["y"]), 3) if signs2 else 0)
        hand = next((a for t, a in lv["signs"] if t == "tutorial10"), None)
        HandOn.append(1 if hand else 0)
        HandX.append(round(float(hand["x"]), 3) if hand else 0)
        HandY.append(round(float(hand["y"]), 3) if hand else 0)
        # 原版 special=2 手指时间线 TimelineLoopType=1、loopsLimit=2（3.1s x 2 = 6.2s）；
        # 文字/虚线/手指一起在第二次循环末尾淡出消失。30fps 下总时长 186 帧：
        # 淡入 30 帧(1.0s) + 保持 141 帧 + 淡出 15 帧(0.5s)。
        TutHold.append(141)
        # HUD 左下角关卡标签（iPhone 5 底对齐）
        lab_img, lab_pad = A.hud_label_png(name)
        lw, lh = lab_img.size
        lkey = "lab_%d" % li
        lp = os.path.join(HIGH, "images", lkey + ".png")
        lab_img.save(lp, "PNG", optimize=True)
        entries[lkey] = _text_entry(lab_img)
        images[lkey] = (lp, "image/png")
        LabK.append(lkey)
        LabCx.append(round(4.0 + lw / 4.0, 2))
        LabCy.append(round(A.DESIGN_H - 6.0 - lh / 4.0, 2))
    # 过关标题（中文，与原版黄色字+棕色描边一致）
    timg, _ = A.render_text("太棒了！", 240.0, px=2, size_design=38,
                            color=(255, 240, 130, 255), stroke=(120, 62, 22, 255))
    tpath = os.path.join(HIGH, "images", "title.png")
    timg.save(tpath, "PNG", optimize=True)
    entries["title"] = _text_entry(timg)
    images["title"] = (tpath, "image/png")
    ext_url, bundle_len = finalize_atlas(entries, images)
    print("high atlas entries", len(entries), "bundle bytes", bundle_len)
    P = SB.Project(extensions=["cr2d"], ext_urls={"cr2d": ext_url})
    NP = len(initPX)
    NC = len(cA)
    NR = len(rStart)
    NS = len(starX)
    L_star0 = [1 + 3 * i for i in range(len(LEVELS))]
    print("high data: points", NP, "constraints", NC, "ropes", NR, "stars", NS)

    # ---------------------------------------------- 变量 / 列表 / 广播
    P.gvars([
        ("level", 1), ("state", 0), ("ready", 0),
        ("paused", 0), ("hudWasDown", 0), ("hudAnim", 0), ("hudSlot", -1),
        ("starGot", 0), ("starSnd", "star_1"),
        ("mouseWasDown", 0), ("prevMX", 0), ("prevMY", 0),
        ("swdx", 0), ("swdy", 0), ("swdd", 1), ("amx", 0), ("amy", 0),
        ("mxD", 160), ("myD", 284),
        ("pointCount", 0), ("p0", 1), ("conCount", 0), ("c0", 1),
        ("ropeCount", 0), ("r0", 1), ("tailIdx", 1), ("ji", 1),
        ("tFrame", 0), ("tick", 0), ("tutTick", 0), ("ht", 0), ("hpos", 0), ("cbTick", 0),
        # 第二阶段提示（special=1）：h2On=已满足出现条件，h2Tick=淡入计时，ta2=其透明度
        ("h2On", 0), ("h2Tick", 0), ("h2dx", 0), ("h2dy", 0), ("h2d", 0), ("ta2", 0),
        ("sbPh", 0), ("sbU", 0), ("sbOff", 0),
        ("ta", 1), ("ha", 1), ("hu", 0),
        ("winShown", 0), ("winK", 0), ("winX0", 0), ("winY0", 0),
        # 原版 target 时间线状态：anim=时间线编号，aIdx=时间线内局部帧号，
        # aTick 以 30fps 的 2/3 步进（每 3 帧推进 2 个 0.05s 关键帧 = 20fps）
        ("anim", 0), ("aIdx", 0), ("aTick", 0),
        ("mouthOpen", 0), ("mouthCnt", 0),
        ("blinkTimer", 3), ("blinkOn", 0), ("blinkK", 0),
        ("idlesTimer", 12), ("animPick", 0),
        ("greetDone", 0), ("greetCnt", 0),
        ("gi", 1), ("ci", 1), ("ri", 1), ("si", 0), ("ai", 1), ("bi", 1),
        ("ia", 0), ("ib", 0), ("dx", 0), ("dy", 0), ("dd", 0), ("ff", 0),
        ("kk", 0), ("cn", 0), ("cdx", 0), ("cdy", 0), ("ct", 0), ("cd2", 0),
        ("px2", 0), ("py2", 0),
        ("rj", 1), ("jm", 0), ("an", 1),
        ("bubState", 0), ("bubX", 0), ("bubY", 0), ("bubPop", 0), ("popHit", 0), ("ropeExt", 1),
        ("GDT2", GDT2),
    ])
    for b in ("reset", "win", "lose"):
        P.gbroadcast(b)
    P.glist("initPX", initPX); P.glist("initPY", initPY); P.glist("initInv", initInv)
    P.glist("pX", [0] * NP); P.glist("pY", [0] * NP)
    P.glist("qX", [0] * NP); P.glist("qY", [0] * NP)
    P.glist("inv", [0] * NP)
    P.glist("cA", cA); P.glist("cB", cB); P.glist("cRest", cRest)
    P.glist("cOn", [1] * NC)
    P.glist("rStart", rStart); P.glist("rN", rN); P.glist("rC0", rC0)
    P.glist("rConLast", rConLast); P.glist("rCut", rCut); P.glist("rRest", rRest)
    P.glist("ropeActive", [1] * NR)
    # 原版 Bungee::setCut: cutTime=2.0、forceWhite=1；update 中 cutTime 以 1/s 递减，
    # <1.95 时 removePart 并清 forceWhite；draw alpha = cut==-1||forceWhite ? 1 : cutTime/2。
    # 用剩余帧数 60（30fps × 2s）实现 2s 线性淡出；rHide 对应 hideTailParts。
    P.glist("rCutF", [0] * NR)
    P.glist("rHide", [0] * NR)
    P.glist("hookX", hookX); P.glist("hookY", hookY)
    P.glist("hookVar", [1] * NR)
    # 原版自动绳（radius != -1）：autoRad=触发半径(0=普通固定锚点)、
    # autoAlpha=光圈透明度(初始0.4，挂绳后按 -1.5·dt 淡出)、rDiv=链节点均分分母 count。
    # autoRad 会在光圈淡出结束后被运行时写成 0，因此另存 autoRad0 供重开时恢复。
    P.glist("autoRad0", autoRad)
    P.glist("autoRad", autoRad); P.glist("autoAlpha", autoAlpha)
    P.glist("rDiv", rDiv)
    P.glist("targetX", targetX); P.glist("targetY", targetY)
    P.glist("bubX0", bubX); P.glist("bubY0", bubY)
    P.glist("starX", starX); P.glist("starY", starY); P.glist("starPhase", starPhase)
    P.glist("starFlags", [0] * NS)
    P.glist("fxOn", [0] * 4); P.glist("fxX", [0] * 4); P.glist("fxY", [0] * 4); P.glist("fxT", [0] * 4)
    P.glist("L_p0", L_p0); P.glist("L_pc", L_pc)
    P.glist("L_c0", L_c0); P.glist("L_cc", L_cc)
    P.glist("L_r0", L_r0); P.glist("L_rc", L_rc); P.glist("L_tail", L_tail)
    P.glist("L_star0", L_star0)
    P.glist("TxtK1", TxtK1); P.glist("TxtCx1", TxtCx1); P.glist("TxtCy1", TxtCy1)
    P.glist("TxtK2", TxtK2); P.glist("TxtCx2", TxtCx2); P.glist("TxtCy2", TxtCy2)
    P.glist("SgK", SgK); P.glist("HandOn", HandOn)
    P.glist("Sg2K", Sg2K); P.glist("Sg2X", Sg2X); P.glist("Sg2Y", Sg2Y)
    P.glist("TxtSp1", TxtSp1); P.glist("TxtSp2", TxtSp2)
    P.glist("HandX", HandX); P.glist("HandY", HandY); P.glist("TutHold", TutHold)
    P.glist("LabK", LabK); P.glist("LabCx", LabCx); P.glist("LabCy", LabCy)

    # 舞台空白造型（画面全部由扩展覆盖层绘制）
    P.stage_costumes = [P.costume_png("blank", A.png_bytes(A.button_png("", 1, 1, px=1)), 2, 2, (1, 1))]

    # ---------------------------------------------- setup_level
    reset_body = [
        # 绿旗/R 键不会把 level 恢复成 sb3 保存时的初值；旧版本或异常时序可能留下
        # 0、空值或超过本包关卡数的 level（例如旧推进链遗留的 11）。所有装载入口都
        # 汇聚到 setup_level，因此在这里统一夹回合法槽位，避免用越界索引读空关卡表。
        if_(lt(var("level"), 1), [setv("level", 1)]),
        if_(gt(var("level"), len(LEVELS)), [setv("level", len(LEVELS))]),
        setv("ready", 0),
        setv("pointCount", item("L_pc", var("level"))),
        setv("p0", item("L_p0", var("level"))),
        setv("conCount", item("L_cc", var("level"))),
        setv("c0", item("L_c0", var("level"))),
        setv("ropeCount", item("L_rc", var("level"))),
        setv("r0", item("L_r0", var("level"))),
        setv("tailIdx", item("L_tail", var("level"))),
        setv("gi", var("p0")),
        repeat(var("pointCount"), [
            replace_list("pX", var("gi"), item("initPX", var("gi"))),
            replace_list("pY", var("gi"), item("initPY", var("gi"))),
            replace_list("qX", var("gi"), item("initPX", var("gi"))),
            replace_list("qY", var("gi"), item("initPY", var("gi"))),
            replace_list("inv", var("gi"), item("initInv", var("gi"))),
            chgv("gi", 1),
        ]),
        setv("ci", var("c0")),
        repeat(var("conCount"), [replace_list("cOn", var("ci"), 1), chgv("ci", 1)]),
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            replace_list("rCut", var("ri"), 0),
            replace_list("rCutF", var("ri"), 0),
            replace_list("rHide", var("ri"), 0),
            # 自动绳触发并淡出后 autoRad 会被清零；重开必须先恢复原始半径，
            # 否则下面会把已用完的自动绳误当成普通固定绳重新挂上。
            replace_list("autoRad", var("ri"), item("autoRad0", var("ri"))),
            ifelse(gt(item("autoRad", var("ri")), 0), [
                # 原版自动绳开局不挂绳：关掉该绳全部约束，只画 obj_hook_auto + 半径光圈
                replace_list("ropeActive", var("ri"), 0),
                replace_list("hookVar", var("ri"), 3),
                replace_list("autoAlpha", var("ri"), AUTO_ALPHA),
                setv("ci", item("rC0", var("ri"))),
                repeat(item("rN", var("ri")), [
                    replace_list("cOn", var("ci"), 0),
                    chgv("ci", 1),
                ]),
            ], [
                replace_list("ropeActive", var("ri"), 1),
                # 原版 arc4random()&1 随机 obj_hook_01/02
                replace_list("hookVar", var("ri"), rand(1, 2)),
                replace_list("autoAlpha", var("ri"), 0),
            ]),
            chgv("ri", 1),
        ]),
        setv("si", item("L_star0", var("level"))),
        repeat(3, [
            replace_list("starFlags", var("si"), 0),
            # 原版 Star 位置时间线随机相移 0.0~2.0s（步长 0.1s = 3 帧 @30fps）
            replace_list("starPhase", var("si"), mul(rand(0, 20), 3)),
            chgv("si", 1),
        ]),
        setv("fi", 1),
        repeat(3, [replace_list("fxOn", var("fi"), 0), chgv("fi", 1)]),
        ifelse(lt(item("bubX0", var("level")), 9000), [
            setv("bubState", 1),
            setv("bubX", item("bubX0", var("level"))),
            setv("bubY", item("bubY0", var("level"))),
        ], [
            setv("bubState", 0), setv("bubX", 0), setv("bubY", 0),
        ]),
        setv("bubPop", 0), setv("popHit", 0),
        setv("state", 0), setv("starGot", 0), setv("starSnd", "star_1"),
        setv("tutTick", 0), setv("ht", 0), setv("hpos", 0), setv("cbTick", 0),
        setv("h2On", 0), setv("h2Tick", 0), setv("ta2", 0),
        setv("winShown", 0), setv("winK", 0), setv("winX0", 0), setv("winY0", 0),
        setv("tFrame", 0),
        setv("anim", 0), setv("aIdx", 0), setv("aTick", 0),
        setv("mouthOpen", 0), setv("mouthCnt", 0),
        setv("blinkTimer", 3), setv("blinkOn", 0), setv("blinkK", 0),
        setv("idlesTimer", rand(5, 20)),
        if_(eq(var("greetDone"), 0), [setv("greetCnt", 39)]),
        setv("mouseWasDown", 0),
        setv("paused", 0),
        setv("hudAnim", 0), setv("hudSlot", -1),
        setv("ready", 1),
    ]

    # 原版 Star 位置时间线（Timeline ID 0，2.0s 循环，30fps=60 帧）：
    # y: 基准 → 0.5s 上移（ease-out: 2u-u²）→ 1.0s 回基准（ease-in）
    #    → 1.5s 下移（ease-out）→ 2.0s 回基准（ease-in）。
    # Star.c 关键帧幅度 6 为 Retina 世界像素；Retina 世界坐标是逻辑设计坐标的 2 倍
    # （GameScene show 中 d12=2），故设计坐标幅度为 6/2=3px。
    # 合并为一个周期函数：前半周期 y=base-3*u*(2-u)，后半周期 y=base+3*u*(2-u)，u∈[0,2]。
    def star_bob(si_expr, amp=3.0):
        return [
            setv("sbPh", mod(add(var("tick"), item("starPhase", si_expr)), 60)),
            ifelse(lt(var("sbPh"), 30), [
                setv("sbU", div(var("sbPh"), 15)),
                setv("sbOff", mul(num(-amp), mul(var("sbU"), sub(2, var("sbU"))))),
            ], [
                setv("sbU", div(sub(var("sbPh"), 30), 15)),
                setv("sbOff", mul(num(amp), mul(var("sbU"), sub(2, var("sbU"))))),
            ]),
        ]

    def pair_indices():
        return [
            setv("ai", add(item("rStart", var("ri")), var("si"))),
            ifelse(eq(var("si"), sub(item("rN", var("ri")), 1)),
                   [setv("bi", var("tailIdx"))],
                   [setv("bi", add(var("ai"), 1))]),
        ]

    integrate = [
        # 绳索长度恒为原版值（不因泡泡托举而伸长）：1-5 里右侧绳长 140、锚点 (219,252)，
        # 绳长+末端余量后糖果最远只能升到 y≈82，正好停在 tutorial05 光圈 (218,78) 与
        # 第三颗星 (217,74) 上。之前为了「够到顶部星星」把绳伸长 30%，反而让糖果冲到 y≈19，
        # 既吃不到星星，也和原版提示位置错开。
        setv("ropeExt", 1),
        setv("gi", var("p0")),
        repeat(var("pointCount"), [
            if_(gt(item("inv", var("gi")), 0), [
                ifelse(and_(eq(var("gi"), var("tailIdx")), eq(var("bubState"), 2)), [
                    # 原版泡泡冲量：先做正常 Verlet 积分（保留入泡时的下落动量与重力），
                    # 再按原版 applyImpulse 施加速度阻尼 -v/20 与向上 -9 设计px/s
                    setv("dx", item("pX", var("gi"))),
                    setv("dy", item("pY", var("gi"))),
                    setv("px2", sub(mul(var("dx"), 2), item("qX", var("gi")))),
                    setv("py2", add(sub(mul(var("dy"), 2), item("qY", var("gi"))), var("GDT2"))),
                    replace_list("pX", var("gi"),
                                 sub(var("px2"),
                                     mul(sub(var("px2"), var("dx")), BUB_DRAG))),
                    replace_list("pY", var("gi"),
                                 sub(sub(var("py2"),
                                         mul(sub(var("py2"), var("dy")), BUB_DRAG)),
                                     BUB_UP * DT)),
                    replace_list("qX", var("gi"), var("dx")),
                    replace_list("qY", var("gi"), var("dy")),
                ], [
                    setv("dx", item("pX", var("gi"))),
                    setv("dy", item("pY", var("gi"))),
                    replace_list("pX", var("gi"), sub(mul(var("dx"), 2), item("qX", var("gi")))),
                    replace_list("pY", var("gi"),
                                 add(sub(mul(var("dy"), 2), item("qY", var("gi"))), var("GDT2"))),
                    replace_list("qX", var("gi"), var("dx")),
                    replace_list("qY", var("gi"), var("dy")),
                ]),
            ]),
            chgv("gi", 1),
        ]),
    ]
    # 原版 Bungee::strengthen：从锚点向每个非尾点加 type1 最大长度约束，
    # restLength = 局部序号 * 31.5 设计px（HD 63 / 2）；锚点固定等价于夹回圆内。
    # 切绳后只保留锚点侧（未断开段）的径向约束，尾段与糖果一起自由下落。
    radial = [
        # 泡泡戳破后绳索已解除，不再施加锚点径向约束
        if_(lt(var("bubState"), 3), [
            setv("ri", var("r0")),
            repeat(var("ropeCount"), [
                ifelse(eq(item("rCut", var("ri")), 0),
                       [setv("jm", sub(item("rN", var("ri")), 1))],
                       [setv("jm", sub(item("rCut", var("ri")), 1))]),
                if_(gt(var("jm"), 0), [
                    setv("an", item("rStart", var("ri"))),
                    setv("rj", 1),
                    repeat(var("jm"), [
                        setv("gi", add(var("an"), var("rj"))),
                        if_(gt(item("inv", var("gi")), 0), [
                            setv("dx", sub(item("pX", var("gi")), item("pX", var("an")))),
                            setv("dy", sub(item("pY", var("gi")), item("pY", var("an")))),
                            setv("dd", sqrt(add(mul(var("dx"), var("dx")), mul(var("dy"), var("dy"))))),
                            setv("kk", mul(mul(var("rj"), item("rRest", var("ri"))), var("ropeExt"))),
                            if_(gt(var("dd"), var("kk")), [
                                setv("ff", div(var("kk"), var("dd"))),
                                replace_list("pX", var("gi"),
                                             add(item("pX", var("an")), mul(var("dx"), var("ff")))),
                                replace_list("pY", var("gi"),
                                             add(item("pY", var("an")), mul(var("dy"), var("ff")))),
                            ]),
                        ]),
                        chgv("rj", 1),
                    ]),
                ]),
                chgv("ri", 1),
            ]),
        ]),
    ]
    relax = [
        repeat(RELAX, [
            setv("ci", var("c0")),
            repeat(var("conCount"), [
                if_(eq(item("cOn", var("ci")), 1), [
                    setv("ai", item("cA", var("ci"))),
                    setv("bi", item("cB", var("ci"))),
                    setv("ia", item("inv", var("ai"))),
                    setv("ib", item("inv", var("bi"))),
                    if_(gt(add(var("ia"), var("ib")), 0), [
                        setv("dx", sub(item("pX", var("bi")), item("pX", var("ai")))),
                        setv("dy", sub(item("pY", var("bi")), item("pY", var("ai")))),
                        setv("dd", sqrt(add(mul(var("dx"), var("dx")), mul(var("dy"), var("dy"))))),
                        setv("kk", mul(item("cRest", var("ci")), var("ropeExt"))),
                        # 原版 Bungee roll 用 type=0 等长约束：d<rest 也修正（双向），不是只防拉长的单向绳
                        if_(gt(absv(sub(var("dd"), var("kk"))), 0.0001), [
                            setv("ff", div(sub(var("dd"), var("kk")),
                                          mul(mul(0.5, add(add(var("dd"), 1),
                                                            absv(sub(var("dd"), 1)))),
                                              add(var("ia"), var("ib"))))),
                            if_(gt(var("ia"), 0), [
                                replace_list("pX", var("ai"),
                                             add(item("pX", var("ai")), mul(mul(var("ia"), var("ff")), var("dx")))),
                                replace_list("pY", var("ai"),
                                             add(item("pY", var("ai")), mul(mul(var("ia"), var("ff")), var("dy")))),
                            ]),
                            if_(gt(var("ib"), 0), [
                                replace_list("pX", var("bi"),
                                             sub(item("pX", var("bi")), mul(mul(var("ib"), var("ff")), var("dx")))),
                                replace_list("pY", var("bi"),
                                             sub(item("pY", var("bi")), mul(mul(var("ib"), var("ff")), var("dy")))),
                            ]),
                        ]),
                    ]),
                ]),
                chgv("ci", 1),
            ]),
        ]),
    ]
    # 原版每帧约 60Hz：每帧执行 2 个物理子步，每子步各 30 轮等长链约束松弛
    physics = [repeat(SUBSTEPS, integrate + relax)]
    # 泡泡托举时糖果受持续向上冲量，绳索只能靠有限的松弛轮数追回来，稳定状态会
    # 略微越过绳长上限。原版 Bungee 的径向约束（锚点 → 第 j 个节点 = rj × 31.5）
    # 本就给出这条硬上限，这里只在托举期按同一公式把糖果尾巴夹回绳长内，
    # 让它停在原版的停点上。
    carry_clamp = [
        if_(eq(var("bubState"), 2), [
            setv("ri", var("r0")),
            repeat(var("ropeCount"), [
                if_(eq(item("rCut", var("ri")), 0), [
                    setv("an", item("rStart", var("ri"))),
                    setv("dx", sub(item("pX", var("tailIdx")), item("pX", var("an")))),
                    setv("dy", sub(item("pY", var("tailIdx")), item("pY", var("an")))),
                    setv("dd", sqrt(add(mul(var("dx"), var("dx")), mul(var("dy"), var("dy"))))),
                    setv("kk", add(mul(sub(item("rN", var("ri")), 1), item("rRest", var("ri"))),
                                   item("cRest", item("rConLast", var("ri"))))),
                    if_(gt(var("dd"), var("kk")), [
                        setv("ji", div(var("kk"), var("dd"))),
                        replace_list("pX", var("tailIdx"),
                                     add(item("pX", var("an")), mul(var("dx"), var("ji")))),
                        replace_list("pY", var("tailIdx"),
                                     add(item("pY", var("an")), mul(var("dy"), var("ji")))),
                    ]),
                ]),
                chgv("ri", 1),
            ]),
        ]),
    ]
    mouse_read = [
        setv("mxD", ex("cr2d_mouseX")),
        setv("myD", ex("cr2d_mouseY")),
        setv("popHit", 0),
    ]
    # 原版自动绳（1-10 的 radius=45 锚点）：开局不挂绳；糖果进入 radius+15 设计px 内时
    # 新建 Bungee（andLength = radius+15），并让光圈 radiusAlpha 以 1.5*dt 淡出，
    # 淡尽即 radius=-1（转为普通固定锚点，断后不再重生）。原版每 60Hz 物理步执行一次，
    # 这里在每帧 step 之前检查（等价且不改变 step 的 14 段结构）。
    auto_grab = [
        if_(and_(eq(var("paused"), 0), eq(var("state"), 0)), [
            setv("ri", var("r0")),
            repeat(var("ropeCount"), [
                if_(gt(item("autoRad", var("ri")), 0), [
                    ifelse(eq(item("ropeActive", var("ri")), 1), [
                        # 已挂绳：光圈淡出
                        if_(gt(item("autoAlpha", var("ri")), 0), [
                            replace_list("autoAlpha", var("ri"),
                                         sub(item("autoAlpha", var("ri")), AUTO_FADE)),
                            if_(not_(gt(item("autoAlpha", var("ri")), 0)), [
                                replace_list("autoAlpha", var("ri"), 0),
                                replace_list("autoRad", var("ri"), 0),
                            ]),
                        ]),
                    ], [
                        # 未挂绳：检测糖果是否进入触发圆
                        setv("dx", sub(item("pX", var("tailIdx")), item("hookX", var("ri")))),
                        setv("dy", sub(item("pY", var("tailIdx")), item("hookY", var("ri")))),
                        setv("dd", add(item("autoRad", var("ri")), AUTO_DELTA)),
                        if_(lt(add(mul(var("dx"), var("dx")), mul(var("dy"), var("dy"))),
                              mul(var("dd"), var("dd"))), [
                            replace_list("rCut", var("ri"), 0),
                            replace_list("rCutF", var("ri"), 0),
                            replace_list("rHide", var("ri"), 0),
                            # 启用该绳全部约束
                            setv("ci", item("rC0", var("ri"))),
                            repeat(item("rN", var("ri")), [
                                replace_list("cOn", var("ci"), 1),
                                chgv("ci", 1),
                            ]),
                            # 锚点归位
                            replace_list("pX", item("rStart", var("ri")), item("hookX", var("ri"))),
                            replace_list("pY", item("rStart", var("ri")), item("hookY", var("ri"))),
                            replace_list("qX", item("rStart", var("ri")), item("hookX", var("ri"))),
                            replace_list("qY", item("rStart", var("ri")), item("hookY", var("ri"))),
                            replace_list("inv", item("rStart", var("ri")), 0),
                            # 中间节点按原版 roll 沿锚点→糖果均分（j/count），速度清零
                            setv("gi", add(item("rStart", var("ri")), 1)),
                            setv("cn", sub(item("rN", var("ri")), 1)),
                            setv("rj", 1),
                            repeat(var("cn"), [
                                setv("an", div(var("rj"), item("rDiv", var("ri")))),
                                replace_list("pX", var("gi"),
                                             add(item("hookX", var("ri")), mul(var("dx"), var("an")))),
                                replace_list("pY", var("gi"),
                                             add(item("hookY", var("ri")), mul(var("dy"), var("an")))),
                                replace_list("qX", var("gi"), item("pX", var("gi"))),
                                replace_list("qY", var("gi"), item("pY", var("gi"))),
                                replace_list("inv", var("gi"), 50),
                                chgv("gi", 1), chgv("rj", 1),
                            ]),
                            replace_list("ropeActive", var("ri"), 1),
                            play_sound("rope_get"),
                        ]),
                    ]),
                ]),
                chgv("ri", 1),
            ]),
        ]),
    ]
    bubble_capture = [
        if_(eq(var("bubState"), 1), [
            # 原版吸附判定：以泡泡为心的方形 AABB（半边长 30 设计px）
            if_(and_(lt(absv(sub(item("pX", var("tailIdx")), var("bubX"))), BUB_HALF),
                     lt(absv(sub(item("pY", var("tailIdx")), var("bubY"))), BUB_HALF)), [
                setv("bubState", 2),
                setv("bubX", item("pX", var("tailIdx"))),
                setv("bubY", item("pY", var("tailIdx"))),
                play_sound("bubble"),
            ]),
        ]),
        if_(eq(var("bubState"), 2), [
            setv("bubX", item("pX", var("tailIdx"))),
            setv("bubY", item("pY", var("tailIdx"))),
        ]),
        if_(and_(and_(mdown(), eq(var("mouseWasDown"), 0)),
                 or_(eq(var("bubState"), 1), eq(var("bubState"), 2))), [
            # 原版 handleBubbleTouch：点击点落在泡泡方形 AABB（±30 设计px）内即戳破
            if_(and_(lt(absv(sub(var("mxD"), var("bubX"))), BUB_HALF),
                     lt(absv(sub(var("myD"), var("bubY"))), BUB_HALF)), [
                # 原版 popBubble: 只解绑糖果与泡泡并播破裂动画，不碰绳子：
                # 绳仍连着糖果（1-5 里正是靠右绳摆回 OmNom 嘴边），
                # 过关时 gameWon -> releaseAllRopes: -> setCut 才解绳（见 collide 段）。
                setv("bubState", 3), setv("bubPop", 0), setv("popHit", 1),
                play_sound("bubble_break"),
            ]),
        ]),
    ]
    cut_block = [
        if_(and_(mdown(), eq(var("popHit"), 0)), [
            # 必须按住并滑动（不能只点一下/按住不动）；用滑动轨迹线段检测是否扫过绳子中点
            if_(and_(eq(var("mouseWasDown"), 1),
                     gt(dist2(var("mxD"), var("myD"), var("prevMX"), var("prevMY")), 4)), [
                setv("swdx", sub(var("mxD"), var("prevMX"))),
                setv("swdy", sub(var("myD"), var("prevMY"))),
                setv("swdd", add(mul(var("swdx"), var("swdx")),
                                 mul(var("swdy"), var("swdy")))),
                setv("ri", var("r0")),
                repeat(var("ropeCount"), [
                    if_(eq(item("ropeActive", var("ri")), 1), [
                        setv("si", 0),
                        repeat(item("rN", var("ri")), pair_indices() + [
                            # 原版用手指滑动线段与每段绳子做精确线段相交判定；
                            # 不再用“中点附近半径”判定，避免划过糖果附近凭空切绳。
                            *_seg_prep(
                                item("pX", var("ai")), item("pY", var("ai")),
                                item("pX", var("bi")), item("pY", var("bi")),
                                var("prevMX"), var("prevMY"), var("mxD"), var("myD")),
                            if_(_seg_hit(
                                item("pX", var("ai")), item("pY", var("ai")),
                                item("pX", var("bi")), item("pY", var("bi")),
                                var("prevMX"), var("prevMY"), var("mxD"), var("myD")), [
                                # 在命中的分段 si 处切断：断开该约束，记录切点，
                                # 非尾点改为原版 removePart 的近无质量(weight 1e-5 -> inv 1e5)
                                replace_list("ropeActive", var("ri"), 0),
                                replace_list("rCut", var("ri"), add(var("si"), 1)),
                                replace_list("rCutF", var("ri"), 60),
                                replace_list("cOn", add(item("rC0", var("ri")), var("si")), 0),
                                if_(gt(item("rN", var("ri")), 1), [
                                    setv("gi", add(item("rStart", var("ri")), 1)),
                                    repeat(sub(item("rN", var("ri")), 1), [
                                        replace_list("inv", var("gi"), 100000),
                                        chgv("gi", 1),
                                    ]),
                                ]),
                                setv("cutSnd", join("rope_bleak_", rand(1, 4))),
                                play_sound(var("cutSnd", string=True)),
                            ]),
                            chgv("si", 1),
                        ]),
                    ]),
                    chgv("ri", 1),
                ]),
            ]),
        ]),
        ifelse(mdown(), [setv("mouseWasDown", 1)], [setv("mouseWasDown", 0)]),
        setv("prevMX", var("mxD")),
        setv("prevMY", var("myD")),
    ]
    collide = [
        setv("si", item("L_star0", var("level"))),
        repeat(3, [
            if_(eq(item("starFlags", var("si")), 0), [
                *star_bob(var("si")),
                setv("cd2", dist2(item("pX", var("tailIdx")), item("pY", var("tailIdx")),
                                  item("starX", var("si")),
                                  add(item("starY", var("si")), var("sbOff")))),
                if_(lt(var("cd2"), STAR_R * STAR_R), [
                    replace_list("starFlags", var("si"), 1),
                    # 原版吃星特效：obj_star_disappear 在星星当前位置播放（帧0..12，0.05s/帧）
                    setv("fxSlot", add(sub(var("si"), item("L_star0", var("level"))), 1)),
                    replace_list("fxOn", var("fxSlot"), 1),
                    replace_list("fxX", var("fxSlot"), item("starX", var("si"))),
                    replace_list("fxY", var("fxSlot"),
                                 add(item("starY", var("si")), var("sbOff"))),
                    replace_list("fxT", var("fxSlot"), var("tick")),
                    chgv("starGot", 1),
                    setv("hudSlot", sub(var("starGot"), 1)),
                    setv("hudAnim", 12),
                    # 原版 GameScene: playSound(starsCollected + 0x3b) -> 第1/2/3颗依次 star_1/2/3
                    setv("starSnd", join("star_", add(mod(sub(var("starGot"), 1), 3), 1))),
                    play_sound(var("starSnd", string=True)),
                ]),
            ]),
            chgv("si", 1),
        ]),
        setv("cd2", dist2(item("pX", var("tailIdx")), item("pY", var("tailIdx")),
                          item("targetX", var("level")), item("targetY", var("level")))),
        # 原版 canOpenMouth / canCloseMouth：糖果距 target < 100 像素张嘴（timeline 7），
        # 张嘴计时 1 秒（30 帧）递减；计时结束且糖果离开 100 像素后闭嘴（timeline 8 -> 4 -> 0）
        ifelse(eq(var("mouthOpen"), 0), [
            if_(lt(var("cd2"), 100 * 100), [
                setv("mouthOpen", 1), setv("mouthCnt", 30),
                setv("anim", 7), setv("aIdx", 0), setv("tFrame", 32), setv("aTick", 0),
                play_sound("monster_open"),
            ]),
        ], [
            setv("mouthCnt", sub(var("mouthCnt"), 1)),
            if_(lt(var("mouthCnt"), 1), [
                ifelse(gt(var("cd2"), 100 * 100), [
                    setv("mouthOpen", 0),
                    setv("anim", 8), setv("aIdx", 0), setv("tFrame", 41), setv("aTick", 0),
                    play_sound("monster_close"),
                ], [
                    setv("mouthCnt", 30),
                ]),
            ]),
        ]),
        ifelse(lt(var("cd2"), 30 * 30), [
            # 原版 gameWon -> releaseAllRopes(0)：已切绳立即 hideTailParts=1；
            # 未切绳 setCut(parts.count-2)（靠糖端断一节），统一 2s 淡出。
            setv("ri", var("r0")),
            repeat(var("ropeCount"), [
                ifelse(and_(eq(item("rCut", var("ri")), 0),
                            eq(item("ropeActive", var("ri")), 1)), [
                    replace_list("ropeActive", var("ri"), 0),
                    replace_list("rCut", var("ri"), sub(item("rN", var("ri")), 1)),
                    replace_list("rCutF", var("ri"), 60),
                    replace_list("rHide", var("ri"), 0),
                    replace_list("cOn",
                                 add(item("rC0", var("ri")),
                                     sub(item("rN", var("ri")), 2)), 0),
                    if_(gt(item("rN", var("ri")), 1), [
                        setv("gi", add(item("rStart", var("ri")), 1)),
                        repeat(sub(item("rN", var("ri")), 1), [
                            replace_list("inv", var("gi"), 100000),
                            chgv("gi", 1),
                        ]),
                    ]),
                ], [
                    replace_list("rHide", var("ri"), 1),
                ]),
                chgv("ri", 1),
            ]),
            # 原版 gameWon：若 candyBubble != nil 立即 popBubble_(candyBubble) ——
            # 解绑糖果并播放破裂动画/音效（GameScene.c 5970-5972），
            # 不能让泡泡在吃掉糖果后继续挂着或继续托举（1-9 升到 target 时）。
            if_(eq(var("bubState"), 2), [
                setv("bubState", 3), setv("bubPop", 0), setv("popHit", 1),
                play_sound("bubble_break"),
            ]),
            setv("winX0", item("pX", var("tailIdx"))),
            setv("winY0", item("pY", var("tailIdx"))),
            setv("winK", 0),
            setv("state", 1), broadcast("win"),
        ], [
            if_(or_(or_(lt(item("pY", var("tailIdx")), -30),
                        gt(item("pX", var("tailIdx")), 370)),
                    or_(lt(item("pX", var("tailIdx")), -50),
                        gt(item("pY", var("tailIdx")), 530))), [
                setv("state", 2), broadcast("lose"),
            ]),
        ]),
    ]

    # ---------------------------------------------- render（每帧绘制）
    def draw(key, frame, x, y, scale=1, rot=0, blend=0, alpha=1):
        return ext_cmd("cr2d_draw", {
            "KEY": key_input(key),
            "FRAME": arg(frame), "X": arg(x), "Y": arg(y),
            "SCALE": arg(scale), "ROT": arg(rot), "BLEND": arg(blend),
            "ALPHA": arg(alpha),
        })

    render = [
        if_(eq(var("paused"), 0), [chgv("tick", 1)]),
        ext_cmd("cr2d_begin", {}),
        draw("bg_screen", 0, 160, 284),
        # 原版 draw 顺序：support 先于 target，且与 target 中心坐标相同
        # 关卡世界 320x480 在 iPhone 5 上整体下移 WOFF 居中
        draw("support", 0, item("targetX", var("level")), add(item("targetY", var("level")), WOFF)),
        draw("omnom", var("tFrame"), item("targetX", var("level")), add(item("targetY", var("level")), WOFF)),
        # 原版 blink 子动画覆层：帧序列 [54,55,55,55]，每帧 0.05s
        if_(eq(var("blinkOn"), 1), [
            ifelse(eq(var("blinkK"), 0), [
                draw("omnom", 54, item("targetX", var("level")), add(item("targetY", var("level")), WOFF)),
            ], [
                draw("omnom", 55, item("targetX", var("level")), add(item("targetY", var("level")), WOFF)),
            ]),
        ]),
        # 原版 tutorials 数组（TutorialText 教程文本）紧跟 target 之后绘制，
        # 位于 bungees(绳索/挂钩)/stars/candy 之下；所有教程元素共用同一显隐：
        # 0→1(1.0s) 淡入，保持到 5.7s，最后 0.5s 与第二次循环的手指一起淡出(共 6.2s)。
        # 例外：XML 里 special="1" 的教程元素属于「第二阶段提示」（1_5 的「用手指戳破泡泡」
        # 文本 + tutorial05 光圈）。原版触发条件在 GameScene::simulationUpdate：
        #   special == 1 && <标志位> == 0 && candyBubble != nil && candy.y < 100 && candy.x > 200
        # （100/200 为 320×480 基准常量，高分辨率设备按 2×/4× 放大），成立那一刻把 special
        # 清零并对 special==1 的教程调用 playTimeline:0，因此只播一次。
        # 注意不是一进泡泡就提示：要等泡泡托着糖果升到接近最高点（本关绳长决定停点 y≈74.5，
        # 所以在 y 刚跌破 100 时触发）；光圈位置就是 XML 写的 (218,78)，不跟随泡泡。
        # 时间线（原版 timeline 0 的 4 个关键帧）：淡入 1.0s → 保持 10.0s → 淡出 0.5s。
        setv("ta2", 0),
        if_(and_(not_(eq(item("Sg2K", var("level")), "")), eq(var("winShown"), 0)), [
            if_(and_(eq(var("bubState"), 2),
                     and_(lt(item("pY", var("tailIdx")), 100),
                          gt(item("pX", var("tailIdx")), 200))), [
                setv("h2On", 1),
            ]),
            if_(eq(var("h2On"), 1), [
                chgv("h2Tick", 1),
                ifelse(lt(var("h2Tick"), 30), [
                    setv("ta2", div(var("h2Tick"), 30)),
                ], [
                    ifelse(lt(var("h2Tick"), 330), [
                        setv("ta2", 1),
                    ], [
                        ifelse(lt(var("h2Tick"), 345), [
                            setv("ta2", div(sub(345, var("h2Tick")), 15)),
                        ], [
                            setv("h2On", 2),
                        ]),
                    ]),
                ]),
            ]),
        ]),
        if_(and_(eq(var("winShown"), 0),
                 lt(var("tutTick"), add(45, item("TutHold", var("level"))))), [
            ifelse(lt(var("tutTick"), 30), [
                setv("ta", div(var("tutTick"), 30)),
            ], [
                ifelse(gt(var("tutTick"), add(30, item("TutHold", var("level")))), [
                    setv("ta", div(sub(add(45, item("TutHold", var("level"))),
                                       var("tutTick")), 15)),
                ], [
                    setv("ta", 1),
                ]),
            ]),
            if_(and_(not_(eq(item("TxtK1", var("level")), "")),
                     eq(item("TxtSp1", var("level")), 0)), [
                draw(item("TxtK1", var("level")), 0,
                     item("TxtCx1", var("level")), add(item("TxtCy1", var("level")), WOFF),
                     alpha=var("ta")),
            ]),
            if_(and_(not_(eq(item("TxtK2", var("level")), "")),
                     eq(item("TxtSp2", var("level")), 0)), [
                draw(item("TxtK2", var("level")), 0,
                     item("TxtCx2", var("level")), add(item("TxtCy2", var("level")), WOFF),
                     alpha=var("ta")),
            ]),
        ]),
        # 第二阶段提示文本（special=1）：随光圈一起出现，透明度 ta2 由泡泡位置驱动
        if_(gt(var("ta2"), 0), [
            if_(and_(not_(eq(item("TxtK1", var("level")), "")),
                     eq(item("TxtSp1", var("level")), 1)), [
                draw(item("TxtK1", var("level")), 0,
                     item("TxtCx1", var("level")), add(item("TxtCy1", var("level")), WOFF),
                     alpha=var("ta2")),
            ]),
            if_(and_(not_(eq(item("TxtK2", var("level")), "")),
                     eq(item("TxtSp2", var("level")), 1)), [
                draw(item("TxtK2", var("level")), 0,
                     item("TxtCx2", var("level")), add(item("TxtCy2", var("level")), WOFF),
                     alpha=var("ta2")),
            ]),
        ]),
        # 教程手指（tutorial10 special=2）：按用户确认的层级位于糖果/绳索下方
        # 独立时间线（循环 3.1s=93 帧）：颜色轨 0.5s 淡入 → 保持到 2.6s → 0.5s 淡出；
        # 位置轨：x 停留到 1.5s → 1.5~2.0s 缓入移到 x+115 → 2.0~2.5s 缓出移到 x+220；rotation=10°
        if_(and_(and_(eq(item("HandOn", var("level")), 1), eq(var("winShown"), 0)),
                 lt(var("tutTick"), add(45, item("TutHold", var("level"))))), [
            setv("ht", mod(var("tutTick"), 93)),
            ifelse(lt(var("ht"), 45), [
                setv("hpos", item("HandX", var("level"))),
            ], [
                ifelse(lt(var("ht"), 60), [
                    setv("hu", div(sub(var("ht"), 45), 15)),
                    setv("hpos", add(item("HandX", var("level")),
                                     mul(115, mul(var("hu"), var("hu"))))),
                ], [
                    ifelse(lt(var("ht"), 75), [
                        setv("hu", div(sub(var("ht"), 60), 15)),
                        setv("hpos", add(add(item("HandX", var("level")), 115),
                                         mul(105, mul(var("hu"), sub(2, var("hu")))))),
                    ], [
                        setv("hpos", add(item("HandX", var("level")), 220)),
                    ]),
                ]),
            ]),
            ifelse(lt(var("ht"), 15), [
                setv("ha", div(var("ht"), 15)),
            ], [
                ifelse(gt(var("ht"), 78), [
                    setv("ha", div(sub(93, var("ht")), 15)),
                ], [
                    setv("ha", 1),
                ]),
            ]),
            draw("tut_hand", 0, var("hpos"), add(item("HandY", var("level")), WOFF),
                 rot=10, alpha=var("ha")),
        ]),
        # 原版 GameScene draw：先遍历 Grab::drawBack 绘制钉子底图（在绳索下面）
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            ifelse(eq(item("hookVar", var("ri")), 3), [
                # 原版 Grab::drawBack：自动绳底图 obj_hook_auto + 半径光圈（淡出前）
                draw("hookA", 0, item("hookX", var("ri")), add(item("hookY", var("ri")), WOFF)),
                if_(gt(item("autoAlpha", var("ri")), 0), [
                    ext_cmd("cr2d_ring", {
                        "X": item("hookX", var("ri")),
                        "Y": add(item("hookY", var("ri")), WOFF),
                        "R": item("autoRad", var("ri")),
                        "W": 2.5, "ALPHA": item("autoAlpha", var("ri")),
                    }),
                ]),
            ], [
                ifelse(eq(item("hookVar", var("ri")), 1), [
                    draw("hook", 0, item("hookX", var("ri")), add(item("hookY", var("ri")), WOFF)),
                ], [
                    draw("hook2", 0, item("hookX", var("ri")), add(item("hookY", var("ri")), WOFF)),
                ]),
            ]),
            chgv("ri", 1),
        ]),
        # 绳索（原版 FUN_00072cd8：顶点色 rgb(77,50,31)、3px 线宽；setCut 后
        # alpha = cutTime/2 在 2s 内线性淡出到 0；gameWon 时已切绳的尾段立即隐藏）
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            ifelse(eq(item("ropeActive", var("ri")), 1), [
                ext_cmd("cr2d_rope", {
                    "LX": txt("pX"), "LY": txt("pY"),
                    "START": item("rStart", var("ri")),
                    "COUNT": item("rN", var("ri")),
                    "TAILIDX": var("tailIdx"), "OFFSET": WOFF, "EXTEND": 0, "WIDTH": 3.0,
                    "ALPHA": 1,
                }),
            ], [
                if_(gt(item("rCutF", var("ri")), 0), [
                    # 锚点侧：原版 removePart 在断口补的新点（restLength 30）用 30px 延长近似
                    ext_cmd("cr2d_rope", {
                        "LX": txt("pX"), "LY": txt("pY"),
                        "START": item("rStart", var("ri")),
                        "COUNT": item("rCut", var("ri")),
                        "TAILIDX": 0, "OFFSET": WOFF, "EXTEND": 30, "WIDTH": 3.0,
                        "ALPHA": div(item("rCutF", var("ri")), 60),
                    }),
                    if_(and_(lt(item("rCut", var("ri")), item("rN", var("ri"))),
                             eq(item("rHide", var("ri")), 0)), [
                        ext_cmd("cr2d_rope", {
                            "LX": txt("pX"), "LY": txt("pY"),
                            "START": add(item("rStart", var("ri")), item("rCut", var("ri"))),
                            "COUNT": sub(item("rN", var("ri")), item("rCut", var("ri"))),
                            "TAILIDX": var("tailIdx"), "OFFSET": WOFF, "EXTEND": 0, "WIDTH": 3.0,
                            "ALPHA": div(item("rCutF", var("ri")), 60),
                        }),
                    ]),
                    if_(eq(var("paused"), 0), [
                        replace_list("rCutF", var("ri"), sub(item("rCutF", var("ri")), 1)),
                    ]),
                ]),
            ]),
            chgv("ri", 1),
        ]),
        # 原版 Grab::draw：绳索之后绘制钉子前景高光（压在绳头之上）
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            ifelse(eq(item("hookVar", var("ri")), 3), [
                draw("hookA", 1, item("hookX", var("ri")), add(item("hookY", var("ri")), WOFF)),
            ], [
                ifelse(eq(item("hookVar", var("ri")), 1), [
                    draw("hook", 1, item("hookX", var("ri")), add(item("hookY", var("ri")), WOFF)),
                ], [
                    draw("hook2", 1, item("hookX", var("ri")), add(item("hookY", var("ri")), WOFF)),
                ]),
            ]),
            chgv("ri", 1),
        ]),
        # 星星（原版 bungees 之后、candy 之前绘制）
        setv("si", item("L_star0", var("level"))),
        repeat(3, [
            if_(and_(eq(item("starFlags", var("si")), 0), not_(eq(var("state"), 1))), [
                *star_bob(var("si")),
                # 底层光晕帧0 + 上层旋转星体；普通 alpha（JPEG RGB + 原版 alpha 蒙版）
                draw("star", 0, item("starX", var("si")),
                     add(add(item("starY", var("si")), var("sbOff")), WOFF)),
                # 原版 idle 动画帧 1..18，0.05s/帧（20fps，30fps 下每 1.5 帧推进一帧）
                draw("star", add(mod(floorv(div(var("tick"), 1.5)), 18), 1),
                     item("starX", var("si")),
                     add(add(item("starY", var("si")), var("sbOff")), WOFF)),
            ]),
            chgv("si", 1),
        ]),
        # 糖果（原版 scale 0.71；过关后 0.1s 内吸入 Om Nom 嘴中并缩小消失）
        ifelse(eq(var("state"), 1), [
            if_(lt(var("winK"), 3), [
                draw("candy", 0,
                     add(var("winX0"), mul(div(var("winK"), 3),
                                           sub(item("targetX", var("level")), var("winX0")))),
                     add(add(var("winY0"), mul(div(var("winK"), 3),
                                               sub(add(item("targetY", var("level")), 10),
                                                   var("winY0")))), WOFF),
                     scale=mul(0.71, sub(1, div(var("winK"), 3)))),
            ]),
        ], [
            draw("candy", 0, item("pX", var("tailIdx")),
                 add(item("pY", var("tailIdx")), WOFF), scale=0.71),
            # 原版 doCandyBlink：开场 1s 后播一次糖果旋转高光(5..14, 0.07s/帧) + 两次帧15闪光(0.3s)
            if_(and_(not_(lt(var("cbTick"), 30)), lt(var("cbTick"), 56)), [
                ifelse(lt(var("cbTick"), 50), [
                    draw("candy_fx", add(5, floorv(div(sub(var("cbTick"), 30), 2))),
                         item("pX", var("tailIdx")), add(item("pY", var("tailIdx")), WOFF),
                         scale=0.71),
                ], [
                    # 原版 timeline 1 track4 颜色 white -> 透明（0.2s）：帧15 闪光淡出
                    draw("candy_fx", 15, item("pX", var("tailIdx")),
                         add(item("pY", var("tailIdx")), WOFF), scale=0.71,
                         alpha=sub(1, div(sub(var("cbTick"), 50), 6))),
                ]),
            ]),
        ]),
        # 泡泡：空泡 idle / 托举糖果 flight / 戳破 pop
        if_(eq(var("bubState"), 1), [
            # 原版 attached 仅第 0 帧有像素（atlas 1..3 为空帧），空泡固定第 0 帧
            draw("bub_idle", 0, var("bubX"), add(var("bubY"), WOFF)),
        ]),
        if_(eq(var("bubState"), 2), [
            draw("bub_fly", floorv(div(mod(var("tick"), 28), 2)), var("bubX"), add(var("bubY"), WOFF)),
        ]),
        if_(eq(var("bubState"), 3), [
            draw("bub_pop", var("bubPop"), var("bubX"), add(var("bubY"), WOFF)),
            chgv("bubPop", 1),
            if_(gt(var("bubPop"), 11), [setv("bubState", 4)]),
        ]),
        # 教程虚线/箭头位于最上层；通用时间线 1.0s 淡入 / 保持 / 0.5s 淡出。
        if_(and_(and_(not_(eq(item("SgK", var("level")), "")), eq(var("winShown"), 0)),
                 lt(var("tutTick"), add(45, item("TutHold", var("level"))))), [
            draw(item("SgK", var("level")), 0, 160, 284, alpha=var("ta")),
        ]),
        # 第二阶段图形（special=1，如 1_5 的 tutorial05 戳泡泡光圈）：随 ta2 出现
        # 位置固定为 XML 坐标（覆盖层整幅居中画在 160,284），因为糖果被绳长卡住后
        # 正好停在光圈里 —— 提示不该跟着泡泡跑，它标的是原版规定的「戳破位置」。
        if_(gt(var("ta2"), 0), [
            if_(not_(eq(item("Sg2K", var("level")), "")), [
                draw(item("Sg2K", var("level")), 0, 160, 284, alpha=var("ta2")),
            ]),
        ]),
        # 原版 gameWon 后延迟 2.0s 才进入过关结算（期间播放咀嚼/进食动画）
        if_(and_(eq(var("state"), 1), eq(var("winShown"), 1)), [
            draw("title", 0, 160, 180 + WOFF),
        ]),
        # 吃星消失特效（原版 aniPool 在所有场景元素/教程之后、HUD 之前绘制）
        setv("fi", 1),
        repeat(3, [
            if_(eq(item("fxOn", var("fi")), 1), [
                setv("ff", floorv(div(sub(var("tick"), item("fxT", var("fi"))), 1.5))),
                ifelse(lt(var("ff"), 13), [
                    draw("star_fx", var("ff"), item("fxX", var("fi")),
                         add(item("fxY", var("fi")), WOFF)),
                ], [replace_list("fxOn", var("fi"), 0)]),
            ]),
            chgv("fi", 1),
        ]),
    ]

    def hud_hit(ex, ey, x0, y0, x1, y1):
        return and_(and_(gt(ex, x0), lt(ex, x1)), and_(gt(ey, y0), lt(ey, y1)))

    # HUD：顶部居中的 3 个星槽（实测原版 iPhone5 截图中心 139.5/171.5/203.5, y=18）
    for hi in range(3):
        hx = 140.0 + 32.0 * hi  # frame0 quad 中心相对锚点 -0.5 -> +0.5 补偿
        hy = 18.5
        anim_frame = floorv(div(mul(sub(12, var("hudAnim")), 10), 12))
        render += [
            ifelse(gt(var("starGot"), hi), [
                ifelse(and_(eq(var("hudSlot"), hi), gt(var("hudAnim"), 0)), [
                    draw("hud_star", anim_frame, hx, hy),
                ], [
                    draw("hud_star", 10, hx, hy),
                ]),
            ], [
                draw("hud_star", 0, hx, hy),
            ]),
        ]
    # 右上重玩 / 暂停按钮（实测原版 iPhone5 截图中心 256,19.5 / 295.5,20）
    mouse_scr_y = add(var("myD"), WOFF)
    btn_press_r = and_(mdown(), hud_hit(var("mxD"), mouse_scr_y, 241, 4, 271, 35))
    btn_press_p = and_(mdown(), hud_hit(var("mxD"), mouse_scr_y, 276, 5.75, 315, 34.25))
    render += [
        ifelse(btn_press_r, [draw("hud_btn", 1, 165, 20.75)], [draw("hud_btn", 0, 165, 20.75)]),
        ifelse(btn_press_p, [draw("hud_btn", 5, 165.5, 21.25)], [draw("hud_btn", 4, 165.5, 21.25)]),
        # 左上角三个道具按钮（实测中心 18/53.5/88.5, y=19.5）
        draw("hud_power_hint", 0, 18.0, 19.5),
        draw("hud_power_sp", 0, 53.5, 19.5),
        draw("hud_power_magnet", 0, 88.5, 19.5),
    ]

    # ---------------------------------------------- 原版 target 时间线状态机
    # 原版 -[GameScene show] / Animation addAnimationWithID:Delay:Loop:First:Last:
    # 每条时间线关键帧延迟 0.05s（20fps），帧区间与切换关系逐条取反编译值：
    #   0: 0..18 循环（待机）
    #   1: 76..100 -> 0（随机待机小动作）
    #   2: 101..116 重复两遍 -> 0（随机待机小动作）
    #   3: 56..75 -> 0
    #   4: 117..143 -> 0（闭嘴后续）
    #   5: 19..31 停在末帧（失败难过）
    #   6: 41..44 -> 9（过关开始咀嚼）
    #   7: 32..40，暂停在 index 8（张嘴保持）
    #   8: 41..44 -> 4（闭嘴）
    #   9: 45..53 循环（过关咀嚼）
    #   10: 144..172 -> 0（问候）
    #   11: 173..179 停在末帧（睡觉）
    #   12: 56..61,73..75 -> 0（醒来）
    anim_cases = [
        (0, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 18), [
                setv("aIdx", 0),
                setv("tFrame", 0),
                setv("blinkTimer", sub(var("blinkTimer"), 1)),
                if_(lt(var("blinkTimer"), 1), [
                    setv("blinkTimer", 3),
                    if_(eq(var("blinkOn"), 0), [
                        setv("blinkOn", 1), setv("blinkK", 0),
                    ]),
                ]),
                setv("idlesTimer", sub(var("idlesTimer"), 1)),
                if_(lt(var("idlesTimer"), 1), [
                    setv("idlesTimer", rand(5, 20)),
                    setv("animPick", rand(1, 2)),
                    setv("anim", var("animPick")),
                    # aIdx=-1 使本帧 anim_switch 推进后正好显示首帧 76/101
                    setv("aIdx", -1),
                ]),
            ], [
                setv("tFrame", var("aIdx")),
            ]),
        ]),
        (1, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 24), [
                setv("anim", 0), setv("aIdx", 0), setv("tFrame", 0),
            ], [
                setv("tFrame", add(76, var("aIdx"))),
            ]),
        ]),
        (2, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 31), [
                setv("anim", 0), setv("aIdx", 0), setv("tFrame", 0),
            ], [
                setv("tFrame", add(101, mod(var("aIdx"), 16))),
            ]),
        ]),
        (3, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 19), [
                setv("anim", 0), setv("aIdx", 0), setv("tFrame", 0),
            ], [
                setv("tFrame", add(56, var("aIdx"))),
            ]),
        ]),
        (4, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 26), [
                setv("anim", 0), setv("aIdx", 0), setv("tFrame", 0),
            ], [
                setv("tFrame", add(117, var("aIdx"))),
            ]),
        ]),
        (5, [
            if_(lt(var("aIdx"), 12), [
                chgv("aIdx", 1),
                setv("tFrame", add(19, var("aIdx"))),
            ]),
        ]),
        (6, [
            ifelse(lt(var("aIdx"), 3), [
                chgv("aIdx", 1),
                setv("tFrame", add(41, var("aIdx"))),
            ], [
                setv("anim", 9), setv("aIdx", 0), setv("tFrame", 45),
            ]),
        ]),
        (7, [
            if_(lt(var("aIdx"), 8), [
                chgv("aIdx", 1),
                setv("tFrame", add(32, var("aIdx"))),
            ]),
        ]),
        (8, [
            ifelse(lt(var("aIdx"), 3), [
                chgv("aIdx", 1),
                setv("tFrame", add(41, var("aIdx"))),
            ], [
                setv("anim", 4), setv("aIdx", 0), setv("tFrame", 117),
            ]),
        ]),
        (9, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 8), [
                setv("aIdx", 0), setv("tFrame", 45),
            ], [
                setv("tFrame", add(45, var("aIdx"))),
            ]),
        ]),
        (10, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 28), [
                setv("anim", 0), setv("aIdx", 0), setv("tFrame", 0),
            ], [
                setv("tFrame", add(144, var("aIdx"))),
            ]),
        ]),
        (11, [
            if_(lt(var("aIdx"), 6), [
                chgv("aIdx", 1),
                setv("tFrame", add(173, var("aIdx"))),
            ]),
        ]),
        (12, [
            chgv("aIdx", 1),
            ifelse(gt(var("aIdx"), 8), [
                setv("anim", 0), setv("aIdx", 0), setv("tFrame", 0),
            ], [
                ifelse(lt(var("aIdx"), 6), [
                    setv("tFrame", add(56, var("aIdx"))),
                ], [
                    setv("tFrame", add(67, var("aIdx"))),
                ]),
            ]),
        ]),
    ]
    anim_switch = [setv("tFrame", 0)]
    for aid, cmds in reversed(anim_cases):
        anim_switch = [ifelse(eq(var("anim"), aid), cmds, anim_switch)]

    anim_update = [
        # 过关：糖果 0.1s 吸入动画（3 帧）；原版 timeline 6 -> 9；失败：timeline 5
        if_(and_(eq(var("state"), 1), lt(var("winK"), 3)), [chgv("winK", 1)]),
        if_(eq(var("state"), 1), [
            if_(and_(not_(eq(var("anim"), 6)), not_(eq(var("anim"), 9))), [
                setv("anim", 6), setv("aIdx", 0), setv("tFrame", 41), setv("aTick", 0),
                play_sound("monster_chewing"),
            ]),
        ]),
        if_(eq(var("state"), 2), [
            if_(not_(eq(var("anim"), 5)), [
                setv("anim", 5), setv("aIdx", 0), setv("tFrame", 19), setv("aTick", 0),
                play_sound("monster_sad"),
            ]),
        ]),
        # 原版 showGreeting：首次 show 后延迟 1.3s 播 timeline 10，且只播一次
        if_(and_(eq(var("state"), 0), eq(var("greetDone"), 0)), [
            setv("greetCnt", sub(var("greetCnt"), 1)),
            if_(lt(var("greetCnt"), 1), [
                setv("greetDone", 1),
                if_(and_(eq(var("anim"), 0), eq(var("mouthOpen"), 0)), [
                    setv("anim", 10), setv("aIdx", 0), setv("tFrame", 144), setv("aTick", 0),
                ]),
            ]),
        ]),
        # 20fps 关键帧推进：每帧 +2，累计到 3 推进一个关键帧（每 3 个 30fps 帧推进 2 帧）
        setv("aTick", add(var("aTick"), 2)),
        if_(not_(lt(var("aTick"), 3)), [
            setv("aTick", sub(var("aTick"), 3)),
            if_(eq(var("blinkOn"), 1), [
                chgv("blinkK", 1),
                if_(gt(var("blinkK"), 3), [
                    setv("blinkOn", 0), setv("blinkK", 0),
                ]),
            ]),
        ] + anim_switch),
    ]

    hud_click = [
        if_(and_(mdown(), eq(var("hudWasDown"), 0)), [
            if_(hud_hit(var("mxD"), mouse_scr_y, 241, 4, 271, 35), [
                play_sound("tap"),
                setv("paused", 0), setv("mouseWasDown", 1),
                setv("prevMX", var("mxD")), setv("prevMY", var("myD")),
                broadcast("reset"),
                setv("mouseWasDown", 1),
                setv("prevMX", var("mxD")), setv("prevMY", var("myD")),
            ]),
            if_(hud_hit(var("mxD"), mouse_scr_y, 276, 5.75, 315, 34.25), [
                play_sound("tap"),
                setv("paused", sub(1, var("paused"))),
                setv("mouseWasDown", 1),
                setv("prevMX", var("mxD")), setv("prevMY", var("myD")),
            ]),
        ]),
        ifelse(mdown(), [setv("hudWasDown", 1)], [setv("hudWasDown", 0)]),
    ]
    game_procs = [
        ("setup_level", reset_body),
        ("step", physics + carry_clamp + bubble_capture + cut_block + collide),
        # 过关后 2s 吃糖期间继续物理：断绳尾段随糖果下落离开画面，挂点侧绳自然下垂
        ("fall", physics),
        ("anim_update", anim_update),
        ("render", render),
    ]
    game_scripts = [
        # 绿旗/重新运行保持当前关卡变量 level（TurboWarp/Scratch 绿旗不会重置变量），
        # 首次打开时 level 初值为 1；重跑时重开当前关而不是强制跳回 1-1。
        ([when_flag(), ext_cmd("cr2d_loadAtlas", {"URL": txt("embedded")}),
          setv("ready", 0), wait_until(ex("cr2d_ready")),
          wait(0.05), broadcast("reset")], 60, 60),
        ([when_broadcast("reset"), proc_call("setup_level")], 60, 280),
        ([when_flag(), forever([
            if_(eq(var("ready"), 1), mouse_read + auto_grab + hud_click + [
                if_(eq(var("paused"), 0), [
                    chgv("tutTick", 1), chgv("cbTick", 1),
                    if_(eq(var("state"), 0), [proc_call("step")]),
                    if_(eq(var("state"), 1), [proc_call("fall")]),
                    if_(gt(var("hudAnim"), 0), [chgv("hudAnim", -1)]),
                    proc_call("anim_update"),
                ]),
                proc_call("render"),
            ]),
            wait(0),
        ])], 420, 60),
        ([when_broadcast("win"), wait(2.0), if_(eq(var("state"), 1), [
            setv("winShown", 1),
            play_sound("win"),
        ])], 420, 300),
        # 过关 3s 后：只有「后面还有关卡」时（整包 level<10）才 level+1 并 reset
        # 自动进入下一关。最后一关（整包 1-10 或单关版自身）不再 reset 重开——
        # 停在过关结算画面（state 保持 1，胜利标题与吃糖演出继续），
        # 玩家可用右上重玩按钮或 R 键手动重开当前关。
        ([when_broadcast("win"), wait(3.0), if_(eq(var("state"), 1), [
            if_(lt(var("level"), len(LEVELS)), [
                chgv("level", 1),
                broadcast("reset"),
            ]),
        ])], 420, 560),
        ([when_broadcast("lose"), wait(1.0), if_(eq(var("state"), 2), [
            broadcast("reset"),
        ])], 420, 760),
        ([when_flag(), forever([play_sound_wait("game_music")])], 720, 300),
        ([when_key("r"), broadcast("reset")], 720, 60),
    ]
    game_sounds = []
    for sname, rel in [("game_music", "assets/audio/music/game_music.wav"),
                       ("rope_bleak_1", "assets/audio/sfx/rope_bleak_1.wav"),
                       ("rope_bleak_2", "assets/audio/sfx/rope_bleak_2.wav"),
                       ("rope_bleak_3", "assets/audio/sfx/rope_bleak_3.wav"),
                       ("rope_bleak_4", "assets/audio/sfx/rope_bleak_4.wav"),
                       ("tap", "assets/audio/sfx/tap.wav"),
                       ("star_1", "assets/audio/sfx/star_1.wav"),
                       ("star_2", "assets/audio/sfx/star_2.wav"),
                       ("star_3", "assets/audio/sfx/star_3.wav"),
                       ("monster_open", "assets/audio/sfx/monster_open.wav"),
                       ("monster_close", "assets/audio/sfx/monster_close.wav"),
                       ("monster_chewing", "assets/audio/sfx/monster_chewing.wav"),
                       ("win", "assets/audio/sfx/win.wav"),
                       ("monster_sad", "assets/audio/sfx/monster_sad.wav"),
                       ("bubble", "assets/audio/sfx/bubble.wav"),
                       ("bubble_break", "assets/audio/sfx/bubble_break.wav"),
                       ("rope_get", "assets/audio/sfx/rope_get.wav")]:
        data, rate, n = A.load_wav(rel)
        game_sounds.append(P.sound_wav(sname, data, rate, n))
    P.add_sprite("Game",
                 [P.costume_png("blank", A.png_bytes(A.button_png("", 1, 1, px=1)), 2, 2, (1, 1))],
                 visible=False, layer=1, sounds=game_sounds, scripts=game_scripts,
                 procs=game_procs)

    # 兜底提示：若扩展没有在非沙箱模式运行，overlay 无法绘制，舞台会一直空白
    hint_img, _ = A.render_text(
        "如果画面空白或不动：请重新加载，在扩展安全提示里勾选 Run without sandbox，再点 Allow",
        260.0, px=2, size_design=14)
    hw, hh = hint_img.size
    P.add_sprite("Hint",
                 [P.costume_png("hint", A.png_bytes(hint_img), hw, hh, (hw // 2, hh // 2))],
                 x=0, y=0, visible=False, size=75, layer=5,
                 scripts=[([when_flag(), hide(), wait(3), if_(eq(var("ready"), 0), [show()])], 40, 40)])

    os.makedirs(HIGH, exist_ok=True)
    proj = P.write(OUT)
    print("written", OUT, os.path.getsize(OUT), "bytes")
    print("blocks total:", sum(len(t["blocks"]) for t in proj["targets"]))
    return OUT


def build_split(levels=None):
    """整包之外，再逐关导出独立 sb3：build/high/levels/ctr_high_1_1.sb3 …
    中间图片写到 levels/_stage/<关>/ 下，导出完即删，避免污染整包产物目录。"""
    levels = levels or LEVELS
    os.makedirs(SPLIT_DIR, exist_ok=True)
    stage = os.path.join(SPLIT_DIR, "_stage")
    outs = []
    for name in levels:
        out = os.path.join(SPLIT_DIR, "ctr_high_%s.sb3" % name)
        outs.append(build(levels=[name], out=out,
                          img_dir=os.path.join(stage, name)))
    shutil.rmtree(stage, ignore_errors=True)
    return outs


if __name__ == "__main__":
    if "--split" in sys.argv:
        build()
        for p in build_split():
            print("split ->", p)
    else:
        build()
