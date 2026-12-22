"""中/低档纯原生积木复用的 Om Nom 原版时间线动画。

帧区间、0.05s/帧（20fps）、切换链、张嘴/闭嘴与问候逻辑取自原版
-[GameScene show] / Animation addAnimationWithID:Delay:Loop:First:Last:
与 -[GameScene simulationUpdate] 反编译结果，与高档 build_high.py 一致。
"""
from scratch_builder import (
    add, sub, mod, eq, lt, gt, and_, not_, join, var, rand,
    setv, chgv, if_, ifelse, play_sound,
)


# 原版 target 时间线：0:待机 0..18；1/2:随机待机；3:56..75；4:117..143；
# 5:失败 19..31；6:过关 41..44→9；7:张嘴 32..40（停在末帧）；
# 8:闭嘴 41..44→4；9:过关咀嚼 45..53 循环；10:问候 144..172；
# 11:睡觉 173..179；12:醒来 56..61,73..75
def anim_cases():
    return [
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


def extra_vars():
    return [
        ("tFrame", 0), ("anim", 0), ("aIdx", 0), ("aTick", 0),
        ("mouthOpen", 0), ("mouthCnt", 0),
        ("blinkTimer", 3), ("blinkOn", 0), ("blinkK", 0),
        ("idlesTimer", 12), ("animPick", 0),
        ("greetDone", 0), ("greetCnt", 39), ("shownFrame", -1),
    ]


def reset_body():
    return [
        setv("tFrame", 0),
        setv("anim", 0), setv("aIdx", 0), setv("aTick", 0),
        setv("mouthOpen", 0), setv("mouthCnt", 0),
        setv("blinkTimer", 3), setv("blinkOn", 0), setv("blinkK", 0),
        setv("idlesTimer", rand(5, 20)),
        if_(eq(var("greetDone"), 0), [setv("greetCnt", 39)]),
        setv("shownFrame", -1),
    ]


def mouth_blocks(cd2_var, threshold):
    return [
        ifelse(eq(var("mouthOpen"), 0), [
            if_(lt(var(cd2_var), threshold * threshold), [
                setv("mouthOpen", 1), setv("mouthCnt", 30),
                setv("anim", 7), setv("aIdx", 0), setv("tFrame", 32), setv("aTick", 0),
                play_sound("monster_open"),
            ]),
        ], [
            setv("mouthCnt", sub(var("mouthCnt"), 1)),
            if_(lt(var("mouthCnt"), 1), [
                ifelse(gt(var(cd2_var), threshold * threshold), [
                    setv("mouthOpen", 0),
                    setv("anim", 8), setv("aIdx", 0), setv("tFrame", 41), setv("aTick", 0),
                    play_sound("monster_close"),
                ], [
                    setv("mouthCnt", 30),
                ]),
            ]),
        ]),
    ]


def build_anim_update(win_state, lose_state):
    anim_switch = [setv("tFrame", 0)]
    for aid, cmds in reversed(anim_cases()):
        anim_switch = [ifelse(eq(var("anim"), aid), cmds, anim_switch)]
    return [
        if_(eq(var("state"), win_state), [
            if_(and_(not_(eq(var("anim"), 6)), not_(eq(var("anim"), 9))), [
                setv("anim", 6), setv("aIdx", 0), setv("tFrame", 41), setv("aTick", 0),
                play_sound("monster_chewing"),
            ]),
        ]),
        if_(eq(var("state"), lose_state), [
            if_(not_(eq(var("anim"), 5)), [
                setv("anim", 5), setv("aIdx", 0), setv("tFrame", 19), setv("aTick", 0),
                play_sound("monster_sad"),
            ]),
        ]),
        if_(and_(eq(var("state"), 0), eq(var("greetDone"), 0)), [
            setv("greetCnt", sub(var("greetCnt"), 1)),
            if_(lt(var("greetCnt"), 1), [
                setv("greetDone", 1),
                if_(and_(eq(var("anim"), 0), eq(var("mouthOpen"), 0)), [
                    setv("anim", 10), setv("aIdx", 0), setv("tFrame", 144), setv("aTick", 0),
                ]),
            ]),
        ]),
        # 20fps 关键帧推进（30fps 下每 3 帧推进 2 个关键帧）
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


def target_costumes(P, A, k=1, count=180, rid=0xEF):
    """Om Nom 时间线造型：默认取原版高清 char_animations_hd(0xEF)，
    画布 410px、配合 sprite size=75 与高档同尺寸显示。"""
    out = []
    for i in range(count):
        img = A.frame_canvas(rid, i, k)
        w, h = img.size
        out.append(P.costume_png("f%d" % i, A.png_bytes(img), w, h,
                                 center=(w / 2.0, h / 2.0)))
    return out


def blink_costumes(P, A, k=1, rid=0xEF):
    out = []
    for i in (54, 55):
        img = A.frame_canvas(rid, i, k)
        w, h = img.size
        out.append(P.costume_png("blink%d" % i, A.png_bytes(img), w, h,
                                 center=(w / 2.0, h / 2.0)))
    return out
