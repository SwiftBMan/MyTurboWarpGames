# -*- coding: utf-8 -*-
"""课堂初始工程生成器：从 build/high/levels 的完成版里挖掉本课要写的那一段物理，
   留下中文注释说明「写什么、用哪些变量、怎么验收」。

输出：build/high/course/ctr_course_1_N.sb3（初始版）
      完成版直接引用 build/high/levels/ctr_high_1_N.sb3，不再复制。

用法：
  python3 tools/build_course.py            # 生成全部
  python3 tools/build_course.py --check    # 只做结构自检
"""
import json
import os
import shutil
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LEV = os.path.join(ROOT, "build", "high", "levels")
OUTD = os.path.join(ROOT, "build", "high", "course")

# step 过程体里直接子块的顺序固定为 14 段（10 关完全一致，已实测）
SEG = {
    1: "Verlet 积分 + 30 轮松弛",
    2: "径向约束（锚点→第 j 点 = j×31.5 的硬上限）",
    3: "泡泡吸附（糖果靠近泡泡就被装进去）",
    4: "泡泡跟随糖果（bubX/bubY 每帧贴住糖果）",
    5: "戳破泡泡（点击泡泡）",
    6: "切绳判定 + 断绳处理",
    7: "鼠标按下状态记录",
    8: "记录 prevMX",
    9: "记录 prevMY",
    10: "星星循环计数复位",
    11: "星星收集",
    12: "目标距离 cd2",
    13: "OmNom 张嘴",
    14: "胜负判定",
}

