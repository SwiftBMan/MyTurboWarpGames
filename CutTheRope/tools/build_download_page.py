# -*- coding: utf-8 -*-
"""生成课堂文件下载页 course/download.html（学生只用这一页拿本课工程）。

数据来源：tools/build_course.py 的 LESSONS（课号 → 关卡 → 缺口），
文件大小从 build/high/course 实际读取，保证页面写的是真值。

用法： python3 tools/build_download_page.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)

from build_course import LESSONS  # noqa: E402
import refactor_high as RH  # noqa: E402

OUT = os.path.join(ROOT, "course", "download.html")
CUR = os.path.join(ROOT, "build", "high", "course")
LEVEL_NAMES = {
    1: "1 根绳 + 3 颗星", 2: "3 根绳（最难的一关）", 3: "3 根不等长绳",
    4: "4 根绳（四面拉）", 5: "2 绳 + 1 泡泡", 6: "1 绳 + 1 泡泡（高空星星）",
    7: "6 根绳", 8: "2 绳 + 1 泡泡", 9: "3 根长绳", 10: "4 根绳（圆盘）",
}

# 随包提供的 TurboWarp 桌面版（官方 v1.17.1 release：Windows 7 Legacy + macOS 通用）
# 大小取自实际文件，文件放在 CutTheRope/TurboWarp/ 下
TW_FILES = [
    ("TurboWarp-Legacy-Setup-1.17.1-ia32.exe", "Windows 7 / 8 · 32 位", "118.2 MB"),
    ("TurboWarp-Legacy-Setup-1.17.1-x64.exe", "Windows 7 / 8 · 64 位", "122.0 MB"),
    ("TurboWarp-Setup-1.17.1.dmg", "macOS（Intel / Apple 芯片通用）", "266.6 MB"),
]


def size_of(name, d=CUR):
    p = os.path.join(d, name)
    if not os.path.isfile(p):
        return None, 0
    mb = os.path.getsize(p) / 1048576.0
    return p, mb


def gap_text(cfg):
    # hole 段号 → refactor_high.STEP_UNITS 里的带标签积木全名
    blocks = "、".join(
        '<code style="white-space:normal">%s</code>' % RH.STEP_UNITS[i - 1]
        for i in cfg["holes"]
    )
    if cfg.get("render"):
        return ("任务 A：把 9 只「画…」图层积木接回 render<br>"
                "任务 B：空自制积木 " + blocks)
    return "空自制积木 " + blocks


CSS = """
:root{--ink:#2f3a33;--muted:#6b7b70;--teal:#3f6b52;--teal-d:#2f5140;--line:#d8e2d4;
  --paper:#fffdf5;--bg:#f4f7ee;--gold:#a8811a}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--ink);
  font:15px/1.7 -apple-system,"PingFang SC","Microsoft YaHei",system-ui,sans-serif}
