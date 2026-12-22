"""朝向往证：在实机上取若干时刻的 (idaBase, idaSlot, uvSlotId, idaI, 方向) 与画面裁切。"""
import json, time, shutil, os, sys
from playwright.sync_api import sync_playwright

from mvpaths import BUILD, SHOTS, temp_project
from mvgeo import W, H
name = temp_project("probe_or")
URL = ("https://turbowarp.org/embed?autoplay=1&fps=60&project_url="
       "http%3A%2F%2F127.0.0.1%3A8766%2F" + name)
KEYS = ["idaI", "idaMoving", "idaTarget", "idaBase", "idaSlot", "uvSlotId",
        "idaDirI", "idaDirEff", "angle", "uvSlotId"]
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
P = json.load(open(os.path.join(str(BUILD), "ida_path.json")))["points"]

with sync_playwright() as p:
    b = p.chromium.launch(headless=False)
    pg = b.new_page(viewport={"width": 1000, "height": 820})
    pg.on("pageerror", lambda e: print("PAGEERROR", str(e)[:300]))
    pg.goto(URL, wait_until="load")
    pg.wait_for_timeout(8000)
    st = json.loads(pg.evaluate("""() => { const c=document.querySelector('canvas'); const r=c.getBoundingClientRect();
      return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height}); }"""))
    clip = {"x": st["x"], "y": st["y"], "width": st["w"], "height": st["h"]}

    def shot(tag):
        pg.screenshot(path=str(SHOTS) + r"\orient_%s.png" % tag, clip=clip)
        print(tag, json.dumps(pg.evaluate(JS_STATE, KEYS)))

    def to_page(sx, sy):
        return (st["x"] + (sx + W / 2) / W * st["w"], st["y"] + (H / 2 - sy) / H * st["h"])

    shot("spawn")
    # 走到闸口前
    xy = pg.evaluate(JS_XY, len(P))
    cx, cy = to_page(xy["sx"], xy["sy"])
    pg.mouse.move(cx, cy); pg.wait_for_timeout(80)
    pg.mouse.down(); pg.wait_for_timeout(120); pg.mouse.up()
    for i in range(6):
        pg.wait_for_timeout(700)
        shot("walk%d" % i)
        s = pg.evaluate(JS_STATE, KEYS)
        if s["idaMoving"] == 0:
            break
    pg.wait_for_timeout(1500)
    shot("stop")
    b.close()