# 每课：level=第几关, holes=挖掉哪几段, task=注释里写给学生的任务
LESSONS = [
    dict(n=1, level=1, holes=[11], task="""★ 第 1 课任务：把「星星收集」写回来

这一课要补的是 step 里第 11 段（原来是一个「重复执行 3 次」）。
现在它被挖掉了：糖果会正常下落、能吃进 OmNom 的嘴，但吃到星星没有反应。

保底（人人必做）：
  重复执行 3 次（si 从 1 到 3）：
    如果 <starFlags 第 si 项 = 0> 那么        ← 还没吃过
      如果 <糖果到第 si 颗星的距离² < 32×32> 那么
        把 starFlags 第 si 项 设为 1
        把 starGot 加 1
        把 hudSlot 设为 starGot
        把 hudAnim 设为 12
        播放 starSnd
      （距离²用 dx*dx+dy*dy，比开根号快，也别用「碰到」——星星是画出来的，没有碰撞体）

拔高：
  吃到时同时点亮吃星特效：fxSlot 取一个没在播的槽位，把 fxOn/fxX/fxY/fxT 写上（原版那段照抄即可）。

验收：
  糖果穿过三颗星 → 左上角星槽逐个点亮、星星消失、有音效；三颗都吃到 = 3/3。
  漏吃了也不会过关失败（原版允许），但星星数会少。

变量速查：pX/pY = 糖果尾点；starX/starY/starFlag（Stage 列表，按关卡偏移）；
         starGot / hudSlot / hudAnim / fxOn / fxX / fxY / fxT / tick"""),

    dict(n=2, level=2, holes=[6], task="""★ 第 2 课任务：把「切绳」写回来

这一课要补的是 step 里第 6 段（原来 34 块，是整套滑动线段相交判定）。
现在整段没了：无论怎么划，绳子都不断。

保底（人人必做，约 12 块）：
  如果 <鼠标按下?> 那么
    重复执行 ropeCount 次（ri 从 r0 开始）：
      如果 <ropeActive 第 ri 项 = 1> 那么
        取这根绳的尾点 pX/pY（第 tailIdx 项），算它到鼠标的距离²
        如果 <距离² < 40×40> 那么
          把 ropeActive 第 ri 项 设为 0     ← 绳子消失（render 靠这个判断）
          把 cOn 第 ci 项 设为 0（该绳所有约束）
          把 rCutF 第 ri 项 设为 60（2 秒淡出）
          播放 cutSnd
    （这就是「靠近就断」，判定粗糙但能通关）

拔高（对齐原版）：
  用线段相交替代距离判定：把「上一帧鼠标点 prevMX/prevMY → 当前鼠标点 mxD/myD」这条线段，
  和绳子的每一小段求交（叉积同号判断），碰到哪一段就在哪一段断（rCut 记段号）。
  原版就是这么做的，1_2 里三根绳交叉时只有被划过的那根会断。

验收：
  划过一根绳 → 只有这一根断，另外两根还在；糖果荡出去。
  三根都切对顺序才能进 OmNom 的嘴（切错会卡住，这是本关的难点）。

变量速查：ropeActive / rStart / rN / rC0 / rConLast / rCut / rCutF / rRest / tailIdx
         prevMX / prevMY / mxD / myD / mouseWasDown / cutSnd"""),

    dict(n=3, level=3, holes=[2], task="""★ 第 3 课任务：把「径向约束」写回来

这一课要补的是 step 里第 2 段（14 块）。
它保证「从锚点数第 j 个绳结，离锚点不能超过 j×31.5」——绳长就是靠这条硬上限成立的。
挖掉以后：绳子会像橡皮筋一样被拉长，长短不一的绳子看不出区别。

保底：
  重复执行 ropeCount 次（ri 从 r0 开始）：
    如果 <ropeActive 第 ri 项 = 1> 那么
      记 an = 这根绳的节点数 rN、锚点 rStart
      从锚点算 d = 尾点到锚点的距离
      如果 <d > an × 31.5> 那么
        按比例把尾点拉回 an × 31.5 处（x、y 各乘 31.5×an/d）

拔高：
  step 第 1 段里对**每个中间节点**也做同样的夹回（原版 Bungee::strengthen 对每个 j 都加约束），
  这样绳子摆动时不会「软塌塌」，形态才和原版一致。

验收：
  1-3 里三根绳长度不同（约 90 / 150 / 210 设计px）——
  绳短的那根把糖果吊得高、绳长的那根吊得低；切长绳糖果掉得更多。

变量速查：pX/pY（点坐标）、ropeActive / rStart / rN / r0 / ropeCount / tailIdx"""),

    dict(n=4, level=4, holes=[1], task="""★ 第 4 课任务：把「物理积分 + 松弛」写回来

这一课要补的是 step 里第 1 段（39 块，全课最难的一段）。
它做两件事：① 每个点按重力下落（Verlet：新位置 = 2×当前位置 − 上一位置 + 重力×dt²）；
② 30 轮「把每段绳长拉回 restLength」的松弛，让绳子看起来是绷紧的。
挖掉以后：点不动、绳不摆，整关是静止的。

保底（先让糖果会掉）：
  重复执行 2 次（两个物理子步，对齐原版 60Hz）：
    重复执行 pointCount 次（gi 从 p0 开始）：
      如果 <inv 第 gi 项 = 0>（锚点，钉死）→ 跳过
      否则：qX ← pX（存档上一帧）、pX ← 2pX − qX（惯性）、
            再给 y 加上重力 392×dt²（dt=1/60）
    重复执行 30 次：
      重复执行 conCount 次（ci 从 c0 开始）：
        如果 <cOn 第 ci 项 = 1>：把 cA/cB 两点按 cRest 拉回等距（各让一半）

拔高：
  让锚点（inv=0）也能跟着转盘转（第 10 课会用到），或者把 30 轮改成可调变量，观察 <=10 轮时的抖动。

验收：
  点绿旗，糖果挂在绳子下方轻轻晃；切绳后自由下落；四根绳都断掉才落进 OmNom（1-4 的四面拉绳）。

变量速查：pX/pY/qX/qY（当前点 / 上一帧点）、inv（0=锚点钉死，50=绳结，1=糖果尾点）
         cA/cB/cRest/cOn（约束两端、静止长度、是否生效）、pointCount/p0/conCount/c0/GDT2"""),

    dict(n=5, level=5, holes=[3], task="""★ 第 5 课任务：把「泡泡吸附」写回来

这一课要补的是 step 里第 3 段（7 块）。
它判断「糖果够不够靠近泡泡」，够近就把糖果装进泡泡（bubState 从 1 变 2）。
挖掉以后：泡泡在那儿飘，糖果怎么碰都不进去。

保底：
  如果 <bubState = 1> 那么            ← 1 = 泡泡在原地等
    算糖果到 (bubX, bubY) 的距离²
    如果 <距离² < 52×52> 那么          ← BUB_CAP=52 设计px
      把 bubState 设为 2               ← 2 = 已装进去，开始托举
      把 bubX / bubY 设为糖果当前位置（泡泡跟着糖果）
      播放泡泡音效

拔高：
  把方形判定换成圆形判定并调整半径，观察「差一点点也能吸进去」的手感差异；
  原版是方形判定（|dx|<cap 且 |dy|<cap），可以对比两种手感。

验收：
  糖果掉进泡泡 → 泡泡包住糖果 → 开始上升；再点一下泡泡就破（第 6 课补这段）。

变量速查：bubState（0=无泡，1=待吸，2=已装，3=已破）、bubX / bubY、pX/pY 的 tailIdx 项"""),

    dict(n=6, level=6, holes=[5], task="""★ 第 6 课任务：把「戳破泡泡」写回来

这一课要补的是 step 里第 5 段（16 块）。
它判断「玩家有没有点在泡泡上」，点中就扎破：泡泡破裂动画 + 糖果脱出重新下落。
挖掉以后：泡泡会一直带着糖果往上飞，永远出不了泡（1-6 的星星在很高的位置，必须扎破）。

保底：
  如果 <bubState = 2> 那么
    算鼠标点到 (bubX, bubY) 的距离²
    如果 <距离² < 48×48> 且 <鼠标刚按下（不是按住不放）> 那么
      把 bubState 设为 3
      把 popHit 设为 1
      播放 bubble_break 音效

拔高：
  原版 destroyRopesForCandy：扎破时把该关所有 ropeActive 设为 0、cOn 设为 0（绳子一起消失），
  糖果才不会拖着绳头飞。把这一段补上，再对比「不消绳」时的画面差异。

验收：
  泡泡升到星星高度 → 点一下 → 扑的一声 → 糖果脱出并下落。
  1-6 要「升到最上面那颗星的同一高度」再扎，早了吃不到星。

变量速查：bubState / bubX / bubY / BUB_POP_R（48）/ popHit / mxD / myD / mouseWasDown"""),

    dict(n=7, level=7, holes=[14], task="""★ 第 7 课任务：把「胜负判定」写回来

这一课要补的是 step 里第 14 段（24 块）。
它判断「糖果有没有进 OmNom 的嘴」→ 进则广播 win（3 秒后自动进下一关），
掉出屏幕下方则广播 lose（1 秒后重开）。
挖掉以后：糖果进嘴了也不过关、掉下去也不重开。

保底：
  算糖果尾点到 (targetX, targetY) 的距离²
  如果 <距离² < 30×30> 那么
    把所有 ropeActive 设为 0、cOn 设为 0（过关时绳子消失）
    把 state 设为 1
    广播 win
  否则如果 <糖果尾点跑出画面>（y < -30 或 y > 530 或 x < -50 或 x > 370）那么
    把 state 设为 2
    广播 lose

拔高：
  加分判定：过关时按 starGot 给 1~3 星（原版是吃几颗给几颗），并让 HUD 播放结算动画。

验收：
  糖果进嘴 → 停顿 → 「太棒了！」→ 自动下一关；掉出画面 → 1 秒后重开本关。

变量速查：state（0 进行中 / 1 过关 / 2 失败）、targetX/targetY（Stage 列表按关卡偏移）、
         ropeActive / cOn / rHide / winShown、广播 win / lose / reset"""),

    dict(n=8, level=8, holes=[4], task="""★ 第 8 课任务：把「泡泡跟随糖果」写回来

这一课要补的是 step 里第 4 段（只有 3 块，却是泡泡关的关键）。
泡泡把糖果装进去以后，泡泡自己也要跟着糖果走：bubX/bubY 每帧贴住糖果尾点。
挖掉以后：糖果被托着往上飞，但泡泡的坐标还停在原地 ——
画面上泡泡和糖果分家，玩家点原来的位置才「破」，等于这关点不到。

保底：
  如果 <bubState = 2> 那么
    把 bubX 设为 pX 的第 tailIdx 项
    把 bubY 设为 pY 的第 tailIdx 项

拔高：
  原版是「泡泡包着糖果一起动」，可以让泡泡有 0.1 秒延迟跟随（做个缓动），
  对比「硬跟随」的手感差异，并说明为什么原版不用缓动（判定位置必须和画面一致）。

验收：
  糖果被托起时，泡泡始终包着糖果（不分离）；点泡泡任意位置都能扎破；
  扎破位置 = 糖果位置。

变量速查：bubState（2 = 已装进去）、bubX / bubY、pX/pY 第 tailIdx 项"""),

    dict(n=9, level=9, holes=[13], task="""★ 第 9 课任务：把「OmNom 张嘴」写回来

这一课要补的是 step 里第 13 段（19 块）。
糖果靠近嘴巴时 OmNom 要张嘴等着（anim=7 停在第 8 帧张嘴姿势），
糖果进嘴后闭嘴开始咀嚼（anim=8 → anim=9 循环）。
挖掉以后：OmNom 一直待机，糖果「穿嘴而过」也不会吃。

保底：
  如果 <糖果到 target 的距离² < 100×100> 那么      ← 原版是 100 设计px
    如果 <mouthOpen = 0> 那么
      把 mouthOpen 设为 1、mouthCnt 设为 30
      把 anim 设为 7、aIdx 设为 0、tFrame 设为 32、aTick 设为 0   ← 张嘴时间线
  否则
    把 mouthCnt 减 1
    如果 <mouthCnt < 1> 那么
      如果 <距离² > 100×100> 那么
        把 mouthOpen 设为 0、anim 设为 8、tFrame 设为 41          ← 闭嘴时间线
      否则
        把 mouthCnt 设为 30（糖果还在嘴边，继续张嘴等着）
      （anim_update 过程会按 tFrame 自动推进帧，不用你写逐帧）

拔高：
  在长绳关（1-9）里让「糖果还在很高处」就提前张嘴（把 100 改成 140），
  对比原版：原版是近距离才张嘴，提前张嘴会显得 OmNom 很馋，但会误导玩家判断落点。

验收：
  糖果下落接近 OmNom（100 设计px 以内）→ 张嘴；进嘴 → 闭嘴咀嚼 → 过关动画。

变量速查：mouthOpen / mouthCnt / anim / aIdx / tFrame / aTick / targetX / targetY
         anim_update 过程（已有，负责按 tFrame 推帧）"""),

    dict(n=10, level=10, holes=[12], task="""★ 第 10 课任务：把「目标距离 cd2」接上，并给圆盘加旋转

这一课要补的是 step 里第 12 段（1 块）。别看它只有一块，第 13 段（张嘴）和第 14 段（胜负）
都读 cd2 —— 少了它，Om Nom 不张嘴、糖果进嘴也不过关。

保底：
  把 cd2 设为「糖果尾点到 (targetX, targetY) 的距离²」

拔高（本关重点，真的加机关）：
  1-10 的关卡数据里，三个锚点带 radius=45（原版是可以绕半径 45 的圆轨道移动的），
  本工程目前把锚点当固定点画。想还原它：
    在 step 第 1 段的点循环里，遇到 inv=0 的锚点：
      角度 += 转速（每子步 1.5°）
      pX = 锚点x + 45×cos(角度)
      pY = 锚点y + 45×sin(角度)
  锚点一动，径向约束和松弛会自动把整条绳带着转，糖果被甩起来。

验收：
  保底：糖果进嘴能过关、OmNom 会张嘴（这两件事都靠 cd2）。
  拔高：圆盘转起来 → 绳子跟着转 → 糖果被甩到能吃星的角度 → 切绳。

变量速查：cd2 / targetX / targetY / hookX / hookY / initInv（0=锚点）/ pX/pY"""),
]

