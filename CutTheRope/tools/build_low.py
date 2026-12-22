# -*- coding: utf-8 -*-
"""低档：课堂极简版（纯原生积木，零扩展）。
- 舞台 480x852（iPhone 5 设计坐标 320x568 x1.5，顶对齐），糖豆点 Verlet + 绳索最大长度投影
- 关卡：第一章 1_1..1_5（原版坐标/长度/星星/中文教程/Om Nom）
- 支持多挂点绳（最多 4 根）与 1_5 泡泡：点击泡泡戳破，泡泡托举糖果上升
- 操作：鼠标按下/拖动划过绳子即切断；糖果落到 Om Nom 即过关
输出：CutTheRope/build/low/ctr_low.sb3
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
    atan, absv, roundv, floorv, ceilv, join, num, pos, txt, ang, var, mx, my, mdown,
    setv, chgv, show, hide, gotofront, gotoxy, setsize, point_towards, pointdir, rotate_right,
    switch_costume, switch_costume_expr, set_effect, change_effect, clear_effects,
    if_, ifelse, forever, repeat, repeat_until, wait, broadcast, broadcast_wait,
    stop_all_sounds, play_sound, play_sound_wait, add_list, replace_list, clear_list,
    item, llen, when_flag, when_broadcast, when_clicked, keypressed, proc_call,
    create_clone, when_clone,
)

OUT = os.path.join(A.ROOT, "build", "low", "ctr_low.sb3")
LEVELS = ["1_1", "1_2", "1_3", "1_4", "1_5"]
DT = 1.0 / 30.0
# 原版 HD 内部重力 784，内部坐标 2 倍于设计坐标 → 设计重力 392
G = 392.0 * A.S
GDT2 = G * DT * DT
RELAX = 10
MAX_ROPE = 4
SEG_POOL = 42
SEG_UNIT = 24.0       # 视觉绳段目标长度（舞台px）
CUT_R = 30.0          # 切绳点击容差（舞台px）
STAR_R = 32.0 * A.S
# 原版 Star 位置时间线关键帧幅度为 6 Retina 世界像素；Retina 世界坐标为设计坐标 2 倍，
# 故 320x480 设计坐标下上下各浮动 3 设计像素（2.0s 周期）
STAR_AMP = 3.0 * A.S
BUB_CAP = 52.0 * A.S
BUB_POP_R = 48.0 * A.S
BUB_LIFT = 3.0 * A.S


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


def rope_length(length_design, dist_stage):
    """原版 Bungee 总长 = length + 30 设计px（末尾链段为不足30的余数）。"""
    return (length_design + 30.0) * A.S


def build():
    P = SB.Project()
    # ---------------- 全局变量 / 列表 / 广播
    P.gvars([
        ("level", 1), ("state", 0), ("ready", 0),
        ("cx", 0), ("cy", 0), ("qx", 0), ("qy", 0), ("vx", 0), ("vy", 0),
        ("targetX", 0), ("targetY", 0), ("starGot", 0), ("starSnd", "star_1"),
        ("mouseWasDown", 0), ("prevMX", 0), ("prevMY", 0),
        ("swdx", 0), ("swdy", 0), ("swdd", 1), ("amx", 0), ("amy", 0),
        ("paused", 0), ("hudWasDown", 0),
        ("ri", 1), ("r0", 1), ("ropeCount", 0), ("si", 1), ("cr", 1),
        ("dx", 0), ("dy", 0), ("dd", 0), ("ff", 0),
        ("ct", 0), ("cd2", 0), ("tmpD2", 0), ("sden", 0), ("st", 0),
        ("bubState", 0), ("bubX", 0), ("bubY", 0), ("bubPop", 0), ("popHit", 0), ("ropeExt", 1),
        ("bubTick", 0), ("bubAF", 0), ("bubFF", 0), ("bubFT", 0),
        ("tick", 0), ("segCount", 0), ("cutDone", 0),
        ("tutTick", 0), ("tutTotal", 201), ("hu", 0),
        ("ht", 0), ("hpos", 0), ("cbTick", 0), ("fxF", 5),
        ("winShown", 0), ("winK", 0), ("winX0", 0), ("winY0", 0),
        ("rhx", 0), ("rhy", 0), ("rdx2", 0), ("rdy2", 0), ("rdist", 0),
        ("rslack", 0), ("rsag", 0), ("ropeHeld", 0), ("rsegN", 0), ("rMx", 0), ("rMy", 0),
        ("rux", 0), ("ruy", 0), ("rvx", 0), ("rvy", 0), ("rdot", 0),
        ("rAx", 0), ("rAy", 0), ("rBx", 0), ("rBy", 0), ("rT", 0), ("rT1", 0),
        ("rt", 0), ("rn0", 0), ("rsi", 0), ("rstub", 0), ("rchunk", 0), ("rfade", 0),
        ("rcc", 0), ("cuax", 0), ("cuay", 0), ("cubx", 0), ("cuby", 0),
        ("cudx", 0), ("cudy", 0), ("cudd", 0),
    ] + OM.extra_vars())
    for b in ("reset", "win", "lose"):
        P.gbroadcast(b)

    # ---------------- 关卡数据（多绳平铺表，1 基索引）
    hookX, hookY, ropeLen, ropeSegN = [], [], [], []
    L_r0, L_rc = [], []
    candyX, candyY, targetX, targetY = [], [], [], []
    bubX0, bubY0 = [], []
    sx, sy = [], []
    handOn, handX, handY = [], [], []
    for name in LEVELS:
        lv = A.load_level("p00", name)
        cand = lv["candy"]
        cx0, cy0 = A.to_stage(cand["x"], cand["y"])
        r0 = len(hookX) + 1
        for grab in lv["grabs"]:
            hx, hy = A.to_stage(grab["x"], grab["y"])
            dist = math.hypot(cx0 - hx, cy0 - hy)
            hookX.append(round(hx, 3)); hookY.append(round(hy, 3))
            rl = rope_length(float(grab["length"]), dist)
            ropeLen.append(round(rl, 3))
            ropeSegN.append(max(4, int(round(rl / SEG_UNIT))))
        L_r0.append(r0); L_rc.append(len(lv["grabs"]))
        candyX.append(round(cx0, 3)); candyY.append(round(cy0, 3))
        tgt = lv["target"]
        tx, ty = A.to_stage(tgt["x"], tgt["y"])
        targetX.append(round(tx, 3)); targetY.append(round(ty, 3))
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
        for st in lv["stars"][:3]:
            px, py = A.to_stage(st["x"], st["y"])
            sx.append(px); sy.append(py)
    while len(sx) < len(LEVELS) * 3:
        sx.append(0); sy.append(0)
    NR = len(hookX)
    P.glist("hookX", hookX)
    P.glist("hookY", hookY)
    P.glist("hookVar", [1] * NR)
    P.glist("segPal", [0] * (SEG_POOL + 2))
    P.glist("ropeLen", ropeLen)
    P.glist("ropeSegN", ropeSegN)
    P.glist("ropeActive", [1] * NR)
    P.glist("rFlash", [0] * NR)
    # 原版 cutTime=2.0 淡出（60 帧）：rLife 递减，stub 用 GHOST 0..100 淡出至消失
    P.glist("rLife", [0] * NR)
    P.glist("stubLen", [0] * NR)
    P.glist("segAX", [0] * (SEG_POOL + 2))
    P.glist("segAY", [0] * (SEG_POOL + 2))
    P.glist("segBX", [0] * (SEG_POOL + 2))
    P.glist("segBY", [0] * (SEG_POOL + 2))
    P.glist("segFlash", [0] * (SEG_POOL + 2))
    P.glist("segGhost", [0] * (SEG_POOL + 2))
    P.glist("segRope", [0] * (SEG_POOL + 2))
    P.glist("segJ", [0] * (SEG_POOL + 2))
    P.glist("segN", [0] * (SEG_POOL + 2))
    P.glist("L_r0", L_r0)
    P.glist("L_rc", L_rc)
    P.glist("L_candyX", candyX)
    P.glist("L_candyY", candyY)
    P.glist("L_targetX", targetX)
    P.glist("L_targetY", targetY)
    P.glist("bubX0", bubX0)
    P.glist("bubY0", bubY0)
    P.glist("L_starX", sx)
    P.glist("L_starY", sy)
    P.glist("starPhase", [0] * (len(LEVELS) * 3))
    P.glist("L_handOn", handOn)
    P.glist("L_handX", handX)
    P.glist("L_handY", handY)
    P.glist("starFlags", [0] * (len(LEVELS) * 3))
    P.glist("fxOn", [0] * 4)
    P.glist("fxX", [0] * 4)
    P.glist("fxY", [0] * 4)
    P.glist("fxT", [0] * 4)

    # ---------------- 资源
    bg = P.costume_png("bg_01", A.png_bytes(A.bg_png(1)), A.STAGE_W, A.STAGE_H,
                       center=(A.STAGE_W / 2, A.STAGE_H / 2))
    P.stage_costumes = [bg]

    # 与高档一致：使用原版高清图集（HD, k=1 引擎像素）
    sprite_canvas = {
        "candy": A.candy_png(1),
        # 原版 Grab::drawBack 底图（帧0）与 Grab::draw 前景高光（帧1）分开：
        # 层级为 钉子底图 < 绳索 < 钉子前景高光
        "hb1": A.frame_canvas(0xF5, 0, 1),
        "hb2": A.frame_canvas(0xF6, 0, 1),
        "hf1": A.frame_canvas(0xF5, 1, 1),
        "hf2": A.frame_canvas(0xF6, 1, 1),
        "support": A.support_png(1),
    }
    for _i, _img in enumerate(A.star_anim_canvases(1)):
        sprite_canvas["s%d" % _i] = _img
    # 原版吃星特效 obj_star_disappear_hd(0xf8) 帧0..12
    for _i in range(13):
        sprite_canvas["sfx%d" % _i] = A.frame_canvas(0xF8, _i, 1)
    for _i in range(4):
        sprite_canvas["bub_a%d" % _i] = A.frame_canvas(0xF2, _i, 1)
    for _i in range(14):
        sprite_canvas["bub_f%d" % _i] = A.frame_canvas(0xF3, _i, 1)
    for _i in range(12):
        sprite_canvas["bub_p%d" % _i] = A.frame_canvas(0xF4, _i, 1)
    # 原版 doCandyBlink（obj_candy_fx_hd 0xFF）：开场 1s 后糖果闪烁提示
    for _i in range(5, 16):
        sprite_canvas["fx%d" % _i] = A.frame_canvas(0xFF, _i, 1)
    SPR_SIZE = 75  # 高清 k=1 造型（2x 设计像素），舞台 1.5 倍 -> 75%
    cv_cache = {}

    def costume(name, img, center=None):
        key = name
        if key not in cv_cache:
            w, h = img.size
            cv_cache[key] = P.costume_png(name, A.png_bytes(img), w, h, center=center)
        return cv_cache[key]

    def spr_costumes(*names):
        out = []
        for n in names:
            img = sprite_canvas[n]
            w, h = img.size
            out.append(P.costume_png(n, A.png_bytes(img), w, h, center=(w / 2.0, h / 2.0)))
        return out

    # ---------------- 游戏主控（隐藏） ------------------------------------
    reset_body = [
        setv("ready", 0),
        setv("r0", item("L_r0", var("level"))),
        setv("ropeCount", item("L_rc", var("level"))),
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            replace_list("ropeActive", var("ri"), 1),
            replace_list("rFlash", var("ri"), 0),
            replace_list("rLife", var("ri"), 0),
            replace_list("stubLen", var("ri"), 0),
            # 原版 arc4random()&1 随机 obj_hook_01/02
            replace_list("hookVar", var("ri"), rand(1, 2)),
            chgv("ri", 1),
        ]),
        setv("segCount", 0), setv("tick", 0), setv("cutDone", 0),
        setv("tutTick", 0), setv("hu", 0),
        # 教程统一时长：手指时间线 loopsLimit=2（3.1s x 2 = 6.2s），文字/虚线/手指一起淡出
        setv("tutTotal", 186),
        setv("ht", 0), setv("hpos", 0), setv("cbTick", 0), setv("fxF", 5),
        setv("winShown", 0), setv("winK", 0), setv("winX0", 0), setv("winY0", 0),
        setv("cx", item("L_candyX", var("level"))),
        setv("cy", item("L_candyY", var("level"))),
        setv("qx", var("cx")), setv("qy", var("cy")),
        setv("vx", 0), setv("vy", 0),
        setv("targetX", item("L_targetX", var("level"))),
        setv("targetY", item("L_targetY", var("level"))),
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
        # 原版 Star 位置时间线随机相移 0.0~2.0s（步长 0.1s = 3 帧 @30fps）
        setv("si", add(mul(sub(var("level"), 1), 3), 1)),
        repeat(3, [
            replace_list("starPhase", var("si"), mul(rand(0, 20), 3)),
            chgv("si", 1),
        ]),
        setv("fi", 1),
        repeat(3, [replace_list("fxOn", var("fi"), 0), chgv("fi", 1)]),
        setv("mouseWasDown", 0), setv("prevMX", mx()), setv("prevMY", my()),
        setv("paused", 0),
        setv("dx", 0), setv("dy", 0), setv("dd", 0), setv("ct", 0), setv("cd2", 0),
    ] + OM.reset_body()
    for i in range(1, len(LEVELS) * 3 + 1):
        reset_body.append(replace_list("starFlags", num(i), num(0)))
    reset_body.append(setv("ready", 1))

    # 绳索约束松弛（糖果点投影到每根激活绳的最大长度圆内）
    relax_ropes = repeat(RELAX, [
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            if_(eq(item("ropeActive", var("ri")), 1), [
                setv("dx", sub(var("cx"), item("hookX", var("ri")))),
                setv("dy", sub(var("cy"), item("hookY", var("ri")))),
                setv("dd", sqrt(add(mul(var("dx"), var("dx")), mul(var("dy"), var("dy"))))),
                if_(gt(var("dd"), mul(item("ropeLen", var("ri")), var("ropeExt"))), [
                    setv("ff", div(mul(item("ropeLen", var("ri")), var("ropeExt")), var("dd"))),
                    # 绳绷紧时只修正位置，并去掉速度的径向分量：单点模型没有中间节点，
                    # 直接投影会把位置修正量变成巨大径向速度（第二关初始超长时糖果会向上飞过挂钩）。
                    setv("rux", div(var("dx"), var("dd"))),
                    setv("ruy", div(var("dy"), var("dd"))),
                    setv("rvx", sub(var("cx"), var("qx"))),
                    setv("rvy", sub(var("cy"), var("qy"))),
                    setv("rdot", add(mul(var("rvx"), var("rux")), mul(var("rvy"), var("ruy")))),
                    setv("cx", add(item("hookX", var("ri")), mul(var("dx"), var("ff")))),
                    setv("cy", add(item("hookY", var("ri")), mul(var("dy"), var("ff")))),
                    setv("qx", sub(var("cx"),
                                   sub(var("rvx"), mul(var("rdot"), var("rux"))))),
                    setv("qy", sub(var("cy"),
                                   sub(var("rvy"), mul(var("rdot"), var("ruy"))))),
                ]),
            ]),
            chgv("ri", 1),
        ]),
    ])

    bubble_step = [
        setv("popHit", 0),
        if_(eq(var("bubState"), 1), [
            setv("cd2", dist2(var("cx"), var("cy"), var("bubX"), var("bubY"))),
            if_(lt(var("cd2"), BUB_CAP * BUB_CAP), [
                setv("bubState", 2),
                setv("bubX", var("cx")), setv("bubY", var("cy")),
                play_sound("bubble"),
            ]),
        ]),
        if_(eq(var("bubState"), 2), [
            setv("bubX", var("cx")), setv("bubY", var("cy")),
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
                ]),
                setv("bubState", 3), setv("bubPop", 0), setv("popHit", 1),
                play_sound("bubble_break"),
            ]),
        ]),
    ]

    # 视觉绳段表：切线 / 戳泡命中判定都基于可见绳曲线
    def emit_vis(ax, ay, bx, by, rope, j, n, flash, ghost=0):
        return [
            setv("svdx", sub(bx, ax)),
            setv("svdy", sub(by, ay)),
            setv("svlen", sqrt(add(mul(var("svdx"), var("svdx")),
                                   mul(var("svdy"), var("svdy"))))),
            # 原版绳身沿弧长每 20 设计像素换色
            setv("spal", floorv(div(add(var("arcBase"), div(var("svlen"), 2)), 20))),
            if_(gt(var("spal"), 15), [setv("spal", 15)]),
            chgv("segCount", 1),
            replace_list("segPal", var("segCount"), var("spal")),
            chgv("arcBase", var("svlen")),
            replace_list("segAX", var("segCount"), ax),
            replace_list("segAY", var("segCount"), ay),
            replace_list("segBX", var("segCount"), bx),
            replace_list("segBY", var("segCount"), by),
            replace_list("segFlash", var("segCount"), flash),
            replace_list("segGhost", var("segCount"), ghost),
            replace_list("segRope", var("segCount"), rope),
            replace_list("segJ", var("segCount"), j),
            replace_list("segN", var("segCount"), n),
        ]

    def qb(h, m, c, t):
        om = sub(num(1), t)
        return add(add(mul(mul(om, om), h),
                       mul(mul(mul(num(2), om), t), m)),
                   mul(mul(t, t), c))

    # 低档保持简化单点物理；绳索只做视觉还原：端点+绳长推出下垂二次曲线
    rope_segments = [
        setv("segCount", 0),
        setv("ropeHeld", 0),
        # 原版绳索节点初始共线：糖果自由落体阶段整根绳保持直线，只有其他绳已绷紧时才出现静态下垂
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            if_(eq(item("ropeActive", var("ri")), 1), [
                setv("rhx", item("hookX", var("ri"))),
                setv("rhy", item("hookY", var("ri"))),
                setv("rdx2", sub(var("cx"), var("rhx"))),
                setv("rdy2", sub(var("cy"), var("rhy"))),
                setv("rdist", sqrt(add(mul(var("rdx2"), var("rdx2")),
                                       mul(var("rdy2"), var("rdy2"))))),
                if_(lt(sub(item("ropeLen", var("ri")), var("rdist")), num(2.0)), [
                    setv("ropeHeld", 1),
                ]),
            ]),
            chgv("ri", 1),
        ]),
        setv("ri", var("r0")),
        repeat(var("ropeCount"), [
            setv("arcBase", 0),
            ifelse(eq(item("ropeActive", var("ri")), 1), [
                setv("rhx", item("hookX", var("ri"))),
                setv("rhy", item("hookY", var("ri"))),
                setv("rdx2", sub(var("cx"), var("rhx"))),
                setv("rdy2", sub(var("cy"), var("rhy"))),
                setv("rdist", sqrt(add(mul(var("rdx2"), var("rdx2")),
                                       mul(var("rdy2"), var("rdy2"))))),
                setv("rslack", sub(item("ropeLen", var("ri")), var("rdist"))),
                if_(lt(var("rslack"), 0), [setv("rslack", 0)]),
                ifelse(eq(var("ropeHeld"), 1), [
                    ifelse(gt(var("rdist"), 0), [
                        setv("rsag", sqrt(div(mul(mul(3, var("rdist")), var("rslack")), 8))),
                    ], [setv("rsag", 0)]),
                ], [setv("rsag", 0)]),
                setv("rMx", div(add(var("rhx"), var("cx")), 2)),
                setv("rMy", sub(div(add(var("rhy"), var("cy")), 2),
                                mul(2, var("rsag")))),
                setv("rsegN", item("ropeSegN", var("ri"))),
                setv("rcc", 0),
                repeat(var("rsegN"), [
                    setv("rT", div(var("rcc"), var("rsegN"))),
                    setv("rT1", div(add(var("rcc"), 1), var("rsegN"))),
                    setv("rAx", qb(var("rhx"), var("rMx"), var("cx"), var("rT"))),
                    setv("rAy", qb(var("rhy"), var("rMy"), var("cy"), var("rT"))),
                    setv("rBx", qb(var("rhx"), var("rMx"), var("cx"), var("rT1"))),
                    setv("rBy", qb(var("rhy"), var("rMy"), var("cy"), var("rT1"))),
                ] + emit_vis(var("rAx"), var("rAy"), var("rBx"), var("rBy"),
                             var("ri"), add(var("rcc"), 1), var("rsegN"),
                             item("rFlash", var("ri"))) + [
                    chgv("rcc", 1),
                ]),
            ], [
                if_(and_(gt(item("stubLen", var("ri")), 0),
                         gt(item("rLife", var("ri")), 0)), [
                    setv("rfade", mul(sub(1, div(item("rLife", var("ri")), 60)), 100)),
                    setv("rchunk", ceilv(div(item("stubLen", var("ri")), SEG_UNIT))),
                    if_(lt(var("rchunk"), 1), [setv("rchunk", 1)]),
                    setv("rcc", 0),
                    repeat(var("rchunk"), [
                        setv("rT", mul(var("rcc"), SEG_UNIT)),
                        setv("rT1", add(var("rT"), SEG_UNIT)),
                        if_(gt(var("rT1"), item("stubLen", var("ri"))), [
                            setv("rT1", item("stubLen", var("ri"))),
                        ]),
                        setv("rAx", item("hookX", var("ri"))),
                        setv("rAy", sub(item("hookY", var("ri")), var("rT"))),
                        setv("rBx", item("hookX", var("ri"))),
                        setv("rBy", sub(item("hookY", var("ri")), var("rT1"))),
                    ] + emit_vis(var("rAx"), var("rAy"), var("rBx"), var("rBy"),
                                 var("ri"), add(var("rcc"), 1), var("rchunk"),
                                 0, var("rfade")) + [
                        chgv("rcc", 1),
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
            if_(gt(item("rLife", var("ri")), 0), [
                replace_list("rLife", var("ri"),
                             sub(item("rLife", var("ri")), 1)),
            ]),
            chgv("ri", 1),
        ]),
    ]

    cut_step = [
        if_(and_(mdown(), eq(var("popHit"), 0)), [
            # 必须按住并滑动（不能只点一下/按住不动）；用滑动轨迹线段检测是否扫过绳段中点
            if_(and_(eq(var("mouseWasDown"), 1),
                     gt(dist2(mx(), my(), var("prevMX"), var("prevMY")), 9)), [
                setv("swdx", sub(mx(), var("prevMX"))),
                setv("swdy", sub(my(), var("prevMY"))),
                setv("swdd", add(mul(var("swdx"), var("swdx")),
                                 mul(var("swdy"), var("swdy")))),
                setv("cutDone", 0),
                setv("si", 1),
                repeat(var("segCount"), [
                    if_(eq(var("cutDone"), 0), [
                        setv("cr", item("segRope", var("si"))),
                        if_(eq(item("ropeActive", var("cr")), 1), [
                            # 原版用手指滑动线段与每段绳子做精确线段相交判定；
                            # 不用“中点附近半径”判定，避免划过糖果附近凭空切绳。
                            *_seg_prep(
                                item("segAX", var("si")), item("segAY", var("si")),
                                item("segBX", var("si")), item("segBY", var("si")),
                                var("prevMX"), var("prevMY"), mx(), my()),
                            if_(_seg_hit(
                                item("segAX", var("si")), item("segAY", var("si")),
                                item("segBX", var("si")), item("segBY", var("si")),
                                var("prevMX"), var("prevMY"), mx(), my()), [
                                # 相交参数 t 用于计算原版切断后的残绳长度
                                setv("sden", sub(mul(var("dx"), var("swdy")),
                                                 mul(var("dy"), var("swdx")))),
                                ifelse(not_(eq(var("sden"), 0)), [
                                    setv("st", div(
                                        sub(mul(sub(var("prevMX"), item("segAX", var("si"))),
                                                var("swdy")),
                                            mul(sub(var("prevMY"), item("segAY", var("si"))),
                                                var("swdx"))),
                                        var("sden"))),
                                ], [setv("st", 0.5)]),
                                if_(lt(var("st"), 0), [setv("st", 0)]),
                                if_(gt(var("st"), 1), [setv("st", 1)]),
                                replace_list("ropeActive", var("cr"), 0),
                                replace_list("rLife", var("cr"), 60),
                                setv("rt", div(
                                    add(sub(item("segJ", var("si")), 1), var("st")),
                                    item("segN", var("si")))),
                                setv("rn0", ceilv(div(item("ropeLen", var("cr")),
                                                      30.0 * A.S))),
                                if_(lt(var("rn0"), 1), [setv("rn0", 1)]),
                                setv("rsi", floorv(mul(var("rt"), var("rn0")))),
                                if_(lt(var("rsi"), 0), [setv("rsi", 0)]),
                                if_(gt(var("rsi"), sub(var("rn0"), 1)), [
                                    setv("rsi", sub(var("rn0"), 1)),
                                ]),
                                replace_list("stubLen", var("cr"), add(
                                    mul(var("rsi"), div(item("ropeLen", var("cr")),
                                                        var("rn0"))),
                                    30.0 * A.S)),
                                setv("cutSnd", join("rope_bleak_", rand(1, 4))),
                                play_sound(var("cutSnd", string=True)),
                                setv("cutDone", 1),
                            ]),
                        ]),
                    ]),
                    chgv("si", 1),
                ]),
            ]),
        ]),
        ifelse(mdown(), [setv("mouseWasDown", 1)], [setv("mouseWasDown", 0)]),
        setv("prevMX", mx()),
        setv("prevMY", my()),
    ]

    # 星星拾取（当前关 3 颗）
    star_blocks = []
    for s in range(1, 4):
        fi = add(mul(sub(var("level"), 1), 3), s)
        star_blocks += [
            if_(eq(item("starFlags", fi), 0), [
                # 原版 Star 位置时间线：2.0s 周期上下各 6 设计像素（60 帧 @30fps）
                setv("sbPh", mod(add(var("tick"), item("starPhase", fi)), 60)),
                ifelse(lt(var("sbPh"), 30), [
                    setv("sbU", div(var("sbPh"), 15)),
                    # Scratch 坐标系 y 向上，与设计坐标上下相反：前半周期向上浮动
                    setv("sbOff", mul(num(STAR_AMP), mul(var("sbU"), sub(2, var("sbU"))))),
                ], [
                    setv("sbU", div(sub(var("sbPh"), 30), 15)),
                    setv("sbOff", mul(num(-STAR_AMP), mul(var("sbU"), sub(2, var("sbU"))))),
                ]),
                setv("tmpD2", dist2(var("cx"), var("cy"), item("L_starX", fi),
                                    add(item("L_starY", fi), var("sbOff")))),
                if_(lt(var("tmpD2"), STAR_R * STAR_R), [
                    replace_list("starFlags", fi, num(1)),
                    # 原版吃星特效 obj_star_disappear 在当前位置播放（帧0..12，0.05s/帧）
                    setv("fxSlot", add(sub(fi, add(mul(sub(var("level"), 1), 3), 1)), 1)),
                    replace_list("fxOn", var("fxSlot"), 1),
                    replace_list("fxX", var("fxSlot"), item("L_starX", fi)),
                    replace_list("fxY", var("fxSlot"),
                                 add(item("L_starY", fi), var("sbOff"))),
                    replace_list("fxT", var("fxSlot"), var("tick")),
                    chgv("starGot", 1),
                    # 原版 GameScene: playSound(starsCollected + 0x3b) -> 依次 star_1/2/3
                    setv("starSnd", join("star_", add(mod(sub(var("starGot"), 1), 3), 1))),
                    play_sound(var("starSnd", string=True)),
                ]),
            ]),
        ]

    physics_loop = [
        if_(eq(var("state"), 0),
            [
                # 泡泡托举时绳索弹性伸长 30%（原版弹性绳）
                ifelse(eq(var("bubState"), 2), [setv("ropeExt", 1.3)], [setv("ropeExt", 1)]),
                # Verlet 积分；泡泡托举时改按恒定速度上升（约束仍生效）
                ifelse(eq(var("bubState"), 2), [
                    setv("qx", var("cx")),
                    setv("qy", var("cy")),
                    setv("cy", add(var("cy"), BUB_LIFT)),
                ], [
                    setv("vx", sub(var("cx"), var("qx"))),
                    setv("vy", sub(var("cy"), var("qy"))),
                    setv("qx", var("cx")),
                    setv("qy", var("cy")),
                    setv("cx", add(var("cx"), var("vx"))),
                    setv("cy", add(var("cy"), sub(var("vy"), GDT2))),
                ]),
            ]
            + [relax_ropes] + bubble_step + cut_step + star_blocks
            + [
                setv("tmpD2", dist2(var("cx"), var("cy"), var("targetX"), var("targetY"))),
            ]
            + OM.mouth_blocks("tmpD2", 150)
            + [
                ifelse(lt(var("tmpD2"), 44 * 44), [
                    # 原版 gameWon -> releaseAllRopes：未切绳从糖端 setCut，统一 2s 淡出
                    setv("ri", var("r0")),
                    repeat(var("ropeCount"), [
                        ifelse(eq(item("ropeActive", var("ri")), 1), [
                            replace_list("ropeActive", var("ri"), 0),
                            replace_list("stubLen", var("ri"),
                                         item("ropeLen", var("ri"))),
                            replace_list("rLife", var("ri"), 60),
                        ], []),
                        chgv("ri", 1),
                    ]),
                    # 原版 gameWon：糖果 0.2s 内吸入 Om Nom 嘴中并缩小消失
                    setv("winX0", var("cx")), setv("winY0", var("cy")), setv("winK", 0),
                    setv("state", 2),
                    broadcast("win"),
                ], [
                    if_(or_(or_(lt(var("cy"), -420), gt(var("cx"), 280)),
                            or_(lt(var("cx"), -280), gt(var("cy"), 420))), [
                        setv("state", 3),
                        broadcast("lose"),
                    ]),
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
        ([when_flag(), setv("level", 1), wait(0.05), broadcast("reset")], 60, 60),
        ([when_broadcast("reset")] + reset_body, 60, 240),
        ([when_flag(), forever(hud_click + [
            if_(eq(var("paused"), 0), physics_loop + [
                if_(eq(var("ready"), 1), [
                    chgv("tick", 1), chgv("tutTick", 1), chgv("cbTick", 1),
                    proc_call("rope_segments"),
                    proc_call("flash_decay"),
                ]),
                proc_call("anim_update"),
                if_(and_(eq(var("state"), 2), lt(var("winK"), 3)), [chgv("winK", 1)]),
            ]),
            wait(0),
        ])], 380, 60),
        ([when_broadcast("win"), wait(2.0), if_(eq(var("state"), 2), [
            setv("winShown", 1),
            play_sound("win"),
        ])], 380, 440),
        ([when_broadcast("win"), wait(3.0), if_(eq(var("state"), 2), [
            setv("level", add(mod(var("level"), len(LEVELS)), 1)),
            broadcast("reset"),
        ])], 380, 560),
        ([when_broadcast("lose"), wait(1.0), if_(eq(var("state"), 3), [
            broadcast("reset"),
        ])], 380, 760),
        ([when_flag(), forever([play_sound_wait("game_music")])], 720, 260),
    ]
    # 声音挂到 Game 精灵上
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
    P.gvar("G", G)
    P.add_sprite("Game", [costume("blank", A.button_png("", 1, 1), center=(0, 0))],
                 visible=False, layer=12, sounds=game_sounds, scripts=game_scripts,
                 procs=[("anim_update", OM.build_anim_update(2, 3)),
                        ("rope_segments", rope_segments),
                        ("flash_decay", flash_decay)])

    # ---------------- 主角站立平台（原版 support，中心坐标与 target 相同） ----------
    support_scripts = [
        ([when_flag(), hide(), forever([
            if_(eq(var("ready"), 1), [
                # 原版：preCut205x205 中心锚点 + quadOffset(53,85)，quad 98x102
                # => 画布中心相对 target 偏 (-0.5,+33.5) 设计 => 舞台 (-0.75,-50.25)
                gotoxy(sub(item("L_targetX", var("level")), 0.75),
                       sub(item("L_targetY", var("level")), 50.25)),
                show(),
            ]),
            wait(0),
        ])], 60, 60),
        ([when_broadcast("reset"),
          gotoxy(sub(item("L_targetX", var("level")), 0.75),
                 sub(item("L_targetY", var("level")), 50.25)),
          show()], 60, 260),
    ]
    P.add_sprite("Support", spr_costumes("support"), visible=False, size=SPR_SIZE,
                 layer=2, scripts=support_scripts)

    # ---------------- Om Nom 目标（原版时间线动画，纯原生） --------------
    target_scripts = [
        ([when_flag(), hide(), forever([
            gotoxy(var("targetX"), var("targetY")),
            if_(not_(eq(var("shownFrame"), var("tFrame"))), [
                switch_costume_expr(join("f", var("tFrame"))),
                setv("shownFrame", var("tFrame")),
            ]),
            wait(0),
        ])], 60, 60),
        ([when_broadcast("reset"),
          gotoxy(var("targetX"), var("targetY")),
          switch_costume("f0"), setv("shownFrame", 0), show()], 60, 260),
    ]
    P.add_sprite("Target", OM.target_costumes(P, A), visible=False, size=SPR_SIZE,
                 layer=4, scripts=target_scripts)
    blink_scripts = [
        ([when_flag(), hide(), setv("bOn", 0), forever([
            ifelse(eq(var("blinkOn"), 1), [
                gotoxy(var("targetX"), var("targetY")),
                ifelse(eq(var("blinkK"), 0), [
                    switch_costume("blink54"),
                ], [
                    switch_costume("blink55"),
                ]),
                if_(eq(var("bOn"), 0), [show(), setv("bOn", 1)]),
                wait(0),
            ], [
                if_(eq(var("bOn"), 1), [hide(), setv("bOn", 0)]),
                wait(0.05),
            ]),
        ])], 60, 60),
    ]
    P.add_sprite("Blink", OM.blink_costumes(P, A), visible=False, size=SPR_SIZE,
                 layer=5, local_vars={"bOn": 0}, scripts=blink_scripts)

    # ---------------- 挂钩 / 绳索（最多 4 组，各自本地 hIdx） -------------
    def ridx():
        return add(item("L_r0", var("level")), sub(var("hIdx"), 1))

    for i in range(1, MAX_ROPE + 1):
        def hook_scripts(prefix):
            return [
                ([when_flag(), hide(), setv("hOn", 0), setv("hC", 0), forever([
                    ifelse(and_(eq(var("ready"), 1),
                                lt(sub(var("hIdx"), 1), item("L_rc", var("level")))), [
                        if_(not_(eq(item("hookVar", ridx()), var("hC"))), [
                            switch_costume_expr(join(prefix, item("hookVar", ridx()))),
                            setv("hC", item("hookVar", ridx())),
                        ]),
                        gotoxy(item("hookX", ridx()), item("hookY", ridx())),
                        if_(eq(var("hOn"), 0), [show(), setv("hOn", 1)]),
                        wait(0),
                    ], [
                        if_(eq(var("hOn"), 1), [hide(), setv("hOn", 0)]),
                        wait(0.05),
                    ]),
                ])], 60, 60),
            ]
        # 原版层级：钉子底图(帧0)在绳索下方（layer 6），前景高光(帧1)压绳（layer 8）
        P.add_sprite("HookBack%d" % i, spr_costumes("hb1", "hb2"), visible=False, size=SPR_SIZE,
                     layer=6, local_vars={"hIdx": i, "hOn": 0, "hC": 0},
                     scripts=hook_scripts("hb"))
        P.add_sprite("HookFront%d" % i, spr_costumes("hf1", "hf2"), visible=False, size=SPR_SIZE,
                     layer=8, local_vars={"hIdx": i, "hOn": 0, "hC": 0},
                     scripts=hook_scripts("hf"))

    # 绳索视觉线段克隆池：与高档同色同线宽，沿二次下垂曲线/断绳垂段绘制
    rope_img = A.rope_line_png(anchor="center", width=40, length=150, thickness=26)
    rope_cost = P.costume_png("seg", A.png_bytes(rope_img), 40, 150, center=(20, 75))
    rope_wimg = A.rope_line_png(anchor="center", width=40, length=150, thickness=26,
                                color=(255, 255, 255, 255))
    rope_wcost = P.costume_png("segW", A.png_bytes(rope_wimg), 40, 150, center=(20, 75))
    rope_costs = [rope_cost, rope_wcost]
    for _ci in range(16):
        _img = A.rope_line_png(anchor="center", width=40, length=150, thickness=26,
                               color=(tuple(A.rope_chunk_rgb(_ci)) + (255,)))
        rope_costs.append(P.costume_png("rc%d" % _ci, A.png_bytes(_img), 40, 150, center=(20, 75)))
    seg_scripts = [
        ([when_flag(), hide(), setv("myIdx", 0), repeat(SEG_POOL, [
            chgv("myIdx", 1), create_clone(),
        ]), hide()], 60, 60),
        ([when_clone(), setv("cOn", 0), setv("cKey", -1), setv("cGhost", -1), forever([
            ifelse(and_(eq(var("ready"), 1),
                        lt(var("myIdx"), add(var("segCount"), 1))), [
                setv("cuax", item("segAX", var("myIdx"))),
                setv("cuay", item("segAY", var("myIdx"))),
                setv("cubx", item("segBX", var("myIdx"))),
                setv("cuby", item("segBY", var("myIdx"))),
                setv("cudx", sub(var("cubx"), var("cuax"))),
                setv("cudy", sub(var("cuby"), var("cuay"))),
                setv("cudd", sqrt(add(mul(var("cudx"), var("cudx")),
                                      mul(var("cudy"), var("cudy"))))),
                gotoxy(div(add(var("cuax"), var("cubx")), 2),
                       div(add(var("cuay"), var("cuby")), 2)),
                ifelse(eq(var("cudy"), 0),
                       [ifelse(gt(var("cudx"), 0),
                               [setv("dirBase", 90)], [setv("dirBase", -90)])],
                       [ifelse(gt(var("cudy"), 0),
                               [setv("dirBase", atan(div(var("cudx"), var("cudy"))))],
                               [setv("dirBase", add(atan(div(var("cudx"), var("cudy"))), 180))])]),
                pointdir(add(var("dirBase"), 90)),
                setsize(mul(div(var("cudd"), A.S), 1.15)),
                if_(not_(eq(item("segGhost", var("myIdx")), var("cGhost"))), [
                    set_effect("GHOST", item("segGhost", var("myIdx"))),
                    setv("cGhost", item("segGhost", var("myIdx"))),
                ]),
                ifelse(gt(item("segFlash", var("myIdx")), 0), [
                    if_(not_(eq(var("cKey"), 100)), [
                        switch_costume("segW"),
                        setv("cKey", 100),
                    ]),
                ], [
                    if_(not_(eq(var("cKey"), item("segPal", var("myIdx")))), [
                        switch_costume_expr(join("rc", item("segPal", var("myIdx")))),
                        setv("cKey", item("segPal", var("myIdx"))),
                    ]),
                ]),
                if_(eq(var("cOn"), 0), [show(), setv("cOn", 1)]),
                wait(0),
            ], [
                if_(eq(var("cOn"), 1), [
                    hide(), setv("cOn", 0), setv("cKey", -1), setv("cGhost", -1),
                ]),
                wait(0.05),
            ]),
        ])], 260, 60),
    ]
    P.add_sprite("RopeSeg", rope_costs, visible=False, layer=7,
                 local_vars={"myIdx": 0, "cuax": 0, "cuay": 0, "cubx": 0,
                             "cuby": 0, "cudx": 0, "cudy": 0, "cudd": 0,
                             "cOn": 0, "cKey": -1, "cGhost": -1},
                 scripts=seg_scripts)

    # ---------------- 糖果 ----------------------------------------------
    candy_scripts = [
        ([when_flag(), hide()], 60, 60),
        ([when_flag(), forever([
            ifelse(eq(var("ready"), 0), [hide()], [
                ifelse(eq(var("state"), 2), [
                    ifelse(lt(var("winK"), 3), [
                        gotoxy(
                            add(var("winX0"), mul(div(var("winK"), 3),
                                                  sub(var("targetX"), var("winX0")))),
                            add(var("winY0"), mul(div(var("winK"), 3),
                                                  sub(sub(var("targetY"), 10 * A.S),
                                                      var("winY0"))))),
                        setsize(mul(SPR_SIZE * 0.71, sub(1, div(var("winK"), 3)))),
                        show(),
                    ], [hide()]),
                ], [
                    gotoxy(var("cx"), var("cy")),
                    setsize(SPR_SIZE * 0.71),
                    show(),
                ]),
            ]),
            wait(0),
        ])], 60, 300),
    ]
    P.add_sprite("Candy", spr_costumes("candy"), visible=False, size=SPR_SIZE * 0.71, layer=10,
                 scripts=candy_scripts)

    # 原版 doCandyBlink：开场 1s 后播一次糖果旋转高光(5..14, 0.07s/帧) + 两次帧15闪光(0.3s)
    fx_names = ["fx%d" % i for i in range(5, 16)]
    fx_scripts = [
        ([when_flag(), hide(), setv("fxOn", 0)], 60, 60),
        ([when_flag(), forever([
            ifelse(and_(and_(eq(var("ready"), 1), eq(var("state"), 0)),
                        and_(not_(lt(var("cbTick"), 30)), lt(var("cbTick"), 56))), [
                gotoxy(var("cx"), var("cy")),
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
                setv("fxOn", 1),
                wait(0),
            ], [
                if_(eq(var("fxOn"), 1), [hide(), clear_effects(), setv("fxOn", 0)]),
                wait(0.05),
            ]),
        ])], 60, 180),
    ]
    P.add_sprite("CandyFx", spr_costumes(*fx_names), visible=False, size=SPR_SIZE * 0.71,
                 layer=10, local_vars={"fxOn": 0}, scripts=fx_scripts)

    # ---------------- 泡泡（HD 原版帧：attached/flight/pop） -------------
    bub_names = (["bub_a%d" % i for i in range(4)]
                 + ["bub_f%d" % i for i in range(14)]
                 + ["bub_p%d" % i for i in range(12)])
    bub_scripts = [
        ([when_flag(), hide(), setv("bOn", 0)], 60, 60),
        ([when_flag(), forever([
            ifelse(and_(eq(var("ready"), 1), eq(var("bubState"), 1)), [
                gotoxy(var("bubX"), var("bubY")),
                # SD attached 仅第 0 帧有像素（1..3 为空白帧），空泡固定用第 0 帧
                switch_costume("bub_a0"),
                if_(eq(var("bOn"), 0), [show(), setv("bOn", 1)]),
                wait(0),
            ], [
                ifelse(eq(var("bubState"), 2), [
                    gotoxy(var("bubX"), var("bubY")),
                    chgv("bubFT", 1),
                    if_(gt(var("bubFT"), 1), [
                        setv("bubFT", 0), chgv("bubFF", 1),
                        if_(gt(var("bubFF"), 13), [setv("bubFF", 0)]),
                    ]),
                    switch_costume_expr(join("bub_f", var("bubFF"))),
                    if_(eq(var("bOn"), 0), [show(), setv("bOn", 1)]),
                    wait(0),
                ], [
                    ifelse(eq(var("bubState"), 3), [
                        gotoxy(var("bubX"), var("bubY")),
                        switch_costume_expr(join("bub_p", var("bubPop"))),
                        if_(eq(var("bOn"), 0), [show(), setv("bOn", 1)]),
                        chgv("bubPop", 1),
                        if_(gt(var("bubPop"), 11), [setv("bubState", 4)]),
                        wait(0),
                    ], [
                        if_(eq(var("bOn"), 1), [hide(), setv("bOn", 0)]),
                        wait(0.05),
                    ]),
                ]),
            ]),
        ])], 60, 200),
    ]
    P.add_sprite("Bubble", spr_costumes(*bub_names), visible=False, size=SPR_SIZE,
                 layer=11, local_vars={"bOn": 0}, scripts=bub_scripts)

    # ---------------- 三颗星星（HD 原版旋转光晕动画 + 上下浮动） -----------------
    star_names = ["s%d" % i for i in range(18)]
    for idx in range(1, 4):
        li = add(mul(sub(var("level"), 1), 3), idx)
        star_scripts = [
            ([when_flag(), hide()], 60, 60),
            ([when_broadcast("reset"),
              setv("sIdx", li),
              gotoxy(item("L_starX", var("sIdx")), item("L_starY", var("sIdx"))),
              switch_costume("s0"),
              show()], 60, 180),
            ([when_flag(), forever([
                ifelse(eq(item("starFlags", var("sIdx")), 1), [hide()], [
                    # 原版 Star 位置时间线：y 上下各 6 设计像素，2.0s 周期
                    setv("stPh", mod(add(var("tick"), item("starPhase", var("sIdx"))), 60)),
                    ifelse(lt(var("stPh"), 30), [
                        setv("stU", div(var("stPh"), 15)),
                        setv("stOff", mul(num(STAR_AMP), mul(var("stU"), sub(2, var("stU"))))),
                    ], [
                        setv("stU", div(sub(var("stPh"), 30), 15)),
                        setv("stOff", mul(num(-STAR_AMP), mul(var("stU"), sub(2, var("stU"))))),
                    ]),
                    gotoxy(item("L_starX", var("sIdx")),
                           add(item("L_starY", var("sIdx")), var("stOff"))),
                    # 原版 idle 帧 1..18，0.05s/帧（20fps，30fps 下每 1.5 帧推进一帧）
                    switch_costume_expr(join("s", mod(floorv(div(var("tick"), 1.5)), 18))),
                    show(),
                ]),
                wait(0),
            ])], 60, 360),
        ]
        P.add_sprite("Star%d" % idx, spr_costumes(*star_names), visible=False, size=SPR_SIZE,
                     layer=9, local_vars={"sIdx": idx, "stPh": 0, "stU": 0, "stOff": 0}, scripts=star_scripts)

    # ---------------- 吃星消失特效（3 槽） ----------------
    fx_names = ["sfx%d" % i for i in range(13)]
    for idx in range(1, 4):
        fx_scripts = [
            ([when_flag(), hide(), setv("fOn", 0)], 60, 60),
            ([when_flag(), forever([
                ifelse(and_(eq(var("ready"), 1), eq(item("fxOn", idx), 1)), [
                    setv("fxF", floorv(div(sub(var("tick"), item("fxT", idx)), 1.5))),
                    ifelse(lt(var("fxF"), 13), [
                        gotoxy(item("fxX", idx), item("fxY", idx)),
                        switch_costume_expr(join("sfx", var("fxF"))),
                        if_(eq(var("fOn"), 0), [show(), setv("fOn", 1)]),
                        wait(0),
                    ], [
                        replace_list("fxOn", idx, 0),
                        if_(eq(var("fOn"), 1), [hide(), setv("fOn", 0)]),
                        wait(0),
                    ]),
                ], [
                    if_(eq(var("fOn"), 1), [hide(), setv("fOn", 0)]),
                    wait(0.05),
                ]),
            ])], 60, 200),
        ]
        P.add_sprite("StarFx%d" % idx, spr_costumes(*fx_names), visible=False, size=SPR_SIZE,
                     layer=13, local_vars={"fxF": 0, "fOn": 0}, scripts=fx_scripts)

    # ---------------- 原版教程图形（虚线/箭头 + 手指） ----------------
    sign_costs = []
    for li, name in enumerate(LEVELS):
        lv = A.load_level("p00", name)
        ov = A.tutorial_overlay_png(lv["signs"])
        w, h = ov.size
        sign_costs.append(P.costume_png("l%d" % (li + 1), A.png_bytes(ov), w, h,
                                        center=(w / 2.0, h / 2.0)))
    def sign_branch(li):
        if li == len(LEVELS) - 1:
            return [switch_costume("l%d" % (li + 1)), show()]
        return [ifelse(eq(var("level"), li + 1), [switch_costume("l%d" % (li + 1))],
                       sign_branch(li + 1)), show()]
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

    # ---------------- 原版 HUD：星槽 / 重玩 / 暂停 / 关卡标签 ----------------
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

    # ---------------- 教程文本（预渲染中文 PNG，最多两块） ----------------
    guide_texts = {i: [] for i in range(len(LEVELS))}
    for li, name in enumerate(LEVELS):
        lv = A.load_level("p00", name)
        for attrs in lv["texts"][:2]:
            img, pad = A.render_text(attrs["text"], float(attrs.get("width", 130)) * 1.0, px=2)
            gx, gy = A.to_stage(attrs["x"] - pad / 2.0, attrs["y"] - pad / 2.0)
            guide_texts[li].append((img, gx, gy))
    for slot, spname in enumerate(("GuideA", "GuideB")):
        costumes = []
        branches = []
        for li in range(len(LEVELS)):
            cname = "l%d" % (li + 1)
            if slot < len(guide_texts[li]):
                img, gx, gy = guide_texts[li][slot]
                w, h = img.size
                costumes.append(P.costume_png(cname, A.png_bytes(img), w, h, center=(0, 0)))
                branches.append((cname, gx, gy, True))
            else:
                blank = A.button_png("", 1, 1, px=1)
                costumes.append(P.costume_png(cname, A.png_bytes(blank), 1, 1, center=(0, 0)))
                branches.append((cname, 0, 0, False))

        def mk(c, x, y, v):
            r = [switch_costume(c)]
            r += [gotoxy(x, y), set_effect("GHOST", 100), show()] if v else [hide()]
            return r

        def branch_at(li):
            c, x, y, v = branches[li]
            if li == len(LEVELS) - 1:
                return mk(c, x, y, v)
            return [ifelse(eq(var("level"), li + 1), mk(c, x, y, v), branch_at(li + 1))]

        body = [when_broadcast("reset")] + branch_at(0)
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
                              ([when_broadcast("win"), wait(2.0), if_(eq(var("state"), 2), [hide()])],
                               60, 300)])

    # ---------------- 过关提示（与高档同尺寸/位置） --------------------
    # 原版 gameWon 后先播 2.0s 吃糖/咀嚼动画，再由 GameController 弹出过关结算
    win_img, _ = A.render_text("太棒了！", 240, px=2, size_design=38,
                               color=(255, 240, 130, 255), stroke=(120, 62, 22, 255))
    ww, wh = win_img.size
    win_cost = P.costume_png("win", A.png_bytes(win_img), ww, wh, center=(ww / 2.0, wh / 2.0))
    win_scripts = [
        ([when_flag(), hide()], 60, 60),
        ([when_broadcast("win"), wait(2.0),
          if_(eq(var("state"), 2), [gotoxy(0, 90), gotofront(), show()])], 60, 180),
        ([when_broadcast("reset"), hide()], 60, 320),
    ]
    P.add_sprite("WinText", [win_cost], visible=False, size=SPR_SIZE, layer=13, scripts=win_scripts)

    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    proj = P.write(OUT)
    nblocks = sum(len(t["blocks"]) for t in proj["targets"])
    print("written", OUT, os.path.getsize(OUT), "bytes")
    print("targets:", [(t["name"], len(t["blocks"])) for t in proj["targets"]])
    print("blocks total:", nblocks)
    return OUT


if __name__ == "__main__":
    build()
