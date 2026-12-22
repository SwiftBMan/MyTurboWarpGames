# -*- coding: utf-8 -*-
"""对任意章节 sb3 抓一张实机截图（本地 8766 静态服务 + TurboWarp embed）。

用法：.venv\\Scripts\\python.exe tools\\shot_chapter.py chapters/Intro_Export/chapter.sb3 intro_ch2
输出：build/shots/<name>.png（只裁舞台）
"""
import json
import sys
import time
import urllib.parse
from playwright.sync_api import sync_playwright

from mvpaths import BUILD, SHOTS

rel = sys.argv[1] if len(sys.argv) > 1 else "prelude.sb3"
name = sys.argv[2] if len(sys.argv) > 2 else "chapter"
wait = int(sys.argv[3]) if len(sys.argv) > 3 else 6000
def _num(x):
    try:
        return float(x)
    except ValueError:
        return None


click = None
if len(sys.argv) > 5 and _num(sys.argv[4]) is not None and _num(sys.argv[5]) is not None:
    click = (_num(sys.argv[4]), _num(sys.argv[5]))
after = int(sys.argv[6]) if len(sys.argv) > 6 and _num(sys.argv[6]) is not None else 3000
#  --seq "x,y,ms" "x,y,ms" ...：按顺序点击（舞台坐标，与 click 同一套换算）
seq = []
if "--seq" in sys.argv:
    for a in sys.argv[sys.argv.index("--seq") + 1:]:
        if a.startswith("--"):
            break
        parts = [float(x) for x in a.split(",")]
        seq.append((parts[0], parts[1], int(parts[2]) if len(parts) > 2 else 3000))
#  --steps 按顺序执行，用来做端到端验证（headless 帧率不定，等待改成轮询变量）：
#    click:x,y      点舞台坐标
#    wait:name=val  轮询舞台变量直到等于 val（可加 :秒 设超时，默认 240 s）
#    ms:毫秒        固定等待
steps = []
if "--steps" in sys.argv:
    for a in sys.argv[sys.argv.index("--steps") + 1:]:
        if a.startswith("--"):
            break
        kind, _, arg = a.partition(":")
        steps.append((kind, arg))
url = ("https://turbowarp.org/embed?autoplay=1&fps=60&project_url="
       + urllib.parse.quote("http://127.0.0.1:8766/" + rel, safe=""))

