# -*- coding: utf-8 -*-
"""课堂初始工程生成器：从 build/high/levels 的完成版生成课程工程。

新结构（封装由 refactor_high.py 统一完成，只搬移积木、不改任何逻辑）：
  · 整包/单关/课程包里的长脚本都被封装成带标签的自制积木：
      S01..S14 …【学生·第 N 课】/【框架】、画…（图层）、init..、anim..、fall..、frame..
  · 课程初始版：本课 hole 对应的那只 S 段积木定义体被清空（step 中的调用保留），
    学生在「自制积木」面板打开带【学生·第 N 课】标签的空定义写代码；
  · 第 1 课额外保留任务 A：render 只留 tick + cr2d_begin，画图层积木（1_1 无泡泡，
    为 9 只）的定义保留、调用由学生自己接；完成版 ctr_course_1_1_done.sb3 调用全部接好。

标准构建顺序（仓库根，统一用 Toolbox 内置 Python）：
  Toolbox\\py.bat CutTheRope\\tools\\build_high.py
  Toolbox\\py.bat CutTheRope\\tools\\build_high.py --split
  Toolbox\\py.bat CutTheRope\\tools\\build_course.py
  Toolbox\\py.bat CutTheRope\\tools\\refactor_high.py --all

用法：
  Toolbox\\py.bat CutTheRope\\tools\\build_course.py            # 生成全部
  Toolbox\\py.bat CutTheRope\\tools\\build_course.py --check    # 只做结构自检
"""
import json
import os
import shutil
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import refactor_high as RH

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LEV = os.path.join(ROOT, "build", "high", "levels")
OUTD = os.path.join(ROOT, "build", "high", "course")

WOFF = 44  # 设计坐标 → 画面坐标的固定偏移（render 里每处 Y 都 +44）


def render_task_text(has_bubble):
    """生成任务 A 注释文本。has_bubble=False 时去掉「画泡泡」行（第 1 课 1_1 无泡泡）。"""
    bubble_line = "   7  画泡泡                 待吸 / 装着糖果 / 破裂 三种状态\n" if has_bubble else ""
    # 后续行号按是否有泡泡调整
    if has_bubble:
        lines = """   1  画背景                 米色底图，铺满整屏
   2  画OmNom (x) (y)        先画底托再画 OmNom，会眨眼
         x = targetX 的第 level 项
         y = (targetY 的第 level 项) + %d     ← 设计坐标 → 画面坐标必须 +44
   3  画提示                 教程文字 + 手指
   4  画绳子                 钩子 + 绳链（要压在 OmNom 上面）
   5  画星星                 三颗星 + 上下浮动 + 旋转帧
   6  画糖果 (x) (y)         x = pX 的第 tailIdx 项
                             y = (pY 的第 tailIdx 项) + %d
   7  画泡泡                 待吸 / 装着糖果 / 破裂 三种状态
   8  画引导                 本关的虚线、箭头提示图
   9  画星星特效             吃星时的小爆炸
  10  画HUD                  左上角星槽 + 两个按钮 + 三个道具图标"""
    else:
        lines = """   1  画背景                 米色底图，铺满整屏
   2  画OmNom (x) (y)        先画底托再画 OmNom，会眨眼
         x = targetX 的第 level 项
         y = (targetY 的第 level 项) + %d     ← 设计坐标 → 画面坐标必须 +44
   3  画提示                 教程文字 + 手指
   4  画绳子                 钩子 + 绳链（要压在 OmNom 上面）
   5  画星星                 三颗星 + 上下浮动 + 旋转帧
   6  画糖果 (x) (y)         x = pX 的第 tailIdx 项
                             y = (pY 的第 tailIdx 项) + %d
   7  画引导                 本关的虚线、箭头提示图
   8  画星星特效             吃星时的小爆炸
   9  画HUD                  左上角星槽 + 两个按钮 + 三个道具图标"""
    cnt = 10 if has_bubble else 9
    return """★★★ 课堂初始工程 · 第 1 课任务 A：把画面搭起来 ★★★

render 是「每帧把整个画面重画一遍」的过程。现在它只剩三块：
  如果 <paused = 0> 那么 → tick 加 1        （动画计时，别删）
  cr2d_begin                                （清屏，别删）

所以点绿旗后舞台是空的：物理在跑、糖果在掉，但你什么都看不见。
工具箱已经给你 %d 只画面积木（左侧「自制积木」分类，名字都以「画」开头），
按下面的顺序接在 cr2d_begin 后面 —— 顺序就是图层顺序，先画的在最底下：

%s

验收：点绿旗 → 米色背景、OmNom 站在下方、糖果挂在绳子上晃、三颗星在飘、
      左上角有星槽 —— 画面对了。
常见错：① 顺序接反（糖果跑到绳子底下、HUD 被背景盖住）；
       ② 忘了 +44（整个角色整体偏上 44 像素）。

做完 A 再做 B（就在 step 过程里，另一条注释）：星星收集。
（本注释可以删，删了不影响运行。完成版对照：ctr_course_1_1_done.sb3）""" % (cnt, lines % (WOFF, WOFF))


