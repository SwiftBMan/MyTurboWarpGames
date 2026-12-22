# -*- coding: utf-8 -*-
"""中档：零扩展进阶版（纯原生积木，零扩展）。
- 舞台 480x852（iPhone 5 设计坐标 320x568 x1.5，顶对齐），原版重力 784(设计px/s^2) x1.5，Verlet 积分 + 约束投影松弛
- 多绳共享糖果尾点（对应 Bungee：anchor->parts->tail），可切绳：切断后绳尾脱落、余绳悬挂
- 关卡：第一章 1_1 / 1_2 / 1_3 / 1_4 / 1_7 / 1_24（原版坐标/长度/星星/中文教程）
- 绳索用 20 个线段克隆体绘制（零扩展）
输出：CutTheRope/build/medium/ctr_medium.sb3
"""
import math
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ctr_assets as A
import ctr_omnom as OM
import scratch_builder as SB
from scratch_builder import (
    ex, add, sub, mul, div, mod, eq, lt, gt, and_, or_, not_, sqrt, sin, cos, rand,
    atan, absv, roundv, floorv, join, num, txt, var, mx, my, mdown,
    setv, chgv, show, hide, gotofront, gotoxy, setsize, pointdir,
    switch_costume, switch_costume_expr, set_effect, clear_effects,
    if_, ifelse, forever, repeat, wait, broadcast,
    play_sound, play_sound_wait, replace_list, item,
    when_flag, when_broadcast, when_clicked, create_clone, delete_clone,
    when_clone, proc_call,
)

OUT = os.path.join(A.ROOT, "build", "medium", "ctr_medium.sb3")
LEVELS = ["1_1", "1_2", "1_3", "1_4", "1_5"]
# 原版物理约 60Hz；Scratch 30fps 下每帧跑 2 个物理子步，每子步 30 轮松弛。
SUBSTEPS = 2
DT = 1.0 / 60.0
# 原版 HD 内部重力 784，内部坐标 2 倍于设计坐标 → 设计重力 392
G = 392.0 * A.S
GDT2 = G * DT * DT
SPACING = 33.0 * A.S
RELAX = 30
SPR_SIZE = 75
STAR_R = 32.0 * A.S
# 原版 Star 位置时间线关键帧幅度为 6 Retina 世界像素；Retina 世界坐标为设计坐标 2 倍，
# 故 320x480 设计坐标下上下各浮动 3 设计像素（2.0s 周期）
STAR_AMP = 3.0 * A.S
BUB_CAP = 52.0 * A.S
BUB_POP_R = 48.0 * A.S
BUB_LIFT = 1.5 * A.S  # 90 设计px/s / 60Hz 子步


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