.wrap{max-width:1000px;margin:0 auto;padding:28px 20px 60px}
.hero{background:linear-gradient(135deg,#eaf3e3,#f8f4e4);border:1px solid var(--line);
  border-radius:16px;padding:22px 24px;margin-bottom:18px}
.hero h1{margin:0 0 6px;font-size:25px;color:var(--teal-d)}
.hero p{margin:0;color:var(--muted);font-size:14px}
.steps{display:grid;grid-template-columns:repeat(3,1fr);gap:12px;margin:16px 0 22px}
.step{background:var(--paper);border:1px solid var(--line);border-radius:12px;padding:13px 15px}
.step b{display:block;color:var(--teal-d);font-size:14px;margin-bottom:4px}
.step span{font-size:13px;color:var(--muted)}
h2{font-size:18px;color:var(--teal-d);margin:26px 0 10px;padding-left:10px;border-left:5px solid var(--teal)}
table{width:100%;border-collapse:collapse;background:var(--paper);border:1px solid var(--line);
  border-radius:12px;overflow:hidden;font-size:14px}
th,td{padding:10px 12px;border-bottom:1px solid var(--line);text-align:left;vertical-align:top}
th{background:#edf3e6;color:var(--teal-d);font-size:13px;font-weight:700;white-space:nowrap}
tr:last-child td{border-bottom:0}
td.c{white-space:nowrap;color:var(--gold);font-weight:700}
a.dl{display:inline-block;padding:5px 11px;border-radius:8px;background:var(--teal);color:#fff;
  text-decoration:none;font-weight:700;font-size:13px;margin:2px 4px 2px 0}
a.dl:hover{background:var(--teal-d)}
a.dl.alt{background:var(--gold)}
a.dl.alt:hover{background:#8a6a12}
.mono{font-family:ui-monospace,Menlo,Consolas,monospace;font-size:12px;color:var(--muted);display:block;margin-top:3px}
.note{background:var(--paper);border:1px solid var(--line);border-left:5px solid var(--gold);
  border-radius:10px;padding:14px 16px;margin-top:18px;font-size:14px}
.note b{color:var(--gold)}
.warn{border-left-color:#c0392b}
.warn b{color:#c0392b}
.small{font-size:12.5px;color:var(--muted)}
footer{margin-top:30px;text-align:center;color:var(--muted);font-size:12.5px}
@media (max-width:820px){.steps{grid-template-columns:1fr}
  table{font-size:13px;display:block;max-width:100%;overflow-x:auto;-webkit-overflow-scrolling:touch}
  th,td{white-space:normal}
  th{white-space:nowrap}}
"""


def main():
    l1_path, l1_mb = size_of("ctr_course_1_1.sb3")
    rows = []
    for cfg in LESSONS:
        n, lv = cfg["n"], cfg["level"]
        starter = "ctr_course_1_%d.sb3" % lv
        p, mb = size_of(starter)
        # 所有课程的完成对照版统一放在 course/ 下，命名为 ctr_course_1_N_done.sb3。
        dn, ddir, rel = "ctr_course_1_%d_done.sb3" % lv, CUR, "course"
        dp, dmb = size_of(dn, ddir)
        done = (dn, dmb, "../build/high/%s/%s" % (rel, dn)) if dp else None
        cell = ""
        if p:
            cell += ('<a class="dl" href="../build/high/course/%s" download>下载初始文件</a>'
                     '<span class="mono">%s · %.1f MB</span>' % (starter, starter, mb))
        if done:
            cell += ('<a class="dl alt" href="%s" download>完成版（对照）</a>'
                     '<span class="mono">%s · %.1f MB</span>' % (done[2], done[0], done[1]))
        rows.append("<tr><td class=\"c\">第 %d 课</td><td>1-%d</td><td>%s</td><td>%s</td><td>%s</td></tr>"
                    % (n, lv, LEVEL_NAMES.get(lv, ""), gap_text(cfg), cell))

    tw_rows = []
    for fn, sysname, sz in TW_FILES:
        tw_rows.append('<tr><td>%s</td><td class="mono" style="display:table-cell;color:#2f3a33">%s</td>'
                       '<td>%s</td><td><a class="dl" href="../TurboWarp/%s" download>下载</a></td></tr>'
                       % (sysname, fn, sz, fn))

    html = """<!DOCTYPE html>
<html lang="zh-CN">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>课堂文件下载 · 割绳子 12 节课</title>
<style>%s</style>
</head>
<body>
<div class="wrap">
  <div class="hero">
    <h1>课堂文件下载</h1>
    <p>这里只有一件事：拿到<b>本课那一份初始工程</b>。十个关卡的初始文件都在下面这张表里，
       按老师说的课号点「下载初始文件」就行 —— 不要在这里挑别的文件。</p>
  </div>

  <div class="steps">
    <div class="step"><b>① 下载本课初始文件</b><span>照下表找你的课号，点绿色按钮。文件名形如
      <code>ctr_course_1_1.sb3</code>，第 1 课约 %.1f MB。</span></div>
    <div class="step"><b>② 拖进 TurboWarp</b><span>把下载到的 <code>.sb3</code> 拖进 TurboWarp 窗口
      （或「文件 → 从电脑中载入」）。</span></div>
    <div class="step"><b>③ 允许扩展，点绿旗</b><span>第一次会弹 <b>Extension Security</b>：
      勾选 <b>Run without sandbox</b> → 点 <b>Allow</b>，再点绿旗。</span></div>
  </div>

  <div class="note">
    <b>看不懂工程里的积木？</b>
    新整理的 <a href="blocks.html"><b>积木手册（cr2d 扩展 11 块 + 自制积木 45 个）</b></a>
    逐条说明每只积木的作用、参数、在工程里的位置，并带可照抄的例子与图集 KEY 目录；
    教师还可参考 <a href="high_1_2.html">高保真工程导读</a> 与 <a href="index.html">课程目录</a>。
  </div>

  <h2>第 1–10 课：本课初始工程</h2>
  <table>
    <thead><tr><th>课</th><th>关卡</th><th>这一关长什么样</th><th>本课要补的缺口</th><th>文件</th></tr></thead>
    <tbody>%s</tbody>
  </table>

  <h2>还没装 TurboWarp？（Windows 7 机房 / macOS 装这些）</h2>
  <table>
    <thead><tr><th>适用系统</th><th>安装包</th><th>大小</th><th>下载</th></tr></thead>
    <tbody>%s</tbody>
  </table>
  <div class="note">
    <b>装哪个</b>　Windows 在「我的电脑 / 此电脑」上右键 →「属性」，看「系统类型」：
    写 <b>64 位</b> 就点 x64，写 <b>32 位</b> 就点 ia32。macOS 不分 Intel / Apple 芯片，都装 <code>TurboWarp-Setup-1.17.1.dmg</code>。
    装一次就行，以后不用再装。
    <br><b>为什么 Windows 是 Legacy 版</b>　TurboWarp 从 1.18 起不再支持 Windows 7，Legacy 1.17.1 是官方为老系统保留的最后一个可安装版本；
    Windows 10 / 11 装它也能正常用。
    <br><b>装完第一次打开工程</b>　双击本课下载的 <code>.sb3</code>，若弹出 <b>Extension Security</b>，
    勾选 <b>Run without sandbox</b> → <b>Allow</b>，再点绿旗。
  </div>

  <div class="note">
    <b>打开后怎么找到要写的积木</b>　所有长脚本都已封装成带中文标签的自制积木（Game 角色 →
    左侧「自制积木」分类）：名字带 <b>【学生·第 N 课】</b> 的是本课要写的<b>空定义</b>，
    打开工程后默认就停在左上角，黄色任务注释挂在积木上；带 <b>【框架】</b> 的是已写好的底层逻辑，不要改；
    「画…」开头的是画面图层积木。step 积木里对 S01..S14 的调用都保留着，<b>不要删调用</b>。
  </div>

  <div class="note">
    <b>两个文件怎么用</b>　「初始文件」是上课用的，本课那只 <b>【学生·第 N 课】</b> 积木是空的、
    上面挂着中文任务注释；「完成版」统一命名为 <code>ctr_course_1_N_done.sb3</code>，只在<b>卡住超过 10 分钟</b>时打开对照，不要一开始就抄。
    <b>十节课都有同目录、同命名规则的完成版</b>：第 1 课的完成版保留 9 只「画…」图层积木接回 render 的结构（和你自己摆的一模一样，可逐块比）；
    第 2–10 课的完成版与初始文件同源，只有本课那只 S 积木的定义体不同，对照最准。
  </div>

  <div class="note">
    <b>点按钮 = 下载到电脑</b>　绿色的「下载初始文件」和金色的「完成版（对照）」都是<b>下载</b>，
    不会在浏览器里打开。下载到的 .sb3 一般在「下载」文件夹里，拖进 TurboWarp 即可。
  </div>

  <div class="note warn">
    <b>保存与交作业</b>　改完先 <code>Ctrl+S</code>（Mac 是 <code>Cmd+S</code>）再点绿旗。
    交作业时把文件名改成 <code>1-1_你的姓名.sb3</code>（关卡号在下表第二列），
    不要再用 ctr_course_1_1.sb3 这个名字，否则收上来分不清是谁的。
  </div>

  <div class="note">
    <b>打不开 / 舞台全白怎么办</b>　① 是不是没勾 <b>Run without sandbox</b>（这一步占九成）；
    ② 是不是改完没保存就点了绿旗；③ 第 1 课的舞台本来就是白的 —— 那一课的第一个任务就是把画面搭出来。
  </div>

  <p class="small">本页由 <code>tools/build_download_page.py</code> 生成；文件与
  <code>build/high/course/</code> 里的实际内容一致。课程教案在
  <a href="index.html">课程目录</a>。</p>
  <footer>割绳子 · 12 节课 · 课堂文件下载</footer>
</div>
</body>
</html>
""" % (CSS, l1_mb, "\n    ".join(rows), "\n    ".join(tw_rows))

    open(OUT, "w", encoding="utf-8").write(html)
    print("wrote", OUT, len(html), "bytes,", len(rows), "rows,", len(tw_rows), "tw files")


if __name__ == "__main__":
    main()
