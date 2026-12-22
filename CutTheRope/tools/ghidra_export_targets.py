# -*- coding: utf-8 -*-
"""从 reverse/objc_classes.json 生成 Ghidra 反编译目标清单 TSV（Class<TAB>selector<TAB>imp）。

只导出核心玩法相关的类（不含第三方 SDK、菜单/商店/广告 UI）。
输出：reverse/decompiled/_targets.tsv
"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REV = os.path.join(ROOT, "reverse")
OUT = os.path.join(REV, "decompiled", "_targets.tsv")

CORE_CLASSES = [
    # 关卡/场景/总控
    "GameScene", "GameController", "GameView", "BaseElement", "ElementFactory", "Camera2D",
    # 物件基类与特殊物件
    "CTRGameObject", "GameObject", "GameObjectSpecial", "BindableGameObject",
    # 糖果与运动件
    "Grab", "Bouncer", "Bubble", "Spikes", "Sock", "Pump", "SteamTube", "Transporter",
    "TransporterPlate", "RotatedCircle", "Lantern", "LightBulb", "BoxGap", "BoxGapContainer",
    "Star", "StarsBreak", "Bungee", "BungeeDrawer", "Razor", "MonsterSlot",
    "SCandy", "SlowMotionCandy", "CandyBreak", "HiddenElement", "TutorialText",
    # 幽灵系列
    "Ghost", "GhostGrab", "GhostBouncer", "GhostBubble", "GhostMorphingCloud",
    "GhostMorpingParticles", "GhostSupportingClouds",
    # 绳物理与动画/移动器
    "ConstraintSystem", "MaterialPoint", "Constraint", "ConstraintedPoint",
    "Mover", "CTRMover", "StarsMagnitMover", "Timeline", "TimelineTrack",
    "Animation", "AnimationHelper",
]


def main():
    classes = {c["name"]: c for c in json.load(open(os.path.join(REV, "objc_classes.json"), encoding="utf-8"))}
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    rows = 0
    missing = []
    with open(OUT, "w", encoding="utf-8") as f:
        for name in CORE_CLASSES:
            c = classes.get(name)
            if not c:
                missing.append(name)
                continue
            for m in c["methods"]:
                f.write("%s\t%s\t0x%x\n" % (name, m["selector"], m["imp"]))
                rows += 1
    print("classes:", len(CORE_CLASSES) - len(missing), "methods:", rows, "missing:", missing)


if __name__ == "__main__":
    main()