HEADER = """★★★ 课堂初始工程（初始版）· 第 %d 课 %s ★★★

这是一份「素材、数据、渲染、音效都齐了，只缺一段逻辑」的工程：
  · 关卡数据已经装好（Stage 里的 initPX / initPY / cA / cB / starX … 都是本关真值）
  · 画面、HUD、动画、音效全部可用
  · 本课要写的那一段被挖掉了，缺口处就挂着这条注释（就在 Game 角色的 step 过程里）

怎么找到缺口：
  Game 角色 → 变量/自制积木区找到「step」定义 → 从上往下数，注释标着「★ 第 N 课任务」的那一块。

%s

（本注释可以删，删了不影响运行。完成版对照：ctr_high_1_%d.sb3）"""


def find_step(B):
    for k, v in B.items():
        if isinstance(v, dict) and v.get("opcode") == "procedures_definition":
            proto = B[v["inputs"]["custom_block"][1]]
            if proto.get("mutation", {}).get("proccode") == "step":
                return k
    raise SystemExit("找不到 step 定义")


def children(B, def_id):
    out = []
    k = B[def_id].get("next")
    while k:
        out.append(k)
        k = B[k].get("next")
    return out


def collect(B, bid, acc, stop=None):
    stack = [bid]
    while stack:
        k = stack.pop()
        while k and k != stop:
            v = B.get(k)
            if not isinstance(v, dict) or k in acc:
                break
            acc.add(k)
            for key, arr in v.get("inputs", {}).items():
                if isinstance(arr, list) and len(arr) > 1 and isinstance(arr[1], str) \
                        and arr[1] in B and key in ("SUBSTACK", "SUBSTACK2"):
                    stack.append(arr[1])
            k = v.get("next")


