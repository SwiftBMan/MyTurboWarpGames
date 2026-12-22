"""完整流程验收：走到闸口停住 -> 转 90° -> 继续走到终点。"""
import json, math, time, shutil, os
from playwright.sync_api import sync_playwright

from mvpaths import BUILD as _BUILD, SHOTS, temp_project
import mvgeo
from mvgeo import W, H
BUILD = str(_BUILD)
name = temp_project("prelude")
# 副本由 mvpaths.temp_project 复制，脚本退出时自动删除
URL = ("https://turbowarp.org/embed?autoplay=1&project_url="
       "http%3A%2F%2F127.0.0.1%3A8766%2F" + name)
OUT = str(SHOTS)
KEYS = ["fps", "angle", "idaI", "idaMoving", "idaTarget",
        "atGate", "idaSlot", "uvSlotId", "hMoveVal", "hRotVal", "rotAligned",
        "walkSpeed", "stepSound", "stepVariant", "bridgeCrossed", "rotSound", "ended",
        "dragging",
        "snapping", "svgVel", "hMoveDir", "hRotDir", "hMoveT", "hRotT",
        "hasMoved", "lastIdaMoved", "lastRotMoved", "hF"]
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

P = json.load(open(os.path.join(BUILD, "ida_path.json")))["points"]
gate = [i + 1 for i, p in enumerate(P) if p["g"] == 1]
print("gate samples", gate[:3], "...", gate[-3:], "total", len(P))