def build():
    P = SB.Project()
    # ------------------------------------------------ 关卡数据 -> 主表（1 基索引）
    initPX, initPY, initInv = [], [], []
    cA, cB, cRest = [], [], []
    rStart, rN, rConLast, rC0, rCut, rFlash, rRest = [], [], [], [], [], [], []
    hookX, hookY = [], []
    starX, starY = [], []
    targetX, targetY = [], []
    bubX0, bubY0 = [], []
    handOn, handX, handY = [], [], []
    L_p0, L_pc, L_c0, L_cc, L_r0, L_rc, L_tail = [], [], [], [], [], [], []
    max_seg = 0
    max_vis = 0
    for name in LEVELS:
        lv = A.load_level("p00", name)
        cand = lv["candy"]
        cx0, cy0 = A.to_stage(cand["x"], cand["y"])
        p0 = len(initPX) + 1
        c0 = len(cA) + 1
        r0 = len(rStart) + 1
        chains = []
        for grab in lv["grabs"]:
            hx, hy = A.to_stage(grab["x"], grab["y"])
            ld = float(grab["length"])
            # 原版 Bungee::initWithHead + roll：count=int(length/30+2)，
            # 每满 30px 插入一个中间点；末端段 restLength=余数（整除为30）。
            steps = int(ld // 30.0)
            rem = ld - steps * 30.0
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
                # 原版 roll 对中间点 setWeight:0.02 → invWeight=50
                initPX.append(round(x, 3)); initPY.append(round(y, 3)); initInv.append(50)
                chain.append(idx)
            chains.append((chain, n, rem if rem > 1e-6 else 30.0))
            hookX.append(round(hx, 3)); hookY.append(round(hy, 3))
        tail = len(initPX) + 1
        initPX.append(round(cx0, 3)); initPY.append(round(cy0, 3)); initInv.append(1)
        level_segs = 0
        for chain, n, last_rem in chains:
            pts = chain + [tail]
            last = None
            rC0.append(len(cA) + 1)
            for j in range(n):
                rest = last_rem if j == n - 1 else 30.0
                cA.append(pts[j]); cB.append(pts[j + 1]); cRest.append(round(rest * A.S, 3))
                last = len(cA)
            rStart.append(chain[0]); rN.append(n); rConLast.append(last)
            rCut.append(0); rFlash.append(0); rRest.append(31.5 * A.S)
            level_segs += n
        max_seg = max(max_seg, level_segs)
        max_vis = max(max_vis, 2 * level_segs + len(chains) + 2)
        tgt = lv["target"]
        tx, ty = A.to_stage(tgt["x"], tgt["y"])
        targetX.append(round(tx, 3)); targetY.append(round(ty, 3))
        st = lv["stars"][:3]
        for k in range(3):
            if k < len(st):
                sx, sy = A.to_stage(st[k]["x"], st[k]["y"])
            else:
                sx, sy = 0, 0
            starX.append(round(sx, 3)); starY.append(round(sy, 3))
        bub = lv["bubbles"][0] if lv.get("bubbles") else None
        if bub:
            bx, by = A.to_stage(bub["x"], bub["y"])
            bubX0.append(round(bx, 3)); bubY0.append(round(by, 3))
        else:
            bubX0.append(9999); bubY0.append(9999)
        hand = next((a for t, a in lv["signs"] if t == "tutorial10"), None)
        if hand:
            hx, hy = A.to_stage(hand["x"], hand["y"])
            handOn.append(1); handX.append(round(hx, 3)); handY.append(round(hy, 3))
        else:
            handOn.append(0); handX.append(0); handY.append(0)
        L_p0.append(p0); L_pc.append(len(initPX) - p0 + 1)
        L_c0.append(c0); L_cc.append(len(cA) - c0 + 1)
        L_r0.append(r0); L_rc.append(len(rStart) - r0 + 1)
        L_tail.append(tail)
    NP = len(initPX)
    NC = len(cA)
    NR = len(rStart)
    NS = len(starX)
    POOL = max_vis + 2  # 视觉线段克隆池（含活动绳端点倒角平滑后的段数）
    print("data: points", NP, "constraints", NC, "ropes", NR, "stars", NS,
          "maxSeg", max_seg, "POOL", POOL)

    # ------------------------------------------------ 全局变量 / 列表 / 广播
    P.gvars([
        ("level", 1), ("state", 0), ("ready", 0),
        ("starGot", 0), ("starSnd", "star_1"),
        ("mouseWasDown", 0), ("prevMX", 0), ("prevMY", 0),
        ("swdx", 0), ("swdy", 0), ("swdd", 1), ("amx", 0), ("amy", 0),
        ("paused", 0), ("hudWasDown", 0),
        ("pointCount", 0), ("p0", 1), ("conCount", 0), ("c0", 1),
        ("ropeCount", 0), ("r0", 1), ("tailIdx", 1), ("segCount", 0),
        ("gi", 1), ("ci", 1), ("ri", 1), ("si", 0), ("ai", 1), ("bi", 1),
        ("ia", 0), ("ib", 0), ("dx", 0), ("dy", 0), ("dd", 0), ("ff", 0),
        ("kk", 0), ("cn", 0), ("dirBase", 90), ("cdx", 0), ("cdy", 0),
        ("ct", 0), ("cd2", 0), ("GDT2", GDT2),
        ("bubState", 0), ("bubX", 0), ("bubY", 0), ("bubPop", 0), ("popHit", 0), ("ropeExt", 1),
        ("bubTick", 0), ("bubAF", 0), ("bubFF", 0), ("bubFT", 0),
        ("tick", 0), ("tutTick", 0), ("tutTotal", 201), ("hu", 0),
        ("ht", 0), ("hpos", 0), ("cbTick", 0), ("fxF", 5),
        ("winShown", 0), ("winK", 0), ("winX0", 0), ("winY0", 0),
        ("rc", 0), ("sax", 0), ("say", 0), ("sbx", 0), ("sby", 0),
        ("sdx", 0), ("sdy", 0), ("sdd", 0),
        ("pax", 0), ("pay", 0), ("pmx", 0), ("pmy", 0),
        ("pqx", 0), ("pqy", 0), ("prx", 0), ("pry", 0), ("sk", 0),
        ("rj", 1), ("jm", 0), ("an", 1),
    ] + OM.extra_vars())
    for b in ("reset", "win", "lose"):
        P.gbroadcast(b)
    P.glist("initPX", initPX); P.glist("initPY", initPY); P.glist("initInv", initInv)
    P.glist("pX", [0] * NP); P.glist("pY", [0] * NP)
    P.glist("qX", [0] * NP); P.glist("qY", [0] * NP)
    P.glist("inv", [0] * NP)
    P.glist("cA", cA); P.glist("cB", cB); P.glist("cRest", cRest)
    P.glist("cOn", [1] * NC)
    P.glist("rStart", rStart); P.glist("rN", rN); P.glist("rConLast", rConLast)
    P.glist("rRest", rRest)
    P.glist("rC0", rC0); P.glist("rCut", [0] * NR); P.glist("rFlash", [0] * NR)
    # 原版 cutTime=2.0 线性淡出（60 帧）、hideTailParts（过关时已切绳尾段立即隐藏）
    P.glist("rCutF", [0] * NR); P.glist("rHide", [0] * NR)
    P.glist("ropeActive", [1] * NR)
    P.glist("hookX", hookX); P.glist("hookY", hookY)
    P.glist("hookVar", [1] * NR)
    P.glist("targetX", targetX); P.glist("targetY", targetY)
    P.glist("bubX0", bubX0); P.glist("bubY0", bubY0)
    P.glist("L_handOn", handOn); P.glist("L_handX", handX); P.glist("L_handY", handY)
    P.glist("starX", starX); P.glist("starY", starY)
    P.glist("starPhase", [0] * NS)
    P.glist("starFlags", [0] * NS)
    P.glist("fxOn", [0] * 4); P.glist("fxX", [0] * 4); P.glist("fxY", [0] * 4); P.glist("fxT", [0] * 4)
    P.glist("segMX", [0] * (POOL + 2)); P.glist("segMY", [0] * (POOL + 2))
    P.glist("segDir", [90] * (POOL + 2)); P.glist("segSize", [0] * (POOL + 2))
    P.glist("segFlash", [0] * (POOL + 2)); P.glist("segKind", [0] * (POOL + 2))
    P.glist("segGhost", [0] * (POOL + 2))
    P.glist("segPal", [0] * (POOL + 2))
    P.glist("L_p0", L_p0); P.glist("L_pc", L_pc)
    P.glist("L_c0", L_c0); P.glist("L_cc", L_cc)
    P.glist("L_r0", L_r0); P.glist("L_rc", L_rc); P.glist("L_tail", L_tail)

    # ------------------------------------------------ 共享图片造型
    bg = P.costume_png("bg_01", A.png_bytes(A.bg_png(1)), A.STAGE_W, A.STAGE_H,
                       center=(A.STAGE_W / 2, A.STAGE_H / 2))
    P.stage_costumes = [bg]
    # 与高档一致：全部使用原版高清图集（HD, k=1 引擎像素），纯原生精灵显示
    imgs = {
        "candy": A.candy_png(1),
        # 原版 Grab::drawBack 底图（帧0）与 Grab::draw 前景高光（帧1）分开：
        # 层级为 钉子底图 < 绳索 < 钉子前景高光
        "hb1": A.frame_canvas(0xF5, 0, 1),
        "hb2": A.frame_canvas(0xF6, 0, 1),
        "hf1": A.frame_canvas(0xF5, 1, 1),
        "hf2": A.frame_canvas(0xF6, 1, 1),
        "support": A.support_png(1),
    }
    star_frames = A.star_anim_canvases(1)
    for _i, _img in enumerate(star_frames):
        imgs["s%d" % _i] = _img
    # 原版吃星特效 obj_star_disappear_hd(0xf8) 帧0..12
    for _i in range(13):
        imgs["sfx%d" % _i] = A.frame_canvas(0xF8, _i, 1)
    for _i in range(4):
        imgs["bub_a%d" % _i] = A.frame_canvas(0xF2, _i, 1)
    for _i in range(14):
        imgs["bub_f%d" % _i] = A.frame_canvas(0xF3, _i, 1)
    for _i in range(12):
        imgs["bub_p%d" % _i] = A.frame_canvas(0xF4, _i, 1)
    # 原版 doCandyBlink（obj_candy_fx_hd 0xFF）：开场 1s 后糖果闪烁提示
    for _i in range(5, 16):
        imgs["fx%d" % _i] = A.frame_canvas(0xFF, _i, 1)
    cost_cache = {}

    def costumes_of(*names):
        out = []
        for n in names:
            if n not in cost_cache:
                img = imgs[n]
                w, h = img.size
                cost_cache[n] = P.costume_png(n, A.png_bytes(img), w, h,
                                              center=(w / 2.0, h / 2.0))
            out.append(cost_cache[n])
        return out

    blank_png = A.button_png("", 1, 1, px=1)

    # ------------------------------------------------ 游戏主控
    reset_body = [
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
        repeat(var("conCount"), [
            replace_list("cOn", var("ci"), 1),
            chgv("ci", 1),
        ]),
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            replace_list("ropeActive", var("ri"), 1),
            replace_list("rCut", var("ri"), 0),
            replace_list("rFlash", var("ri"), 0),
            replace_list("rCutF", var("ri"), 0),
            replace_list("rHide", var("ri"), 0),
            # 原版 arc4random()&1 随机 obj_hook_01/02
            replace_list("hookVar", var("ri"), rand(1, 2)),
            chgv("ri", 1),
        ]),
        setv("si", add(mul(sub(var("level"), 1), 3), 1)),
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
        setv("bubPop", 0), setv("popHit", 0), setv("bubTick", 0),
        setv("bubAF", 0), setv("bubFF", 0), setv("bubFT", 0),
        setv("state", 0), setv("starGot", 0), setv("starSnd", "star_1"),
        setv("mouseWasDown", 0), setv("prevMX", mx()), setv("prevMY", my()),
        setv("paused", 0),
        setv("segCount", 0), setv("tick", 0), setv("tutTick", 0), setv("hu", 0),
        # 教程统一时长：手指时间线 loopsLimit=2（3.1s x 2 = 6.2s），文字/虚线/手指一起淡出
        setv("tutTotal", 186),
        setv("ht", 0), setv("hpos", 0), setv("cbTick", 0), setv("fxF", 5),
        setv("winShown", 0), setv("winK", 0), setv("winX0", 0), setv("winY0", 0),
    ] + OM.reset_body() + [
        setv("ready", 1),
    ]

    # 原版 Star 位置时间线（2.0s 循环 = 60 帧 @30fps）：
    # 基准 → 0.5s 上移 3px(ease-out) → 1.0s 回基准(ease-in) → 1.5s 下移 3px(ease-out)
    # → 2.0s 回基准(ease-in)。前半 y=base-amp*u*(2-u)，后半 y=base+amp*u*(2-u)。
    def star_bob(si_expr):
        return [
            setv("sbPh", mod(add(var("tick"), item("starPhase", si_expr)), 60)),
            ifelse(lt(var("sbPh"), 30), [
                setv("sbU", div(var("sbPh"), 15)),
                # Scratch 坐标系 y 向上，与设计坐标上下相反：前半周期向上浮动
                setv("sbOff", mul(num(STAR_AMP), mul(var("sbU"), sub(2, var("sbU"))))),
            ], [
                setv("sbU", div(sub(var("sbPh"), 30), 15)),
                setv("sbOff", mul(num(-STAR_AMP), mul(var("sbU"), sub(2, var("sbU"))))),
            ]),
        ]

    def pair_indices(default_tail=True):
        # si -> ai = rStart[ri] + si ; bi = tail if si == rN[ri]-1 else ai+1
        return [
            setv("ai", add(item("rStart", var("ri")), var("si"))),
            ifelse(eq(var("si"), sub(item("rN", var("ri")), 1)),
                   [setv("bi", var("tailIdx"))],
                   [setv("bi", add(var("ai"), 1))]),
        ]

    # 积分 + 约束松弛 + 线段表
    integrate = [
        # 泡泡托举时绳索弹性伸长 30%，让糖果可随泡泡升到顶部星星处（原版弹性绳）
        ifelse(eq(var("bubState"), 2), [setv("ropeExt", 1.3)], [setv("ropeExt", 1)]),
        setv("gi", var("p0")),
        repeat(var("pointCount"), [
            if_(gt(item("inv", var("gi")), 0), [
                ifelse(and_(eq(var("gi"), var("tailIdx")), eq(var("bubState"), 2)), [
                    setv("dx", item("pX", var("gi"))),
                    replace_list("qX", var("gi"), var("dx")),
                    replace_list("qY", var("gi"), item("pY", var("gi"))),
                    replace_list("pY", var("gi"), add(item("pY", var("gi")), BUB_LIFT)),
                ], [
                    setv("dx", item("pX", var("gi"))),
                    setv("dy", item("pY", var("gi"))),
                    replace_list("pX", var("gi"),
                                 sub(mul(var("dx"), 2), item("qX", var("gi")))),
                    replace_list("pY", var("gi"),
                                 sub(mul(var("dy"), 2), add(item("qY", var("gi")), var("GDT2")))),
                    replace_list("qX", var("gi"), var("dx")),
                    replace_list("qY", var("gi"), var("dy")),
                ]),
            ]),
            chgv("gi", 1),
        ]),
    ]
    # 原版 Bungee::strengthen：锚点到每个内部点的最大长度径向约束（restLength=j*31.5 设计px），
    # 与链段约束一起参与每一轮松弛；切绳后只约束锚点侧保留的节点。
    radial = [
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
                            setv("dd", sqrt(add(mul(var("dx"), var("dx")),
                                                mul(var("dy"), var("dy"))))),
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
                        setv("dd", sqrt(add(mul(var("dx"), var("dx")),
                                            mul(var("dy"), var("dy"))))),
                        setv("kk", mul(item("cRest", var("ci")), var("ropeExt"))),
                        # 原版 Bungee roll 用 type=0 等长约束：双向修正（d<rest 也修正）
                        if_(gt(absv(sub(var("dd"), var("kk"))), 0.0001), [
                            setv("ff", div(sub(var("dd"), var("kk")),
                                          mul(mul(0.5, add(add(var("dd"), 1),
                                                            absv(sub(var("dd"), 1)))),
                                              add(var("ia"), var("ib"))))),
                            if_(gt(var("ia"), 0), [
                                replace_list("pX", var("ai"),
                                             add(item("pX", var("ai")),
                                                 mul(mul(var("ia"), var("ff")), var("dx")))),
                                replace_list("pY", var("ai"),
                                             add(item("pY", var("ai")),
                                                 mul(mul(var("ia"), var("ff")), var("dy")))),
                            ]),
                            if_(gt(var("ib"), 0), [
                                replace_list("pX", var("bi"),
                                             sub(item("pX", var("bi")),
                                                 mul(mul(var("ib"), var("ff")), var("dx")))),
                                replace_list("pY", var("bi"),
                                             sub(item("pY", var("bi")),
                                                 mul(mul(var("ib"), var("ff")), var("dy")))),
                            ]),
                        ]),
                    ]),
                ]),
                chgv("ci", 1),
            ]),
        ]),
    ]
    physics = [repeat(SUBSTEPS, integrate + relax)]
    def emit_seg(ax, ay, bx, by, flash, kind=0, ghost=0):
        return [
            setv("sax", ax), setv("say", ay), setv("sbx", bx), setv("sby", by),
            setv("sdx", sub(var("sbx"), var("sax"))),
            setv("sdy", sub(var("sby"), var("say"))),
            setv("sdd", sqrt(add(mul(var("sdx"), var("sdx")),
                                 mul(var("sdy"), var("sdy"))))),
            chgv("segCount", 1),
            # 原版绳身沿弧长每 20 设计像素换色，记录该段所属色块索引
            setv("spal", floorv(div(add(var("arcBase"), div(var("sdd"), 2)), 20))),
            if_(gt(var("spal"), 15), [setv("spal", 15)]),
            replace_list("segPal", var("segCount"), var("spal")),
            chgv("arcBase", var("sdd")),
            replace_list("segMX", var("segCount"),
                         div(add(var("sax"), var("sbx")), 2)),
            replace_list("segMY", var("segCount"),
                         div(add(var("say"), var("sby")), 2)),
            replace_list("segSize", var("segCount"), div(var("sdd"), A.S)),
            replace_list("segFlash", var("segCount"), flash),
            replace_list("segKind", var("segCount"), kind),
            replace_list("segGhost", var("segCount"), ghost),
            ifelse(eq(var("sdy"), 0),
                   [ifelse(gt(var("sdx"), 0), [setv("dirBase", 90)],
                           [setv("dirBase", -90)])],
                   [ifelse(gt(var("sdy"), 0),
                           [setv("dirBase", atan(div(var("sdx"), var("sdy"))))],
                           [setv("dirBase", add(atan(div(var("sdx"), var("sdy"))), 180))])]),
            # 竖直造型在 Scratch 中 direction=90 为正立；旋转到绳方向需 +90
            replace_list("segDir", var("segCount"), add(var("dirBase"), 90)),
        ]

    EXT = 30.0 * A.S
    # 切绳后与高档一致：在命中分段处断开，锚点侧保留断口前段 + 30px 新点；
    # 糖果侧保留剩余绳段随尾点下落（两侧链点仍参与 Verlet，近无质量 inv=1e5）。
    build_segs = [
        setv("segCount", 0),
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            setv("arcBase", 0),
            ifelse(eq(item("ropeActive", var("ri")), 1), [
                # 用 Chaikin 细分近似原版高阶 Bezier 平滑绳曲线
                setv("pax", item("pX", item("rStart", var("ri")))),
                setv("pay", item("pY", item("rStart", var("ri")))),
                setv("si", 0),
                repeat(item("rN", var("ri")),
                       pair_indices() + [
                           setv("pqx", add(mul(0.75, item("pX", var("ai"))),
                                           mul(0.25, item("pX", var("bi"))))),
                           setv("pqy", add(mul(0.75, item("pY", var("ai"))),
                                           mul(0.25, item("pY", var("bi"))))),
                           setv("prx", add(mul(0.25, item("pX", var("ai"))),
                                           mul(0.75, item("pX", var("bi"))))),
                           setv("pry", add(mul(0.25, item("pY", var("ai"))),
                                           mul(0.75, item("pY", var("bi"))))),
                           ifelse(eq(var("si"), 0), [setv("sk", 1)], [setv("sk", 0)]),
                       ] + emit_seg(
                           var("pax"), var("pay"), var("pqx"), var("pqy"),
                           item("rFlash", var("ri")), var("sk")) + emit_seg(
                           var("pqx"), var("pqy"), var("prx"), var("pry"),
                           item("rFlash", var("ri")), 0) + [
                           setv("pax", var("prx")),
                           setv("pay", var("pry")),
                           chgv("si", 1),
                       ]),
            ] + emit_seg(
                var("pax"), var("pay"),
                item("pX", var("tailIdx")), item("pY", var("tailIdx")),
                item("rFlash", var("ri")), 1), [
                setv("rc", item("rCut", var("ri"))),
                # 原版 alpha = cutTime/2（60 帧线性淡出）-> Scratch GHOST 0..100
                setv("sk", mul(sub(1, div(item("rCutF", var("ri")), 60)), 100)),
                if_(gt(item("rCutF", var("ri")), 0), [
                    ifelse(lt(var("rc"), 2),
                           emit_seg(item("pX", item("rStart", var("ri"))),
                                    item("pY", item("rStart", var("ri"))),
                                    item("pX", item("rStart", var("ri"))),
                                    sub(item("pY", item("rStart", var("ri"))), EXT),
                                    0, 0, var("sk")), [
                        setv("si", 0),
                        repeat(sub(var("rc"), 1),
                               [setv("ai", add(item("rStart", var("ri")), var("si"))),
                                setv("bi", add(var("ai"), 1))] + emit_seg(
                                   item("pX", var("ai")), item("pY", var("ai")),
                                   item("pX", var("bi")), item("pY", var("bi")),
                                   0, 0, var("sk")) + [
                                   chgv("si", 1),
                               ]),
                        setv("ai", add(item("rStart", var("ri")), sub(var("rc"), 2))),
                        setv("bi", add(var("ai"), 1)),
                        setv("sdx", sub(item("pX", var("bi")), item("pX", var("ai")))),
                        setv("sdy", sub(item("pY", var("bi")), item("pY", var("ai")))),
                        setv("sdd", sqrt(add(mul(var("sdx"), var("sdx")),
                                             mul(var("sdy"), var("sdy"))))),
                        ifelse(gt(var("sdd"), 0),
                               [setv("sax", item("pX", var("bi"))),
                                setv("say", item("pY", var("bi"))),
                                setv("sbx", add(var("sax"), mul(div(var("sdx"), var("sdd")), EXT))),
                                setv("sby", add(var("say"), mul(div(var("sdy"), var("sdd")), EXT)))] + emit_seg(
                                   var("sax"), var("say"), var("sbx"), var("sby"),
                                   0, 0, var("sk")),
                               emit_seg(item("pX", var("bi")), item("pY", var("bi")),
                                        item("pX", var("bi")),
                                        sub(item("pY", var("bi")), EXT),
                                        0, 0, var("sk"))),
                    ]),
                    # 尾段：gameWon 时已切绳 hideTailParts=1 立即隐藏
                    if_(and_(gt(sub(item("rN", var("ri")), var("rc")), 0),
                             eq(item("rHide", var("ri")), 0)), [
                        setv("si", var("rc")),
                        repeat(sub(item("rN", var("ri")), var("rc")),
                               pair_indices() + emit_seg(
                                   item("pX", var("ai")), item("pY", var("ai")),
                                   item("pX", var("bi")), item("pY", var("bi")),
                                   0, 0, var("sk")) + [
                                   chgv("si", 1),
                               ]),
                    ]),
                ]),
            ]),
            chgv("ri", 1),
        ]),
    ]
    flash_decay = [
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            if_(gt(item("rFlash", var("ri")), 0), [
                replace_list("rFlash", var("ri"),
                             sub(item("rFlash", var("ri")), 1)),
            ]),
            if_(gt(item("rCutF", var("ri")), 0), [
                replace_list("rCutF", var("ri"),
                             sub(item("rCutF", var("ri")), 1)),
            ]),
            chgv("ri", 1),
        ]),
    ]
    bubble_step = [
        setv("popHit", 0),
        if_(eq(var("bubState"), 1), [
            setv("cd2", dist2(item("pX", var("tailIdx")), item("pY", var("tailIdx")),
                              var("bubX"), var("bubY"))),
            if_(lt(var("cd2"), BUB_CAP * BUB_CAP), [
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
            setv("cd2", dist2(mx(), my(), var("bubX"), var("bubY"))),
            if_(lt(var("cd2"), BUB_POP_R * BUB_POP_R), [
                # 原版 destroyRopesForCandy：戳破泡泡后解除绳索，糖果自由下落
                if_(eq(var("bubState"), 2), [
                    setv("ri", var("r0")),
                    repeat(var("ropeCount"), [
                        replace_list("ropeActive", var("ri"), 0),
                        chgv("ri", 1),
                    ]),
                    setv("ci", var("c0")),
                    repeat(var("conCount"), [
                        replace_list("cOn", var("ci"), 0),
                        chgv("ci", 1),
                    ]),
                ]),
                setv("bubState", 3), setv("bubPop", 0), setv("popHit", 1),
                play_sound("bubble_break"),
            ]),
        ]),
    ]
    cut_block = [
        if_(and_(mdown(), eq(var("popHit"), 0)), [
            # 必须按住并滑动（不能只点一下/按住不动）；用滑动轨迹线段检测是否扫过绳子中点
            if_(and_(eq(var("mouseWasDown"), 1),
                     gt(dist2(mx(), my(), var("prevMX"), var("prevMY")), 9)), [
                setv("swdx", sub(mx(), var("prevMX"))),
                setv("swdy", sub(my(), var("prevMY"))),
                setv("swdd", add(mul(var("swdx"), var("swdx")),
                                 mul(var("swdy"), var("swdy")))),
                setv("ri", var("r0")),
                repeat(var("ropeCount"), [
                    if_(eq(item("ropeActive", var("ri")), 1), [
                        setv("si", 0),
                        repeat(item("rN", var("ri")), pair_indices() + [
                            # 原版用手指滑动线段与每段绳子做精确线段相交判定；
                            # 不用“中点附近半径”判定，避免划过糖果附近凭空切绳。
                            *_seg_prep(
                                item("pX", var("ai")), item("pY", var("ai")),
                                item("pX", var("bi")), item("pY", var("bi")),
                                var("prevMX"), var("prevMY"), mx(), my()),
                            if_(_seg_hit(
                                item("pX", var("ai")), item("pY", var("ai")),
                                item("pX", var("bi")), item("pY", var("bi")),
                                var("prevMX"), var("prevMY"), mx(), my()), [
                                replace_list("ropeActive", var("ri"), 0),
                                replace_list("rCut", var("ri"), add(var("si"), 1)),
                                replace_list("rCutF", var("ri"), 60),
                                replace_list("rHide", var("ri"), 0),
                                replace_list("cOn",
                                             add(item("rC0", var("ri")), var("si")), 0),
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
        setv("prevMX", mx()), setv("prevMY", my()),
    ]
    collide = [
        setv("si", add(mul(sub(var("level"), 1), 3), 1)),
        repeat(3, [
            if_(eq(item("starFlags", var("si")), 0), [
                *star_bob(var("si")),
                setv("cd2", dist2(item("pX", var("tailIdx")), item("pY", var("tailIdx")),
                                  item("starX", var("si")),
                                  add(item("starY", var("si")), var("sbOff")))),
                if_(lt(var("cd2"), STAR_R * STAR_R), [
                    replace_list("starFlags", var("si"), 1),
                    # 原版吃星特效 obj_star_disappear 在当前位置播放（帧0..12，0.05s/帧）
                    setv("fxSlot", add(sub(var("si"), add(mul(sub(var("level"), 1), 3), 1)), 1)),
                    replace_list("fxOn", var("fxSlot"), 1),
                    replace_list("fxX", var("fxSlot"), item("starX", var("si"))),
                    replace_list("fxY", var("fxSlot"),
                                 add(item("starY", var("si")), var("sbOff"))),
                    replace_list("fxT", var("fxSlot"), var("tick")),
                    chgv("starGot", 1),
                    # 原版 GameScene: playSound(starsCollected + 0x3b) -> 依次 star_1/2/3
                    setv("starSnd", join("star_", add(mod(sub(var("starGot"), 1), 3), 1))),
                    play_sound(var("starSnd", string=True)),
                ]),
            ]),
            chgv("si", 1),
        ]),
        setv("cd2", dist2(item("pX", var("tailIdx")), item("pY", var("tailIdx")),
                          item("targetX", var("level")), item("targetY", var("level")))),
    ] + OM.mouth_blocks("cd2", 150) + [
        ifelse(lt(var("cd2"), 44 * 44), [
            # 原版 gameWon -> releaseAllRopes(0)：已切绳立即隐藏尾段；
            # 未切绳 setCut(parts.count-2) 从糖端断一节，2s 淡出。
            setv("ri", var("r0")),
            repeat(var("ropeCount"), [
                ifelse(eq(item("rCut", var("ri")), 0), [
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
            setv("winX0", item("pX", var("tailIdx"))),
            setv("winY0", item("pY", var("tailIdx"))),
            setv("winK", 0),
            setv("state", 1), broadcast("win"),
        ], [
            if_(or_(or_(lt(item("pY", var("tailIdx")), -430),
                        gt(item("pX", var("tailIdx")), 290)),
                    or_(lt(item("pX", var("tailIdx")), -290),
                        gt(item("pY", var("tailIdx")), 430))), [
                setv("state", 2), broadcast("lose"),
            ]),
        ]),
    ]
    def hit_expr(ex_, ey_, rect):
        x0, x1, y0, y1 = rect
        return and_(and_(gt(ex_, x0), lt(ex_, x1)), and_(gt(ey_, y0), lt(ey_, y1)))

    def st_rect(dx0, dy0, dx1, dy1):
        ax, ay = A.screen_to_stage(dx0, dy0)
        bx, by = A.screen_to_stage(dx1, dy1)
        return min(ax, bx), max(ax, bx), min(ay, by), max(ay, by)

    HUD_RECT_RESTART = st_rect(241, 4, 271, 35)
    HUD_RECT_PAUSE = st_rect(276, 5.75, 315, 34.25)
    hud_click = [
        if_(and_(mdown(), eq(var("hudWasDown"), 0)), [
            if_(hit_expr(mx(), my(), HUD_RECT_RESTART), [
                play_sound("tap"),
                setv("paused", 0), setv("mouseWasDown", 1),
                setv("prevMX", mx()), setv("prevMY", my()),
                broadcast("reset"),
                setv("mouseWasDown", 1),
                setv("prevMX", mx()), setv("prevMY", my()),
            ]),
            if_(hit_expr(mx(), my(), HUD_RECT_PAUSE), [
                play_sound("tap"),
                setv("paused", sub(1, var("paused"))),
                setv("mouseWasDown", 1),
                setv("prevMX", mx()), setv("prevMY", my()),
            ]),
        ]),
        ifelse(mdown(), [setv("hudWasDown", 1)], [setv("hudWasDown", 0)]),
    ]
    game_scripts = [
        ([when_flag(), setv("ready", 0), setv("level", 1), wait(0.05),
          broadcast("reset")], 60, 60),
        ([when_broadcast("reset"), proc_call("setup_level")], 60, 260),
        ([when_flag(), forever(hud_click + [
            if_(eq(var("paused"), 0), [
                if_(eq(var("ready"), 1), [
                    chgv("tick", 1), chgv("tutTick", 1), chgv("cbTick", 1),
                    if_(eq(var("state"), 0), [proc_call("step")]),
                    if_(eq(var("state"), 1), [proc_call("fall")]),
                    proc_call("flash_decay"),
                    proc_call("anim_update"),
                    if_(and_(eq(var("state"), 1), lt(var("winK"), 3)), [chgv("winK", 1)]),
                ]),
            ]),
            wait(0),
        ])], 420, 60),
        ([when_broadcast("win"), wait(2.0), if_(eq(var("state"), 1), [
            setv("winShown", 1),
            play_sound("win"),
        ])], 420, 440),
        ([when_broadcast("win"), wait(3.0), if_(eq(var("state"), 1), [
            setv("level", add(mod(var("level"), len(LEVELS)), 1)),
            broadcast("reset"),
        ])], 420, 620),
        ([when_broadcast("lose"), wait(1.0), if_(eq(var("state"), 2), [
            broadcast("reset"),
        ])], 420, 820),
        ([when_flag(), forever([play_sound_wait("game_music")])], 720, 260),
    ]
    game_procs = [
        ("setup_level", reset_body),
        ("step", physics + bubble_step + cut_block + build_segs + collide),
        # 过关后 2s 吃糖期间继续物理：断绳尾段随糖果下落离开画面，挂点侧绳自然下垂
        ("fall", physics + build_segs),
        ("flash_decay", flash_decay),
        ("anim_update", OM.build_anim_update(1, 2)),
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
                       ("monster_sad", "assets/audio/sfx/monster_sad.wav"),
                       ("bubble", "assets/audio/sfx/bubble.wav"),
                       ("bubble_break", "assets/audio/sfx/bubble_break.wav"),
                       ("win", "assets/audio/sfx/win.wav")]:
        data, rate, n = A.load_wav(rel)
        game_sounds.append(P.sound_wav(sname, data, rate, n))
    P.add_sprite("Game", [P.costume_png("blank", A.png_bytes(blank_png), 2, 2, (0, 0))],
                 visible=False, layer=14, sounds=game_sounds, scripts=game_scripts,
                 procs=game_procs)

    # ------------------------------------------------ 主角站立平台（原版 support，中心坐标与 target 相同）
    support_scripts = [
        ([when_flag(), hide(), forever([
            if_(eq(var("ready"), 1), [
                # 原版：preCut205x205 中心锚点 + quadOffset(53,85)，quad 98x102
                # => 画布中心相对 target 偏 (-0.5,+33.5) 设计 => 舞台 (-0.75,-50.25)
                gotoxy(sub(item("targetX", var("level")), 0.75),
                       sub(item("targetY", var("level")), 50.25)),
                show(),
            ]),
            wait(0),
        ])], 60, 60),
        ([when_broadcast("reset"),
          gotoxy(sub(item("targetX", var("level")), 0.75),
                 sub(item("targetY", var("level")), 50.25)),
          show()], 60, 260),
    ]
    P.add_sprite("Support", costumes_of("support"), visible=False, size=SPR_SIZE,
                 layer=2, scripts=support_scripts)

    # ------------------------------------------------ Om Nom 目标（原版时间线动画，纯原生）
    target_scripts = [
        ([when_flag(), hide(), forever([
            if_(eq(var("ready"), 1), [
                gotoxy(item("targetX", var("level")), item("targetY", var("level"))),
                if_(not_(eq(var("shownFrame"), var("tFrame"))), [
                    switch_costume_expr(join("f", var("tFrame"))),
                    setv("shownFrame", var("tFrame")),
                ]),
            ]),
            wait(0),
        ])], 60, 60),
        ([when_broadcast("reset"),
          gotoxy(item("targetX", var("level")), item("targetY", var("level"))),
          switch_costume("f0"), setv("shownFrame", 0), show()], 60, 260),
    ]
    P.add_sprite("Target", OM.target_costumes(P, A), visible=False, size=SPR_SIZE,
                 layer=4, scripts=target_scripts)
    blink_scripts = [
        ([when_flag(), hide(), forever([
            ifelse(and_(eq(var("ready"), 1), eq(var("blinkOn"), 1)), [
                gotoxy(item("targetX", var("level")), item("targetY", var("level"))),
                ifelse(eq(var("blinkK"), 0), [
                    switch_costume("blink54"),
                ], [
                    switch_costume("blink55"),
                ]),
                show(),
            ], [hide()]),
            wait(0),
        ])], 60, 60),
    ]
    P.add_sprite("Blink", OM.blink_costumes(P, A), visible=False, size=SPR_SIZE,
                 layer=5, scripts=blink_scripts)

    # ------------------------------------------------ 6 个挂钩（底图层 + 前景高光层）
    for i in range(1, 7):
        def hook_script(prefix):
            return [
                ([when_flag(), hide(), forever([
                    ifelse(and_(eq(var("ready"), 1),
                                lt(i, add(var("ropeCount"), 1))), [
                        switch_costume_expr(join(prefix, item("hookVar", add(var("r0"), i - 1)))),
                        gotoxy(item("hookX", add(var("r0"), i - 1)),
                               item("hookY", add(var("r0"), i - 1))),
                        show(),
                    ], [hide()]),
                    wait(0),
                ])], 60, 60),
            ]
        # 原版层级：钉子底图(帧0)在绳索下方（layer 6），前景高光(帧1)压绳（layer 8）
        P.add_sprite("HookBack%d" % i, costumes_of("hb1", "hb2"), visible=False, size=SPR_SIZE,
                     layer=6, scripts=hook_script("hb"))
        P.add_sprite("HookFront%d" % i, costumes_of("hf1", "hf2"), visible=False, size=SPR_SIZE,
                     layer=8, scripts=hook_script("hf"))

    # ------------------------------------------------ 绳索线段克隆池
    # 造型厚度按线段尺寸补偿：拉直时约 3 设计px（舞台 4.5px），与高档线宽一致
    # 两档厚度造型按线段比例补偿：无论半段/整段，拉直时视觉线宽都约 3 设计px
    def rope_costume(cname, thick, white=False, color=None):
        col = (255, 255, 255, 255) if white else (tuple(color) + (255,) if color else (77, 50, 31, 255))
        img = A.rope_line_png(anchor="center", width=64, length=150, thickness=thick, color=col)
        return P.costume_png(cname, A.png_bytes(img), 64, 150, center=(32, 75))
    rope_costs = [
        rope_costume("seg", 26), rope_costume("segW", 26, True),
        rope_costume("segS", 52), rope_costume("segSW", 52, True),
        rope_costume("segF", 13), rope_costume("segFW", 13, True),
    ]
    for _ci in range(16):
        _rgb = A.rope_chunk_rgb(_ci)
        rope_costs += [rope_costume("c%d" % _ci, 26, color=_rgb),
                       rope_costume("cS%d" % _ci, 52, color=_rgb),
                       rope_costume("cF%d" % _ci, 13, color=_rgb)]
    seg_scripts = [
        ([when_flag(), hide(), setv("myIdx", 0), repeat(POOL, [
            chgv("myIdx", 1), create_clone(),
        ]), hide()], 60, 60),
        ([when_clone(), forever([
            ifelse(lt(var("myIdx"), add(var("segCount"), 1)), [
                gotoxy(item("segMX", var("myIdx")), item("segMY", var("myIdx"))),
                pointdir(item("segDir", var("myIdx"))),
                setsize(mul(item("segSize", var("myIdx")), 1.06)),
                set_effect("GHOST", item("segGhost", var("myIdx"))),
                ifelse(eq(item("segKind", var("myIdx")), 1), [
                    ifelse(gt(item("segFlash", var("myIdx")), 0),
                           [switch_costume("segSW")],
                           [switch_costume_expr(join("cS", item("segPal", var("myIdx"))))]),
                ], [
                    ifelse(eq(item("segKind", var("myIdx")), 2), [
                        ifelse(gt(item("segFlash", var("myIdx")), 0),
                               [switch_costume("segFW")],
                               [switch_costume_expr(join("cF", item("segPal", var("myIdx"))))]),
                    ], [
                        ifelse(gt(item("segFlash", var("myIdx")), 0),
                               [switch_costume("segW")],
                               [switch_costume_expr(join("c", item("segPal", var("myIdx"))))]),
                    ]),
                ]),
                show(),
            ], [hide()]),
            wait(0),
        ])], 260, 60),
    ]
    P.add_sprite("RopeSeg", rope_costs, visible=False, layer=7,
                 local_vars={"myIdx": 0}, scripts=seg_scripts)

    # ------------------------------------------------ 糖果
    candy_scripts = [
        ([when_flag(), hide()], 60, 60),
        ([when_flag(), forever([
            ifelse(eq(var("ready"), 0), [hide()], [
                ifelse(eq(var("state"), 1), [
                    ifelse(lt(var("winK"), 3), [
                        gotoxy(
                            add(var("winX0"), mul(div(var("winK"), 3),
                                                  sub(item("targetX", var("level")), var("winX0")))),
                            add(var("winY0"), mul(div(var("winK"), 3),
                                                  sub(sub(item("targetY", var("level")), 10 * A.S),
                                                      var("winY0"))))),
                        setsize(mul(SPR_SIZE * 0.71, sub(1, div(var("winK"), 3)))),
                        show(),
                    ], [hide()]),
                ], [
                    gotoxy(item("pX", var("tailIdx")), item("pY", var("tailIdx"))),
                    setsize(SPR_SIZE * 0.71),
                    show(),
                ]),
            ]),
            wait(0),
        ])], 60, 180),
    ]
    P.add_sprite("Candy", costumes_of("candy"), visible=False, size=SPR_SIZE * 0.71,
                 layer=10, scripts=candy_scripts)

    # 原版 doCandyBlink：开场 1s 后播一次糖果旋转高光(5..14, 0.07s/帧) + 两次帧15闪光(0.3s)
    fx_names = ["fx%d" % i for i in range(5, 16)]
    fx_scripts = [
        ([when_flag(), hide()], 60, 60),
        ([when_flag(), forever([
            ifelse(and_(and_(eq(var("ready"), 1), eq(var("state"), 0)),
                        and_(not_(lt(var("cbTick"), 30)), lt(var("cbTick"), 56))), [
                gotoxy(item("pX", var("tailIdx")), item("pY", var("tailIdx"))),
                ifelse(lt(var("cbTick"), 50), [
                    clear_effects(),
                    setv("fxF", add(5, floorv(div(sub(var("cbTick"), 30), 2)))),
                    switch_costume_expr(join("fx", var("fxF"))),
                ], [
                    # 原版 track4 颜色 white -> 透明（0.2s）：帧15 闪光淡出
                    set_effect("GHOST", mul(div(sub(var("cbTick"), 50), 6), 100)),
                    switch_costume("fx15"),
                ]),
                show(),
            ], [hide(), clear_effects()]),
            wait(0),
        ])], 60, 180),
    ]
    P.add_sprite("CandyFx", costumes_of(*fx_names), visible=False, size=SPR_SIZE * 0.71,
                 layer=10, scripts=fx_scripts)

    # ------------------------------------------------ 泡泡（HD 原版帧：attached/flight/pop）
    bub_names = (["bub_a%d" % i for i in range(4)]
                 + ["bub_f%d" % i for i in range(14)]
                 + ["bub_p%d" % i for i in range(12)])
    bub_scripts = [
        ([when_flag(), hide()], 60, 60),
        ([when_flag(), forever([
            ifelse(and_(eq(var("ready"), 1), eq(var("bubState"), 1)), [
                gotoxy(var("bubX"), var("bubY")),
                # SD attached 仅第 0 帧有像素（1..3 为空白帧），空泡固定用第 0 帧
                switch_costume("bub_a0"),
                show(),
            ], [
                ifelse(eq(var("bubState"), 2), [
                    gotoxy(var("bubX"), var("bubY")),
                    chgv("bubFT", 1),
                    if_(gt(var("bubFT"), 1), [
                        setv("bubFT", 0), chgv("bubFF", 1),
                        if_(gt(var("bubFF"), 13), [setv("bubFF", 0)]),
                    ]),
                    switch_costume_expr(join("bub_f", var("bubFF"))),
                    show(),
                ], [
                    ifelse(eq(var("bubState"), 3), [
                        gotoxy(var("bubX"), var("bubY")),
                        switch_costume_expr(join("bub_p", var("bubPop"))),
                        show(),
                        chgv("bubPop", 1),
                        if_(gt(var("bubPop"), 11), [setv("bubState", 4)]),
                    ], [hide()]),
                ]),
            ]),
            wait(0),
        ])], 60, 200),
    ]
    P.add_sprite("Bubble", costumes_of(*bub_names), visible=False, size=SPR_SIZE,
                 layer=11, scripts=bub_scripts)

    # ------------------------------------------------ 三颗星星（HD 原版旋转光晕动画 + 上下浮动）
    star_names = ["s%d" % i for i in range(18)]
    for idx in range(1, 4):
        ss = [
            ([when_flag(), hide()], 60, 60),
            ([when_flag(), forever([
                setv("sIdx", add(mul(sub(var("level"), 1), 3), idx)),
                ifelse(or_(eq(var("ready"), 0),
                           or_(eq(item("starFlags", var("sIdx")), 1),
                               eq(var("state"), 1))), [hide()], [
                    # 原版 Star 位置时间线：y 上下各 3 设计像素，2.0s 周期
                    setv("stPh", mod(add(var("tick"), item("starPhase", var("sIdx"))), 60)),
                    ifelse(lt(var("stPh"), 30), [
                        setv("stU", div(var("stPh"), 15)),
                        setv("stOff", mul(num(STAR_AMP), mul(var("stU"), sub(2, var("stU"))))),
                    ], [
                        setv("stU", div(sub(var("stPh"), 30), 15)),
                        setv("stOff", mul(num(-STAR_AMP), mul(var("stU"), sub(2, var("stU"))))),
                    ]),
                    gotoxy(item("starX", var("sIdx")),
                           add(item("starY", var("sIdx")), var("stOff"))),
                    # 原版 idle 帧 1..18，0.05s/帧（20fps，30fps 下每 1.5 帧推进一帧）
                    switch_costume_expr(join("s", mod(floorv(div(var("tick"), 1.5)), 18))),
                    show(),
                ]),
                wait(0),
            ])], 60, 180),
        ]
        P.add_sprite("Star%d" % idx, costumes_of(*star_names), visible=False, size=SPR_SIZE,
                     layer=9, local_vars={"sIdx": idx, "stPh": 0, "stU": 0, "stOff": 0}, scripts=ss)

    # ------------------------------------------------ 吃星消失特效（3 槽）
    fx_names = ["sfx%d" % i for i in range(13)]
    for idx in range(1, 4):
        fs = [
            ([when_flag(), hide()], 60, 60),
            ([when_flag(), forever([
                ifelse(and_(eq(var("ready"), 1), eq(item("fxOn", idx), 1)), [
                    setv("fxF", floorv(div(sub(var("tick"), item("fxT", idx)), 1.5))),
                    ifelse(lt(var("fxF"), 13), [
                        gotoxy(item("fxX", idx), item("fxY", idx)),
                        switch_costume_expr(join("sfx", var("fxF"))),
                        show(),
                    ], [hide(), replace_list("fxOn", idx, 0)]),
                ], [hide()]),
                wait(0),
            ])], 60, 200),
        ]
        P.add_sprite("StarFx%d" % idx, costumes_of(*fx_names), visible=False, size=SPR_SIZE,
                     layer=13, local_vars={"fxF": 0}, scripts=fs)

    # ------------------------------------------------ 原版教程图形（虚线/箭头 + 手指）
    sign_costs = []
    for li_idx, lname in enumerate(LEVELS):
        lv = A.load_level("p00", lname)
        ov = A.tutorial_overlay_png(lv["signs"])
        w, h = ov.size
        sign_costs.append(P.costume_png("l%d" % (li_idx + 1), A.png_bytes(ov), w, h,
                                        center=(w / 2.0, h / 2.0)))
    def sign_branch(li_idx):
        if li_idx == len(LEVELS) - 1:
            return [switch_costume("l%d" % (li_idx + 1)), show()]
        return [ifelse(eq(var("level"), li_idx + 1),
                       [switch_costume("l%d" % (li_idx + 1))],
                       sign_branch(li_idx + 1)), show()]
    P.add_sprite("TutSigns", sign_costs, x=0, y=0, visible=False, size=SPR_SIZE, layer=12,
                 scripts=[([when_flag(), hide()], 60, 60),
                          ([when_broadcast("reset")] + sign_branch(0), 60, 160),
                          ([when_flag(), forever([
                              ifelse(and_(lt(var("tutTick"), var("tutTotal")),
                                          eq(var("winShown"), 0)), [
                                  show(),
                                  ifelse(lt(var("tutTick"), 30), [
                                      set_effect("GHOST", mul(sub(1, div(var("tutTick"), 30)), 100)),
                                  ], [
                                      ifelse(gt(var("tutTick"), sub(var("tutTotal"), 15)), [
                                          set_effect("GHOST", mul(sub(
                                              1, div(sub(var("tutTotal"), var("tutTick")), 15)), 100)),
                                      ], [set_effect("GHOST", 0)]),
                                  ]),
                              ], [hide()]),
                              wait(0),
                          ])], 60, 160)])
    hand_img = A.sign_hd_png(9)
    hw, hh = hand_img.size
    hand_cost = P.costume_png("hand", A.png_bytes(hand_img), hw, hh,
                              center=(hw / 2.0, hh / 2.0))
    hand_scripts = [
        ([when_flag(), hide()], 60, 60),
        ([when_flag(), forever([
            ifelse(and_(and_(eq(item("L_handOn", var("level")), 1), eq(var("winShown"), 0)),
                        lt(var("tutTick"), var("tutTotal"))), [
                # 原版 special=2 时间线循环 3.1s(93 帧)：0.5s 淡入 + 左侧停留至 1.5s，
                # 1.5~2.0s 缓入到 +115，2.0~2.5s 缓出到 +220，2.6~3.1s 淡出；rotation=10°
                setv("ht", mod(var("tutTick"), 93)),
                ifelse(lt(var("ht"), 45), [
                    setv("hpos", item("L_handX", var("level"))),
                ], [
                    ifelse(lt(var("ht"), 60), [
                        setv("hu", div(sub(var("ht"), 45), 15)),
                        setv("hpos", add(item("L_handX", var("level")),
                                         mul(115 * A.S, mul(var("hu"), var("hu"))))),
                    ], [
                        ifelse(lt(var("ht"), 75), [
                            setv("hu", div(sub(var("ht"), 60), 15)),
                            setv("hpos", add(add(item("L_handX", var("level")), 115 * A.S),
                                             mul(105 * A.S, mul(var("hu"), sub(2, var("hu")))))),
                        ], [
                            setv("hpos", add(item("L_handX", var("level")), 220 * A.S)),
                        ]),
                    ]),
                ]),
                ifelse(lt(var("ht"), 15), [
                    set_effect("GHOST", mul(sub(1, div(var("ht"), 15)), 100)),
                ], [
                    ifelse(gt(var("ht"), 78), [
                        set_effect("GHOST", mul(sub(1, div(sub(93, var("ht")), 15)), 100)),
                    ], [set_effect("GHOST", 0)]),
                ]),
                gotoxy(var("hpos"), item("L_handY", var("level"))),
                pointdir(100),
                show(),
            ], [hide()]),
            wait(0),
        ])], 60, 160),
    ]
    # 手指位于糖果/绳索下方（低于 RopeSeg=7、Star=9、Candy=10、Bubble=11、TutSigns=12）
    P.add_sprite("Hand", [hand_cost], visible=False, size=SPR_SIZE, layer=6, scripts=hand_scripts)

    # ------------------------------------------------ 原版 HUD：星槽 / 重玩 / 暂停 / 关卡标签
    star_costs = []
    for fi in range(11):
        im = A.atlas_frame_png(0xF1, fi)
        sw, sh = im.size
        star_costs.append(P.costume_png("h%d" % fi, A.png_bytes(im), sw, sh,
                                        center=(sw / 2.0, sh / 2.0)))
    for si in range(3):
        gx, gy = A.screen_to_stage(139.5 + 32.0 * si, 18.0)
        spin = []
        for fi in range(1, 11):
            spin += [switch_costume("h%d" % fi), wait(0.05)]
        s_scripts = [
            ([when_flag(), gotoxy(gx, gy), switch_costume("h0"), show()], 60, 60),
            ([when_flag(), forever([
                ifelse(gt(var("starGot"), si), [
                    if_(eq(var("done"), 0), [setv("done", 1)] + spin),
                    switch_costume("h10"),
                ], [
                    if_(eq(var("done"), 1), [setv("done", 0)]),
                    switch_costume("h0"),
                ]),
                wait(0.04),
            ])], 60, 180),
        ]
        P.add_sprite("HudStar%d" % (si + 1), star_costs, x=gx, y=gy, visible=True,
                     size=SPR_SIZE, layer=15, local_vars={"done": 0}, scripts=s_scripts)

    def hud_button(prefix, rid, up_idx, down_idx, cx, cy, rect):
        ups = A.atlas_frame_png(rid, up_idx); dws = A.atlas_frame_png(rid, down_idx)
        uw, uh = ups.size
        ucost = P.costume_png("up", A.png_bytes(ups), uw, uh, center=(uw / 2.0, uh / 2.0))
        dw, dh = dws.size
        dcost = P.costume_png("down", A.png_bytes(dws), dw, dh, center=(dw / 2.0, dh / 2.0))
        bx, by = A.screen_to_stage(cx, cy)
        scripts = [
            ([when_flag(), gotoxy(bx, by), switch_costume("up"), show()], 60, 60),
            ([when_flag(), forever([
                ifelse(and_(mdown(), hit_expr(mx(), my(), rect)),
                       [switch_costume("down")], [switch_costume("up")]),
                wait(0.04),
            ])], 60, 180),
        ]
        P.add_sprite(prefix, [ucost, dcost], x=bx, y=by, visible=True,
                     size=SPR_SIZE, layer=15, scripts=scripts)

    hud_button("HudRestart", 0xFA, 0, 1, 256.0, 19.5, HUD_RECT_RESTART)
    hud_button("HudPause", 0xFA, 4, 5, 295.5, 20.0, HUD_RECT_PAUSE)

    # 左上角三个原版道具按钮（hint OmNom / sp 闪电×2 / magnet 磁铁×2）
    for pk, pcx in (("hint", 18.0), ("sp", 53.5), ("magnet", 88.5)):
        pim = A.hud_power_png(pk); pw_, ph_ = pim.size
        pcost = P.costume_png(pk, A.png_bytes(pim), pw_, ph_, center=(pw_ / 2.0, ph_ / 2.0))
        px_, py_ = A.screen_to_stage(pcx, 19.5)
        P.add_sprite("HudPower_" + pk, [pcost], x=px_, y=py_, visible=True,
                     size=SPR_SIZE, layer=15,
                     scripts=[([when_flag(), gotoxy(px_, py_), show()], 60, 60)])

    # ------------------------------------------------ 教程文本（预渲染中文 PNG）
    def level_text(sp, li):
        lv = A.load_level("p00", li)
        if sp < len(lv["texts"]):
            attrs = lv["texts"][sp]
            img, pad = A.render_text(attrs["text"], float(attrs.get("width", 130)), px=2)
            gx, gy = A.to_stage(attrs["x"] - pad / 2.0, attrs["y"] - pad / 2.0)
            return img, gx, gy
        return None

    for sp, spname in enumerate(("GuideA", "GuideB")):
        costumes = []
        per_level = []
        for li_idx, lname in enumerate(LEVELS):
            li = li_idx + 1
            info = level_text(sp, lname)
            if info:
                img, gx, gy = info
                w, h = img.size
                cname = "l%d" % li
                costumes.append(P.costume_png(cname, A.png_bytes(img), w, h, center=(0, 0)))
                per_level.append((cname, gx, gy))
            else:
                per_level.append(None)
        if not costumes:
            costumes.append(P.costume_png("blank", A.png_bytes(blank_png), 2, 2, (0, 0)))
        def action(li_idx, info):
            if info is None:
                return [hide()]
            cname, gx, gy = info
            return [switch_costume(cname), gotoxy(gx, gy), set_effect("GHOST", 100), show()]

        def nest(li_idx):
            if li_idx == len(LEVELS) - 1:
                return action(li_idx, per_level[li_idx])
            return [ifelse(eq(var("level"), li_idx + 1),
                           action(li_idx, per_level[li_idx]), nest(li_idx + 1))]
        body = [when_broadcast("reset")] + nest(0)
        P.add_sprite(spname, costumes, visible=False, size=SPR_SIZE, layer=6,
                     scripts=[([when_flag(), hide()], 60, 60), (body, 60, 200),
                              ([when_flag(), forever([
                                  ifelse(lt(var("tutTick"), var("tutTotal")), [
                                      ifelse(lt(var("tutTick"), 30), [
                                          set_effect("GHOST", mul(sub(1, div(var("tutTick"), 30)), 100)),
                                      ], [
                                          ifelse(gt(var("tutTick"), sub(var("tutTotal"), 15)), [
                                              set_effect("GHOST", mul(sub(
                                                  1, div(sub(var("tutTotal"), var("tutTick")), 15)), 100)),
                                          ], [set_effect("GHOST", 0)]),
                                      ]),
                                  ], [hide()]),
                                  wait(0),
                              ])], 60, 200),
                              ([when_broadcast("win"), wait(2.0), if_(eq(var("state"), 1), [hide()])],
                               60, 300)])

    # ------------------------------------------------ 过关提示（与高档同尺寸/位置）
    # 原版 gameWon 后先播 2.0s 吃糖/咀嚼动画，再由 GameController 弹出过关结算
    win_img, _ = A.render_text("太棒了！", 240, px=2, size_design=38,
                               color=(255, 240, 130, 255), stroke=(120, 62, 22, 255))
    ww, wh = win_img.size
    win_cost = P.costume_png("win", A.png_bytes(win_img), ww, wh, center=(ww / 2.0, wh / 2.0))
    win_scripts = [
        ([when_flag(), hide()], 60, 60),
        ([when_broadcast("win"), wait(2.0),
          if_(eq(var("state"), 1), [gotoxy(0, 90), gotofront(), show()])], 60, 180),
        ([when_broadcast("reset"), hide()], 60, 320),
    ]
    P.add_sprite("WinText", [win_cost], visible=False, size=SPR_SIZE, layer=13,
                 scripts=win_scripts)

    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    proj = P.write(OUT)
    print("written", OUT, os.path.getsize(OUT), "bytes")
    print("targets:", [(t["name"], len(t["blocks"])) for t in proj["targets"]])
    print("blocks total:", sum(len(t["blocks"]) for t in proj["targets"]))
    return OUT


if __name__ == "__main__":
    build()
