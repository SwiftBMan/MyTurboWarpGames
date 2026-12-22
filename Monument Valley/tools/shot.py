import json, time, shutil, os
from playwright.sync_api import sync_playwright

from mvpaths import BUILD, SHOTS, temp_project
name = temp_project("prelude")

URL = ("https://turbowarp.org/embed?autoplay=1&fps=60&project_url="
       "http%3A%2F%2F127.0.0.1%3A8766%2F" + name)
OUT = str(SHOTS)
KEYS = ["angle", "idaI", "idaMoving", "idaTarget", "hasMoved", "atGate",
        "hMoveShow", "hRotShow", "idaBase", "idaSlot", "uvSlotId", "fps"]

JS_STATE = """(keys) => {
  const st = window.vm.runtime.getTargetForStage();
  const out = {};
  for (const k of keys) { const v = st.lookupVariableByNameAndType(k, ''); out[k] = v ? v.value : null; }
  return out;
}"""

with sync_playwright() as p:
    b = p.chromium.launch(headless=True, args=[
        "--use-gl=angle", "--use-angle=swiftshader",
        # Chrome 的 Private Network Access 会拦住 https://turbowarp.org 访问 127.0.0.1，
        # 无头截图环境里直接关掉 web security（只影响这个测试浏览器）。
        "--disable-web-security", "--allow-running-insecure-content"])
    pg = b.new_page(viewport={"width": 1200, "height": 950})
    pg.on("console", lambda m: print("CONSOLE", m.type, m.text[:300]))
    pg.on("pageerror", lambda e: print("PAGEERROR", str(e)[:300]))
    pg.goto(URL, wait_until="load")
    pg.wait_for_timeout(5000)
    #  整包现在从封面开场：先留一张封面图，再按一下（长按 0.4 s，保证跨帧）
    #  切到第一章，后面所有状态与比对图仍然是第一章的画面。
    stage = json.loads(pg.evaluate("""() => {
      const c = document.querySelector('canvas'); const r = c.getBoundingClientRect();
      return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height}); }"""))
    pg.screenshot(path=OUT + r"\v2_cover.png",
                  clip={"x": stage["x"], "y": stage["y"],
                        "width": stage["w"], "height": stage["h"]})
    pg.mouse.move(stage["x"] + stage["w"] / 2, stage["y"] + stage["h"] / 2)
    pg.mouse.down()
    pg.wait_for_timeout(400)
    pg.mouse.up()
    pg.wait_for_timeout(2500)
    print("state", json.dumps(pg.evaluate(JS_STATE, KEYS)))
    pg.wait_for_timeout(1200)
    print("state2", json.dumps(pg.evaluate(JS_STATE, KEYS)))
    stage = json.loads(pg.evaluate("""() => {
      const c = document.querySelector('canvas'); const r = c.getBoundingClientRect();
      return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height}); }"""))
    print("stage", stage)
    pg.screenshot(path=OUT + r"\v2_full.png")
    # 1024x768 舞台区域裁切
    pg.screenshot(path=OUT + r"\v2_stage.png", clip={"x": stage["x"], "y": stage["y"],
                                                    "width": stage["w"], "height": stage["h"]})
    b.close()
