# -*- coding: utf-8 -*-
"""从原版场景抽出导航数据（NavBrushComponent 瓦片 + NavBoundaryComponent 相邻关系）。

原版的行走不是「一条预设路线」，而是在「刷子」上导航：每块刷子是一张 1x1 的
可走面（Flat/Stairs/Ladder/Hole），刷子边缘的 Boundary 组件两两重合就连通，
NavManager 在刷子图上做 A*。本工具只做数据搬运，不猜：

  * 瓦片 = 带 NavBrushComponent 的 GameObject，中心取其世界坐标（关卡坐标 =
    AssetRipper GLB 空间 = Unity x 取反），平面基向量取其世界矩阵的本地轴。
  * 连通 = 两块刷子的相邻边界（NavBoundaryComponent）在 pan 空间重合：原版的
    NavBrushGraph.GenerateConnection 先用 RectUtil.Intersects 粗筛刷子 footprint，
    再由 NavBoundaryComponent.CanConnect 比两条边界在屏幕平面的位置和朝外方向。
    permanentConnection 显式指定的连接也保留。
  * 机构归属 = 从刷子向上找第一个挂着机构脚本（AutoMover/AutoRotator/...）的
    祖先，记成 group，便于运行时按机构状态启用/禁用整块平台。
  * 出生点 = Player/Ida 的世界变换；同时在 nav.json 里记 CharacterLocomotion
    的移动速度参数（原版数值，不做拟合）。

用法（工程根 = Monument Valley/）：
  .venv\\Scripts\\python.exe tools\\nav_chapter.py "Intro Export"        # 写 nav.json
  .venv\\Scripts\\python.exe tools\\nav_chapter.py "Intro Export" --overlay
输出：build/prelude/chapters/<slug>/nav.json（+ --overlay 时 build/shots/<slug>_nav.png）
"""
import json
import re
import sys

import numpy as np
from PIL import Image, ImageDraw

import export_chapter as E
import mvgeo
import mvpaths

CH_ROOT = mvpaths.BUILD / "chapters"
SHOTS = mvpaths.SHOTS
TILE_HALF = 0.5          # 原版刷子是 1x1 的单位面
PAN_EPS = 1e-3           # pan 空间 AABB 相交容差（贴边算连通）
BOUND_EPS = 0.02         # 边界在 pan 空间重合的容差：实测相邻边界 0~0.0122，
                         # 次近的错配对 0.4023，留出两侧余量后取 0.02（1/50 瓦片）

# 会让整块平台运动的机构脚本：刷子挂在这些祖先下面时，整块瓦片跟着动。
MECH = {"AutoMover", "AutoMoverStaggered", "AutoRotator", "Rotatable",
        "RotatorHandle", "AutoRotateForRise", "Nav_RotateMe"}

TYPE_NAME = {0: "flat", 1: "stairs", 2: "ladder", 3: "hole", 4: "noTotem"}


def slug(name):
    return re.sub(r"[^0-9A-Za-z_]+", "_", name).strip("_")


def script_names():
    m = {}
    for p in (E.IL / "Scripts").rglob("*.cs.meta"):
        t = p.read_text(encoding="utf-8", errors="replace")
        g = re.search(r"^guid: (\w+)", t, re.M)
        if g:
            m[g.group(1)] = p.name[:-len(".cs.meta")]
    return m


def field(body, key):
    m = re.search(r"^\s+%s: (.+)$" % re.escape(key), body, flags=re.M)
    return m.group(1).strip() if m else None


def vec3(text):
    m = re.search(r"x: ([^,]+), y: ([^,]+), z: ([^}]+)", text or "")
    return [float(x) for x in m.groups()] if m else None


def ref(body, key):
    m = re.search(r"%s: \{fileID: (-?\d+)" % re.escape(key), body)
    return int(m.group(1)) if m else 0


def level(p):
    """Unity 世界坐标 -> 关卡坐标（GLB 空间，x 取反）。"""
    return [-float(p[0]), float(p[1]), float(p[2])]


