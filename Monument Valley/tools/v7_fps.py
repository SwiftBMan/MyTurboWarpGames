"""帧率与速度验收：默认(30fps) 与 fps=60 两种模式各测一次行走速度。"""
import json, time, shutil, os
from playwright.sync_api import sync_playwright

from mvpaths import BUILD as _BUILD, SHOTS, temp_project
from mvgeo import W, H
BUILD = str(_BUILD)
name = temp_project("prelude")
BASE = ("https://turbowarp.org/embed?autoplay=1&project_url="
        "http%3A%2F%2F127.0.0.1%3A8766%2F" + name)
KEYS = ["fps", "stepN", "idaI", "idaMoving", "idaTarget"]
JS_STATE = """(keys) => {
  const st = window.vm.runtime.getTargetForStage();
  const out = {};
  for (const k of keys) { const v = st.lookupVariableByNameAndType(k, ''); out[k] = v ? v.value : null; }
  return out;
}"""
JS_XY = """(i) => {
  const st = window.vm.runtime.getTargetForStage();
  const sx = st.lookupVariableByNameAndType('sx','list').value;
  const sy = st.lookupVariableByNameAndType('sy','list').value;
  return {sx: sx[i-1], sy: sy[i-1]};
}"""

with sync_playwright() as p:
    b = p.chromium.launch(headless=False)
    for extra in ("", "&fps=60"):
        pg = b.new_page(viewport={"width": 900, "height": 1000})
        pg.goto(BASE + extra, wait_until="load")
        pg.wait_for_timeout(6000)
        st = json.loads(pg.evaluate("""() => { const c=document.querySelector('canvas'); const r=c.getBoundingClientRect();
          return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height}); }"""))
        xy = pg.evaluate(JS_XY, 300)
        cx = st["x"] + (xy["sx"] + W / 2) / W * st["w"]
        cy = st["y"] + (H / 2 - xy["sy"]) / H * st["h"]
        pg.mouse.move(cx, cy); pg.wait_for_timeout(80)
        pg.mouse.down(); pg.wait_for_timeout(120); pg.mouse.up()
        pg.wait_for_timeout(500)
        a = pg.evaluate(JS_STATE, KEYS)
        t0 = time.time()
        pg.wait_for_timeout(3000)
        b2 = pg.evaluate(JS_STATE, KEYS)
        dt = time.time() - t0
        print("%-8s fps=%s stepN=%s  samples/s=%.1f  速度=%.2f 单位/秒"
              % (extra or "默认", a["fps"], a["stepN"],
                 (b2["idaI"] - a["idaI"]) / dt, (b2["idaI"] - a["idaI"]) / dt * 0.02))
        pg.screenshot(path=str(SHOTS / ("fps_%s.png" % (extra or "30"))),
                      clip={"x": st["x"], "y": st["y"], "width": st["w"], "height": st["h"]})
        pg.close()
    b.close()
