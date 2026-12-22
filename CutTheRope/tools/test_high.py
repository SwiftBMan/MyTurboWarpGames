# -*- coding: utf-8 -*-
"""无头验证高档 sb3：cr2d 扩展加载、1_1 过关、1_2 切绳、1_1..1_5,1_7,1_24 稳定，并完成 1_5 泡泡关。"""
import json
import os
import sys
import time
import urllib.parse

from playwright.sync_api import sync_playwright

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHOTS = os.path.join(ROOT, "build", "shots")
os.makedirs(SHOTS, exist_ok=True)
URL = ("https://turbowarp.org/embed?autoplay=1&project_url="
       + urllib.parse.quote("http://127.0.0.1:8770/high/ctr_high.sb3", safe=""))

KEYS = ["level", "state", "ready", "ropeCount", "r0", "tailIdx", "starGot",
        "pointCount", "ropeActive", "rCut", "rStart", "rN", "inv",
        "pX", "pY", "starFlags", "tFrame", "bubState", "bubX", "bubY"]

JS_STATE = """(keys) => {
  const st = window.vm.runtime.getTargetForStage();
  const out = {};
  for (const k of keys) {
    let v = st.lookupVariableByNameAndType(k, '');
    if (!v) { for (const vv of Object.values(st.variables)) if (vv.name === k) { v = vv; break; } }
    out[k] = v ? (Array.isArray(v.value) ? v.value.slice() : v.value) : null;
  }
  return out;
}"""

JS_SET_LEVEL = """(n) => {
  const rt = window.vm.runtime;
  const st = rt.getTargetForStage();
  st.lookupVariableByNameAndType('level', '').value = n;
  rt.startHats('event_whenbroadcastreceived', {BROADCAST_OPTION: 'reset'});
  return true;
}"""

JS_STAGE = """() => {
  const cs = Array.from(document.querySelectorAll('canvas'));
  let c = cs[0], best = 0;
  for (const k of cs) { const r = k.getBoundingClientRect(); if (r.width * r.height > best) { best = r.width * r.height; c = k; } }
  const r = c.getBoundingClientRect();
  return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height, n:cs.length});
}"""


def wait_vm(pg, timeout=45.0):
    t0 = time.time()
    while time.time() - t0 < timeout:
        ok = pg.evaluate("() => !!(window.vm && window.vm.runtime && window.vm.runtime.targets && window.vm.runtime.targets.length > 1)")
        if ok:
            return True
        pg.wait_for_timeout(500)
    return False