def parse(scene_name):
    path = E.SCENES[scene_name]
    docs, gos, tfs = E.parse_scene(path)
    sn = script_names()
    tf_of_go = {t["go"]: f for f, t in tfs.items()}
    go_parent = {}

    def scripts_of(gfid):
        out = {}
        for c in gos[gfid]["components"]:
            if c in docs and docs[c][0] == 114:
                body = docs[c][1]
                m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
                name = sn.get(m.group(1), "?") if m else "?"
                out[name] = body
        return out

    brushes, bounds = {}, {}
    for gfid, g in gos.items():
        sc = scripts_of(gfid)
        tf = tf_of_go.get(gfid)
        if tf is None:
            continue
        W = E.world(tfs, tf)
        if "NavBrushComponent" in sc:
            b = sc["NavBrushComponent"]
            brushes[gfid] = {
                "go": gfid, "tf": tf, "name": g["name"],
                "path": E.go_path(gos, tfs, tf),
                "type": int(field(b, "type") or 0),
                "touchable": field(b, "touchable") == "1",
                "discarded": field(b, "discarded") == "1",
                "normal": vec3(field(b, "normal")),
                "W": W, "parent": None,
            }
        if "NavBoundaryComponent" in sc:
            b = sc["NavBoundaryComponent"]
            bounds[gfid] = {
                "go": gfid, "name": g["name"],
                "path": E.go_path(gos, tfs, tf),
                "pos": level(W[:3, 3]),
                "perm": ref(b, "permanentConnection"),
                "tf": tf,
            }
        go_parent[gfid] = tfs[tf]["parent"]

    # 刷子的机构祖先
    border = {}
    for gfid, b in brushes.items():
        mech = None
        cur = go_parent.get(gfid)
        seen = 0
        while cur and cur in tfs and seen < 64:
            go = tfs[cur]["go"]
            sc = scripts_of(go)
            hit = [s for s in sc if s in MECH]
            if hit:
                mech = {"script": hit[0], "go": gos[go]["name"],
                        "path": E.go_path(gos, tfs, cur)}
                break
            cur = tfs[cur]["parent"]
            seen += 1
        b["mech"] = mech
        border[gfid] = mech

    # Boundary 归属刷子：向上找第一个刷子祖先
    for bfid, b in bounds.items():
        cur = go_parent.get(b["go"])
        seen = 0
        while cur and cur in tfs and seen < 64:
            go = tfs[cur]["go"]
            if go in brushes:
                b["brush"] = go
                break
            cur = tfs[cur]["parent"]
            seen += 1
        b.setdefault("brush", None)

    return docs, gos, tfs, brushes, bounds


