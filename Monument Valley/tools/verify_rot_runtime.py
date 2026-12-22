"""运行时验证旋转音：只有「越过 90° 档位」那一刻响一声竖琴，没有落停音/轰鸣循环。

原版 MoverAudio(motionType=3, overrideEvents=1) 的分支：
  sign(上次 angle - 最近档位) != sign(本次 angle - 最近档位) -> PostEvent Harp_<chord[n mod 4]>
松手吸附不会额外发声。

前提：build/prelude 由本地 http 服务（127.0.0.1:8766）提供。
"""
import os, sys, time, math, json, shutil
from playwright.sync_api import sync_playwright
from mvpaths import BUILD, temp_project
import mvgeo
from mvgeo import W, H

FAIL = []


def check(ok, msg, detail=""):
    print(("  PASS  " if ok else "  FAIL  ") + msg + (("  " + detail) if detail else ""))
    if not ok:
        FAIL.append(msg)


name = temp_project("verify_rot")
URL = ("https://turbowarp.org/embed?autoplay=1&fps=60&project_url="
       "http%3A%2F%2F127.0.0.1%3A8766%2F" + name)
STATE = """() => {
  const st = vm.runtime.getTargetForStage();
  const g = k => { const v = st.lookupVariableByNameAndType(k, ''); return v ? v.value : null; };
  return {angle: g('angle'), rotSound: g('rotSound'), noteNotch: g('lastNoteNotch'),
          lastAngle: g('lastAngleRot'), snapping: g('snapping'), dragging: g('dragging'),
          ended: g('ended'), idaTarget: g('idaTarget'), idaI: g('idaI'),
          hMoveVal: g('hMoveVal'), hRotVal: g('hRotVal')};
}"""
HAS_TARGET = """n => vm.runtime.targets.some(t => t.getName() === n)"""

try:
    with sync_playwright() as p:
        b = p.chromium.launch(headless=True, args=["--use-gl=angle", "--use-angle=swiftshader",
                                                   "--autoplay-policy=no-user-gesture-required"])
        pg = b.new_page(viewport={"width": 1000, "height": 820})
        errs = []
        pg.on("pageerror", lambda e: errs.append(str(e)[:200]))
        pg.goto(URL, wait_until="load")
        pg.wait_for_timeout(7000)
        st = pg.evaluate("""() => { const c = document.querySelector('canvas'); const r = c.getBoundingClientRect();
          return {x: r.x, y: r.y, w: r.width, h: r.height}; }""")

        def to_page(sx, sy):
            return (st["x"] + (sx + W / 2) / W * st["w"], st["y"] + (H / 2 - sy) / H * st["h"])

        # 轮盘平面上的真实转角 -> 屏幕点（与 v6_play 同一组线性系数）
        hx, hy = mvgeo.stage_xy((1.0, 0.0, -5.884))
        k = mvgeo.PPU * 1.2

        def plane_pt(t):
            c, s = math.cos(math.radians(t)), math.sin(math.radians(t))
            return to_page(hx - 0.7071 * k * c, hy - 0.4083 * k * c + 0.8165 * k * s)

        check(not pg.evaluate(HAS_TARGET, "RotLoop"), "没有 RotLoop 目标（原版无持续轰鸣）")
        s0 = pg.evaluate(STATE)
        check(s0["rotSound"] == "", "初始未发音符", json.dumps(s0, ensure_ascii=False))

        # 1. 拖到 30°（没越档）-> 不该响
        mx, my = plane_pt(0)
        pg.mouse.move(mx, my)
        pg.mouse.down()
        pg.wait_for_timeout(120)
        for i in range(1, 13):
            pg.mouse.move(*plane_pt(30.0 * i / 12))
            pg.wait_for_timeout(25)
        pg.wait_for_timeout(200)
        s1 = pg.evaluate(STATE)
        check(s1["rotSound"] == "", "拖到 30° 未越档，不发音符", json.dumps(s1, ensure_ascii=False))

        # 2. 继续拖过 90° -> 越过档位那一刻发 harp<chord[1]>=harp2
        #    屏幕路径是小角度近似，拖到 130° 才能保证轮盘真实转角过 90°
        for i in range(1, 41):
            pg.mouse.move(*plane_pt(30.0 + 100.0 * i / 40))
            pg.wait_for_timeout(25)
        pg.wait_for_timeout(200)
        s2 = pg.evaluate(STATE)
        check(float(s2["angle"]) > 90.0, "轮盘真实转角已越过 90°", str(s2["angle"]))
        check(s2["rotSound"] == "harp2", "越过 90° 档位发 harp2", json.dumps(s2, ensure_ascii=False))
        check(abs(float(s2["noteNotch"]) - 90) < 1e-6, "音符档位记到 90°",
              str(s2["noteNotch"]))
        check(pg.evaluate("""n => vm.runtime.getTargetForStage().sprite.sounds
          .some(s => s.name === n)""", s2["rotSound"]), "竖琴声音名有效")
        pg.mouse.up()
        for _ in range(30):
            s3 = pg.evaluate(STATE)
            if s3["snapping"] == 0:
                break
            pg.wait_for_timeout(200)
        check(s3["snapping"] == 0 and abs(float(s3["angle"]) % 90) < 1e-6,
              "松手后吸附停在 90° 档位", json.dumps(s3, ensure_ascii=False))
        check(s3["rotSound"] == "harp2", "吸附收尾不额外换音（无落停音）", s3["rotSound"])

        check(not errs, "无页面报错", "; ".join(errs))
        b.close()
finally:
    try:
        os.remove(os.path.join(str(BUILD), name))
    except OSError:
        pass

print("\n%s (%d 项失败)" % ("ALL PASS" if not FAIL else "FAILED", len(FAIL)))
sys.exit(1 if FAIL else 0)