def build_one(cfg, proj_bytes, check_only=False):
    n = cfg["n"]
    src = os.path.join(LEV, "ctr_high_1_%d.sb3" % cfg["level"])
    with zipfile.ZipFile(src) as z:
        names = z.namelist()
        pj = json.loads(z.read("project.json").decode("utf-8"))
        blobs = {nm: z.read(nm) for nm in names if nm != "project.json"}

    g = None
    for t in pj["targets"]:
        if t["name"] == "Game":
            g = t
    B = g["blocks"]
    step = find_step(B)
    ch = children(B, step)
    if len(ch) != 14:
        raise SystemExit("第 %d 课：step 子块数 %d != 14，结构变了，停止" % (n, len(ch)))

    removed = set()
    for idx in cfg["holes"]:
        bid = ch[idx - 1]
        prev = None
        for c in ch:
            if c == bid:
                break
            prev = c
        nxt = B[bid].get("next")
        if prev is None:
            B[step]["next"] = nxt
        else:
            B[prev]["next"] = nxt
        collect(B, bid, removed, stop=nxt)
        # 记下注释锚点
        cfg.setdefault("_anchor", prev or step)

    for bid in removed:
        B.pop(bid, None)

    # 校验没有悬空引用
    dangling = []
    for k, v in B.items():
        if not isinstance(v, dict):
            continue
        nx = v.get("next")
        if nx and nx not in B:
            dangling.append((k, "next", nx))
        for key, arr in v.get("inputs", {}).items():
            if isinstance(arr, list) and len(arr) > 1 and isinstance(arr[1], str):
                if arr[1] not in B and key in ("SUBSTACK", "SUBSTACK2"):
                    dangling.append((k, key, arr[1]))
    if dangling:
        raise SystemExit("第 %d 课：悬空引用 %s" % (n, dangling[:5]))

    # 挂注释
    cid = "ctr_course_%d_task" % n
    anchor = cfg.get("_anchor") or step
    g.setdefault("comments", {})
    g["comments"][cid] = {
        "blockId": anchor,
        "x": 40, "y": 40, "width": 520, "height": 420,
        "minimized": False,
        "text": HEADER % (n, cfg["title"] if "title" in cfg else "", cfg["task"], cfg["level"]),
    }
    B[anchor]["comment"] = cid

    print("  第 %2d 课 1_%-2d 挖掉 %s → 剩 %d 块 (减 %d)"
          % (n, cfg["level"], cfg["holes"], len(B), len(removed)))
    if check_only:
        return None

    out = os.path.join(OUTD, "ctr_course_1_%d.sb3" % cfg["level"])
    tmp = out + ".tmp"
    with zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("project.json", json.dumps(pj, ensure_ascii=False))
        for nm, data in blobs.items():
            z.writestr(nm, data)
    shutil.move(tmp, out)
    return out


def main():
    check = "--check" in sys.argv
    if not check:
        os.makedirs(OUTD, exist_ok=True)
    for cfg in LESSONS:
        out = build_one(cfg, None, check)
        if out:
            print("    →", os.path.relpath(out, ROOT))


if __name__ == "__main__":
    main()