def tiles(brushes):
    out = []
    for i, (gfid, b) in enumerate(sorted(brushes.items())):
        W = b["W"]
        #  本地轴 -> 关卡方向（x 取反）；长度取 0.5，即单位面的半宽
        u = level(W[:3, 0] / max(np.linalg.norm(W[:3, 0]), 1e-9) * TILE_HALF)
        v = level(W[:3, 2] / max(np.linalg.norm(W[:3, 2]), 1e-9) * TILE_HALF)
        c = level(W[:3, 3])
        #  刷子组件的 normal 是本地空间的，必须乘上世界旋转才是可走面朝向。
        nl = np.array(b["normal"] or [0, 1, 0], float)
        nw = W[:3, :3] @ nl
        nw = nw / max(np.linalg.norm(nw), 1e-9)
        n = level(nw)
        corners = [[round(c[k] + sx * u[k] + sy * v[k], 4) for k in range(3)]
                   for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
        out.append({
            "i": i,
            "name": b["name"],
            "path": b["path"],
            "type": TYPE_NAME.get(b["type"], str(b["type"])),
            "normal": [round(x, 4) for x in n],
            "flat": bool(abs(n[1]) > 0.9),
            "touchable": b["touchable"],
            "discarded": b["discarded"],
            "center": [round(x, 4) for x in c],
            "u": [round(x, 4) for x in u],
            "v": [round(x, 4) for x in v],
            "corners": corners,
            "mech": b["mech"],
            "_go": gfid,
        })
    return out


PAN = {}                 # 场景名 -> 世界 -> pan 空间矩阵（原版 GameScene.scenePanSpaceTransform）


def pan_matrix(scene_name):
    """原版 pan 空间 = 相机平面（GameScene.scenePanSpaceTransform 的世界矩阵求逆）。

    NavBrushGraph.GenerateConnection 先用 RectUtil.Intersects 比较两块刷子的
    NavBrushComponent._panSpaceRect（刷子四角投到 pan 空间的 AABB）；CanConnect
    里再比 Boundary 的 panSpacePos / flattenedPanSpaceDir —— 这两个字段在本作
    序列化数据里恒为 0（二进制里也没有任何写入点），所以实际生效的判据就是
    「同一 zone + pan 空间footprint 相交」。
    """
    if scene_name in PAN:
        return PAN[scene_name]
    docs, gos, tfs = E.parse_scene(E.SCENES[scene_name])
    sn = script_names()
    M = None
    for fid, (cls, body) in docs.items():
        if cls != 114:
            continue
        m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
        if not m or sn.get(m.group(1)) != "GameScene":
            continue
        t = ref(body, "scenePanSpaceTransform")
        if t in tfs:
            M = E.world(tfs, t)
        break
    if M is None:                      # 兜底：没有 GameScene 时用相机朝向
        M = np.eye(4)
    #  scenePanSpaceTransform 是 Unity 空间的，而瓦片坐标是关卡坐标（x 已取反），
    #  不补这个 diag(-1,1,1) 会把屏幕投影沿 x 镜像：校验值是 inv(M)@S 的第 0/1 行
    #  (-0.7071,0,-0.7071) / (-0.4082,0.8165,0.4082)，与引擎渲染的 VIEW 逐项相同；
    #  镜像版的第 0 行是 (0.7071,0,-0.7071)，会把出生走廊和上层环廊按对角 AABB
    #  错连成 4 条 ~9.4 单位的假边（见 build/prelude/chapters/*/nav.json 旧版）。
    S = np.diag([-1.0, 1.0, 1.0, 1.0])
    PAN[scene_name] = np.linalg.inv(M) @ S
    return PAN[scene_name]


def pan_rect(t, inv):
    """刷子四角投到 pan 空间的 AABB（原版 _panSpaceRect）。"""
    c = np.asarray(t["center"], float)
    u = np.asarray(t["u"], float)
    v = np.asarray(t["v"], float)
    pts = []
    for su, sv in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
        p = inv @ np.array([*(c + su * u + sv * v), 1.0], float)
        pts.append((p[0], p[1]))
    xs = [p[0] for p in pts]
    ys = [p[1] for p in pts]
    return min(xs), min(ys), max(xs), max(ys)


def pan_pt(p, inv):
    """世界点（关卡坐标）投到 pan 空间。"""
    return inv @ np.array([float(p[0]), float(p[1]), float(p[2]), 1.0])


def edges(ts, bounds, brushes, inv, pos=None):
    """刷子连通 = 两块刷子的 NavBoundaryComponent 在 pan 空间落在同一点。

    原版 NavBrushGraph.GenerateConnection 两步判定：
      1) RectUtil.Intersects 比两块刷子的 _panSpaceRect（粗筛，见 pan_rect）；
      2) NavBoundaryComponent.CanConnect 比两条边界的 panSpacePos /
         flattenedPanSpaceDir —— 投影到屏幕平面后同位、且朝外方向相反才算连通。
    本作 152 条边界的序列化字段全是默认值（zone -1、panSpacePos 0、
    flattenedPanSpaceDir 0、hasFrontFace 0、permanentConnection 0），实际数值由
    Awake 按各自世界变换重算，所以这里直接拿边界的世界点投 pan 空间比对。
    39 块刷子共 152 条边界（37 块四条、2 块梯子各上/下两条）。

    朝外方向不单独判：实测 33 对同位边界的朝外方向点积都是 -1.000，另 2 对是
    -0.500（梯子上/下边界与地板边界的方位天生垂直），方向判据对梯子会误杀，
    而位置重合本身已经足够唯一。

    只比 pan 的 x/y，不比 z：pan 空间就是屏幕平面，深度被压掉正是原版的错觉机制
    （例：0 号与 34 号刷子的边界屏幕同位，深度差 10.4 单位，原版照样连通）。

    pos = {boundary go: 世界点} 是机关态变换后的边界位置；不给就用序列化位姿。
    """
    by_go = {t["_go"]: t["i"] for t in ts}
    rects = [pan_rect(t, inv) for t in ts]

    def overlap(ia, ib):
        ai, bj = rects[ia], rects[ib]
        if ai[0] > bj[2] + PAN_EPS or bj[0] > ai[2] + PAN_EPS:
            return False
        if ai[1] > bj[3] + PAN_EPS or bj[1] > ai[3] + PAN_EPS:
            return False
        return True

    items = [b for b in sorted(bounds.values(), key=lambda b: b["go"])
             if b.get("brush") in by_go]
    pts = {b["go"]: pan_pt(pos.get(b["go"], b["pos"]) if pos else b["pos"], inv)
           for b in items}
    out = {}
    for x in range(len(items)):
        bx = items[x]
        ia = by_go[bx["brush"]]
        px = pts[bx["go"]]
        for y in range(x + 1, len(items)):
            by = items[y]
            ib = by_go[by["brush"]]
            if ia == ib:
                continue
            py = pts[by["go"]]
            if abs(px[0] - py[0]) > BOUND_EPS or abs(px[1] - py[1]) > BOUND_EPS:
                continue
            if not overlap(ia, ib):
                continue
            key = (min(ia, ib), max(ia, ib))
            e = out.setdefault(key, {"a": key[0], "b": key[1], "via": [],
                                     "permanent": False})
            e["via"].append([round(float((px[0] + py[0]) * 0.5), 3),
                             round(float((px[1] + py[1]) * 0.5), 3)])
    for e in out.values():
        e["via"] = sorted({tuple(v) for v in e["via"]})
        e["via"] = [[v[0], v[1]] for v in e["via"]]
    #  显式永久连接（permanentConnection 指向另一块刷子的 Boundary）
    b_go = {b["go"]: b for b in bounds.values()}
    for b in bounds.values():
        tgt = b_go.get(b["perm"])
        if not tgt or b["brush"] not in by_go or tgt["brush"] not in by_go:
            continue
        ia, ib = by_go[b["brush"]], by_go[tgt["brush"]]
        if ia == ib:
            continue
        key = (min(ia, ib), max(ia, ib))
        e = out.setdefault(key, {"a": key[0], "b": key[1], "via": [],
                                 "permanent": False})
        e["permanent"] = True
    return sorted(out.values(), key=lambda e: (e["a"], e["b"]))


def spawn(go_name):
    """Player/Ida 的世界变换（原版出生点）。"""
    docs, gos, tfs, _, _ = parse(go_name)
    return None


def loco_params(docs, sn):
    """CharacterLocomotion 里的移动参数（原版速度，不做拟合）。"""
    keys = ("characterVel", "stairVel", "ladderVel", "turnVel", "accel",
            "decel", "gravity", "stepHeight")
    for fid, (cls, body) in docs.items():
        if cls != 114:
            continue
        m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
        if not m or sn.get(m.group(1)) != "CharacterLocomotion":
            continue
        out = {}
        for k in keys:
            v = field(body, k)
            if v is not None:
                try:
                    out[k] = float(v)
                except ValueError:
                    pass
        return out
    return {}


def draw_overlay(scene_name, ts, es, dest):
    spec_p = CH_ROOT / slug(scene_name) / "chapter.json"
    spec = json.loads(spec_p.read_text(encoding="utf-8")) if spec_p.exists() else {}
    man = json.loads((CH_ROOT / slug(scene_name) / "manifest.json").read_text(encoding="utf-8"))
    auto = man["camera"].get("autoframe") or {}
    scale = spec.get("scale", auto.get("scale", man["camera"]["scale"]))
    center = np.array(spec.get("center", auto.get("center", man["camera"]["center_glb"])))
    ref = SHOTS / "ch2_static.png"
    if not ref.exists():
        print("no", ref, "-> skip overlay")
        return None
    img = Image.open(ref).convert("RGB")
    k = img.width / float(mvgeo.W)
    d = ImageDraw.Draw(img)

    def proj(p):
        v = mvgeo.VIEW @ ((np.array(p, dtype=np.float64) - center) * scale)
        return ((v[0] / mvgeo.ASPECT + 1) * 0.5 * mvgeo.W * k,
                (1 - v[1]) * 0.5 * mvgeo.H * k, v[2])

    for t in ts:
        pts = [proj(c) for c in t["corners"]]
        col = (40, 230, 90) if t["mech"] is None else (255, 170, 40)
        if t["type"] == "ladder":
            col = (80, 180, 255)
        if t["discarded"]:
            col = (120, 120, 120)
        d.line([(p[0], p[1]) for p in pts] + [(pts[0][0], pts[0][1])], fill=col, width=2)
        cx, cy, _ = proj(t["center"])
        d.ellipse([cx - 3, cy - 3, cx + 3, cy + 3], fill=col)
        if t["mech"]:
            d.text((cx + 4, cy - 10), t["mech"]["go"][-8:], fill=col)
    for e in es:
        a, b = ts[e["a"]], ts[e["b"]]
        p0, p1 = proj(a["center"]), proj(b["center"])
        d.line([p0[0], p0[1], p1[0], p1[1]], fill=(255, 90, 90), width=1)
    out = SHOTS / (slug(scene_name) + "_nav.png")
    img.save(out)
    return out


def spawn_entry(ts, es, sp, inv, static):
    """出生台可达性：原版把玩家放在 Checkpoint0 所在的刷子上，那块台子连不连
    主可走区，直接决定开局能不能走。

    本作实测：Player 落在 Chunk/BACK 的两块刷子上，这两块在三个机关态里都只
    彼此相连，最近的可走面在 pan 平面还差 3.3~3.7 个瓦片宽；Checkpoint0 的
    showLevelIntroSequence + CameraLookAtPoint.LookAtWithZoomOut 就是这段开场。
    所以不伪造导航边，只记「过场结束后该落在哪块瓦片」，位移量 panGap 单独计量
    （单位 = pan 空间，一块 1x1 瓦片宽 0.8165）。

    落点只在 static 里挑：开局态各机关平台还停在下沉/未转的位姿，站上去等于站
    在空气里，只有不挂机构的刷子任何时刻都在位。
    """
    if not sp:
        return None
    si = min(range(len(ts)), key=lambda i: sum(
        (ts[i]["center"][k] - sp["pos"][k]) ** 2 for k in range(3)))
    cs = components(es, len(ts))
    main = cs[0]
    if si in main:
        return {"tile": si, "isolated": False}
    island = next(c for c in cs if si in c)
    cand = [j for j in main if j in static] or main
    p = pan_pt(ts[si]["center"], inv)
    gap, land = min((float(np.hypot(*(pan_pt(ts[j]["center"], inv)[:2] - p[:2]))), j)
                    for j in cand)
    return {"tile": si, "isolated": True, "island": island, "landing": land,
            "panGap": round(gap, 3),
            "note": "原版 Checkpoint0 就坐在这块台上，开局动作只有 "
                    "CameraLookAtPoint.LookAtWithZoomOut；台上与主可走区无共用边界。"
                    "过场结束后把艾达落到 landing，这段位移是本章唯一的近似。"}


def main(scene_name, overlay):
    docs, gos, tfs, brushes, bounds = parse(scene_name)
    sn = script_names()
    ts = tiles(brushes)
    es = edges(ts, bounds, brushes, pan_matrix(scene_name))
    loco = loco_params(docs, sn)

    #  出生点：Player/Ida（原版存档点即出生点）
    sp = None
    for gfid, g in gos.items():
        if g["name"] == "Player":
            tf = next((f for f, t in tfs.items() if t["go"] == gfid), None)
            if tf is not None:
                W = E.world(tfs, tf)
                sp = {"pos": [round(x, 4) for x in level(W[:3, 3])],
                      "path": E.go_path(gos, tfs, tf)}
            break

    mech = {}
    for t in ts:
        if t["mech"]:
            mech.setdefault(t["mech"]["path"], {"script": t["mech"]["script"],
                                                "tiles": []})["tiles"].append(t["i"])

    dest = CH_ROOT / slug(scene_name)
    dest.mkdir(parents=True, exist_ok=True)
    states = mech_states(dest, scene_name, ts, bounds, brushes)
    #  出生台取「开局态」（机关全未触发、把手在烘死角 ang0）的瓦片位姿与连通。
    #  分档后 states[0] 是 ra0，而烘死位姿对应把手 ang0（花园是 180°），
    #  所以按 rot_ang 找那一档，别让出生台的 island/landing 跟着档位跑。
    st0_i = 0
    if states and states[0].get("rot_ang") is not None:
        _man = dest / "manifest.json"
        _MG = (json.loads(_man.read_text(encoding="utf-8")).get("mech_groups") or {}
               if _man.exists() else {})
        _rg = next((g for g, v in _MG.items() if v.get("rot")), None)
        _a0 = int(round(float(_MG[_rg]["rot"]["ang0"]))) % 360 if _rg else None
        _b0 = states[0].get("base")
        for i, st in enumerate(states):
            if st.get("base") == _b0 and st.get("rot_ang") == _a0:
                st0_i = i
                break
    st0_tiles = states[st0_i]["tiles"] if states else ts
    st0_edges = states[st0_i]["edges"] if states else es

    #  基态名 → states 数组起始索引（展开后可能占多档）。
    base_states = {}
    for i, st in enumerate(states):
        b = st.get("base", st.get("name", ""))
        if b not in base_states:
            base_states[b] = i

    data = {
        "scene": scene_name,
        "note": "瓦片取自原版 NavBrushComponent；连通判据取自 IL2CPP 的 "
                "NavBrushGraph.GenerateConnection：先用 _panSpaceRect 粗筛，再要求"
                "两块刷子的 NavBoundaryComponent 在 pan 空间（屏幕平面）落在同一点；"
                "permanentConnection 额外标记。边界组件的 panSpacePos/"
                "flattenedPanSpaceDir 序列化值恒为 0（运行期按世界变换重算），故此处"
                "直接用边界世界点投 pan 空间比对，容差 BOUND_EPS=0.02。"
                "坐标是关卡坐标（Unity 世界 x 取反）。",
        "tileHalf": TILE_HALF,
        "spawn": sp,
        "spawnEntry": spawn_entry(st0_tiles, st0_edges, sp,
                                  pan_matrix(scene_name),
                                  {t["i"] for t in ts if not t.get("chain")}),
        "loco": loco,
        "tiles": [{k: v for k, v in t.items() if k != "_go"} for t in ts],
        "edges": es,
        "states": states,
        "base_states": base_states,
        "mechanisms": mech,
    }
    out = dest / "nav.json"
    out.write_text(json.dumps(data, indent=1, ensure_ascii=False), encoding="utf-8")

    print("tiles %d  edges %d  mech %d  states %d" %
          (len(ts), len(es), len(mech), len(states)))
    print("spawn", sp["pos"] if sp else None, "loco", loco)
    for name, m in mech.items():
        print("  mech", m["script"], name, len(m["tiles"]), "tiles")
    iso = [t["i"] for t in ts if not any(es and (e["a"] == t["i"] or e["b"] == t["i"])
                                         for e in es)]
    print("isolated tiles (无任何连通):", iso)
    if sp:
        si = min(range(len(ts)), key=lambda i: sum(
            (ts[i]["center"][k] - sp["pos"][k]) ** 2 for k in range(3)))
        nb = sorted({e["b"] if e["a"] == si else e["a"] for e in es
                     if si in (e["a"], e["b"])})
        print("spawn tile %d %s 邻居=%s" % (si, ts[si]["center"], nb))
        se = data["spawnEntry"] or {}
        if se.get("isolated"):
            print("  出生台孤立：island=%s → landing=%d %s，panGap=%.3f" % (
                se["island"], se["landing"], st0_tiles[se["landing"]]["center"],
                se["panGap"]))
    for st in states:
        cs = components(st["edges"], len(ts))
        print("  state %-5s on=%s edges=%d 分量=%s" % (
            st["name"], st["on"], len(st["edges"]), [len(c) for c in cs]))
        print("            分量成员=%s" % [c for c in cs])
    print("written", out)
    if overlay:
        p = draw_overlay(scene_name, ts, es, dest)
        if p:
            print("written", p)


def components(es, n):
    par = list(range(n))

    def find(x):
        while par[x] != x:
            par[x] = par[par[x]]
            x = par[x]
        return x

    for e in es:
        a, b = find(e["a"]), find(e["b"])
        if a != b:
            par[a] = b
    out = {}
    for i in range(n):
        out.setdefault(find(i), []).append(i)
    return sorted(out.values(), key=len, reverse=True)


def mech_states(dest, scene_name, ts, bounds, brushes):
    """机关驱动下的导航状态：每态一套瓦片位姿 + 一套连通。

    原版 AutoMover.refreshNavOnTrigger / AutoRotator.useNavReconfig 在机关触发时
    重刷导航；这里按「触发链」把状态离散成若干静置态：开局、左开关后、右开关后。
    位移/旋转量全部来自 manifest.mech_groups（= mech.json 的 start/end 减去序列化
    位姿），状态成员来自 mech.json 的动作表，不手填数值。
    """
    man_p = dest / "manifest.json"
    mj_p = dest / "mech.json"
    man = json.loads(man_p.read_text(encoding="utf-8")) if man_p.exists() else {}
    mj = json.loads(mj_p.read_text(encoding="utf-8")) if mj_p.exists() else {}
    MG = man.get("mech_groups") or {}
    if not MG:
        return []

    #  组名 -> 根路径：AutoMover 组的 path 是 .../<AutoMover>/Mover，刷子挂在它的
    #  父 GO 下面；AutoRotator 组本身就是 Rotatable 的路径。
    roots = {}
    for g, v in MG.items():
        r = (v.get("path") or "").rstrip("/")
        if r.endswith("/Mover"):
            r = r[:-len("/Mover")]
        roots[g] = r

    def group_of(path_str):
        best, bl = "", 0
        for g, r in roots.items():
            if r and (path_str == r or path_str.startswith(r + "/")) and len(r) > bl:
                best, bl = g, len(r)
        return best

    def chain_of(g):
        out = []
        while g and g in MG and g not in out:
            out.append(g)
            g = MG[g].get("parent") or ""
        return out

    for t in ts:
        t["grp"] = group_of(t["path"])
        t["chain"] = chain_of(t["grp"])
    for b in bounds.values():
        b["grp"] = group_of(brushes[b["brush"]]["path"]) if b.get("brush") in brushes else ""
        b["chain"] = chain_of(b["grp"])

    def trigger_groups(suffix):
        out = set()
        for tr in mj.get("proximity_triggers", []):
            if not (tr.get("path") or "").endswith(suffix):
                continue
            for e in (mj.get("action_tables") or {}).get(str(tr["fid"]), []):
                for a in e.get("actions", []):
                    g = group_of(a.get("target_path") or "")
                    if g:
                        out.add(g)
        return out

    left = trigger_groups("ProximityTrigger_LEFT")
    right = trigger_groups("ProximityTrigger_RIGHT")

    def rot_about(q, axis, ang, piv):
        a = np.asarray(axis, float)
        a = a / max(np.linalg.norm(a), 1e-9)
        p = np.asarray(piv, float)
        v = np.asarray(q, float) - p
        th = np.radians(float(ang))
        return p + v * np.cos(th) + np.cross(a, v) * np.sin(th) + a * float(a @ v) * (1 - np.cos(th))

    #  第一个带 rot 的组 → 角度分档组（一章通常只有一个主旋转轴）。
    #  该组的 90° 分档规则：
    #    * 玩家能拖的把手（rotatables 里有、autorotators 里没有）角度随时可改，
    #      所有机关态都要分 4 档 —— 花园一章开局就要先把把手转到接得上西南按钮，
    #      只给「右开关后」分档会让开局/左开关后转把手对连通毫无作用；
    #    * 只能被 AutoRotator 驱动的组，未触发时角度恒为 ang0，只生成一档
    #      （避免笛卡尔积爆炸）。
    rot_groups = [g for g, v in MG.items() if v.get("rot")]
    ROT_ANG_GROUP = rot_groups[0] if rot_groups else None
    ROT_ANG_STEPS = [0, 90, 180, 270]
    _aut_paths = {(a.get("path") or "").rstrip("/")
                  for a in (mj.get("autorotators") or [])}
    _rotab_paths = {(r.get("path") or "").rstrip("/")
                    for r in (mj.get("rotatables") or [])}
    _rg_path = ((MG.get(ROT_ANG_GROUP) or {}).get("path") or "").rstrip("/")
    ROT_ANG_FREE = bool(_rg_path) and _rg_path in _rotab_paths \
        and _rg_path not in _aut_paths

    def xform(p, chain, on, rot_ang=None):
        """点：先按链上的旋转（绕 pivot）转，再叠加各组的位移。
        rot_ang 若给了，就覆盖 ROT_ANG_GROUP 那一组的旋转角（用于 90° 分档）。"""
        q = np.asarray(p, float)
        for g in chain:
            r = MG[g].get("rot")
            if r:
                if rot_ang is not None and g == ROT_ANG_GROUP:
                    q = rot_about(q, r["axis"], rot_ang, r["pivot"])
                else:
                    q = rot_about(q, r["axis"],
                                  r["ang1"] if g in on else r["ang0"], r["pivot"])
        for g in chain:
            q = q + np.asarray(MG[g]["dy1"] if g in on else MG[g]["dy0"], float)
        return q

    def xform_dir(d, chain, on, rot_ang=None):
        q = np.asarray(d, float)
        for g in chain:
            r = MG[g].get("rot")
            if r:
                if rot_ang is not None and g == ROT_ANG_GROUP:
                    q = rot_about(q, r["axis"], rot_ang, [0, 0, 0])
                else:
                    q = rot_about(q, r["axis"],
                                  r["ang1"] if g in on else r["ang0"], [0, 0, 0])
        return q

    defs = [("start", frozenset())]
    if left:
        defs.append(("left", frozenset(left)))
    if left | right:
        defs.append(("right", frozenset(left | right)))
    uniq = []
    for nm, on in defs:
        if uniq and uniq[-1][1] == on:
            continue
        uniq.append((nm, on))

    #  展开：含 ROT_ANG_GROUP 的态、或该组是自由把手 → 4 档；否则 → 1 档。
    expanded = []
    for nm, on in uniq:
        if ROT_ANG_GROUP and (ROT_ANG_GROUP in on or ROT_ANG_FREE):
            for ra in ROT_ANG_STEPS:
                expanded.append((f"{nm}_ra{ra}", on, ra))
        else:
            expanded.append((nm, on, None))

    out = []
    for nm, on, ra in expanded:
        st_tiles = []
        for t in ts:
            st_tiles.append({
                "i": t["i"], "flat": t["flat"], "_go": t["_go"],
                "center": [round(float(x), 4) for x in xform(t["center"], t["chain"], on, ra)],
                "u": [round(float(x), 4) for x in xform_dir(t["u"], t["chain"], on, ra)],
                "v": [round(float(x), 4) for x in xform_dir(t["v"], t["chain"], on, ra)],
                "normal": [round(float(x), 4)
                           for x in xform_dir(t["normal"], t["chain"], on, ra)],
            })
        pos = {b["go"]: xform(b["pos"], b["chain"], on, ra) for b in bounds.values()}
        base_nm = nm.split("_ra")[0]
        out.append({"name": nm, "base": base_nm, "on": sorted(on), "rot_ang": ra,
                    "tiles": [{k: v for k, v in x.items() if k != "_go"}
                              for x in st_tiles],
                    "edges": edges(st_tiles, bounds, brushes,
                                   pan_matrix(scene_name), pos)})
    return out



if __name__ == "__main__":
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    main(args[0] if args else "Intro Export", "--overlay" in sys.argv)