with sync_playwright() as p:
    HEADFUL = "--headful" in sys.argv
    GPU = "--gpu" in sys.argv
    if GPU:
        args = ["--use-angle=d3d11", "--enable-gpu", "--ignore-gpu-blocklist",
                "--enable-unsafe-swiftshader"]
    elif HEADFUL:
        args = []
    else:
        args = ["--use-gl=angle", "--use-angle=swiftshader"]
    b = p.chromium.launch(headless=not HEADFUL, args=args + [
        "--no-proxy-server", "--proxy-bypass-list=*",
        "--disable-web-security", "--allow-running-insecure-content"])
    pg = b.new_page(viewport={"width": 1200, "height": 950})
    pg.on("console", lambda m: print("CONSOLE", m.type, m.text[:300]))
    pg.on("pageerror", lambda e: print("PAGEERROR", str(e)[:300]))
    pg.goto(url, wait_until="load")
    pg.wait_for_timeout(wait)
    stage = json.loads(pg.evaluate("""() => {
      const c = document.querySelector('canvas'); const r = c.getBoundingClientRect();
      return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height}); }"""))
    print("stage", stage)

    def do_click(cx, cy, ms, hold=2500):
        # 舞台坐标（中心原点，y 向上）-> 页面像素
        SW, SH = 480.0, 805.0
        page_x = stage["x"] + (cx + SW / 2) / SW * stage["w"]
        page_y = stage["y"] + (SH / 2 - cy) / SH * stage["h"]
        pg.mouse.move(page_x, page_y)
        pg.mouse.down()
        pg.wait_for_timeout(hold)     # headless 帧率低（SwiftShader），按住要跨过至少一帧才稳
        pg.mouse.up()
        print("click", (cx, cy), "hold", hold, "->", round(page_x, 1), round(page_y, 1))
        pg.wait_for_timeout(ms)

    for cx, cy, ms in seq:
        do_click(cx, cy, ms)
    if click:
        do_click(click[0], click[1], after)

    def var_now(k):
        return pg.evaluate("""(k) => {
          const st = window.vm.runtime.getTargetForStage();
          const v = Object.values(st.variables).find(x => x.name === k);
          return v ? String(v.value) : null; }""", k)

    for kind, arg in steps:
        if kind == "click":
            cx, cy = [float(v) for v in arg.split(",")]
            do_click(cx, cy, 1500)
        elif kind == "tap":
            #  tap:x,y[,等待ms[,按住ms]] —— 模拟真人短按（默认 80ms）
            xy, _, rest = arg.partition(":")
            cx, cy = [float(v) for v in xy.split(",")]
            p2 = [int(v) for v in rest.split(",")] if rest else []
            do_click(cx, cy, p2[0] if p2 else 1500,
                     p2[1] if len(p2) > 1 else 80)
        elif kind == "set":
            #  set:name=val —— 直接写舞台变量，用来给机关/导航注入测试输入
            name_, _, want = arg.partition("=")
            wv = _num(want)
            pg.evaluate("""([k, v]) => {
              const st = window.vm.runtime.getTargetForStage();
              const sv = Object.values(st.variables).find(x => x.name === k);
              if (sv) sv.value = v; }""",
                        [name_, wv if wv is not None else want])
            print("set %s=%s" % (name_, want))
        elif kind == "snd":
            #  打印当前正在播放的声音（排查"音效互斥/背景音被抢"）
            print("snd", pg.evaluate("""() => {
              const st = window.vm.runtime.getTargetForStage();
              const sb = st.sprite && st.sprite.soundBank;
              const sp = sb && sb.soundPlayers;
              const dump = (p) => [p && ((p.sound && p.sound.name) ||
                                         (p._sound && p._sound.name)) || '?',
                                   p && p.isPlaying];
              let out;
              if (sp instanceof Map) out = [...sp.values()].map(dump);
              else if (Array.isArray(sp)) out = sp.map(dump);
              else out = Object.keys(sp || {}).slice(0, 30);
              return JSON.stringify({t: Object.prototype.toString.call(sp), out});
            }"""))
        elif kind == "ms":
            pg.wait_for_timeout(int(arg))
        elif kind == "shot":
            pg.screenshot(path=str(SHOTS / (arg + ".png")),
                          clip={"x": stage["x"], "y": stage["y"],
                                "width": stage["w"], "height": stage["h"]})
            print("shot", arg)
        elif kind == "wait":
            head, _, lim = arg.partition(":")
            name_, _, want = head.partition("=")
            limit = float(lim) if lim else 240.0
            #  name>=值 表示「大于等于」（大于号在 partition("=") 后会留在名字尾巴上）
            ge = name_.endswith(">")
            if ge:
                name_ = name_[:-1]
            t0 = time.time()
            while time.time() - t0 < limit:
                cur = _num(var_now(name_) or "")
                wv = _num(want)
                if cur is not None and wv is not None and (
                        cur >= wv if ge else abs(cur - wv) < 1e-6):
                    break
                pg.wait_for_timeout(250)
            print("wait %s=%s -> %s (%.1fs)" % (name_, want, var_now(name_),
                                               time.time() - t0))
    state = pg.evaluate("""() => {
      const st = window.vm.runtime.getTargetForStage();
      const out = {};
      for (const k in st.variables) { out[st.variables[k].name] = st.variables[k].value; }
      return out; }""")
    print("vars", json.dumps(state)[:600])
    try:
        print("audio", pg.evaluate(
            "() => window.vm.runtime.audioEngine.audioContext.state"))
    except Exception as e:
        print("audio n/a", str(e)[:120])
    if "mech" in [a.lower() for a in sys.argv]:
        print("varsity", json.dumps({k: v for k, v in state.items()
                                      if k[0] in "dt" or k.startswith("fire")
                                      or k.startswith("rs") or k.startswith("ra")
                                      or k == "lock"}))
    pg.screenshot(path=str(SHOTS / (name + ".png")),
                  clip={"x": stage["x"], "y": stage["y"],
                        "width": stage["w"], "height": stage["h"]})
    b.close()
print("wrote", SHOTS / (name + ".png"))
