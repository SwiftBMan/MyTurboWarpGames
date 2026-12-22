# -*- coding: utf-8 -*-
"""无头验证低档 sb3：多绳关卡 1_1..1_5 切换稳定，并完成 1_5 泡泡关（切左绳→入泡→上升→戳破→吃糖过关）。"""
import json
import os
import sys
import time
import urllib.parse

from playwright.sync_api import sync_playwright

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SHOTS = os.path.join(ROOT, "build", "shots")
os.makedirs(SHOTS, exist_ok=True)
NAME = sys.argv[1] if len(sys.argv) > 1 else "low/ctr_low.sb3"
TAG = os.path.splitext(os.path.basename(NAME))[0]

URL = ("https://turbowarp.org/embed?autoplay=1&project_url="
       + urllib.parse.quote("http://127.0.0.1:8770/" + NAME, safe=""))

KEYS = ["level", "state", "ready", "cx", "cy", "ropeCount", "r0", "ropeActive",
        "bubState", "bubX", "bubY", "starGot", "starFlags", "targetX", "targetY"]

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
  return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height});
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
        b = p.chromium.launch(headless=True, args=[
            "--use-gl=angle", "--use-angle=swiftshader",
            "--disable-web-security", "--allow-running-insecure-content"])
        pg = b.new_page(viewport={"width": 360, "height": 640})
        logs = []
        pg.on("console", lambda m: logs.append(("CONSOLE", m.type, m.text[:400])))
        pg.on("pageerror", lambda e: logs.append(("PAGEERROR", str(e)[:400])))
        pg.goto(URL, wait_until="domcontentloaded", timeout=60000)
        pg.wait_for_selector("canvas", timeout=40000)
        print("vm ready", wait_vm(pg))
        pg.wait_for_timeout(4000)
        st = json.loads(pg.evaluate(JS_STAGE))
        print("stage rect", st)
        sw, sh = st["w"], st["h"]

        def to_page(sx, sy):
            return (st["x"] + (sx + 240.0) / 480.0 * sw,
                    st["y"] + (426.0 - sy) / 852.0 * sh)

        def snap(name):
            pg.screenshot(path=os.path.join(SHOTS, "%s_%s.png" % (TAG, name)),
                          clip={"x": st["x"], "y": st["y"], "width": sw, "height": sh})

        def state():
            return pg.evaluate(JS_STATE, KEYS)

        def wait_until(fn, timeout=15.0):
            t = time.time()
            while time.time() - t < timeout:
                s = state()
                if fn(s):
                    return s
                pg.wait_for_timeout(100)
            return state()

        def click_stage(sx, sy, drag=True):
            px, py = to_page(sx, sy)
            pg.mouse.move(px, py)
            pg.wait_for_timeout(150)
            pg.mouse.down()
            pg.wait_for_timeout(650)
            if drag:
                pg.mouse.move(px + 3, py + 3, steps=2)
                pg.wait_for_timeout(250)
            pg.mouse.up()
            pg.wait_for_timeout(250)

        def swipe_stage(sx, sy):
            # 原版是按住并横向划过绳子切割；低档无头渲染较慢，在绳子中点停留以保证至少一帧采样到
            x0, y0 = to_page(sx - 30.0, sy)
            xm, ym = to_page(sx, sy)
            x1, y1 = to_page(sx + 30.0, sy)
            pg.mouse.move(x0, y0)
            pg.wait_for_timeout(80)
            pg.mouse.down()
            pg.wait_for_timeout(450)
            for i in range(1, 7):
                pg.mouse.move(x0 + (xm - x0) * i / 6.0, y0 + (ym - y0) * i / 6.0)
                pg.wait_for_timeout(70)
            pg.wait_for_timeout(700)
            for i in range(1, 7):
                pg.mouse.move(xm + (x1 - xm) * i / 6.0, ym + (y1 - ym) * i / 6.0)
                pg.wait_for_timeout(70)
            pg.mouse.up()
            pg.wait_for_timeout(200)

        def wait_settled(timeout=20.0):
            # 原版开场糖果会从 XML 坐标掉落到绳长限制处；等物理落定再操作
            t = time.time()
            last = None
            same = 0
            while time.time() - t < timeout:
                cy = state()["cy"]
                if last is not None and abs(cy - last) < 0.02:
                    same += 1
                    if same >= 2:
                        return
                else:
                    same = 0
                last = cy
                pg.wait_for_timeout(1000)

        def set_level(n):
            pg.evaluate(JS_SET_LEVEL, n)
            pg.wait_for_timeout(300)
            wait_until(lambda s: s["level"] == n and s["ready"] == 1, 6.0)
            wait_settled()

        wait_settled(15.0)
        print("initial", state())
        snap("0_init")

        # 1_1: 切绳 -> 过关 -> 自动进入 1_2
        swipe_stage(-3, 215)
        wait_until(lambda z: z["ropeActive"][0] == 0, 10.0)
        s = wait_until(lambda z: z["state"] == 2, 60.0)
        print("1_1 win: state=%s starGot=%s flags=%s" % (s["state"], s["starGot"], s["starFlags"][:3]))
        snap("1_1_win")
        s = wait_until(lambda z: z["level"] == 2 and z["state"] == 0, 60.0)
        print("enter level2: level=%s ropeCount=%s active=%s" % (
            s["level"], s["ropeCount"], s["ropeActive"][:4]))
        snap("2_l2")
        pg.wait_for_timeout(900)
        s = state()
        print("l2 stable: tail=(%.1f,%.1f) state=%s" % (s["cx"], s["cy"], s["state"]))
        snap("3_l2_stable")

        # 各关初始稳定性（1..5）
        for lv in range(1, 6):
            set_level(lv)
            s = state()
            print("level %d: ropeCount=%s active=%s bub=%s tail=(%.1f,%.1f) flags=%s state=%s" % (
                lv, s["ropeCount"], s["ropeActive"][:6], s["bubState"], s["cx"], s["cy"],
                [x for x in s["starFlags"][(lv - 1) * 3:lv * 3]], s["state"]))
            snap("4_level%d" % lv)

        # 1_5 通关：切左绳 -> 落向泡泡并吸附 -> 上升 -> 戳破 -> 落到 Om Nom
        set_level(5)
        swipe_stage(-93, 75)  # 设计坐标 (98,190) 左绳中点
        s = wait_until(lambda z: z["bubState"] == 2, 60.0)
        print("1_5 captured: bubState=%s tail=(%.1f,%.1f) flags=%s" % (
            s["bubState"], s["cx"], s["cy"], s["starFlags"][12:15]))
        snap("5_1_5_carry")
        s = wait_until(lambda z: z["bubState"] == 2 and z["cx"] >= 75 and z["cy"] >= 180, 360.0)
        print("1_5 top: bubState=%s bub=(%.1f,%.1f) tail=(%.1f,%.1f) flags=%s" % (
            s["bubState"], s["bubX"], s["bubY"], s["cx"], s["cy"], s["starFlags"][12:15]))
        snap("6_1_5_top")
        click_stage(s["bubX"], s["bubY"], drag=False)
        s = wait_until(lambda z: z["state"] == 2, 180.0)
        print("1_5 pop/win: state=%s bubState=%s tail=(%.1f,%.1f) flags=%s" % (
            s["state"], s["bubState"], s["cx"], s["cy"], s["starFlags"][12:15]))
        snap("7_1_5_win")
        s = wait_until(lambda z: z["level"] == 1 and z["state"] == 0, 60.0)
        print("after 1_5 advance: level=%s" % s["level"])

        for l in logs:
            print(*l)
        errs = [l for l in logs if l[0] == "PAGEERROR" or (l[0] == "CONSOLE" and l[1] == "error")]
        print("errors", len(errs))
        b.close()


if __name__ == "__main__":
    main()
