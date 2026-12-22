r"""机关把手专项检查：把轮盘拖到指定角度，截图并打印状态。

用法: python tools\check_handle.py [角度=45] [输出名=handle_45.png]
"""
import json, math, os, shutil, sys, time
from playwright.sync_api import sync_playwright
from mvpaths import BUILD, SHOTS, temp_project
import mvgeo
from mvgeo import W, H

DEG = float(sys.argv[1]) if len(sys.argv) > 1 else 45.0
OUT = sys.argv[2] if len(sys.argv) > 2 else ("handle_%d.png" % DEG)

name = temp_project("prelude")
URL = ("https://turbowarp.org/embed?autoplay=1&project_url="
       "http%3A%2F%2F127.0.0.1%3A8766%2F" + name)
KEYS = ["angle", "targetAngle", "dragging", "snapping", "atGate", "idaI"]
JS_STATE = """(keys) => {
  const st = window.vm.runtime.getTargetForStage(); const out = {};
  for (const k of keys) { const v = st.lookupVariableByNameAndType(k, ''); out[k] = v ? v.value : null; }
  return out;
}"""

with sync_playwright() as p:
    b = p.chromium.launch(headless=True, args=["--use-gl=angle", "--use-angle=swiftshader"])
    pg = b.new_page(viewport={"width": 1000, "height": 820})
    pg.on("pageerror", lambda e: print("PAGEERROR", str(e)[:200]))
    pg.goto(URL, wait_until="load")
    pg.wait_for_timeout(6000)
    st = json.loads(pg.evaluate("""() => { const c=document.querySelector('canvas'); const r=c.getBoundingClientRect();
      return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height}); }"""))

    def to_page(sx, sy):
        return (st["x"] + (sx + W / 2) / W * st["w"], st["y"] + (H / 2 - sy) / H * st["h"])

    # 抓取点=轮盘圆心、枢轴=转台轴心（由 mvgeo 的相机算出）
    hx, hy = mvgeo.stage_xy((1.0, 0.0, -5.884))
    pvx, pvy = mvgeo.stage_xy((1.0, 0.0, -4.0))
    a0 = math.atan2(hy - pvy, hx - pvx)
    r = math.hypot(hx - pvx, hy - pvy)
    mx, my = to_page(hx, hy)
    px, py = to_page(pvx, pvy)
    sc = st["w"] / float(W)
    pg.mouse.move(mx, my); pg.mouse.down(); pg.wait_for_timeout(150)
    for i in range(1, 31):
        a = a0 + math.radians(DEG) * i / 30
        pg.mouse.move(px + r * sc * math.cos(a), py - r * sc * math.sin(a))
        pg.wait_for_timeout(30)
    # 故意不松手：看拖动中的真实姿态
    print("dragging", json.dumps(pg.evaluate(JS_STATE, KEYS)))
    pg.screenshot(path=str(SHOTS / OUT), clip={"x": st["x"], "y": st["y"],
                                              "width": st["w"], "height": st["h"]})
    pg.mouse.up()
    pg.wait_for_timeout(1200)
    print("released", json.dumps(pg.evaluate(JS_STATE, KEYS)))
    pg.screenshot(path=str(SHOTS / ("released_" + OUT)), clip={"x": st["x"], "y": st["y"],
                                                              "width": st["w"], "height": st["h"]})
    b.close()