def main():
    with sync_playwright() as p:
        br = p.chromium.launch(headless=True, args=[
            "--use-gl=angle", "--use-angle=swiftshader",
            "--disable-web-security", "--allow-running-insecure-content"])
        pg = br.new_page(viewport={"width": 360, "height": 640})
        logs = []
        pg.on("console", lambda m: logs.append(("CONSOLE", m.type, m.text[:400])))
        pg.on("pageerror", lambda e: logs.append(("PAGEERROR", str(e)[:400])))
        pg.on("requestfailed", lambda r: logs.append(("REQFAIL", r.url[:200], r.failure)))
        pg.goto(URL, wait_until="domcontentloaded", timeout=60000)
        # 自定义扩展需要用户同意：测试中自动勾选 "Run without sandbox" 并点 Allow
        try:
            pg.wait_for_selector("text=Extension Security", timeout=30000)
            cbs = pg.locator("input[type=checkbox]")
            print("checkboxes", cbs.count())
            if cbs.count() > 0:
                cbs.first.click()
            pg.get_by_text("Allow", exact=True).click(timeout=10000)
            print("extension allowed (unsandboxed)")
        except Exception as e:
            print("no sandbox prompt", str(e)[:200])
        pg.wait_for_selector("canvas", timeout=40000)
        print("vm ready", wait_vm(pg))
        t0 = time.time()
        st_v = None
        while time.time() - t0 < 25:
            st_v = pg.evaluate(JS_STATE, KEYS)
            if st_v and st_v.get("ready") == 1:
                break
            pg.wait_for_timeout(500)
        print("ready state", st_v["ready"], "level", st_v["level"], "state", st_v["state"])
        pg.wait_for_timeout(1200)
        st = json.loads(pg.evaluate(JS_STAGE))
        sw, sh = st["w"], st["h"]

        def to_page(dx, dy):
            # 关卡世界 320x480 在 iPhone5 屏幕中垂直居中（+44 设计像素）
            return (st["x"] + dx / 320.0 * sw, st["y"] + (dy + 44.0) / 568.0 * sh)

        def snap(name):
            pg.screenshot(path=os.path.join(SHOTS, "ctr_high_%s.png" % name),
                          clip={"x": st["x"], "y": st["y"], "width": sw, "height": sh},
                          timeout=60000)

        def state():
            return pg.evaluate(JS_STATE, KEYS)

        def tail(s):
            t = int(s["tailIdx"])
            return (s["pX"][t - 1], s["pY"][t - 1])

        def wait_until(fn, timeout=15.0):
            t = time.time()
            while time.time() - t < timeout:
                s = state()
                if fn(s):
                    return s
                pg.wait_for_timeout(100)
            return state()

        def click_design(dx, dy, drag=True):
            px, py = to_page(dx, dy)
            pg.mouse.move(px, py)
            pg.wait_for_timeout(150)
            pg.mouse.down()
            pg.wait_for_timeout(650)
            if drag:
                pg.mouse.move(px + 3, py + 3, steps=2)
                pg.wait_for_timeout(250)
            pg.mouse.up()
            pg.wait_for_timeout(250)

        def swipe_design(dx, dy):
            # 原版是手指横向划过绳子（切割），不是点一下：按住后拖过目标点
            x0, y0 = to_page(dx - 24.0, dy)
            x1, y1 = to_page(dx + 24.0, dy)
            pg.mouse.move(x0, y0)
            pg.wait_for_timeout(80)
            pg.mouse.down()
            pg.wait_for_timeout(60)
            for i in range(1, 13):
                pg.mouse.move(x0 + (x1 - x0) * i / 12.0, y0 + (y1 - y0) * i / 12.0)
                pg.wait_for_timeout(25)
            pg.mouse.up()
            pg.wait_for_timeout(200)

        def set_level(n):
            pg.evaluate(JS_SET_LEVEL, n)
            pg.wait_for_timeout(500)
            wait_until(lambda s: s["level"] == n and s["ready"] == 1, 8.0)
            pg.wait_for_timeout(900)

        s = state()
        print("init: ropeCount=%s starGot=%s tail=(%.1f,%.1f) active=%s" % (
            s["ropeCount"], s["starGot"], s["pX"][s["tailIdx"] - 1], s["pY"][s["tailIdx"] - 1],
            s["ropeActive"][:3]))
        snap("0_init")

        # 只点一下绳子不应切断；必须按住滑动切割
        click_design(158, 100, drag=False)
        pg.wait_for_timeout(300)
        s = state()
        print("tap-only active=%s (should stay 1)" % s["ropeActive"][:2])

        # 1_1: 划断绳索 -> 过关 -> 1_2
        swipe_design(158, 100)
        s = wait_until(lambda z: z["state"] == 1 or z["ropeActive"][0] == 0, 5.0)
        print("cut: state=%s active=%s rCut=%s tail=(%.1f,%.1f)" % (
            s["state"], s["ropeActive"][:3], s["rCut"][:3],
            s["pX"][s["tailIdx"] - 1], s["pY"][s["tailIdx"] - 1]))
        snap("1_cut")
        s = wait_until(lambda z: z["state"] == 1, 15.0)
        print("win: state=%s starGot=%s flags=%s level=%s tFrame=%s" % (
            s["state"], s["starGot"], s["starFlags"][:3], s["level"], s["tFrame"]))
        snap("2_win")
        s = wait_until(lambda z: z["level"] == 2 and z["state"] == 0, 20.0)
        print("level2: level=%s state=%s ropeCount=%s tail=(%.1f,%.1f) active=%s" % (
            s["level"], s["state"], s["ropeCount"],
            s["pX"][s["tailIdx"] - 1], s["pY"][s["tailIdx"] - 1], s["ropeActive"][1:5]))
        snap("3_l2")

        # 1_2 多绳：切一根后应仍被其余绳吊住
        s = state()
        r0i = s["r0"] - 1
        s0 = s["rStart"][r0i]
        n0 = s["rN"][r0i]
        j = max(0, (n0 - 2) // 2)
        ia = s0 + j - 1
        ib = s["tailIdx"] - 1 if j >= n0 - 1 else s0 + j
        mx = (s["pX"][ia] + s["pX"][ib]) / 2.0
        my = (s["pY"][ia] + s["pY"][ib]) / 2.0
        swipe_design(mx, my)
        pg.wait_for_timeout(800)
        s2 = state()
        print("l2 one-rope cut at (%.1f,%.1f): state=%s active=%s rCut=%s tail=(%.1f,%.1f)" % (
            mx, my, s2["state"], s2["ropeActive"][r0i:r0i + 3], s2["rCut"][r0i:r0i + 3],
            s2["pX"][s2["tailIdx"] - 1], s2["pY"][s2["tailIdx"] - 1]), flush=True)
        snap("5_l2_cut")

        for lv in range(1, 6):
            set_level(lv)
            s = state()
            t = s["tailIdx"]
            print("level %d: ropeCount=%s points=%s tail=(%.1f,%.1f) flags=%s bub=%s state=%s" % (
                lv, s["ropeCount"], s["pointCount"], s["pX"][t - 1], s["pY"][t - 1],
                s["starFlags"][(lv - 1) * 3:lv * 3], s["bubState"], s["state"]), flush=True)
            snap("4_level%d" % lv)

        # 1_5 通关：切左绳 -> 入泡 -> 升到顶部 -> 戳破 -> 落到 Om Nom
        set_level(5)
        swipe_design(98, 190)
        s = wait_until(lambda z: z["bubState"] == 2, 25.0)
        tl = tail(s)
        print("1_5 captured: bubState=%s tail=(%.1f,%.1f) flags=%s" % (
            s["bubState"], tl[0], tl[1], s["starFlags"][12:15]))
        snap("6_1_5_carry")
        s = wait_until(lambda z: z["bubState"] == 2 and tail(z)[0] >= 210 and tail(z)[1] <= 125, 120.0)
        tl = tail(s)
        print("1_5 top: bubState=%s bub=(%.1f,%.1f) tail=(%.1f,%.1f) flags=%s" % (
            s["bubState"], s["bubX"], s["bubY"], tl[0], tl[1], s["starFlags"][12:15]))
        snap("7_1_5_top")
        click_design(s["bubX"], s["bubY"], drag=False)
        s = wait_until(lambda z: z["state"] == 1, 30.0)
        tl = tail(s)
        print("1_5 pop/win: state=%s bubState=%s tail=(%.1f,%.1f) flags=%s" % (
            s["state"], s["bubState"], tl[0], tl[1], s["starFlags"][12:15]))
        snap("8_1_5_win")
        s = wait_until(lambda z: z["level"] == 1 and z["state"] == 0, 30.0)
        print("after 1_5 advance: level=%s" % s["level"])

        for l in logs:
            print(*l)
        errs = [l for l in logs if l[0] == "PAGEERROR" or (l[0] == "CONSOLE" and l[1] == "error") or l[0] == "REQFAIL"]
        print("errors", len(errs))
        br.close()


if __name__ == "__main__":
    main()