# 第 1 课（level=1）无泡泡，过滤掉「画泡泡」组
BUBBLE_GROUP = "画泡泡"

# 每课：level=第几关, holes=挖掉哪几段, task=注释里写给学生的任务
LESSONS = [
    dict(n=1, level=1, holes=[11], render=True, task="""★ 第 1 课任务 B：把「星星收集」写回来

（任务 A 是搭画面，见 render 里那条注释。画面搭好之后再写这一段。）

这一课要补的是 step 里第 11 段（「重复执行 3 次」整段，22 个语句积木；
连同嵌套的运算/列表取值在内，整个子树在 project.json 里共 66 个积木）。
现在它被挖掉了：糖果会正常下落、能吃进 OmNom 的嘴，但吃到星星没有反应。
注意：它前面的第 10 段「将 si 设为 L_star0 的第 level 项」工程已保留
（单关 1_1 里 L_star0 第 1 项 = 1，即 si 从 1 开始），不用重写。

对照完成版（ctr_course_1_1_done.sb3）逐块写，变量名、顺序、数字必须一致：

重复执行 3 次：
  如果 <starFlags 的第 si 项 = 0> 那么            ← 0=还没吃过，1=已收集
    sbPh = (tick + starPhase[si]) mod 60            ← 这颗星的相位（0..59）
    如果 <sbPh < 30> 那么
      sbU = sbPh / 15                              ← 注意除数是 15（不是 30）
      sbOff = -3 × sbU × (2 - sbU)                  ← 半波：0 → -3 → 0（向上浮）
    否则
      sbU = (sbPh - 30) / 15                        ← 后半周期（0→1）
      sbOff = 3 × sbU × (2 - sbU)                   ← 半波：0 → +3 → 0（向下沉）
    cd2 = (pX[tailIdx] - starX[si]) × (pX[tailIdx] - starX[si])
        + (pY[tailIdx] - (starY[si] + sbOff))
          × (pY[tailIdx] - (starY[si] + sbOff))     ← 距离²整块嵌套，不要新建 dx/dy
    如果 <cd2 < 1024> 那么                          ← 32×32，原版 STAR_R=32
      starFlags[si] = 1
      fxSlot = (si - L_star0[level]) + 1            ← 本关第几颗星（1..3）
      fxOn[fxSlot] = 1                              ← 吃星特效开
      fxX[fxSlot] = starX[si]
      fxY[fxSlot] = starY[si] + sbOff              ← 特效位置和星当前位置对齐
      fxT[fxSlot] = tick                            ← 记录起始帧，render 按它推进
      starGot += 1
      hudSlot = starGot - 1                         ← 左上角星槽（0=第1颗）
      hudAnim = 12                                  ← 星槽点亮动画 12 帧
      starSnd = join("star_", ((starGot - 1) mod 3) + 1)
                                                    ← star_1 / star_2 / star_3 顺序
      播放声音 (starSnd)                             ← 声音名槽放变量 starSnd，别写死
  si += 1                                           ← 在外层如果之外、重复之内

三个最容易错的点：
  ① 完成版里没有 dx/dy 变量，cd2 直接把两个平方相加（整块嵌套表达式）；
  ② sbU 的除数是 15；前半 sbOff 系数 -3、后半 +3，写反星星会倒着浮；
  ③ 「将 si 增加 1」必须放在「如果 starFlags=0」外面，否则吃过的星会让循环卡住。

验收：
  糖果穿过三颗星 → 左上角星槽逐个点亮、星星消失、爆出吃星特效、依次播放
  star_1/star_2/star_3 音效；三颗都吃到 = 3/3。
  漏吃了也不会过关失败（原版允许），但星星数会少。

变量速查：pX/pY = 糖果尾点（tailIdx=5）；starX/starY/starFlags/starPhase（Stage 列表）；
         L_star0[level] = 本关第一颗星在 starX/starY 表里的下标（本课=1）；
         tick = 全局帧计数；sbPh/sbU/sbOff/cd2 = 本过程临时变量；
         starGot / hudSlot / hudAnim / starSnd / fxSlot / fxOn / fxX / fxY / fxT"""),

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
  让锚点（inv=0）也能按公式移动（例如让某个挂钩来回摆动），或者把 30 轮改成可调变量，观察 <=10 轮时的抖动。

验收：
  点绿旗，糖果挂在绳子下方轻轻晃；切绳后自由下落；四根绳都断掉才落进 OmNom（1-4 的四面拉绳）。

变量速查：pX/pY/qX/qY（当前点 / 上一帧点）、inv（0=锚点钉死，50=绳结，1=糖果尾点）
         cA/cB/cRest/cOn（约束两端、静止长度、是否生效）、pointCount/p0/conCount/c0/GDT2"""),

    dict(n=5, level=5, holes=[3], task="""★ 第 5 课任务：泡泡吸附（保底 15 块，分 A/B/C 三段）

这一课要补的是 step 里第 3 段（原版 6 块）。
光补回 7 块只要 10 分钟，所以本课的保底是三段：
  A（必修，7 块）把吸附写回来
  B（必修，+5 块）加 6 帧延迟，避免「擦边就被吸」
  C（必修，+3 块）进泡瞬间对齐上一帧位置，避免糖果被「弹一下」

── A：吸附本体 ─────────────────────────────
如果 <(bubState) = (1)> 那么
  如果 <<|(pX 的第 (tailIdx) 项) − (bubX)| < (30)> 且 <|(pY 的第 (tailIdx) 项) − (bubY)| < (30)>> 那么
                                      ← 原版是方形判定区，半边长 30 设计px
    将 [bubState v] 设为 (2)
    将 [bubX v] 设为 (pX 的第 (tailIdx) 项)
    将 [bubY v] 设为 (pY 的第 (tailIdx) 项)
    播放声音 (bubble)

── B：6 帧延迟（本课真正的新东西）──────────
新建变量 bubHold，初值 0。把 A 的条件改成分两步：
  如果 <<|dx| < (30)> 且 <|dy| < (30)>> 那么
    将 [bubHold v] 增加 (1)
  否则
    将 [bubHold v] 设为 (0)
  如果 <(bubHold) > (5)> 那么          ← 连续 6 帧都在范围内才吸
    （这里才是 A 里那 5 块）
为什么：糖果从泡泡边上擦过时，只要 1 帧落在范围内就会被吸住，玩家会觉得「莫名其妙被吸」。
原版也是「进入判定区后立刻吸」，但它的帧率高；工程是 30fps，必须补这个延迟手感才对。

── C：进泡对齐（3 块）─────────────────────
在「bubState 设为 2」后面补：
  将 [qX v] 的第 (tailIdx) 项替换为 (pX 的第 (tailIdx) 项)
  将 [qY v] 的第 (tailIdx) 项替换为 (pY 的第 (tailIdx) 项)
为什么：Verlet 的速度 = 当前 − 上一帧。进泡瞬间如果不清上一帧，糖果会带着旧速度「弹一下」出泡。

验收：
  ① 糖果进泡 → 泡泡包住它 → 自动上升（上升是引擎给的，别去找它在哪写）；
  ② 从泡泡边缘快速擦过 → 不会被吸（bubHold 归零）；
  ③ 进泡瞬间糖果不弹跳；
  ④ 把 6 帧改成 20 帧，能明显感到「要停一下才吸」。

变量速查：bubState（0 无 / 1 待吸 / 2 已装 / 3 已破）、bubX / bubY、bubHold、qX/qY、tailIdx"""),

    dict(n=6, level=6, holes=[5], task="""★ 第 6 课任务：把「戳破泡泡」写回来

这一课要补的是 step 里第 5 段（6 块）。
它判断「玩家有没有点在泡泡上」，点中就扎破：泡泡破裂动画 + 糖果脱出重新下落。
挖掉以后：泡泡会一直带着糖果往上飞，永远出不了泡（1-6 的星星在很高的位置，必须扎破）。

保底：
  如果 <bubState = 2> 那么
    如果 <|(mxD) − (bubX)| < (30)> 且 <|(myD) − (bubY)| < (30)> 且 <鼠标刚按下（不是按住不放）> 那么
      把 bubState 设为 3
      把 popHit 设为 1
      播放 bubble_break 音效
    （原版点击判定与吸附同一个方形区域：泡泡中心 ±30 设计px）

拔高：
  原版 popBubble 只解绑糖果与泡泡、播破裂动画，并不销毁绳子：绳仍连着糖果，由物理把它摆回去
  （1-5 就是靠右绳把戳破后的糖果摆到 OmNom 嘴边；过关时 releaseAllRopes → setCut 才解绳）。
  所以不要急着把 ropeActive 置 0；写完去 1-5 戳破泡泡，观察糖果沿右绳摆回 OmNom 的整段弧线。

验收：
  泡泡升到星星高度 → 点一下 → 扑的一声 → 糖果脱出并下落。
  1-6 刚进泡就会吃掉泡心的星 (163,293)；想三颗全吃：让泡泡继续升过最上面的星 (161,91) 再扎破，
  糖果下落时又会穿过下方的星 (161,371) 落进 OmNom 的嘴。

变量速查：bubState / bubX / bubY / popHit / mxD / myD / mouseWasDown"""),

    dict(n=7, level=7, holes=[14], task="""★ 第 7 课任务：把「胜负判定」写回来

这一课要补的是 step 里第 14 段（24 块）。
它判断「糖果有没有进 OmNom 的嘴」→ 进则广播 win（2 秒后出胜利标题和音效；
整包里 3 秒后自动进下一关，本课单关版会停在胜利画面，按 R 或右上重玩按钮再来一次），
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
  糖果进嘴 → 停顿 → 「太棒了！」→ 停在胜利画面（整包 1-1~1-9 随后自动进下一关，
  本课单关版按 R 重开）；掉出画面 → 1 秒后重开本关。

变量速查：state（0 进行中 / 1 过关 / 2 失败）、targetX/targetY（Stage 列表按关卡偏移）、
         ropeActive / cOn / rHide / winShown、广播 win / lose / reset"""),

    dict(n=8, level=8, holes=[4], task="""★ 第 8 课任务：泡泡跟随（保底 15 块，要动 step 第 3、4、5 段）

这一课挖掉的是第 4 段（原版只有 3 块），但保底是三段合计约 15 块，
因为「泡泡跟着糖果」这件事只有在吸附、跟随、扎破三处联动时才真正成立。

── A：跟随本体（2 块，第 4 段）────────────
如果 <(bubState) = (2)> 那么
  将 [bubX v] 设为 (pX 的第 (tailIdx) 项)
  将 [bubY v] 设为 (pY 的第 (tailIdx) 项)

── B：吸附瞬间清零速度（4 块，要回第 3 段加）──
新建变量 bubDamp，初值 0。
第 3 段「bubState 设为 2」后面补：
  将 [bubDamp v] 设为 (9)              ← 9 帧内保持「无速度」
第 4 段（A 的下面）补：
  如果 <(bubDamp) > (0)> 那么
    将 [bubDamp v] 减少 (1)
    将 [qX v] 的第 (tailIdx) 项替换为 (pX 的第 (tailIdx) 项)
    将 [qY v] 的第 (tailIdx) 项替换为 (pY 的第 (tailIdx) 项)

── C：破泡后 20 帧内禁止再吸附（4 块，要动第 3、5 段）──
新建变量 bubLock，初值 0。
第 3 段的吸附条件加前置：<(bubLock) = (0)>
第 5 段（戳破）里「bubState 设为 3」后面补：将 [bubLock v] 设为 (20)
第 4 段末尾补：如果 <(bubLock) > (0)> 那么 将 [bubLock v] 减少 (1)
为什么：糖果破泡后下落时可能又碰到同一个泡泡位置，会被「二次吸住」——原版不会，因为它破泡后就销毁了泡泡。

── D：抗抖（4 块，可选但推荐）─────────────
把 A 的直接赋值改成「差值大于 0.5 才写」：
  如果 <(|(pX 的第 (tailIdx) 项) - (bubX)| > (0.5)) 那么 将 [bubX v] 设为 (…)
  如果 <(|(pY 的第 (tailIdx) 项) - (bubY)| > (0.5))> 那么 将 [bubY v] 设为 (…)
为什么：30fps 下浮点抖动会让泡泡边缘出现 1px 抖，抗抖后画面干净。

验收：
  ① 糖果进泡后泡泡始终包着它，不分离；
  ② 点泡泡画面上任意位置都能扎破（判定位置 = 画面位置）；
  ③ 进泡瞬间糖果不弹跳（B 生效）；
  ④ 破泡落地后不会被同一个泡泡再吸一次（C 生效）；
  ⑤ 泡泡边缘不抖（D 生效）。

变量速查：bubState / bubX / bubY / bubDamp / bubLock / qX / qY / pX / pY / tailIdx"""),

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

    dict(n=10, level=10, holes=[12], task="""★ 第 10 课任务：cd2 + 自动绳（保底 10 块，分 A/B/C）

挖掉的只有 1 块（第 12 段 cd2），但 1 块只要 5 分钟，所以本课保底是：
  A（必修，1 块，限时 5 分钟）把 cd2 补回来
  B（必修，读懂）看懂 1-10 的「自动绳」：3 个 radius=45 的挂钩
  C（必修，改参数做对照）把自动绳改成「更贪吃」或「更晚消失」，并验证差别

── A：cd2（第 12 段）──────────────────────
将 [cd2 v] 设为 (糖果尾点到 (targetX 的第 (level) 项, targetY 的第 (level) 项) 的距离平方)
少了它：第 13 段（张嘴）和第 14 段（胜负）都在读旧值（星星循环/切绳检测留下的数）—— OmNom 不按距离张嘴，进嘴也可能不过关或乱触发。

── B：看懂自动绳（只读 + 改参数）─────────
1-10 有 4 个挂钩：3 个 radius=45 是「自动绳」（obj_hook_auto），1 个是普通固定挂钩。
在 Game 角色的绿旗脚本里（step 之前）有一段中文注释「原版自动绳」：
  · 开局：setup_level 把自动绳的 ropeActive 置 0、约束 cOn 全置 0，只画挂钩和半径 45 的虚线光圈
  · 触发：糖果进入挂钩 radius + 15 = 60 设计px 内，才按原版新生成 Bungee（绳长参数 = radius+15）
  · 挂上后：光圈 autoAlpha 从 0.4 每帧 −0.05 淡出，淡尽 radius 归 0（变成普通挂钩，断后不再重生）
  · 挂绳音效 rope_get
在列表里找到 autoRad（[45,45,45,0]）与 autoAlpha，对照脚本读一遍。

── C：改参数做对照实验（每次只改一处，改完玩 3 次）──
① 触发余量：把自动绳段里的 (autoRad + 15) 改成 (autoRad + 30) → 触发圈变成 75，更早挂上；
② 淡出速度：把 0.05 改成 0.01 → 光圈要更久才消失；
③ 光圈大小：把列表 autoRad 第 1~3 项从 45 改成 20 或 70（光圈和触发范围一起变，绳长不变）。
记录：哪一种最像完成版 1-10 的手感？为什么原版余量是 15？

验收：
  ① 点绿旗，3 个自动挂钩显示虚线光圈，第 4 个固定挂钩没有光圈；补完 A 后 OmNom 按目标距离正常张嘴/过关；
  ② 切掉固定绳后糖果下落，靠近自动挂钩（60 设计px 内）自动「啪」一声挂上绳；
  ③ 糖果在两根自动绳之间摆动时切掉一根，能继续甩到下一个自动挂钩，最终落进 OmNom；
  ④ 你能说出「radius=45 不是转盘半径，而是自动绳的触发半径」。

变量速查：cd2 / autoRad / autoAlpha / hookVar（3=自动挂钩）/ rDiv / ropeActive / cOn / rope_get"""),

]

HEADER = """★★★ 课堂初始工程（初始版）· 第 %d 课 %s ★★★

这是一份「素材、数据、渲染、音效都齐了，只缺一段逻辑」的工程：
  · 关卡数据已经装好（Stage 里的 initPX / initPY / cA / cB / starX … 都是本关真值）
  · 画面、HUD、动画、音效全部可用
  · 所有长脚本都已封装成带中文标签的自制积木（Game 角色 → 左侧「自制积木」分类）：
      【学生·第 N 课】= 本课要写的空积木，点开它的 define 把代码写进壳内
      【框架】        = 已写好的底层逻辑，不要改
      「画…」         = 画面图层积木（第 1 课任务 A 会用到）
  · step 定义里按顺序保留了 S01..S14 全部调用，包括本课那只 —— 不要删调用。

怎么找到缺口：
  Game 角色 → 自制积木分类 → 找到名字带【学生·第 %d 课】的积木 → 点开它的定义
  （定义内部现在是空的，这条任务注释就挂在定义上）。

%s

（本注释可以删，删了不影响运行。完成版对照：ctr_course_1_%d_done.sb3）"""


def build_one(cfg, done=False, check_only=False):
    n = cfg["n"]
    src = os.path.join(LEV, "ctr_high_1_%d.sb3" % cfg["level"])
    with zipfile.ZipFile(src) as z:
        names = z.namelist()
        pj = json.loads(z.read("project.json").decode("utf-8"))
        blobs = {nm: z.read(nm) for nm in names if nm != "project.json"}

    # 课程封装参数：
    #  · 非完成版：清空本课 hole 对应的 S 段定义体（step 中的调用保留）
    #  · 第 1 课：render 图层参数化；初始版删光图层调用（任务 A 由学生接）；1_1 无泡泡层
    course = {
        "holes": set() if done else set(cfg["holes"]),
        "lesson1_render": bool(cfg.get("render")),
        "drop_render": {BUBBLE_GROUP} if cfg.get("render") and cfg.get("level") == 1 else set(),
        "remove_render_calls": bool(cfg.get("render") and not done),
        "focus_hole": not done,
    }
    info = RH.encapsulate_project(pj, course=course)
    if info.get("skipped"):
        raise SystemExit("第 %d 课：源单关已被封装，请先重跑 build_high.py --split：%s" % (n, src))

    g = RH.game_blocks(pj)[0]
    B = g["blocks"]

    if not done:
        g.setdefault("comments", {})
        # 任务 B：挂在被清空的 S 段空定义上
        cid = "ctr_course_%d_task" % n
        anchor = info["step_dids"][cfg["holes"][0]]["did"]
        g["comments"][cid] = {
            "blockId": anchor, "x": 60, "y": 150, "width": 620, "height": 600,
            "minimized": False,
            "text": HEADER % (n, cfg.get("title", ""), n, cfg["task"], cfg["level"]),
        }
        B[anchor]["comment"] = cid
        # 任务 A：挂在 render 的 cr2d_begin 块上
        if cfg.get("render"):
            tail = info["render_tail"]
            task_text = render_task_text(has_bubble=(cfg.get("level") != 1))
            g["comments"]["ctr_course_%d_ui" % n] = {
                "blockId": tail, "x": 40, "y": 800, "width": 620, "height": 720,
                "minimized": False, "text": task_text,
            }
            B[tail]["comment"] = "ctr_course_%d_ui" % n

    tag = "完成版" if done else "初始版"
    print("  第 %2d 课 1_%-2d %s 空段 %s → %d 块"
          % (n, cfg["level"], tag, cfg["holes"] if not done else "-", len(B)))
    if check_only:
        return None

    fn = "ctr_course_1_%d%s.sb3" % (cfg["level"], "_done" if done else "")
    out = os.path.join(OUTD, fn)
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
        out = build_one(cfg, False, check)
        if out:
            print("    →", os.path.relpath(out, ROOT))
        # 每课都在 course/ 下输出同名规则的 _done 完成对照版，避免课件分别
        # 引用 course/ 初始包和 levels/ 完成包造成命名口径不一致。
        out = build_one(cfg, True, check)
        if out:
            print("    →", os.path.relpath(out, ROOT))


if __name__ == "__main__":
    main()