with sync_playwright() as p:
    b = p.chromium.launch(headless=False)
    pg = b.new_page(viewport={"width": 900, "height": 1000})
    errors = []
    pg.on("pageerror", lambda e: errors.append("pageerror: " + str(e)))
    pg.on("console", lambda m: errors.append("console: " + m.text) if m.type == "error" else None)
    # turbowarp 对本机会偶发 ERR_CONNECTION_RESET（限流），同一 URL 隔几秒重试即可。
    for attempt in range(4):
        try:
            pg.goto(URL, wait_until="load", timeout=60000)
            break
        except Exception as exc:
            print("goto 失败(%d/4): %s" % (attempt + 1, str(exc).splitlines()[0]))
            if attempt == 3:
                raise
            pg.wait_for_timeout(15000 * (attempt + 1))
    pg.wait_for_timeout(8000)
    st = json.loads(pg.evaluate("""() => { const c=document.querySelector('canvas'); const r=c.getBoundingClientRect();
      return JSON.stringify({x:r.x,y:r.y,w:r.width,h:r.height}); }"""))

    # 整包现在从封面开始：点一下封面 -> 黑场转场 -> scene=1 进第一章。
    cover = pg.evaluate(JS_STATE, ["scene"])
    assert cover["scene"] == 0, "启动后不在封面场景（scene 应为 0）"
    pg.mouse.move(st["x"] + st["w"] / 2, st["y"] + st["h"] / 2)
    pg.wait_for_timeout(120)
    pg.mouse.down(); pg.wait_for_timeout(120); pg.mouse.up()
    for _ in range(40):
        if pg.evaluate(JS_STATE, ["scene"])["scene"] == 1:
            break
        pg.wait_for_timeout(250)
    else:
        raise AssertionError("点击封面后未进入第一章（scene 未置 1）")
    print("scene ->", pg.evaluate(JS_STATE, ["scene"]))
    pg.wait_for_timeout(1500)                      # 等黑幕淡出结束

    # 提示淡入与音乐/环境音起始（转场后才开始）。
    for _ in range(30):
        initial = pg.evaluate(JS_STATE, KEYS)
        audio = pg.evaluate("""() => vm.runtime.targets.filter(t => !t.isStage &&
          (t.getName() === 'Music' || t.getName() === 'Ambience'))
          .map(t => ({name: t.getName(), volume: t.volume}))""")
        if initial["hMoveVal"] > 0.99 and {a["name"]: round(a["volume"], 3)
                                          for a in audio} == {"Music": 100.0,
                                                              "Ambience": 42.17}:
            break
        pg.wait_for_timeout(500)
    print("initial", json.dumps(initial), "audio", audio)
    assert initial["hMoveVal"] > 0.99, "5 秒移动提示未淡入完成"
    assert {a["name"]: round(a["volume"], 3) for a in audio} == {
        "Music": 100.0, "Ambience": 42.17}, "音乐/环境音音量或淡入不正确"

    def to_page(sx, sy):
        return (st["x"] + (sx + W / 2) / W * st["w"], st["y"] + (H / 2 - sy) / H * st["h"])

    def tap(i):
        xy = pg.evaluate(JS_XY, i)
        cx, cy = to_page(xy["sx"], xy["sy"])
        pg.mouse.move(cx, cy); pg.wait_for_timeout(80)
        pg.mouse.down(); pg.wait_for_timeout(120); pg.mouse.up()

    # 1. 一直点到终点
    tap(len(P))
    pg.wait_for_timeout(2500)
    print("walking", json.dumps(pg.evaluate(JS_STATE, KEYS)))
    for _ in range(40):
        s = pg.evaluate(JS_STATE, KEYS)
        if s["idaMoving"] == 0:
            break
        pg.wait_for_timeout(500)
    print("stopped", json.dumps(s))
    assert s["idaI"] == gate[0] - 1 and s["atGate"] == 1, "未在闸口前停住"
    assert s["stepVariant"] > 0 and s["stepSound"].startswith("step"), "平地脚步未触发"
    assert pg.evaluate("""name => vm.runtime.getTargetForStage().sprite.sounds
      .some(sound => sound.name === name)""", s["stepSound"]), "动态脚步声音名无效"
    pg.wait_for_timeout(5500)
    hint = pg.evaluate(JS_STATE, KEYS)
    print("rotate hint", json.dumps(hint))
    assert hint["hRotVal"] > 0.99, "闸口等待后旋转提示未淡入完成"
    pg.screenshot(path=OUT + r"\p1_gate.png", clip={"x": st["x"], "y": st["y"],
                                                    "width": st["w"], "height": st["h"]})

    # 2. 沿轮盘平面转 90°：屏幕路径由 stage_xy(HANDLE_PIVOT) 的线性像推出，
    #    半径 r=1.2 世界单位的圆在屏幕上 = (-0.7071, -0.4083)cos + (0, 0.8165)sin
    #    乘以 PPU（舞台像素/世界单位）。
    hx, hy = mvgeo.stage_xy((1.0, 0.0, -5.884))
    sc = st["w"] / float(W)
    k = mvgeo.PPU * 1.2

    def plane_pt(t):
        c, s = math.cos(math.radians(t)), math.sin(math.radians(t))
        sx = hx - 0.7071 * k * c
        sy = hy - 0.4083 * k * c + 0.8165 * k * s
        return to_page(sx, sy)

    mx, my = plane_pt(0)
    pg.mouse.move(mx, my); pg.mouse.down(); pg.wait_for_timeout(150)
    for i in range(1, 31):
        mx, my = plane_pt(90.0 * i / 30)
        pg.mouse.move(mx, my)
        pg.wait_for_timeout(30)
    pg.mouse.up()
    pg.wait_for_timeout(1200)
    rotated = pg.evaluate(JS_STATE, KEYS)
    print("rotated", json.dumps(rotated))
    assert rotated["angle"] == 90, "轮盘未转到 90°"
    assert rotated["rotAligned"] == 1 and rotated["snapping"] == 0, "轮盘未停在档位"
    assert rotated["hRotVal"] == 0, "桥对齐后旋转提示未淡出"
    assert rotated["rotSound"] == "harp2", "越过 90° 档位未发 Prelude 和弦音"
    pg.screenshot(path=OUT + r"\p2_rot.png", clip={"x": st["x"], "y": st["y"],
                                                  "width": st["w"], "height": st["h"]})
    assert pg.evaluate("""name => vm.runtime.getTargetForStage().sprite.sounds
      .some(sound => sound.name === name)""", rotated["rotSound"]), "竖琴声音名无效"

    # 3. 过桥走到终点
    tap(len(P))
    pg.wait_for_timeout(1500)
    for _ in range(60):
        s = pg.evaluate(JS_STATE, KEYS)
        if s["idaMoving"] == 0:
            break
        pg.wait_for_timeout(500)
    print("end", json.dumps(s))
    assert s["idaI"] == max(i + 1 for i, p in enumerate(P) if p["vis"]), "未到达最后可点击终点"
    assert s["bridgeCrossed"] == 1, "过桥状态未记录"
    assert float(s["walkSpeed"]) == 1 and s["stepSound"].startswith("stair"), "楼梯减速或楼梯脚步未生效"
    # 通关收尾：原版终点 ProximityTrigger 会 TouchHandler.DisableInput + 收提示
    assert s["ended"] == 1, "终点触发未记录"
    assert s["hMoveVal"] == 0 and s["hRotVal"] == 0, "通关后提示未收掉"
    tap(gate[0])
    pg.wait_for_timeout(1200)
    after = pg.evaluate(JS_STATE, KEYS)
    assert after["idaTarget"] == s["idaTarget"] and after["idaMoving"] == 0, "通关后点击仍能移动"
    pg.mouse.move(*to_page(31.5, 4.3))
    pg.mouse.down(); pg.wait_for_timeout(150)
    pg.mouse.move(*to_page(45.0, 12.0)); pg.wait_for_timeout(200); pg.mouse.up()
    pg.wait_for_timeout(900)
    after2 = pg.evaluate(JS_STATE, KEYS)
    assert after2["angle"] == s["angle"] and after2["dragging"] == 0, "通关后轮盘仍能转"
    assert not errors, "运行错误: " + " | ".join(errors)
    print("PASS: hints, movement, rotor, footsteps, audio levels, full route, end lock")
    pg.screenshot(path=OUT + r"\p2_end.png", clip={"x": st["x"], "y": st["y"],
                                                   "width": st["w"], "height": st["h"]})
    b.close()
