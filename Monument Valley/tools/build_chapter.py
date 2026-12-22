# -*- coding: utf-8 -*-
"""按章生成独立 sb3：几何 + 相机 + 艾达（静态取景版）。

整包结构（全 22 章 231 MB，单工程装不下）：
    封面 + 第一章   build/prelude/prelude.sb3            （已有）
    后续每章        build/prelude/chapters/<slug>/chapter.sb3

本章生成器只做「静态一帧」能验证的部分：把 export_chapter.py 导出的全部材质
网格按原版材质设置装载、按原版相机朝向投影、艾达按 Player 出生变换站位。
机关（转轮/压力开关/平台升降）接在后续步骤，不在这里偷跑。

用法（工程根 = Monument Valley/）：
  .venv\\Scripts\\python.exe tools\\build_chapter.py "Intro Export"
输出：build/prelude/chapters/<slug>/chapter.sb3
"""
import hashlib
import json
import os
import re
import sys
import zipfile

import numpy as np

import mvpaths
import mvgeo

BUILD = mvpaths.BUILD
CH_ROOT = BUILD / "chapters"
IL = mvpaths.IL2CPP_ASSETS
W, H = mvgeo.W, mvgeo.H
CAM_PITCH, CAM_YAW, CAM_Z = mvgeo.CAM_PITCH, mvgeo.CAM_YAW, mvgeo.CAM_Z

def slug(name):
    return re.sub(r"[^0-9A-Za-z_]+", "_", name).strip("_")


# ---------------------------------------------------------------- 材质过滤
_tex_meta = {}


def tex_import(name):
    """原版 TextureImporter 的 filterMode / wrapMode（0=Point/Repeat 1=Bilinear/Clamp）。"""
    if name in _tex_meta:
        return _tex_meta[name]
    p = IL / "Texture2D" / (name + ".png.meta")
    d = {"filter": 0, "wrap": 0}
    if p.exists():
        t = p.read_text(encoding="utf-8", errors="replace")
        m = re.search(r"filterMode: (\d)", t)
        if m:
            d["filter"] = int(m.group(1))
        m = re.search(r"wrapU: (\d)", t)
        if m:
            d["wrap"] = int(m.group(1))
    _tex_meta[name] = d
    return d


# ---------------------------------------------------------------- 原版资产解析
_GUID_IDX = {}


def guid_asset(guid):
    """GUID -> 原版资产路径（Material / AnimationClip / Texture2D，去掉 .meta）。

    压力开关的动画 clip 与张开/按下材质只以 GUID 挂在场景组件上，这里按 GUID
    反查原版资产文件，不在代码里硬编码贴图名或曲线数值。
    """
    if not _GUID_IDX:
        for sub in ("Material", "AnimationClip", "Texture2D"):
            for p in (IL / sub).glob("*.meta"):
                m = re.search(r"^guid: ([0-9a-f]{32})$",
                              p.read_text(encoding="utf-8", errors="replace"), re.M)
                if m:
                    _GUID_IDX[m.group(1)] = p.with_suffix("")
    return _GUID_IDX.get(guid)


def anim_pos_curve(anim_path):
    """Legacy AnimationClip 第一条 PositionCurve 的关键帧：[(t, y, inSlope, outSlope)]。

    压力开关是「沿父级 Y 轴下沉 / 回弹」的纯位移：Down/Up 两个 clip 的
    Rotation / Euler / Scale 曲线都为空，只动 m_LocalPosition.y。
    """
    txt = anim_path.read_text(encoding="utf-8", errors="replace")
    seg = txt.split("m_PositionCurves:", 1)[1].split("m_ScaleCurves:", 1)[0]
    keys = []
    for m in re.finditer(
            r"time: ([-\d.eE+]+)\s+value: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}\s+"
            r"inSlope: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}\s+"
            r"outSlope: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}", seg):
        keys.append((float(m.group(1)), float(m.group(3)),
                     float(m.group(6)), float(m.group(9))))
    return keys


def hermite_frames(keys, fps=60.0):
    """按 60 fps 采样 Hermite 曲线（Unity AnimationCurve 的段内插值公式）。"""
    t_end = keys[-1][0]
    n = int(round(t_end * fps))
    out = []
    for k in range(n + 1):
        t = k / fps
        if t <= keys[0][0]:
            out.append(keys[0][1])
            continue
        if t >= keys[-1][0]:
            out.append(keys[-1][1])
            continue
        for j in range(len(keys) - 1):
            t0, v0, _, m0 = keys[j]
            t1, v1, m1, _ = keys[j + 1]
            if t0 <= t <= t1:
                h = t1 - t0
                u = (t - t0) / h
                u2, u3 = u * u, u * u * u
                out.append((2 * u3 - 3 * u2 + 1) * v0
                           + (u3 - 2 * u2 + u) * h * m0
                           + (-2 * u3 + 3 * u2) * v1
                           + (u3 - u2) * h * m1)
                break
    return out


def anim_scalar_curve(anim_path, section, part_name, ax):
    """Legacy clip 的 Position/Scale 段里 path == part_name 的曲线，取 ax 轴：
    [(t, v, inSlope, outSlope)]。RotatorHandle 的 Close/Open 就是逐子物体的
    Position（端帽沿径向平移）+ Scale（四臂沿径向缩放）。"""
    txt = anim_path.read_text(encoding="utf-8", errors="replace")
    head = "m_%sCurves:" % section
    seg = txt.split(head, 1)[1]
    seg = seg.split("m_ScaleCurves:", 1)[0] if section == "Position" else seg
    keys = []
    for m in re.finditer(r"- curve:(.*?)(?=\n  - curve:|\Z)", seg, re.S):
        blk_txt = m.group(1)
        p = re.search(r"\n    path: (.*)", blk_txt)
        if not p or p.group(1).strip() != part_name:
            continue
        for k in re.finditer(
                r"time: ([-\d.eE+]+)\s+value: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}\s+"
                r"inSlope: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}\s+"
                r"outSlope: \{x: ([^,]+), y: ([^,]+), z: ([^}]+)\}", blk_txt):
            f = [float(k.group(i)) for i in range(1, 10)]
            keys.append((f[0], f[1 + ax], f[4 + ax], f[7 + ax]))
        break
    return keys


# ---------------------------------------------------------------- block 工具
B = {}


def blk(bid, opcode, next=None, parent=None, inputs=None, fields=None,
        top=False, x=0, y=0, shadow=False):
    b = {"opcode": opcode, "next": next, "parent": parent,
         "inputs": inputs or {}, "fields": fields or {},
         "shadow": shadow, "topLevel": top}
    if top:
        b["x"], b["y"] = x, y
    B[bid] = b
    return bid


NUM = lambda v: [1, [4, str(v)]]
STR = lambda v: [1, [10, str(v)]]
ANG = lambda v: [1, [8, str(v)]]


class Seq:
    def __init__(self, parent, slot):
        self.parent, self.slot, self.last = parent, slot, None

    def add(self, bid):
        if self.last is None:
            B[self.parent]["inputs"][self.slot] = [2, bid]
            B[bid]["parent"] = self.parent
        else:
            B[self.last]["next"] = bid
            B[bid]["parent"] = self.last
        self.last = bid
        return bid


LOOP = None


def il(bid, opcode, inputs=None, fields=None):
    blk(bid, opcode, inputs=inputs, fields=fields)
    LOOP.add(bid)
    own(bid)
    return bid


def emit_sound(bid, sound_name, manifest, until_done=False):
    """插一个标准 Scratch 声音积木，音名用 sound_sounds_menu 影子块。

    与第一章 build_prelude.py 完全同构。不要把音名伪装成 [12, ...] 变量：
    那会让 VM 走下标/变量解析路径，多个声音并发时可能互相重启。
    """
    if sound_name not in manifest:
        print(f"  audio: skip {sound_name!r} — not in sounds.json manifest")
        return None
    opcode = "sound_playuntildone" if until_done else "sound_play"
    menu = bid + "_menu"
    blk(bid, opcode, inputs={"SOUND_MENU": [1, menu]})
    blk(menu, "sound_sounds_menu", parent=bid, shadow=True,
        fields={"SOUND_MENU": [sound_name, None]})
    own(bid)
    return bid


def attach_to_nest(nest, bid):
    """把一个已 blk 好的 block（比如 emit_sound 创建的）挂到 Nest 上。
    只设 parent/next/last 指针，不覆盖 block 内容（Nest.add 会调 blk 覆盖）。"""
    if nest.last is None:
        B[nest.owner]["inputs"][nest.slot] = [2, bid]
        B[bid]["parent"] = nest.owner
    else:
        B[nest.last]["next"] = bid
        B[bid]["parent"] = nest.last
    nest.last = bid
    own(bid)
    return bid


# ---------------------------------------------------------------- 表达式 / 嵌套语句
#  il() 只能往 forever 的 SUBSTACK 里平铺；拖拽逻辑要 if / if-else 套话，
#  所以另配一个能往任意 SUBSTACK 追加语句的 Nest，和返回 [2, id] 的表达式构造。
_EXPR = [0]


def rep(opcode, inputs=None, fields=None):
    _EXPR[0] += 1
    bid = "e%d" % _EXPR[0]
    blk(bid, opcode, inputs=inputs, fields=fields)
    return [2, bid]


def own(bid):
    """语句块里的表达式引用补 parent（Scratch 载入时按 inputs 重建，parent 只影响编辑器显示）。"""
    for inp in B[bid]["inputs"].values():
        if isinstance(inp, list) and len(inp) > 1 and isinstance(inp[1], str) \
                and inp[1] in B:
            B[inp[1]]["parent"] = bid
            own(inp[1])


class Nest:
    def __init__(self, owner, slot):
        self.owner, self.slot, self.last = owner, slot, None

    def add(self, bid, opcode, inputs=None, fields=None):
        blk(bid, opcode, inputs=inputs, fields=fields)
        if self.last is None:
            B[self.owner]["inputs"][self.slot] = [2, bid]
            B[bid]["parent"] = self.owner
        else:
            B[self.last]["next"] = bid
            B[bid]["parent"] = self.last
        self.last = bid
        own(bid)
        return bid


V_ = lambda name: [3, [12, name, name], [4, "0"]]
ADD = lambda a, b: rep("operator_add", {"NUM1": a, "NUM2": b})
SUB = lambda a, b: rep("operator_subtract", {"NUM1": a, "NUM2": b})
MUL = lambda a, b: rep("operator_multiply", {"NUM1": a, "NUM2": b})
DIV = lambda a, b: rep("operator_divide", {"NUM1": a, "NUM2": b})
EQ = lambda a, b: rep("operator_equals", {"OPERAND1": a, "OPERAND2": b})
GT = lambda a, b: rep("operator_gt", {"OPERAND1": a, "OPERAND2": b})
LT = lambda a, b: rep("operator_lt", {"OPERAND1": a, "OPERAND2": b})
AND = lambda a, b: rep("operator_and", {"OPERAND1": a, "OPERAND2": b})
NOT = lambda a: rep("operator_not", {"OPERAND": a})
ABS = lambda a: rep("operator_mathop", {"NUM": a}, {"OPERATOR": ["abs", None]})


def ITEM(lst, index):
    """data_itemoflist 表达式（列表下标 1 基，与运行时一致）。"""
    _EXPR[0] += 1
    bid = "e%d" % _EXPR[0]
    blk(bid, "data_itemoflist", inputs={"INDEX": index}, fields={"LIST": [lst, lst]})
    return [2, bid]


#  Sprite 内脚本用独立 builder（舞台 blocks 与角色 blocks 不能同 id）
def build_sprite_script(prefix, ops, top=(60, 60)):
    bl = {}
    first = prev = None
    for i, op in enumerate(ops):
        bid = "%s_%d" % (prefix, i)
        bl[bid] = {"opcode": op["op"], "next": None, "parent": None,
                   "inputs": op.get("inputs", {}), "fields": op.get("fields", {}),
                   "shadow": False, "topLevel": i == 0}
        if i == 0:
            bl[bid]["x"], bl[bid]["y"] = top
        if prev:
            bl[prev]["next"] = bid
            bl[bid]["parent"] = prev
        prev = bid
    return bl


# ---------------------------------------------------------------- 资源
def png_asset(name, data):
    return {"name": name, "bitmapResolution": 2, "dataFormat": "png",
            "assetId": hashlib.md5(data).hexdigest(),
            "md5ext": hashlib.md5(data).hexdigest() + ".png",
            "rotationCenterX": 0, "rotationCenterY": 0}


def main(scene_name):
    dest = CH_ROOT / slug(scene_name)
    man = json.loads((dest / "manifest.json").read_text(encoding="utf-8"))
    spec_path = dest / "chapter.json"
    spec = json.loads(spec_path.read_text(encoding="utf-8")) if spec_path.exists() else {}
    autoframe = man["camera"].get("autoframe") or {}
    cam_scale = spec.get("scale", man["camera"].get("scale", autoframe.get("scale")))
    cam_center = tuple(spec.get("center",
                                autoframe.get("center", man["camera"]["center_glb"])))
    near = spec.get("near", man["camera"].get("near", 1.0))
    far = spec.get("far", man["camera"].get("far", 3.0))
    skip = set(spec.get("skip", []))
    spawn = spec.get("spawn")

    mats = {k: v for k, v in man["materials"].items() if k not in skip}
    #  绘制顺序：背景板 -> 不透明 -> 透明。深度缓冲负责不透明组内的遮挡，
    #  只有 alpha 组需要靠后画（与 Prelude 同一套规则）。
    order = sorted(mats, key=lambda k: (
        0 if mats[k]["backdrop"] else (2 if mats[k]["blend"] != "opaque" else 1), k))

    # ---- 机关初始姿态：把原版开局位姿烘进顶点 ----
    #  manifest.mech_groups[key] = {dy0, dy1, dur, parent, rot?, spin?}：
    #  dy0 = 开局相对导出位姿（GLB 里烘死的存档位姿）的位移，rot.ang0 = 开局角
    #  （原版 startAngle，已换算成相对烘死位姿）。运行时版逐帧改 modelToWorld，
    #  静态版只要这一套，所以直接变换 OBJ 顶点，模型矩阵仍只有 S·T(-CENTER)。
    #  复合顺序与运行时 matMove/matRotate 的调用链一致：先绕 pivot 转、再叠加位移；
    #  子组的位移 = 自己的 + 全部祖先的（Ascender1 ⊂ Ascender2）。
    MG = man.get("mech_groups") or {}

    def mech_chain(g):
        out = [g]
        while True:
            p = (MG.get(out[-1]) or {}).get("parent") or ""
            if not p or p not in MG:
                return out
            out.append(p)

    def mech_offset(g):
        off = np.zeros(3)
        for gq in mech_chain(g):
            off = off + np.asarray(MG[gq]["dy0"], dtype=np.float64)
        return off

    def bake_mech(lines, off, rot):
        axis = np.asarray(rot["axis"], dtype=np.float64) if rot else None
        if rot:
            piv = np.asarray(rot["pivot"], dtype=np.float64)
            axk = int(np.argmax(np.abs(axis)))
            ang = np.radians((-1.0 if axis[axk] < 0 else 1.0) * float(rot["ang0"]))
            ca, sa = np.cos(ang), np.sin(ang)
        out = []
        for ln in lines:
            if not ln.startswith("v "):
                out.append(ln)
                continue
            f = ln.split()
            v = np.array([float(x) for x in f[1:4]], dtype=np.float64)
            if rot:
                d = v - piv
                if axk == 0:          # X
                    d = np.array([d[0], d[1] * ca - d[2] * sa, d[1] * sa + d[2] * ca])
                elif axk == 1:        # Y
                    d = np.array([d[0] * ca + d[2] * sa, d[1],
                                  -d[0] * sa + d[2] * ca])
                else:                 # Z
                    d = np.array([d[0] * ca - d[1] * sa, d[0] * sa + d[1] * ca, d[2]])
                v = piv + d
            v = v + off
            out.append("v %.6f %.6f %.6f %s" % (v[0], v[1], v[2], " ".join(f[4:])))
        return out

    #  机关组分三类：
    #    * 会平移（dy0 -> dy1，Automover1..6 / Ascender1 / Ascender2 / IllusionMover）
    #    * 要转（Rotator，绕 pivot 转，且拖动交互实时改角）
    #  这两类都不能烘进顶点，得逐帧出 modelToWorld；剩下只转不挪、本章也没驱动的
    #  组（ArtifactSpin）照旧烘死。
    MOV = sorted(g for g in MG
                 if float(np.max(np.abs(np.subtract(MG[g]["dy1"], MG[g]["dy0"])))) > 1e-9
                 and not MG[g].get("rot"))
    MOV_IDX = {g: i for i, g in enumerate(MOV)}

    def mov_chain(g):
        return [q for q in mech_chain(g) if q in MOV_IDX]

    def off_terms(g):
        """组 g 这一帧的位移 = Σ 链上各组的 dy0 + dy1-dy0 乘以进度。

        返回 (常量部分, [(组序号, dy1-dy0)])；进度为 0 时正好等于旧版烘死的结果。
        """
        c = np.zeros(3)
        t = []
        for q in mech_chain(g):
            c = c + np.asarray(MG[q]["dy0"], dtype=np.float64)
            d = np.subtract(MG[q]["dy1"], MG[q]["dy0"]).astype(np.float64)
            if q in MOV_IDX and float(np.max(np.abs(d))) > 1e-9:
                t.append((MOV_IDX[q], d))
        return c, t

    XFORM = {}
    LIVE = {}            # 组 -> 该组的材质（逐帧单独出矩阵）
    ROT_SET = {g for g in MG if MG[g].get("rot")}   # 全部旋转组（可能互相嵌套）
    for k in order:
        g = mats[k].get("mech") or ""
        if not g or g not in MG:
            continue
        if g in ROT_SET:
            continue                       # 旋转组逐帧单独出矩阵，见 ROT_GROUPS
        if mov_chain(g):
            LIVE.setdefault(g, []).append(k)
            continue
        XFORM[k] = (mech_offset(g), None)

    ROT_MATS = [k for k in order if (mats[k].get("mech") or "") in ROT_SET]
    LIVE_MATS = {k for v in LIVE.values() for k in v}
    #  天空/洞穴底片（Custom/FlatColour 且无机关）：原版是背景层。当前若当普通
    #  不透明几何、按名字排序会在机关之后绘制从而挡住机关。单独先画且不写深度。
    SKY_KEYS = {k for k in order if mats[k].get("shader") == "Custom/FlatColour"
                and not (mats[k].get("mech") or "")}

    # ---- 机关联动：触发器刷子 -> 动作表 -> 各组的起始时刻 ----
    #  nav.json 给瓦片索引（触发器刷子 = 某块 NavBrushComponent），mech.json 给该
    #  触发器要跑的动作表。时序按 IL2CPP 反汇编出来的语义累加，不按名字猜：
    #    * AutoMover.StartMove（0x38FC8）设完 snapping 直接 return，没有 yield，
    #      所以只累加它的 waitTime；
    #    * AutoMover.Move 是「调 StartMove 再 while(snapping) yield」的迭代器，
    #      waitUntilComplete=1 时还要等该组自己的 snapDuration；
    #    * AutoRotator.Move 等它自己的 duration；
    #    * Reparenter.AssignNewParent 立即返回。
    #  另外 AutoMover 的 FromTo 模式每次起步都取 lerp(start, end, curve(t))，不看
    #  当前在哪（GetTargetPosition 0x39CD8），所以同一组被点两次＝跳回起点再走一遍，
    #  这里保留同一组的多条起始时刻（k = 第一条，k2 = 第二条）。
    #  原版节奏没有可导出的关键帧，按 60 fps 换算是本章唯一的计时近似。
    FPS = 60.0
    nav_p = dest / "nav.json"
    NAV = json.loads(nav_p.read_text(encoding="utf-8")) if nav_p.exists() else {}
    if not spawn:
        spawn = NAV.get("spawn")   # 从 nav.json 回退（Keep 没 chapter.json）
    mj_p = dest / "mech.json"
    MJ = json.loads(mj_p.read_text(encoding="utf-8")) if mj_p.exists() else {}
    MOVP = {m.get("target_path"): m for m in (MJ.get("movers") or [])}
    ARB = {a.get("path"): a for a in (MJ.get("autorotators") or [])}

    def group_of_go_path(p):
        best, bl = "", 0
        for g, v in MG.items():
            r = (v.get("path") or "").rstrip("/")
            if r.endswith("/Mover"):
                r = r[:-len("/Mover")]
            if r and (p == r or p.startswith(r + "/")) and len(r) > bl:
                best, bl = g, len(r)
        return best

    def trigger_tile(path):
        for t in NAV.get("tiles", []):
            if t.get("path") == path:
                return t["i"]
        return None

    IDA_TILE = (NAV.get("spawnEntry") or {}).get("tile")

    def trig_tile(path):
        """触发器 GO 路径 -> 它脚下那块刷子的瓦片索引。"""
        for tr in MJ.get("proximity_triggers", []):
            if (tr.get("path") or "") == path:
                return trigger_tile(tr.get("brush") or "")
        return None

    # ---- 压力开关（PressureSwitch）----
    #  原版结构（Intro Export.unity）：ProximityTrigger 的 triggerAnimation 指向开关
    #  子物体的 Legacy Animation，进刷子播 PressureSwitch_Down、离开播 PressureSwitch_Up；
    #  两条 clip 都在第 0 帧发动画事件，把材质在 <章>_PressureSwitch_Mat 与
    #  <章>_PressureSwitch_OffMat（Unlit/Texture，直出 Off 图）之间切换。
    #  这里把同一份数据接成「踩住 -> 逐帧查表下沉/回弹 + 换 Off 图」：
    #    * 曲线：直接读 .anim 的 m_PositionCurves（Hermite），按 60 fps 采样；
    #    * 位移量相对静止位（Down 第 0 帧）—— Down 0 -> -0.175 -> -0.125，
    #      Up 从 -0.125 -> +0.05 -> 0，与烘死位姿（GLB 里 localPosition.y = -0.5）对齐；
    #    * 材质：按开关 GO 上的 PressureSwitchMatSwap.alternateMat GUID 反查 Off
    #      材质与它的 _MainTex，不在代码里写死贴图名。
    PSW = []
    if MJ.get("switches"):
        import export_chapter as E
        try:
            _docs, _gos, _tfs = E.parse_scene(E.SCENES[scene_name])
        except Exception as ex:
            _docs, _gos, _tfs = {}, {}, {}
            print("warn: 压力开关场景解析失败 -> %s" % ex)

        def _comp(go, key):
            """GO 上带某字段的组件体（YAML 片段）。"""
            for _fid, (_cls, _b) in _docs.items():
                if re.search(r"m_GameObject: \{fileID: %d\}" % go, _b) and key in _b:
                    return _b
            return None

        def _ref(body, key):
            m = re.search(r"%s: \{fileID: \d+, guid: ([0-9a-f]{32})" % key, body or "")
            return m.group(1) if m else None

        def _mat_for_bbox(bb, tris):
            """按节点包围盒 + 三角数反查材质 key（一个材质可能被合成一个 mesh）。"""
            c = [(bb[i] + bb[i + 3]) * 0.5 for i in range(3)]
            for k, m in mats.items():
                b = m.get("bbox")
                if not b or m.get("tris") != tris:
                    continue
                if all(abs((b[i] + b[i + 3]) * 0.5 - c[i]) < 1e-4 for i in range(3)) \
                        and all(abs(b[i] - bb[i]) < 1e-4 for i in range(6)):
                    return k
            return None

        for _sw in MJ.get("switches") or []:
            _path = _sw.get("path") or ""
            _par = _path.rsplit("/", 1)[0]
            _tr = next((t for t in (MJ.get("proximity_triggers") or [])
                        if (t.get("path") or "") == _par), None)
            _nd = next((n for n in man.get("nodes") or []
                        if (n.get("path") or "") == _path), None)
            _tile = trig_tile(_par)
            if not _tr or not _nd or _tile is None:
                print("warn: 压力开关节点的触发器/刷子缺失 -> %s" % _path)
                continue
            _mk = _mat_for_bbox(_nd["bbox"],
                                sum(int(p.get("tris") or 0) for p in _nd["prims"]))
            if not _mk:
                print("warn: 压力开关网格未合并进本章材质 -> %s" % _path)
                continue
            _tb = _comp(_tr["go"], "onTriggerAnimationClip")
            _dn_p = (guid_asset(_ref(_tb, "onTriggerAnimationClip"))
                     if _ref(_tb, "onTriggerAnimationClip") else None)
            _up_p = (guid_asset(_ref(_tb, "onExitAnimationClip"))
                     if _ref(_tb, "onExitAnimationClip") else None)
            if not (_dn_p and _up_p and _dn_p.exists() and _up_p.exists()):
                print("warn: 压力开关 Down/Up 动画缺失 -> %s" % _path)
                continue
            _kd, _ku = anim_pos_curve(_dn_p), anim_pos_curve(_up_p)
            if not _kd or not _ku:
                print("warn: 压力开关动画曲线为空 -> %s" % _path)
                continue
            _rest = _kd[0][1]
            _fr_d = [v - _rest for v in hermite_frames(_kd)]
            _fr_u = [v - _rest for v in hermite_frames(_ku)]
            _sb = _comp(_sw["go"], "alternateMat")
            _omat = guid_asset(_ref(_sb, "alternateMat")) if _ref(_sb, "alternateMat") else None
            _otex = None
            if _omat and _omat.exists():
                _mg = re.search(r"_MainTex:\s*\n\s*m_Texture: \{fileID: \d+, guid: ([0-9a-f]{32})",
                                _omat.read_text(encoding="utf-8", errors="replace"))
                if _mg:
                    _otex = guid_asset(_mg.group(1))
            if not (_otex and _otex.exists()):
                print("warn: 压力开关 Off 贴图缺失 -> %s" % _path)
                continue
            #  原版 ProximityTrigger.Update：离开时 EnterExit 只在 isMultiTrigger=1
            #  才清 _triggered 并播 Up；本章开关都是 0，踩下即永久按下。
            _multi = bool(int(re.search(r"isMultiTrigger: (\d)", _tb).group(1))) \
                if re.search(r"isMultiTrigger: (\d)", _tb) else False
            PSW.append({"path": _path, "tile": _tile, "mat": _mk,
                        "grp": group_of_go_path(_path), "multi": _multi,
                        "off_png": _otex, "down": _fr_d, "up": _fr_u})
            print("pressure switch %-52s tile %-3d mat %-38s 多触发=%d  %d 帧  位移 %s -> %s"
                  % (_path, _tile, _mk, _multi, len(_fr_d),
                     "%.3f" % min(_fr_d), "%.3f" % max(_fr_u)))
    PSW_MATS = {p["mat"] for p in PSW}
    for _k in PSW_MATS:
        #  开关网格改由专用 pass 逐帧出矩阵（可能还挂在会动的机关组里），
        #  不能留在组 pass 或烘死表里，否则会被画两遍 / 位移算两次。
        XFORM.pop(_k, None)
        for _g in list(LIVE):
            if _k in LIVE[_g]:
                LIVE[_g].remove(_k)
                if not LIVE[_g]:
                    del LIVE[_g]

    # ---- 旋转组槽位 ----
    #  本章所有「有可见材质 / 有导航瓦片」的旋转组各占一个槽位（AudioAutoRotator
    #  只有声音、无几何，不占槽）。同组的材质逐帧共用一套矩阵。
    #  把手组 = 可拖拽组件（rotatables 里有、autorotators 里没有）对应组，角度由
    #  鼠标拖动变量 ra 驱动；其余组由 AutoRotator 动作表按触发时间推进。
    _AUT = {a.get("path") for a in (MJ.get("autorotators") or [])}
    _ROTAB = {r.get("path") for r in (MJ.get("rotatables") or [])}

    def _is_handle(g):
        p = (MG[g].get("path") or "").rstrip("/")
        return bool(p) and p in _ROTAB and p not in _AUT

    _slot_mats = {g: [k for k in order if (mats[k].get("mech") or "") == g]
                  for g in ROT_SET}
    _slot_tiles = {g: 0 for g in ROT_SET}
    for _t in (NAV.get("tiles") or []):
        for _q in (_t.get("chain") or []):
            if _q in _slot_tiles:
                _slot_tiles[_q] += 1
    ROT_GROUPS = [g for g in sorted(ROT_SET)
                  if _slot_mats.get(g) or _slot_tiles.get(g)]
    SLOT = {g: i for i, g in enumerate(ROT_GROUPS)}
    HANDLE_G = next((g for g in ROT_GROUPS if _is_handle(g)), None)
    SLOT_AXIS, SLOT_SGN, SLOT_PIV = [], [], []
    SLOT_A0, SLOT_A1, SLOT_DF = [], [], []
    SLOT_MATS, SLOT_CHAIN = [], []
    for g in ROT_GROUPS:
        r = MG[g]["rot"]
        ax = np.asarray(r["axis"], dtype=np.float64)
        ai = int(np.argmax(np.abs(ax)))
        SLOT_AXIS.append(ai)
        SLOT_SGN.append(-1.0 if ax[ai] < 0 else 1.0)
        SLOT_PIV.append(np.asarray(r["pivot"], dtype=np.float64))
        SLOT_A0.append(float(r["ang0"]))
        SLOT_A1.append(float(r["ang1"]))
        SLOT_DF.append(max(1.0, float(r.get("dur") or MG[g].get("dur") or 1.0) * FPS))
        SLOT_MATS.append(_slot_mats.get(g) or [])
        SLOT_CHAIN.append([q for q in mech_chain(g) if q in SLOT])
    print("rot slots: %s" % ", ".join(
        "%d:%s(ax%d%s a0=%g a1=%g)" % (i, g, SLOT_AXIS[i],
                                       "" if SLOT_SGN[i] > 0 else "-",
                                       SLOT_A0[i], SLOT_A1[i])
        for i, g in enumerate(ROT_GROUPS)))

    # ---- 把手的 Open/Close（RotatorHandle.Update） ----
    #  反汇编 RotatorHandle.Update：Draggable.AllowDrag(target) 为真（人不在旋转台上）
    #  -> PlayAnimationInChildren("Open")；为假 -> "Close"。AllowDrag 的锁是
    #  Rotatable.lockWhenCharacterPresent=1，判定用 CharacterNavDetector（角色是
    #  Rotator 的子物体 = 人站在上面）。两条 clip 都只动 Handle 下的子物体：
    #  端帽沿径向平移 0 <-> 1（Close 过冲到 1.0625），四臂沿径向缩放到 0.325（Open
    #  过冲到 1.125）。曲线直接从原版 .anim 读，不写死数值。
    HPARTS = []                      # 逐子物体：{mat, kind, u, ax}
    HOPEN_D = HOPEN_S = HCLOSE_D = HCLOSE_S = []
    HROT_TILES = []
    if HANDLE_G is not None:
        import export_chapter as E
        try:
            if "_docs" not in locals():
                _docs, _gos, _tfs = E.parse_scene(E.SCENES[scene_name])
        except Exception as ex:
            _docs = {}
            print("warn: 把手场景解析失败 -> %s" % ex)
        _piv = np.asarray(MG[HANDLE_G]["rot"]["pivot"], dtype=np.float64)
        _nodeb = {}
        for _nd in (man.get("nodes") or []):
            if "/Rotator/Handle/" in (_nd.get("path") or ""):
                _nodeb[_nd["path"].rsplit("/", 1)[1]] = _nd.get("bbox")
        for _k in order:
            _mn = _k.split("#")[-1]
            if "#" not in _k or not _mn.startswith("RotatorCylinder") or _mn not in _nodeb:
                continue
            _b = _nodeb[_mn]
            _c = np.array([(_b[i] + _b[i + 3]) * 0.5 for i in range(3)]) - _piv
            _c[1] = 0.0
            _u = _c / max(np.linalg.norm(_c), 1e-9)
            _ax = int(np.argmax(np.abs(_u)))
            if _mn.startswith("RotatorCylinderArm"):
                HPARTS.append({"mat": _k, "kind": "arm", "ax": _ax, "sgn": _u[_ax]})
            elif _mn.startswith("RotatorCylinderHandle"):
                HPARTS.append({"mat": _k, "kind": "cap", "ax": _ax, "sgn": _u[_ax]})
        #  从 Handle 子树里 Animation 组件拿两条 clip 的 GUID（组件挂在
        #  RotatorCylinder4Arms 上，不在 Handle 本身），再按 GUID 反查 .anim
        _hpath = (MG[HANDLE_G].get("path") or "").rstrip("/")
        _hanim = None
        for _go, _g in _gos.items():
            _tf = next((t for t, v in _tfs.items() if v.get("go") == _go), None)
            if _tf is None:
                continue
            _pth = E.go_path(_gos, _tfs, _tf) or ""
            if _pth != _hpath and not _pth.startswith(_hpath + "/"):
                continue
            for _cid in _g.get("components") or []:
                _cls, _bd = _docs.get(_cid, (0, ""))
                if _cls != 111:
                    continue
                _gids = re.findall(r"fileID: 7400000, guid: ([0-9a-f]{32})", _bd)
                if _gids:
                    _hanim = [_gids[0], _gids[1] if len(_gids) > 1 else None]
                    break
            if _hanim:
                break
        if _hanim:
            _clip = {}
            for _gd in _hanim[:2]:
                if not _gd:
                    continue
                _ap = guid_asset(_gd)
                if not (_ap and _ap.exists()):
                    continue
                #  m_Animations 的顺序是 Close, Open（按资源名，不是语义顺序）
                _nm = re.search(r"m_Name: (\w+)", _ap.read_text(
                    encoding="utf-8", errors="replace"))
                if _nm:
                    _clip.setdefault(_nm.group(1).lower(), _ap)
            if len(_clip) == 2:
                _arm = next(p["mat"] for p in HPARTS if p["kind"] == "arm")
                #  端帽曲线读 +x 那一根（RotatorCylinderHandle），四臂读 Arm
                HCLOSE_D = hermite_frames(anim_scalar_curve(
                    _clip["close"], "Position", "RotatorCylinderHandle", 0))
                HCLOSE_S = hermite_frames(anim_scalar_curve(
                    _clip["close"], "Scale", "RotatorCylinderArm", 0))
                HOPEN_D = hermite_frames(anim_scalar_curve(
                    _clip["open"], "Position", "RotatorCylinderHandle", 0))
                HOPEN_S = hermite_frames(anim_scalar_curve(
                    _clip["open"], "Scale", "RotatorCylinderArm", 0))
                print("handle parts: %d parts, close/open %d/%d 帧  cap %.3f<->%.3f  arm %.3f<->%.3f"
                      % (len(HPARTS), len(HCLOSE_D), len(HOPEN_D),
                         HCLOSE_D[-1], HOPEN_D[-1], HCLOSE_S[-1], HOPEN_S[-1]))
        if HPARTS and not HCLOSE_D:
            print("warn: 把手曲线缺失，退化为不做 Open/Close")
            HPARTS = []
        if HPARTS:
            HROT_TILES = [t["i"] for t in (NAV.get("tiles") or [])
                          if HANDLE_G in (t.get("chain") or [])]
            _si = SLOT[HANDLE_G]
            _drop = {p["mat"] for p in HPARTS}
            SLOT_MATS[_si] = [k for k in SLOT_MATS[_si] if k not in _drop]

    REV = set()          # 反向移动（AutoMover.ReverseMove）的组：进度按 1 -> 0 算

    def chain_of(path):
        """触发器动作表 -> (各组起始秒列表, 各旋转组起始秒, 重挂秒, 重挂 GO 路径)。

        只有 type 0（TriggerAction.Type.TriggerableAction）会真的去调
        componentType.methodName（反汇编 <RunAction>c__Iterator0：1=Animation、
        2=WaitForSeconds、3=SendSceneEvent、5=PlaySound、6=RealTimeAnimation 各自
        单走一条分支，都不碰 methodName）。序列化数据里 type 5 的行同时留着
        AutoMover.StartMove 的字段，那是编辑器残留，不能当动作算。
        """
        starts, rot_starts, acc = {}, {}, 0.0
        rep_at = None
        rep_path = ""
        for tr in MJ.get("proximity_triggers", []):
            if (tr.get("path") or "") != path:
                continue
            for e in (MJ.get("action_tables") or {}).get(str(tr["fid"]), []):
                for a in e.get("actions", []):
                    wait = float(a.get("waitTime") or 0.0)
                    if int(a.get("type") or 0) != 0:
                        acc += wait
                        continue
                    meth = a.get("method") or ""
                    comp = a.get("component") or ""
                    tp = a.get("target_path") or ""
                    block = int(a.get("waitUntilComplete") or 0) == 1
                    if comp == "AutoRotator" and meth in ("Move", "StartMove",
                                                          "DoTrigger"):
                        #  目标可能指向旋转组本身或它的子节点，按最长前缀归组；
                        #  DoTrigger = 触发该组件自己的旋转动画，同样记一个起步时刻。
                        g = group_of_go_path(tp)
                        if g in SLOT:
                            rot_starts.setdefault(g, []).append(round(acc, 3))
                            if meth == "Move" and block:
                                acc += float((ARB.get(tp) or {}).get("duration") or 0.0)
                    elif comp == "Reparenter" and meth == "AssignNewParent":
                        rep_at, rep_path = round(acc, 3), tp
                    elif meth in ("StartMove", "Move", "ReverseMove"):
                        g = group_of_go_path(tp)
                        if g and g in MG:
                            starts.setdefault(g, []).append(round(acc, 3))
                            if meth == "ReverseMove":
                                REV.add(g)     # 反向：从终点回到起点
                            if meth != "StartMove" and block:
                                acc += float(MG[g].get("dur") or 0.0)
                    acc += wait
        return starts, rot_starts, rep_at, rep_path

    #  两个开关：左边（Automover1..6 阶梯上升，StartMove 立即返回 -> waitTime 错峰）
    #  和右边（IllusionMover 桥 -> 转塔 -> 两级升降 -> 重挂 -> 桥再走一次）。
    #  第一章这两个开关的变量名（evl/evr）被音效和日志直接引用，保持固定；
    #  其余章节按 mech.json 的 proximity_triggers 自动发现，变量名 trgN。
    if scene_name == "Intro Export":
        _CAND = [("evl", "Chunk/RIGHT/ProximityTrigger_LEFT"),
                 ("evr", "Chunk/RIGHT/Automover6/Mover/6/ProximityTrigger_RIGHT")]
    else:
        _CAND = [("trg%d" % _i, _tr.get("path") or "")
                 for _i, _tr in enumerate(MJ.get("proximity_triggers") or [])]
    TRIGGERS = []
    for _tv, _tpath in _CAND:
        _tt = trig_tile(_tpath)
        _tc = chain_of(_tpath)
        if _tt is not None and (_tc[0] or _tc[1] or _tc[2] is not None):
            TRIGGERS.append((_tv, _tt, _tc))
    #  被点两次的组：需要第二条起始时刻 k2
    SEC = {g for _t in TRIGGERS for g, s in _t[2][0].items()
           if len(s) > 1 and g in MOV_IDX}
    for _fv, _tile, _ch in TRIGGERS:
        print("trigger %-4s tile %-3s  %s  rot=%s rep=%s" % (
            _fv, _tile,
            ", ".join("%s@%.1fs%s" % (g, s[0], "" if len(s) < 2 else "+%.1fs" % s[1])
                      for g, s in sorted(_ch[0].items())),
            ", ".join("%s@%.1fs" % (g, s[0]) for g, s in sorted(_ch[1].items())),
            _ch[2]))

    #  压力开关的「踩住」是触发式锁存：原版 ProximityTrigger 的 isMultiTrigger=0，
    #  机关一旦开启（evl/evr 非 0）开关就保持按下，不随艾达离开弹起；第一次踩下
    #  之前仍按重量进/出播 Down/Up。
    for _ps in PSW:
        _ps["ev"] = next((_fv for _fv, _tt, _ in TRIGGERS if _tt == _ps["tile"]), "")
        print("pressure switch %s -> %s" % (_ps["path"], _ps["ev"] or "（无触发器，仅随重量）"))

    def reparent_ride(path):
        """Reparenter.AssignNewParent 的随附位移。

        反汇编 0xAB9BC：SetParent(parent, worldPositionStays=false)（x2 传 0），
        局部坐标原样保留、世界位置瞬移到新父级坐标系；随后父级又走一次
        start -> end。合成后随附组的位移 = rid * (父终点 - 自己终点 - d)
        + rid * m父 * d，d = 父级 dy1 - dy0；rid 在重挂那一帧由 0 变 1。
        """
        r = next((x for x in (MJ.get("reparents") or [])
                  if (x.get("path") or "") == path), None)
        if not r:
            print("warn: mech.json 里找不到 Reparenter %s" % path)
            return {}
        try:
            import export_chapter as E
            _docs, gos, tfs = E.parse_scene(E.SCENES[scene_name])
        except Exception as ex:      # 场景读不到时别挡住整章构建
            print("warn: Reparenter 解析场景失败，随附位移跳过 -> %s" % ex)
            return {}

        def gp(tfid):
            return E.go_path(gos, tfs, tfid) if tfid in tfs else ""

        pg = group_of_go_path(gp(r.get("parentTransform")))
        if pg not in MOV_IDX:
            print("warn: Reparenter 父级不在平移组里，随附位移跳过")
            return {}
        d = np.subtract(MG[pg]["dy1"], MG[pg]["dy0"]).astype(np.float64)
        pm = MOVP.get(MG[pg]["path"]) or {}
        out = {}
        for c in (r.get("childTransforms") or []):
            cg = group_of_go_path(gp(c))
            if cg not in MOV_IDX or cg == pg:
                continue
            cm = MOVP.get(MG[cg]["path"]) or {}
            if not (pm.get("end") and cm.get("end")):
                continue
            off0 = np.subtract(pm["end"]["pos"], cm["end"]["pos"]).astype(np.float64) - d
            out[cg] = (MOV_IDX[pg], d, off0)
        return out

    RIDE = {}
    _rep_path = next((t[2][3] for t in TRIGGERS if t[2][3]), "")
    if _rep_path:
        RIDE = reparent_ride(_rep_path)
        print("reparent %s -> %s" % (_rep_path, ", ".join(sorted(RIDE)) or "无随附组"))

    # ---- 艾达点击行走：导航表 + 瓦片当前位姿 ----
    #  原版是「点击 -> 射线打到 NavBrushComponent -> 刷子图 A*」（CharacterLocomotion）。
    #  这里用同一份 nav.json 做等价的离散实现，不另造数据：
    #    * 每块瓦片的当前世界位置 = 序列化中心（= GLB 烘死位姿）+ 所属机构链的 dy0
    #      + 链上各组的 m 进度位移 + 旋转组绕 pivot 的当期角 ra（与逐帧出 modelToWorld
    #      的公式同源，见 emit_off / bake_mech）；
    #    * 屏幕位置用 VIEW·(p-CENTER)·scale 投影，和 nav_chapter.draw_overlay 的校验
    #      叠加图同一个公式（等距正交，线性可逆推，不拟合任何截图）；
    #    * 连通用 nav.json 里三种机关静置态各自的边（原版触发时 refreshNav 重算），
    #      构建期对每态做 BFS，把「下一跳」写成 nhop 列表，运行时只查表；
    #    * waypoint = 瓦片中心 + 机构当期位移，所以站在动平台上会被平台带着走。
    VT = NAV.get("tiles") or []
    NT = len(VT)
    #  终点瓦片：原版 haltPlayer=true 的 ProximityTrigger 所踩的那块刷子。
    #  Intro 是 Exit/Nav_RotateMe/ProximityTrigger/TopFlatBrush（两块，fid 3509/3795）。
    EXIT_TILES = sorted({t["i"] for t in VT
                         for tr in (MJ.get("proximity_triggers") or [])
                         if tr.get("haltPlayer")
                         and (t.get("path") or "") == (tr.get("brush") or "")})
    STATES = NAV.get("states") or []
    if NT and not STATES:
        STATES = [{"name": "start", "edges": NAV.get("edges") or []}]
    #  base_states: 基态名 → states 数组起始索引（nav_chapter 展开后写入）。
    #  旧的 st_id_by_name 直接用 state["name"] 匹配，新的基态名（如 right）
    #  可能对应多档（right_ra0/right_ra90/...），只取起始档。
    base_states = NAV.get("base_states") or {s.get("name"): i
                                             for i, s in enumerate(STATES)}
    ST_IDX = {s.get("name"): i for i, s in enumerate(STATES)}
    #  推导角度档信息：哪些基态有多档、档位列表。
    _rot_ang_set = set()
    for _st in STATES:
        if _st.get("rot_ang") is not None:
            _rot_ang_set.add(_st["rot_ang"])
    ROT_ANG_STEPS = sorted(_rot_ang_set) if _rot_ang_set else []
    #  基态 → 该基态覆盖的 states 索引范围
    _base_ranges = {}
    for _i, _st in enumerate(STATES):
        _b = _st.get("base", _st.get("name", ""))
        if _b not in _base_ranges:
            _base_ranges[_b] = [_i, _i]
        else:
            _base_ranges[_b][1] = _i
    _HAS_ROT_ANG = bool(ROT_ANG_STEPS)
    _SE = NAV.get("spawnEntry") or {}
    LAND = _SE.get("landing")
    ISO = bool(_SE.get("isolated")) and isinstance(LAND, int)
    #  「首击闪现到 landing」已停用：转轮按角度分档后，出生台在 start_ra90 这一档
    #  本来就连到主可走区，原版第一步就是把转轮转到位再走过去，不需要任何位移近似。
    #  保留这段生成代码只为对照旧版行为，开关恒为 False。
    ISO_TELEPORT = False

    def nav_next(edges_):
        """单态刷子图：每对 (src, tgt) 的最短路径下一跳（0 基；-1 = 不连通）。"""
        adj = {i: [] for i in range(NT)}
        for e in edges_:
            adj[e["a"]].append(e["b"])
            adj[e["b"]].append(e["a"])
        nxt = [-1] * (NT * NT)
        for src in range(NT):
            first = {src: src}
            q = [src]
            for u in q:
                for v in adj[u]:
                    if v not in first:
                        first[v] = v if u == src else first[u]
                        q.append(v)
            for tgt, f in first.items():
                if tgt != src:
                    nxt[src * NT + tgt] = f
        return nxt

    NHOP = []
    for _st in STATES:
        NHOP += nav_next(_st.get("edges") or [])
    if not NHOP and NAV.get("edges"):
        NHOP = nav_next(NAV["edges"])   # 无机构状态（Keep）直接用静态 edges

    MV_LEN = len(MOV) + 2               # m0..m<n-1> + rid + rid*m父
    RID_SLOT, RIDM_SLOT = len(MOV), len(MOV) + 1
    RID_PAR = next(iter(RIDE.values()))[0] if RIDE else -1
    TX, TY, TZ = [], [], []
    #  每块瓦片的旋转链（叶->根的顺序），展开成扁平表：
    #    trotb[瓦片] = 在 trot 里的 1 基起始下标；trotn[瓦片] = 链上旋转组个数；
    #    trot        = 各槽位号（1 基）。
    TROT, TROTB, TROTN = [], [], []
    TDT = [[], [], [], []]              # tg / tdx / tdy / tdz，每瓦片 4 个槽
    for _t in VT:
        _c = np.asarray(_t["center"], float)
        _chain = _t.get("chain") or []
        base = _c.copy()
        terms = []
        for q in _chain:
            if q not in MG:
                continue
            base = base + np.asarray(MG[q]["dy0"], float)
            d = np.subtract(MG[q]["dy1"], MG[q]["dy0"]).astype(np.float64)
            if q in MOV_IDX and float(np.max(np.abs(d))) > 1e-9:
                terms.append((MOV_IDX[q], d))
        if (_t.get("grp") or "") in RIDE:
            _pi, _pd, _po = RIDE[_t["grp"]]
            terms.append((RID_SLOT, np.asarray(_po, float)))
            terms.append((RIDM_SLOT, np.asarray(_pd, float)))
        if len(terms) > 4:
            raise SystemExit("瓦片 %d 的位移项 %d 个，超过 4 个槽" % (_t["i"], len(terms)))
        TX.append(float(base[0]))
        TY.append(float(base[1]))
        TZ.append(float(base[2]))
        _rch = [q for q in _chain if q in SLOT]
        TROTB.append(len(TROT) + 1)
        TROTN.append(len(_rch))
        TROT.extend(SLOT[q] + 1 for q in _rch)
        for k in range(4):
            gi, dv = terms[k] if k < len(terms) else (-1, np.zeros(3))
            TDT[0].append(int(gi))
            TDT[1].append(float(dv[0]))
            TDT[2].append(float(dv[1]))
            TDT[3].append(float(dv[2]))

    #  屏幕投影：sx = AX·p + BX，sy = AY·p + BY（正交，线性）。
    _CC = np.asarray(cam_center, float)
    AX = (W / (2.0 * mvgeo.ASPECT)) * cam_scale * mvgeo.VIEW[0]
    AY = -(H / 2.0) * cam_scale * mvgeo.VIEW[1]
    BX = W / 2.0 - float(AX @ _CC)
    BY = H / 2.0 - float(AY @ _CC)
    #  ---- 分区镜头：按连通分量给每个区域一套 (scale, center) ----
    #  Keep 的 275 块瓦片分成 36 个连通分量（原版靠 Doors / Elevator / 大旋 在流程里
    #  逐步打通）。本阶段先让每个区域都能被正确取景：编译期按「该分量瓦片在相机平面
    #  上的包围盒」反算 scale/center，运行时按 idat 所在分量切换。
    #  只有 chapter.json 显式写 dyncam=true 才启用，第一章走原来的常量路径。
    DYN_CAM = bool(spec.get("dyncam")) and NT > 0
    COMP_TILE, COMP_PARAM = [], []
    if DYN_CAM:
        _adj = {i: [] for i in range(NT)}
        for _e in ((STATES[0].get("edges") if STATES else None)
                   or NAV.get("edges") or []):
            _adj[_e["a"]].append(_e["b"])
            _adj[_e["b"]].append(_e["a"])
        _lab = [-1] * NT
        _ncomp = 0
        for _s in range(NT):
            if _lab[_s] >= 0:
                continue
            _stk = [_s]
            _lab[_s] = _ncomp
            while _stk:
                _u = _stk.pop()
                for _v in _adj[_u]:
                    if _lab[_v] < 0:
                        _lab[_v] = _ncomp
                        _stk.append(_v)
            _ncomp += 1
        COMP_TILE = [c + 1 for c in _lab]          # 1 基，与 Scratch 列表一致
        _V0 = np.asarray(mvgeo.VIEW[0], float)
        _V1 = np.asarray(mvgeo.VIEW[1], float)
        _V2 = np.asarray(mvgeo.VIEW[2], float)
        for _c in range(_ncomp):
            _memb = [i for i in range(NT) if _lab[i] == _c]
            _P = np.asarray([VT[i]["center"] for i in _memb], float)
            _u, _v, _d = _P @ _V0, _P @ _V1, _P @ _V2
            #  单瓦片分量给 1 世界单位兜底，避免 scale 爆炸
            _ur = max(float(_u.max() - _u.min()), 1.0)
            _vr = max(float(_v.max() - _v.min()), 1.0)
            _sc = min(2.0 * mvgeo.ASPECT / _ur, 2.0 / _vr) * 0.88
            _C = (((_u.min() + _u.max()) / 2) * _V0
                  + ((_v.min() + _v.max()) / 2) * _V1
                  + ((_d.min() + _d.max()) / 2) * _V2)
            COMP_PARAM.append([round(float(_sc), 6),
                               round(float(_C[0]), 4), round(float(_C[1]), 4),
                               round(float(_C[2]), 4)])
        _sizes = sorted((COMP_TILE.count(i + 1) for i in range(_ncomp)), reverse=True)
        print("dyncam: %d 个连通分量  尺寸 %s" % (_ncomp, _sizes[:8]))
        #  逐分量相机覆盖表：chapter.json 里
        #    dyncam_overrides[分量号] = [scale,cx,cy,cz]  或
        #    dyncam_overrides[分量号] = [scale,cx,cy,cz,near,far]
        #  分量号与 comp_tl 的 1 基编号一致。只覆盖明确给出的分量，其余沿用自动取景。
        #  用于「nav 瓦片与实际可见 mesh 布局不吻合」的分量，按原版参考手工标定。
        COMP_NEAR = [float(near)] * _ncomp
        COMP_FAR = [float(far)] * _ncomp
        _ov = spec.get("dyncam_overrides") or {}
        for _k, _v in _ov.items():
            _ci = int(_k) - 1
            if 0 <= _ci < len(COMP_PARAM):
                COMP_PARAM[_ci] = [float(_v[0]), float(_v[1]),
                                   float(_v[2]), float(_v[3])]
                if len(_v) >= 6:
                    COMP_NEAR[_ci] = float(_v[4])
                    COMP_FAR[_ci] = float(_v[5])
                print("dyncam override comp %s -> %s near/far %s/%s" % (
                    _k, COMP_PARAM[_ci], COMP_NEAR[_ci], COMP_FAR[_ci]))
            else:
                print("warn: dyncam_overrides 分量号 %s 越界（共 %d）" % (_k, _ncomp))
    #  ---- 静态瓦片的屏幕坐标：构建期预计算 ----
    #  判据（与 emit_world 同源）：旋转链为空 + 4 个位移槽全空 ⇒ 世界坐标恒等于
    #  TX/TY/TZ，投影只跟相机有关。点击选点和走路 waypoint 因此可以直接查表，
    #  不必在那一帧里对每块瓦片跑 emit_world（4 次位移槽 + 旋转链两段 repeat）。
    #  转轮 / 载人平台这类动态瓦片仍走运行时公式，行为不变。
    TSX, TSY, TDYN = [], [], []
    _Kp = W / (2.0 * mvgeo.ASPECT)
    for _i in range(len(TX)):
        _static = (TROTN[_i] == 0
                   and all(TDT[0][_i * 4 + _k] < 0 for _k in range(4)))
        TDYN.append(0 if _static else 1)
        if not _static:
            TSX.append(0.0)
            TSY.append(0.0)
            continue
        _p = np.array([TX[_i], TY[_i], TZ[_i]], dtype=np.float64)
        if DYN_CAM:
            _cp = COMP_PARAM[COMP_TILE[_i] - 1]
            _ax = _Kp * cam_scale * mvgeo.VIEW[0] * _cp[0]
            _ay = -(H / 2.0) * cam_scale * mvgeo.VIEW[1] * _cp[0]
            TSX.append(float(_ax @ (_p - np.asarray(_cp[1:4], float))) + W / 2.0)
            TSY.append(float(_ay @ (_p - np.asarray(_cp[1:4], float))) + H / 2.0)
        else:
            TSX.append(float(AX @ (_p - _CC)) + W / 2.0)
            TSY.append(float(AY @ (_p - _CC)) + H / 2.0)
    WALK = bool(spawn) and NT > 0   # STATES 为空时用瓦片序列化 center 做回退

    #  ---- 位移槽项数 ----
    #  构建时位移项已经排在槽的最前面（terms[:len]），所以运行时只需 repeat tsl[wi]
    #  次，空槽不再逐个 if 判空。
    TSL = [sum(1 for _k in range(4) if TDT[0][_i * 4 + _k] >= 0)
           for _i in range(len(TX))]

    if WALK:
        print("walk: tiles %d states %s nhop %d  PX/单位 %.2f  出生台 %s" % (
            NT, [s.get("name") for s in STATES], len(NHOP),
            0.5 * H * cam_scale, ("孤立 -> %s" % LAND) if ISO else "连通"))
        print("pick: 静态瓦片 %d（查表）/ 动态 %d（实时公式）" % (
            TDYN.count(0), TDYN.count(1)))

    # ---- 旗子动效：原版是 shader 里按时间相位位移顶点（Vert/Flag2），Simple3D 没有
    #  shader 回调，只能离线烘多个相位的 OBJ（tools/bake_flag_frames.py），运行时按
    #  timer 取相。原版摆动柔和，取 1 秒一个周期、24 帧相位。帧文件缺了退回静态旗。
    FLAG_FRAMES = 24
    FLAG_PERIOD = 1.0          # 一个完整摆动周期的秒数
    FLAG_KEYS = [k for k in order if mats[k].get("shader") == "Vert/Flag2"]
    FLAG_KEY = FLAG_KEYS[0] if FLAG_KEYS else None
    if FLAG_KEY and not all((dest / ("flag_f%d.obj" % i)).exists()
                            for i in range(FLAG_FRAMES)):
        print("warn: 缺 flag_f*.obj（先跑 tools/bake_flag_frames.py），旗子保持静态")
        FLAG_KEY = None

    asset_files, stage_costumes = {}, []
    #  背景色/清屏色：取自原版天空材质的 _Colour（导出器已烘进顶点色）。
    sky = next((k for k in order if mats[k]["backdrop"]), None)
    sky_rgb = (0.9725, 0.9137, 0.6235)
    if sky:
        tmp = (dest / mats[sky]["obj"]).read_text(encoding="utf-8").splitlines()
        v = next(ln for ln in tmp if ln.startswith("v "))
        sky_rgb = tuple(float(x) for x in v.split()[4:7])

    from PIL import Image as Im
    import io
    buf = io.BytesIO()
    Im.new("RGB", (W, H), tuple(int(c * 255) for c in sky_rgb)).save(buf, "PNG")
    blank_png = buf.getvalue()
    blank_md5 = hashlib.md5(blank_png).hexdigest()
    asset_files[blank_md5 + ".png"] = blank_png
    stage_costumes.append({"name": "", "bitmapResolution": 1, "dataFormat": "png",
                           "assetId": blank_md5, "md5ext": blank_md5 + ".png",
                           "rotationCenterX": W // 2, "rotationCenterY": H // 2})

    #  Simple3D 的默认贴图是调试棋盘格：没有贴图的材质（Custom/FlatColour 的天空板/
    #  远平面）必须显式挂一张 1x1 白图，颜色完全由顶点色（= 材质 _Colour）给出。
    wbuf = io.BytesIO()
    Im.new("RGB", (1, 1), (255, 255, 255)).save(wbuf, "PNG")
    white_png = wbuf.getvalue()
    white_md5 = hashlib.md5(white_png).hexdigest()
    if white_md5 + ".png" not in asset_files:
        asset_files[white_md5 + ".png"] = white_png
        stage_costumes.append({"name": "flat_white", "bitmapResolution": 1,
                               "dataFormat": "png", "assetId": white_md5,
                               "md5ext": white_md5 + ".png",
                               "rotationCenterX": 0, "rotationCenterY": 0})

    for k in order:
        m = mats[k]
        if not m["texture"]:
            continue
        data = (dest / m["texture"]).read_bytes()
        md5 = hashlib.md5(data).hexdigest()
        asset_files[md5 + ".png"] = data
        stage_costumes.append({"name": k, "bitmapResolution": 2, "dataFormat": "png",
                               "assetId": md5, "md5ext": md5 + ".png",
                               "rotationCenterX": 0, "rotationCenterY": 0})

    #  压力开关按下态贴图（原版 OffMat 是不受光的 Unlit/Texture，贴图直出）
    PSW_OFF_COST = {}
    for _ps in PSW:
        _stem = os.path.splitext(_ps["off_png"].name)[0]
        if _stem in PSW_OFF_COST:
            continue
        _data = _ps["off_png"].read_bytes()
        _md5 = hashlib.md5(_data).hexdigest()
        asset_files[_md5 + ".png"] = _data
        _cname = "psw_off_" + _stem
        stage_costumes.append({"name": _cname, "bitmapResolution": 2,
                               "dataFormat": "png", "assetId": _md5,
                               "md5ext": _md5 + ".png",
                               "rotationCenterX": 0, "rotationCenterY": 0})
        PSW_OFF_COST[_stem] = _cname

    # ---- 艾达 / 投影（与第一章共用同一份图集和网格） ----
    IDA = json.loads((BUILD / "ida_frames.json").read_text(encoding="utf-8"))
    for fn in ("ida.png", "ida.obj", "shadow.png", "shadow.obj"):
        data = (BUILD / fn).read_bytes()
        md5 = hashlib.md5(data).hexdigest()
        ext = os.path.splitext(fn)[1]
        asset_files[md5 + ext] = data
        if ext == ".png":
            stage_costumes.append({"name": os.path.splitext(fn)[0],
                                   "bitmapResolution": 2, "dataFormat": "png",
                                   "assetId": md5, "md5ext": md5 + ".png",
                                   "rotationCenterX": 0, "rotationCenterY": 0})

    # ---- 飘絮：原版 Petals 粒子系统的确定性轨迹（tools/particles_chapter.py） ----
    #  mote.png 是圆形带 alpha 的花瓣贴图，Simple3D 用 additive 混合可以正确保留
    #  边缘渐变、无方块边；alpha 混合曾因 premultiplied alpha 问题出现可见方底。
    MOTE_ENABLED = True
    PART = None
    pj = dest / "particles.json"
    if MOTE_ENABLED and pj.exists():
        PART = json.loads(pj.read_text(encoding="utf-8"))
        data = (dest / "mote.png").read_bytes()
        md5 = hashlib.md5(data).hexdigest()
        asset_files[md5 + ".png"] = data
        stage_costumes.append({"name": "mote", "bitmapResolution": 2,
                               "dataFormat": "png", "assetId": md5,
                               "md5ext": md5 + ".png",
                               "rotationCenterX": 0, "rotationCenterY": 0})

    #  ---- 点地涟漪：与第一章同一套屏幕空间精灵（椭圆环 + 中心亮点）----
    #  原版落点是刷子上的世界空间粒子，正交俯角 35.264° 把地面圆压成竖轴
    #  0.577 的椭圆，贴图直接画成椭圆。此前的 Simple3D mesh + Ripple128 图集
    #  方案有两处硬伤：图集第二行 V 偏移越界、quad 贴在台面高度与地面共面被
    #  深度剔除 —— 玩家看不到。弃用 mesh，改回第一章已验证的 Ripple/RippleDot
    #  广播精灵（参照 build_prelude.py RIPPLE_COSTUME/_ring、_dot）。
    import io as _io
    import math as _math
    from PIL import Image as _Im
    RIPPLE_ENABLED = True
    _SQ = _math.sin(_math.radians(CAM_PITCH))
    _ring = _Im.new("RGBA", (64, 64), (0, 0, 0, 0))
    _rp = _ring.load()
    for _y in range(64):
        for _x in range(64):
            _d = _math.hypot(_x - 31.5, (_y - 31.5) / _SQ)
            _a = max(0.0, min(1.0, (1.0 - abs(_d - 26.0) / 3.2)))
            _rp[_x, _y] = (232, 240, 246, int(235 * _a * _a))
    _rdot = _Im.new("RGBA", (64, 64), (0, 0, 0, 0))
    _dp = _rdot.load()
    for _y in range(64):
        for _x in range(64):
            _d = _math.hypot(_x - 31.5, (_y - 31.5) / _SQ)
            _a = max(0.0, min(1.0, 1.0 - _d / 15.0))
            _dp[_x, _y] = (255, 255, 255, int(235 * _a * _a))

    def _rip_costume(name, img):
        buf = _io.BytesIO()
        img.save(buf, "PNG", optimize=True)
        data = buf.getvalue()
        md5 = hashlib.md5(data).hexdigest()
        asset_files[md5 + ".png"] = data
        return {"name": name, "bitmapResolution": 2, "dataFormat": "png",
                "assetId": md5, "md5ext": md5 + ".png",
                "rotationCenterX": 32, "rotationCenterY": 32}

    RIPPLE_COSTUME = _rip_costume("ripple", _ring)
    RIPPLE_DOT_COSTUME = _rip_costume("ripple_dot", _rdot)

    # ---------------------------------------------------------------- 音效
    #  从 build_audio.py 生成的 sounds.json 读入
    sounds_dir = dest / "sounds"
    sounds_json = dest / "sounds.json"
    stage_sounds = []
    ambience_sound = None
    AUDIO_MANIFEST = {}
    if sounds_json.exists():
        import wave
        sfx = json.loads(sounds_json.read_text())
        AUDIO_MANIFEST = sfx  # 暴露给后续 emit_sound()
        for name, info in sfx.items():
            #  按 md5ext 文件名（build_audio 也可能没重命名）或原始 name.wav 找
            f = sounds_dir / (info["md5ext"].split(".")[0] + ".wav")
            if not f.exists():
                f = sounds_dir / (name + ".wav")
            if not f.exists():
                print(f"  audio skip {name}: not found in {sounds_dir}")
                continue
            data = f.read_bytes()
            asset_files[info["md5ext"]] = data
            #  与第一章一致：用 WAV 的真实采样率/帧数，不硬编码、不按字节数猜。
            with wave.open(str(f), "rb") as wf:
                rate, sample_count = wf.getframerate(), wf.getnframes()
            entry = {
                "name": name,
                "assetId": info["md5ext"].split(".")[0],
                "dataFormat": "wav",
                "rate": rate,
                "sampleCount": sample_count,
                "md5ext": info["md5ext"],
            }
            if name == "amb":
                ambience_sound = entry
            else:
                stage_sounds.append(entry)
        print(f"  audio: {len(stage_sounds)} stage sounds + ambience packed")
    else:
        print("  audio: sounds.json not found, run tools/build_audio.py first")

    # ---------------------------------------------------------------- 脚本
    flag = blk("flag", "event_whenflagclicked", top=True, x=60, y=60)
    prev = flag

    def cmd(bid, opcode, inputs=None, fields=None):
        nonlocal prev
        blk(bid, opcode, parent=prev, inputs=inputs, fields=fields)
        B[prev]["next"] = bid
        prev = bid
        own(bid)
        return bid

    #  变量初值放在 3D 扩展块之前：扩展加载失败时拖拽状态也不会是脏值。
    #  ra = 旋转组开局角（原版 startAngle，等于烘死位姿转 180°）。
    VARS = {"ra": 180, "rt": 180, "snp": 0, "drg": 0, "dra": 0, "dba": 0, "dda": 0,
            "dlt": 0, "dfin": 0, "lock": 0, "mpx": 0, "mpy": 0, "ffi": 0, "page": 0,
            "frm": 0, "qq": 0, "evl": 0, "evr": 0, "ka": 1000000000,
            "kr": 1000000000, "rid": 0,
            #  ended=1：艾达踏上 Exit 刷子（原版 ProximityTrigger.haltPlayer）后锁输入。
            "ended": 0,
            #  竖琴越档音（MoverAudio motionType=3）：lastAngleRot/lastNoteNotch
            #  与第一章同一套；音名走静态分支，不再用变量当声音菜单。
            "lastAngleRot": 180, "lastNoteNotch": 180,
            #  脚步按半步态序号触发，stepVariant/ladderVariant 分别轮询原版
            #  6/19 个采样。
            "stepIdx": 0, "lastStepIdx": -1,
            "stepVariant": 0, "ladderVariant": 0,
            #  dyncam 下初始 idat 取 landing（主可走区）：否则第一帧相机会框住出生台
            #  所在的小分量，玩家看到的取景和第一次点击的坐标都错位。
            "idat": (LAND if (DYN_CAM and ISO) else
                     (IDA_TILE if IDA_TILE is not None else 0)),
            "pressX": 0, "pressY": 0,
            #  把手 Open/Close：hpp=上一帧「人站在旋转台上」、hst=1 开/0 收、
            #  hpf=clips 帧号、hod=端帽径向位移、has=四臂径向缩放。
            #  hpf 初值取 Open 末帧：开局没人在台上，把手处于展开末态。
            "hpp": 0, "hst": 1, "hpv": 0,
            "hpf": (len(HOPEN_D) - 1 if HOPEN_D else 0),
            "hod": (HOPEN_D[-1] if HOPEN_D else 0.0),
            "has": (HOPEN_S[-1] if HOPEN_S else 1.0)}
    if HANDLE_G is not None:
        #  把手组开局角 = 原版 startAngle（相对烘死位姿），初值与 manifest 一致。
        VARS["ra"] = float(SLOT_A0[SLOT[HANDLE_G]])
        VARS["rt"] = float(SLOT_A0[SLOT[HANDLE_G]])
        for _k in ("lastAngleRot", "lastNoteNotch"):
            VARS[_k] = VARS["ra"]
    #  环境音不在舞台脚本里播放：末尾挂独立 Ambience 角色，与第一章一致。
    #  艾达行走：ix/iy/iz 是她的世界坐标（出 modelToWorld 用），idat 是脚下瓦片。
    #  wland=0 表示还没从出生台落到主可走区（nav.json spawnEntry 标注的唯一近似）。
    if WALK:
        _sp = np.asarray(spawn["pos"], dtype=np.float64)
        _wl0 = 1        # 出生台也直接进入「站稳」：坐标跟随 idat 所在瓦片，不再等首击
        #  分区镜头 + 孤立出生台：出生台不在 landing 所在分量的取景内（投影落到
        #  舞台外），原版靠 Checkpoint0 的相机过场遮住这段位移。这里直接让艾达
        #  开局就站在 landing 瓦片上（wland=1），避免第一次点击把她瞬移到别处。
        #  注意：仅 dyncam 章节这样做；普通章节仍保留出生台开局 + 首击落到 landing
        #  （landing 是主可走区入口，出生台本身不在该取景内）。
        if DYN_CAM and ISO and isinstance(LAND, int) and 0 <= LAND < NT:
            _c = VT[LAND].get("center")
            if _c:
                _sp = np.asarray(_c, dtype=np.float64)
                _wl0 = 1
        VARS.update({
            "ix": round(float(_sp[0]), 6), "iy": round(float(_sp[1]), 6),
            "iz": round(float(_sp[2]), 6),
            "wvw": int(spawn.get("view", 0)), "wrun": 0, "wn": 1, "bt": 0,
            "wpv": 0, "ipv": 0, "wuv": IDA["idleStart"] + int(spawn.get("idleFrame", 0))
            + int(spawn.get("view", 0)) * IDA["idleFrames"], "wland": _wl0,
            "nst": 0, "wi": 1, "wj": 0, "wg": 0, "wl": 0, "wbd": 0, "wo": 1,
            "wtl": 0, "wdx": 0, "wdy": 0, "wdz": 0, "wnx": 0, "wny": 0, "wnz": 0,
            "wwx": 0, "wwy": 0, "wwz": 0, "wsx": 0, "wsy": 0, "wdl": 0,
            "wdx": 0, "wdy": 0, "wdz": 0, "wln": 1, "wstep": 0, "wda": 0,
            "wrem": 0, "wmove": 0,
            "wdt": 0, "wtm": 0, "rc": 1, "rs": 0, "mclk": 0,
            "wnx": 0, "wny": 0, "wnz": 0, "wrc": 0, "wrs": 0, "wax": 0,
            "wqx": 0, "wqy": 0, "wqz": 0, "wsl": 0, "wlv": 0, "wtb": 0, "wtn": 0,
            "wseg": 0, "_ra_bucket": 0, "wnd": 0})
    if DYN_CAM:
        #  分区镜头运行时量：cv_* = 当前分量相机；ax*/ay* = 本帧投影系数
        #  （sx = ax0*X+ax1*Y+ax2*Z+ax3，sy 同理）。
        VARS.update({"cv_sc": 0, "cv_cx": 0, "cv_cy": 0, "cv_cz": 0, "cvc": -1,
                     "ax0": 0, "ax1": 0, "ax2": 0, "ax3": 0,
                     "ay0": 0, "ay1": 0, "ay2": 0, "ay3": 0})
    for _fv, _tt, _tc in TRIGGERS:
        VARS.setdefault(_fv, 0)            # 触发器「已触发帧」；0 = 还没触发
    for _i, _ps in enumerate(PSW):
        #  pswp=1 表示艾达踩在开关刷子上（原版 ProximityTrigger 的 in/out）
        #  pswf = 曲线帧号（末帧 = 静止），pswy = 当帧沿父级 Y 的位移
        VARS["pswp%d" % _i] = 0
        VARS["pswf%d" % _i] = len(_ps["down"]) - 1
        VARS["pswy%d" % _i] = 0
    for _i in range(len(MOV)):
        VARS["k%d" % _i] = 1000000000      # 该组的起始帧；未下发时取永不成立的值
        VARS["m%d" % _i] = 0               # 该组的进度 0..1
        VARS["r%d" % _i] = 1 if MOV[_i] in REV else 0   # 1 = 反向（进度 1 -> 0）
    for _g in SEC:
        VARS["k2%d" % MOV_IDX[_g]] = 1000000000   # 第二次起步的帧（跳回起点再走一遍）
    for _i in range(len(ROT_GROUPS)):
        VARS["ta%d" % _i] = 1000000000    # 旋转槽起始帧；未触发 = 永不成立
    for _vn, _vv in VARS.items():
        cmd("ini_" + _vn, "data_setvariableto", inputs={"VALUE": NUM(_vv)},
            fields={"VARIABLE": [_vn, _vn]})

    cmd("aa", "xeltallivSimple3D_resetEverythingWithAntialias",
        inputs={"ANTIALIAS": [1, [10, "true"]]})
    cmd("cs", "xeltallivSimple3D_setCanvasSize",
        inputs={"X": NUM(2 * W), "Y": NUM(2 * H)}, fields={"SIZE": ["resolution", None]})
    cmd("cc", "xeltallivSimple3D_clearColor",
        inputs={"RED": NUM("%.6f" % sky_rgb[0]), "GREEN": NUM("%.6f" % sky_rgb[1]),
                "BLUE": NUM("%.6f" % sky_rgb[2]), "ALPHA": NUM("1")})

    for k in order:
        m = mats[k]
        obj = m["obj"]
        cmd("cm_" + k, "xeltallivSimple3D_createMesh", inputs={"NAME": STR(k)})
        cmd("im_" + k, "xeltallivSimple3D_setMeshFromFile", inputs={"NAME": STR(k)},
            fields={"FILETYPE": ["obj mtl", None], "SRCLIST": [obj, None]})

    #  贴图必须在 createMesh 之后挂，顺序与原版材质一一对应
    for k in order:
        m = mats[k]
        if not m["texture"]:
            #  无贴图材质：挂 1x1 白图，颜色只走顶点色
            blk("tf_" + k, "xeltallivSimple3D_textureFromCostume")
            blk("co_" + k, "looks_costume", fields={"COSTUME": ["flat_white", None]},
                shadow=True)
            B["tf_" + k]["inputs"]["NAME"] = [1, "co_" + k]
            B["co_" + k]["parent"] = "tf_" + k
            blk("tx_" + k, "xeltallivSimple3D_setMeshTexture",
                inputs={"NAME": STR(k), "TEXTURE": [2, "tf_" + k]},
                fields={"WRAP": ["clamp to edge", None], "FILTER": ["pixelated", None]})
            B["tf_" + k]["parent"] = "tx_" + k
            B[prev]["next"] = "tx_" + k
            B["tx_" + k]["parent"] = prev
            prev = "tx_" + k
            continue
        meta = tex_import(m.get("texture_src") or "")
        blk("tf_" + k, "xeltallivSimple3D_textureFromCostume")
        blk("co_" + k, "looks_costume", fields={"COSTUME": [k, None]}, shadow=True)
        B["tf_" + k]["inputs"]["NAME"] = [1, "co_" + k]
        B["co_" + k]["parent"] = "tf_" + k
        blk("tx_" + k, "xeltallivSimple3D_setMeshTexture",
            inputs={"NAME": STR(k), "TEXTURE": [2, "tf_" + k]},
            fields={"WRAP": ["repeat" if meta["wrap"] == 0 else "clamp to edge", None],
                    "FILTER": ["pixelated" if meta["filter"] == 0 else "blurred", None]})
        B["tf_" + k]["parent"] = "tx_" + k
        B[prev]["next"] = "tx_" + k
        B["tx_" + k]["parent"] = prev
        prev = "tx_" + k

    for k in order:
        cmd("cu_" + k, "xeltallivSimple3D_setMeshCulling", inputs={"NAME": STR(k)},
            fields={"CULLING": ["back faces" if mats[k]["cull"] == "back" else "nothing",
                                None]})
        if mats[k]["blend"] != "opaque":
            cmd("bd_" + k, "xeltallivSimple3D_setMeshBlending", inputs={"NAME": STR(k)},
                fields={"BLENDING": [mats[k]["blend"], None]})

    # ---- 艾达：网格 + 图集 + 静态帧 ----
    cmd("cm_ida", "xeltallivSimple3D_createMesh", inputs={"NAME": STR("ida")})
    cmd("im_ida", "xeltallivSimple3D_setMeshFromFile", inputs={"NAME": STR("ida")},
        fields={"FILETYPE": ["obj mtl", None], "SRCLIST": ["ida.obj", None]})
    blk("itf", "xeltallivSimple3D_textureFromCostume")
    blk("ico", "looks_costume", fields={"COSTUME": ["ida", None]}, shadow=True)
    B["itf"]["inputs"]["NAME"] = [1, "ico"]
    B["ico"]["parent"] = "itf"
    blk("itx", "xeltallivSimple3D_setMeshTexture",
        inputs={"NAME": STR("ida"), "TEXTURE": [2, "itf"]},
        fields={"WRAP": ["clamp to edge", None], "FILTER": ["blurred", None]})
    B["itf"]["parent"] = "itx"
    B[prev]["next"] = "itx"
    B["itx"]["parent"] = prev
    prev = "itx"
    cmd("cu_ida", "xeltallivSimple3D_setMeshCulling", inputs={"NAME": STR("ida")},
        fields={"CULLING": ["nothing", None]})
    cmd("cm_sh", "xeltallivSimple3D_createMesh", inputs={"NAME": STR("shadow")})
    cmd("im_sh", "xeltallivSimple3D_setMeshFromFile", inputs={"NAME": STR("shadow")},
        fields={"FILETYPE": ["obj mtl", None], "SRCLIST": ["shadow.obj", None]})
    blk("stf", "xeltallivSimple3D_textureFromCostume")
    blk("sco", "looks_costume", fields={"COSTUME": ["shadow", None]}, shadow=True)
    B["stf"]["inputs"]["NAME"] = [1, "sco"]
    B["sco"]["parent"] = "stf"
    blk("stx", "xeltallivSimple3D_setMeshTexture",
        inputs={"NAME": STR("shadow"), "TEXTURE": [2, "stf"]},
        fields={"WRAP": ["clamp to edge", None], "FILTER": ["blurred", None]})
    B["stf"]["parent"] = "stx"
    B[prev]["next"] = "stx"
    B["stx"]["parent"] = prev
    prev = "stx"
    cmd("bd_sh", "xeltallivSimple3D_setMeshBlending", inputs={"NAME": STR("shadow")},
        fields={"BLENDING": ["alpha", None]})

    if PART:
        cmd("cm_mo", "xeltallivSimple3D_createMesh", inputs={"NAME": STR("mote")})
        cmd("im_mo", "xeltallivSimple3D_setMeshFromFile", inputs={"NAME": STR("mote")},
            fields={"FILETYPE": ["obj mtl", None], "SRCLIST": ["mote.obj", None]})
        blk("mtf", "xeltallivSimple3D_textureFromCostume")
        blk("mco", "looks_costume", fields={"COSTUME": ["mote", None]}, shadow=True)
        B["mtf"]["inputs"]["NAME"] = [1, "mco"]
        B["mco"]["parent"] = "mtf"
        blk("mtx", "xeltallivSimple3D_setMeshTexture",
            inputs={"NAME": STR("mote"), "TEXTURE": [2, "mtf"]},
            fields={"WRAP": ["clamp to edge", None], "FILTER": ["pixelated", None]})
        B["mtf"]["parent"] = "mtx"
        B[prev]["next"] = "mtx"
        B["mtx"]["parent"] = prev
        prev = "mtx"
        cmd("cu_mo", "xeltallivSimple3D_setMeshCulling", inputs={"NAME": STR("mote")},
            fields={"CULLING": ["nothing", None]})
        cmd("bd_mo", "xeltallivSimple3D_setMeshBlending", inputs={"NAME": STR("mote")},
            fields={"BLENDING": ["additive", None]})

    #  ---- 旗子 6 个相位帧：网格/贴图/剔除/混合都跟旗子材质一致 ----
    if FLAG_KEY:
        _fm = mats[FLAG_KEY]
        _fmeta = tex_import(_fm.get("texture_src") or "")
        for fi in range(FLAG_FRAMES):
            nm = "flag_f%d" % fi
            cmd("cm_" + nm, "xeltallivSimple3D_createMesh", inputs={"NAME": STR(nm)})
            cmd("im_" + nm, "xeltallivSimple3D_setMeshFromFile",
                inputs={"NAME": STR(nm)},
                fields={"FILETYPE": ["obj mtl", None], "SRCLIST": [nm + ".obj", None]})
            blk("tf_" + nm, "xeltallivSimple3D_textureFromCostume")
            blk("co_" + nm, "looks_costume",
                fields={"COSTUME": [FLAG_KEY, None]}, shadow=True)
            B["tf_" + nm]["inputs"]["NAME"] = [1, "co_" + nm]
            B["co_" + nm]["parent"] = "tf_" + nm
            blk("tx_" + nm, "xeltallivSimple3D_setMeshTexture",
                inputs={"NAME": STR(nm), "TEXTURE": [2, "tf_" + nm]},
                fields={"WRAP": ["repeat" if _fmeta["wrap"] == 0 else "clamp to edge",
                                 None],
                        "FILTER": ["pixelated" if _fmeta["filter"] == 0 else "blurred",
                                   None]})
            B["tf_" + nm]["parent"] = "tx_" + nm
            B[prev]["next"] = "tx_" + nm
            B["tx_" + nm]["parent"] = prev
            prev = "tx_" + nm
            cmd("cu_" + nm, "xeltallivSimple3D_setMeshCulling",
                inputs={"NAME": STR(nm)},
                fields={"CULLING": ["back faces" if _fm["cull"] == "back" else "nothing",
                                    None]})
            cmd("bd_" + nm, "xeltallivSimple3D_setMeshBlending",
                inputs={"NAME": STR(nm)}, fields={"BLENDING": [_fm["blend"], None]})

    #  ---- 压力开关按下态网格：同几何，顶点色改白 ----
    #  原版 OffMat 是 Unlit/Texture，颜色只来自贴图；On 网格的顶点色是烘进去的
    #  光照，乘到 Off 图上会偏暗（本例顶点色 0.976/1.000/0.983），所以复制一份
    #  几何把顶点色置白，贴图直出。
    for _i, _ps in enumerate(PSW):
        _nm = "psw%d_off" % _i
        cmd("cm_" + _nm, "xeltallivSimple3D_createMesh", inputs={"NAME": STR(_nm)})
        cmd("im_" + _nm, "xeltallivSimple3D_setMeshFromFile",
            inputs={"NAME": STR(_nm)},
            fields={"FILETYPE": ["obj mtl", None], "SRCLIST": [_nm + ".obj", None]})
        _cname = PSW_OFF_COST[os.path.splitext(_ps["off_png"].name)[0]]
        blk("tf_" + _nm, "xeltallivSimple3D_textureFromCostume")
        blk("co_" + _nm, "looks_costume", fields={"COSTUME": [_cname, None]}, shadow=True)
        B["tf_" + _nm]["inputs"]["NAME"] = [1, "co_" + _nm]
        B["co_" + _nm]["parent"] = "tf_" + _nm
        _meta = tex_import(os.path.splitext(_ps["off_png"].name)[0])
        blk("tx_" + _nm, "xeltallivSimple3D_setMeshTexture",
            inputs={"NAME": STR(_nm), "TEXTURE": [2, "tf_" + _nm]},
            fields={"WRAP": ["repeat" if _meta["wrap"] == 0 else "clamp to edge", None],
                    "FILTER": ["pixelated" if _meta["filter"] == 0 else "blurred", None]})
        B["tf_" + _nm]["parent"] = "tx_" + _nm
        B[prev]["next"] = "tx_" + _nm
        B["tx_" + _nm]["parent"] = prev
        prev = "tx_" + _nm
        cmd("cu_" + _nm, "xeltallivSimple3D_setMeshCulling", inputs={"NAME": STR(_nm)},
            fields={"CULLING": ["back faces" if mats[_ps["mat"]]["cull"] == "back"
                                else "nothing", None]})

    # ---- 等所有贴图上传完成 ----
    meshes = [k for k in order] + ["ida", "shadow"]
    if PART:
        meshes.append("mote")
    if FLAG_KEY:
        meshes += ["flag_f%d" % i for i in range(FLAG_FRAMES)]
    if PSW:
        meshes += ["psw%d_off" % i for i in range(len(PSW))]
    acc = "mi0"
    for i in range(1, len(meshes)):
        blk("or%d" % i, "operator_or", inputs={"OPERAND1": [2, acc], "OPERAND2": [2, "mi%d" % i]})
        acc = "or%d" % i
    blk("all", "operator_not", inputs={"OPERAND": [2, acc]})
    blk("wu", "control_wait_until", parent=prev, inputs={"CONDITION": [2, "all"]})
    B[prev]["next"] = "wu"
    B["all"]["parent"] = "wu"
    parent = "all"
    for i in range(len(meshes) - 1, 0, -1):
        B["or%d" % i]["parent"] = parent
        parent = "or%d" % i
    for i, k in enumerate(meshes):
        blk("mi%d" % i, "xeltallivSimple3D_meshInfo", inputs={"NAME": STR(k)},
            fields={"PROP": ["texture is loading", None]})
        B["mi%d" % i]["parent"] = "or%d" % i if i else "or1"

    # ---- 投影与视矩阵（旋转与第一章完全相同，只有 SCALE/CENTER 是本章的） ----
    cmd("s_proj", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["viewToProjected", None]})
    #  隔离测试证实：旧的 near/far 会裁掉位于发射器深度的粒子；放宽只改变裁剪范围，
    #  不改变投影位置。无粒子时保留章节原值。
    cmd("p_proj", "xeltallivSimple3D_matStartWithOrthographic",
        inputs={"NEAR": NUM(0.1 if PART else near), "FAR": NUM(100 if PART else far)})
    cmd("s_view", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["worldToView", None]})
    cmd("p_id", "xeltallivSimple3D_matStartWithIdentity")
    cmd("p_mv", "xeltallivSimple3D_matMove", inputs={"X": NUM(0), "Y": NUM(0), "Z": NUM(CAM_Z)})
    cmd("p_rx", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_PITCH)},
        fields={"AXIS": ["X", None]})
    cmd("p_ry", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_YAW)},
        fields={"AXIS": ["Y", None]})

    #  静态帧：EA 待机第 0 帧
    slot = IDA["idleStart"] + (spawn or {}).get("idleFrame", 0) + \
        (spawn or {}).get("view", 0) * IDA["idleFrames"]
    u = (slot % IDA["cols"]) * IDA["stepU"]
    v = (slot // IDA["cols"]) * IDA["stepV"]
    cmd("iuv", "xeltallivSimple3D_setMeshTexCoordOffsetUV",
        inputs={"NAME": STR("ida"), "U": NUM("%.9f" % u), "V": NUM("%.9f" % v)})

    # ---- 每帧 ----
    blk("forever", "control_forever", parent=prev, inputs={"SUBSTACK": [2, None]})
    B[prev]["next"] = "forever"
    global LOOP
    LOOP = Seq("forever", "SUBSTACK")

    #  清屏放在这一帧最后（紧挨绘制之前）：TurboWarp 编译器在循环边界会按帧预算
    #  让出，若先清屏再跑行走扫描，让出时画面就是「只有背景色」的空帧。放到绘制前，
    #  让出只会把上一帧留在屏幕上。
    #  （clear 块在本函数末尾的绘制前发出，见 "il('clr'...)"）

    il("vs", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["worldToView", None]})
    il("vi", "xeltallivSimple3D_matStartWithIdentity")
    il("vm", "xeltallivSimple3D_matMove", inputs={"X": NUM(0), "Y": NUM(0), "Z": NUM(CAM_Z)})
    il("vx", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_PITCH)},
       fields={"AXIS": ["X", None]})
    il("vy", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_YAW)},
       fields={"AXIS": ["Y", None]})

    # ---- 机关：帧序、触发下发、各组进度 ----
    #  触发：艾达所在瓦片（idat）落到触发器刷子上，就把动作表里各组的起始帧一次写死。
    #  进度：m = clamp((frm - k) / (dur*60), 0, 1)，k 未下发时是 1e9 -> 恒为 0。
    #  同一组被点第二次时 k2 生效、k 直接改写成 k2（原版是跳回起点重新走）。
    il("frm_i", "data_changevariableby", inputs={"VALUE": NUM(1)},
       fields={"VARIABLE": ["frm", "frm"]})

    #  若有多档角度态（nav.json base_states 里基态展多档了），每帧根据 ra
    #  把 nst 挪到当前正确的角度档。触发器只写基态起始档（ra0），这里在 ra
    #  变化中持续把 nst 修正到 <基态>_ra0/90/180/270。rad 取模 4：ra 归一化在
    #  0..360 之间，round(359.9/90)=4 会溢出到下一基态，必须先对 360 取模再取档。
    if _HAS_ROT_ANG:
        #  遍历每个有多档的基态，若当前 nst 落在其范围内就修正
        _multi_base = [(nm, rg) for nm, rg in _base_ranges.items()
                       if rg[0] != rg[1]]
        for _nm, _rg in _multi_base:
            _st, _ed = _rg
            #  整数 nst：nst >= _st ≡ GT(nst, _st - 1)；nst <= _ed ≡ LT(nst, _ed + 1)
            il("nst_ra_if_" + _nm, "control_if", inputs={"CONDITION": AND(
                GT(V_("nst"), NUM(_st - 1)), LT(V_("nst"), NUM(_ed + 1)))})
            _NRI = Nest("nst_ra_if_" + _nm, "SUBSTACK")
            _NRI.add("nst_ra_bucket_" + _nm, "data_setvariableto",
                     inputs={"VALUE": rep("operator_mod", {
                         "NUM1": rep("operator_round", {
                             "NUM": DIV(rep("operator_mod", {
                                 "NUM1": V_("ra"), "NUM2": NUM(360)}), NUM(90))}),
                         "NUM2": NUM(4)})},
                     fields={"VARIABLE": ["_ra_bucket", "_ra_bucket"]})
            _NRI.add("nst_ra_set_" + _nm, "data_setvariableto",
                     inputs={"VALUE": ADD(NUM(_st), V_("_ra_bucket"))},
                     fields={"VARIABLE": ["nst", "nst"]})
    for _tn, (_fv, _tile, _chain) in enumerate(TRIGGERS):
        _starts, _rotd, _rep_at, _ = _chain
        _p = "trg%d" % _tn
        il(_p + "_if", "control_if", inputs={"CONDITION": AND(
            EQ(V_(_fv), NUM(0)), EQ(V_("idat"), NUM(_tile)))})
        TNE = Nest(_p + "_if", "SUBSTACK")
        TNE.add(_p + "_ev", "data_setvariableto", inputs={"VALUE": V_("frm")},
                fields={"VARIABLE": [_fv, _fv]})
        #  触发 sting 音效：evl 用 sting1，evr 用 sting2（Intro 原版设计）
        _sfx = "sting1" if _fv == "evl" else "sting2"
        if _fv in ("evl", "evr") and AUDIO_MANIFEST:
            #  开关本体那声 Press 由开关自己的 Down 第 0 帧发（见下面 PSW 段）；
            #  这里只剩 StartMove 的 sting（原版两者同刻）。
            if not any(p.get("ev") == _fv for p in PSW):
                _psw_bid = emit_sound(_p + "_psw", "pressed", AUDIO_MANIFEST)
                if _psw_bid: attach_to_nest(TNE, _psw_bid)
            _sfx_bid = emit_sound(_p + "_sfx", _sfx, AUDIO_MANIFEST)
            if _sfx_bid: attach_to_nest(TNE, _sfx_bid)  # 只挂指针，不覆盖 block
        #  导航态：原版机构触发后 refreshNavOnTrigger 重算刷子连通，这里切到
        #  nav.json 里对应的基态起始档（left = 左链跑完，right = 右链跑完；
        #  right 后面 Rotator 旋转角度还要在每帧里补档偏移）。
        _sname = {"evl": "left", "evr": "right"}.get(_fv, "")
        if WALK and _sname in base_states:
            TNE.add(_p + "_nst", "data_setvariableto",
                    inputs={"VALUE": NUM(base_states[_sname])},
                    fields={"VARIABLE": ["nst", "nst"]})
        for _g, _secs in sorted(_starts.items()):
            if _g not in MOV_IDX:
                continue
            for _j, _sec in enumerate(_secs[:2]):
                _k = ("k%d" if _j == 0 else "k2%d") % MOV_IDX[_g]
                TNE.add("%s_%d_%d" % (_p, MOV_IDX[_g], _j), "data_setvariableto",
                        inputs={"VALUE": ADD(V_("frm"),
                                             NUM(str(int(round(_sec * FPS)))))},
                        fields={"VARIABLE": [_k, _k]})
        if _rotd:
            #  旋转槽起步：每槽写一个绝对起始帧（可错峰，见动作表 waitTime 累加）。
            for _g, _secs in sorted(_rotd.items()):
                _si = SLOT[_g]
                TNE.add("%s_r%d" % (_p, _si), "data_setvariableto",
                        inputs={"VALUE": ADD(V_("frm"),
                                             NUM(str(int(round(_secs[0] * FPS)))))},
                        fields={"VARIABLE": ["ta%d" % _si, "ta%d" % _si]})
        if _rep_at is not None:
            TNE.add(_p + "_rep", "data_setvariableto",
                    inputs={"VALUE": ADD(V_("frm"),
                                         NUM(str(int(round(_rep_at * FPS)))))},
                    fields={"VARIABLE": ["kr", "kr"]})
    for _i, _g in enumerate(MOV):
        _d = max(float(MG[_g]["dur"]), 0.001) * FPS
        if _g in SEC:
            il("pr%d0" % _i, "data_setvariableto",
               inputs={"VALUE": SUB(V_("frm"), V_("k2%d" % _i))},
               fields={"VARIABLE": ["qq", "qq"]})
            il("pr%d1" % _i, "control_if", inputs={"CONDITION": GT(V_("qq"), NUM(-1))})
            _sb = Nest("pr%d1" % _i, "SUBSTACK")
            _sb.add("pr%d2" % _i, "data_setvariableto",
                    inputs={"VALUE": V_("k2%d" % _i)},
                    fields={"VARIABLE": ["k%d" % _i, "k%d" % _i]})
            _sb.add("pr%d3" % _i, "data_setvariableto", inputs={"VALUE": NUM(1000000000)},
                    fields={"VARIABLE": ["k2%d" % _i, "k2%d" % _i]})
        il("pr%da" % _i, "data_setvariableto",
           inputs={"VALUE": SUB(V_("frm"), V_("k%d" % _i))},
           fields={"VARIABLE": ["qq", "qq"]})
        il("pr%db" % _i, "control_if", inputs={"CONDITION": LT(V_("qq"), NUM(0))})
        Nest("pr%db" % _i, "SUBSTACK").add(
            "pr%dc" % _i, "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": ["qq", "qq"]})
        il("pr%dd" % _i, "data_setvariableto",
           inputs={"VALUE": DIV(V_("qq"), NUM("%.4f" % _d))},
           fields={"VARIABLE": ["m%d" % _i, "m%d" % _i]})
        il("pr%de" % _i, "control_if", inputs={"CONDITION": GT(V_("m%d" % _i), NUM(1))})
        Nest("pr%de" % _i, "SUBSTACK").add(
            "pr%df" % _i, "data_setvariableto", inputs={"VALUE": NUM(1)},
            fields={"VARIABLE": ["m%d" % _i, "m%d" % _i]})
        #  ReverseMove 组：进度反相（起点 1、终点 0）。钳位在反相前完成，
        #  所以 qq<0 -> m=1，qq>dur -> m=0，与 FromTo 的两端一致。
        if MOV[_i] in REV:
            il("pr%dr" % _i, "data_setvariableto",
               inputs={"VALUE": SUB(NUM(1), V_("m%d" % _i))},
               fields={"VARIABLE": ["m%d" % _i, "m%d" % _i]})

    #  旋转槽推进：被 AutoRotator 触发的组按「触发帧 -> dur 帧」线性转到 ang1。
    #  rang[槽] 存带符号角（axis 为负时取反），渲染与导航共用同一份。
    #  把手槽不在这里推进，它的角由下面拖拽/吸附逻辑写 ra，再由 rang 拷贝。
    for _si, _g in enumerate(ROT_GROUPS):
        if _g == HANDLE_G:
            continue
        _ta = "ta%d" % _si
        il("ra%d_if" % _si, "control_if",
           inputs={"CONDITION": GT(V_("frm"), SUB(V_(_ta), NUM(1)))})
        _sb = Nest("ra%d_if" % _si, "SUBSTACK")
        _sb.add("ra%d_0" % _si, "data_setvariableto",
                inputs={"VALUE": DIV(SUB(V_("frm"), V_(_ta)),
                                     NUM("%.4f" % SLOT_DF[_si]))},
                fields={"VARIABLE": ["qq", "qq"]})
        _sb.add("ra%d_1" % _si, "control_if", inputs={"CONDITION": LT(V_("qq"), NUM(0))})
        Nest("ra%d_1" % _si, "SUBSTACK").add(
            "ra%d_2" % _si, "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": ["qq", "qq"]})
        _sb.add("ra%d_3" % _si, "control_if", inputs={"CONDITION": GT(V_("qq"), NUM(1))})
        Nest("ra%d_3" % _si, "SUBSTACK").add(
            "ra%d_4" % _si, "data_setvariableto", inputs={"VALUE": NUM(1)},
            fields={"VARIABLE": ["qq", "qq"]})
        _expr = ADD(NUM("%.6f" % SLOT_A0[_si]),
                    MUL(NUM("%.6f" % (SLOT_A1[_si] - SLOT_A0[_si])), V_("qq")))
        if SLOT_SGN[_si] < 0:
            _expr = MUL(NUM(-1), _expr)
        _sb.add("ra%d_5" % _si, "data_replaceitemoflist",
                inputs={"INDEX": NUM(_si + 1), "ITEM": _expr},
                fields={"LIST": ["rang", "rang"]})

    if RIDE:
        il("rep_0", "control_if", inputs={"CONDITION": GT(V_("frm"), SUB(V_("kr"), NUM(1)))})
        _rb = Nest("rep_0", "SUBSTACK")
        _rb.add("rep_1", "data_setvariableto", inputs={"VALUE": NUM(1000000000)},
                fields={"VARIABLE": ["kr", "kr"]})
        _rb.add("rep_2", "data_setvariableto", inputs={"VALUE": NUM(1)},
                fields={"VARIABLE": ["rid", "rid"]})

    # ---- 中央十字把手：鼠标拖拽旋转（原版 Rotator 手感） ----
    #  热区 = 以原版 Rotator pivot 的屏幕投影为中心的矩形（逐帧算，含机关位移）。
    #  取 pivot 而不是写死像素：本章 Rotator ⊂ Ascender1 ⊂ Ascender2，两台 Ascender
    #  各升 3 单位后把手在屏幕上移约 153 px，写死就会「升上去以后拖地板也在转」。
    #  矩形只覆盖四臂轮本身（screen 外接框 58x34 px）：升到顶后把手正好压在塔顶
    #  可走瓦片上，框再放宽会把「走过去」的点击吞掉。
    #  按下记基准角；拖动按「鼠标绕把手中心的逐帧角增量」实时改 ra，
    #  允许 0..360（双向都能转，只钳 0..180 时顺时针会拖不动）；松手按「离 180 起了
    #  多远」折算吸附：转过一半 → 0，否则回弹 180。
    #  注意：没有旋转把手（Keep 首屏 CAVE 无 Rotator）时热区判断为永假。
    HBW, HBH = 48.0, 34.0      # 抓取半径（屏幕像素）：覆盖四臂轮的 58x34 px 外接框
    HANDLE_BASE = None                    # m=0（机构落下）时把手 pivot 的世界坐标
    HANDLE_TERMS = []
    HCX, HCY = 240.0, 419.0
    if HANDLE_G is not None:
        _hbase, HANDLE_TERMS = off_terms(HANDLE_G)
        HANDLE_BASE = np.asarray(MG[HANDLE_G]["rot"]["pivot"], dtype=np.float64) + _hbase
        if not DYN_CAM:                   # 固定镜头：起始热区直接算成像素
            HCX = float(AX @ HANDLE_BASE) + BX
            HCY = float(AY @ HANDLE_BASE) + BY
    VARS["hcx"] = HCX                    # 热区中心的屏幕像素（逐帧更新）
    VARS["hcy"] = HCY
    #  屏幕角 -> 世界角方向：-1 = 把手跟手。网页版实测（设 ra=90/270 取帧比变化重心）
    #  渲染器的 +Y 旋转在屏幕上表现为顺时针，与 numpy Ry 相反；逆时针拖必须让 ra 增大。
    DRG_SGN = -1.0

    def _dx():
        return SUB(V_("mpx"), V_("hcx"))

    def _dy():
        return SUB(V_("mpy"), V_("hcy"))

    def emit_atan2(box, pfx, exf=None, eyf=None, out="dda"):
        """out = atan2(ey, ex)（角度制；Scratch 的 atan 返回角度）。

        默认吃把手用的 mpx/mpy；行走朝向用同一段数学，只是换成位移分量。
        exf/eyf 传「造表达式」的函数（同一段的多个引用必须各有一份块）。
        """
        exf = _dx if exf is None else exf
        eyf = _dy if eyf is None else eyf

        def origin():
            return AND(LT(ABS(exf()), NUM(0.001)), LT(ABS(eyf()), NUM(0.001)))

        box.add(pfx + "z", "control_if", inputs={"CONDITION": origin()})
        Nest(pfx + "z", "SUBSTACK").add(
            pfx + "z0", "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": [out, out]})
        box.add(pfx + "a", "control_if", inputs={"CONDITION": NOT(origin())})
        A1 = Nest(pfx + "a", "SUBSTACK")
        A1.add(pfx + "b", "data_setvariableto",
               inputs={"VALUE": rep("operator_mathop", {"NUM": DIV(eyf(), exf())},
                                    {"OPERATOR": ["atan", None]})},
               fields={"VARIABLE": [out, out]})
        A1.add(pfx + "c", "control_if", inputs={"CONDITION": LT(exf(), NUM(0))})
        A2 = Nest(pfx + "c", "SUBSTACK")
        A2.add(pfx + "d", "control_if_else",
               inputs={"CONDITION": GT(eyf(), NUM(0))})
        Nest(pfx + "d", "SUBSTACK").add(
            pfx + "e", "data_changevariableby", inputs={"VALUE": NUM(180)},
            fields={"VARIABLE": [out, out]})
        Nest(pfx + "d", "SUBSTACK2").add(
            pfx + "f", "data_changevariableby", inputs={"VALUE": NUM(-180)},
            fields={"VARIABLE": [out, out]})

    #  鼠标坐标每帧刷新：mpx 从左边、mpy 从上边算起（舞台 480x805）。
    if FLAG_KEY:
        #  旗子相位按 timer 取：ffi = floor(mod(timer * 帧数/周期, 帧数))，
        #  与渲染帧率无关，周期 1 秒（原版摆动柔和，约 1 Hz）。
        il("ffi_up", "data_setvariableto",
           inputs={"VALUE": rep("operator_mathop",
                                {"NUM": rep("operator_mod",
                                            {"NUM1": MUL(rep("sensing_timer"),
                                                         NUM(FLAG_FRAMES / FLAG_PERIOD)),
                                             "NUM2": NUM(FLAG_FRAMES)})},
                                {"OPERATOR": ["floor", None]})},
           fields={"VARIABLE": ["ffi", "ffi"]})
    il("in_mx", "data_setvariableto",
       inputs={"VALUE": ADD(rep("sensing_mousex"), NUM("%.1f" % (W / 2.0)))},
       fields={"VARIABLE": ["mpx", "mpx"]})
    il("in_my", "data_setvariableto",
       inputs={"VALUE": SUB(NUM("%.1f" % (H / 2.0)), rep("sensing_mousey"))},
       fields={"VARIABLE": ["mpy", "mpy"]})

    #  把手热区跟随：hcx/hcy = 原版 Rotator pivot 当前世界位置的屏幕投影。
    #  世界坐标 = pivot + 祖先链 dy0 之和 + Σ m·(dy1-dy0)（与 render 的 matMove 同源）；
    #  投影用同一套 ax*/ay* 系数（固定镜头时是常量，分区镜头时是逐帧变量）。
    if HANDLE_G is not None:
        def _hcoord(_ax):
            e = NUM("%.6f" % HANDLE_BASE[_ax])
            for _mi, _md in HANDLE_TERMS:
                if abs(_md[_ax]) > 1e-12:
                    e = ADD(e, MUL(NUM("%.6f" % _md[_ax]), V_("m%d" % _mi)))
            return e

        def _hproj(_p, _A, _B):
            terms = []
            for _ax in range(3):
                if DYN_CAM:
                    terms.append(MUL(V_(_p + str(_ax)), _hcoord(_ax)))
                else:
                    terms.append(MUL(NUM("%.8f" % _A[_ax]), _hcoord(_ax)))
            return ADD(ADD(terms[0], terms[1]),
                       ADD(terms[2], V_(_p + "3") if DYN_CAM
                           else NUM("%.6f" % _B)))

        il("hcx_s", "data_setvariableto",
           inputs={"VALUE": _hproj("ax", AX, BX)},
           fields={"VARIABLE": ["hcx", "hcx"]})
        il("hcy_s", "data_setvariableto",
           inputs={"VALUE": _hproj("ay", AY, BY)},
           fields={"VARIABLE": ["hcy", "hcy"]})

    #  ---- 把手 Open/Close 状态机（原版 RotatorHandle.Update） ----
    #  hpv = 人是否站在旋转台上（脚下瓦片的组链含 Rotator）。状态一变就从头播
    #  Close（1->0）或 Open（0->1）的 0.4 s 曲线；逐帧查表，无 repeat。
    #  人站上去时若正在拖，原版走 Rotator.CancelDrag：清动量、回到按下时的角度。
    if HANDLE_G is not None and HPARTS:
        il("hpv_0", "data_setvariableto", inputs={"VALUE": NUM(0)},
           fields={"VARIABLE": ["hpv", "hpv"]})
        for _t in HROT_TILES:
            il("hpv_t%d" % _t, "control_if",
               inputs={"CONDITION": EQ(V_("idat"), NUM(_t))})
            Nest("hpv_t%d" % _t, "SUBSTACK").add(
                "hpv_s%d" % _t, "data_setvariableto", inputs={"VALUE": NUM(1)},
                fields={"VARIABLE": ["hpv", "hpv"]})
        il("hsw", "control_if", inputs={"CONDITION": NOT(EQ(V_("hpv"), V_("hpp")))})
        _hb = Nest("hsw", "SUBSTACK")
        _hb.add("hsw_p", "data_setvariableto", inputs={"VALUE": V_("hpv")},
                fields={"VARIABLE": ["hpp", "hpp"]})
        _hb.add("hsw_f", "data_setvariableto", inputs={"VALUE": NUM(0)},
                fields={"VARIABLE": ["hpf", "hpf"]})
        _hb.add("hsw_j", "control_if_else",
                inputs={"CONDITION": EQ(V_("hpv"), NUM(1))})
        Nest("hsw_j", "SUBSTACK").add(
            "hsw_c", "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": ["hst", "hst"]})
        Nest("hsw_j", "SUBSTACK2").add(
            "hsw_o", "data_setvariableto", inputs={"VALUE": NUM(1)},
            fields={"VARIABLE": ["hst", "hst"]})
        il("hpf_i", "control_if",
           inputs={"CONDITION": LT(V_("hpf"), NUM(len(HOPEN_D) - 1))})
        Nest("hpf_i", "SUBSTACK").add(
            "hpf_c", "data_changevariableby", inputs={"VALUE": NUM(1)},
            fields={"VARIABLE": ["hpf", "hpf"]})
        il("hd_j", "control_if_else", inputs={"CONDITION": EQ(V_("hst"), NUM(1))})
        _ho = Nest("hd_j", "SUBSTACK")
        _ho.add("hd_a", "data_setvariableto",
                inputs={"VALUE": ITEM("hdo", ADD(V_("hpf"), NUM(1)))},
                fields={"VARIABLE": ["hod", "hod"]})
        _ho.add("hs_a", "data_setvariableto",
                inputs={"VALUE": ITEM("hso", ADD(V_("hpf"), NUM(1)))},
                fields={"VARIABLE": ["has", "has"]})
        _hc2 = Nest("hd_j", "SUBSTACK2")
        _hc2.add("hd_b", "data_setvariableto",
                 inputs={"VALUE": ITEM("hdc", ADD(V_("hpf"), NUM(1)))},
                 fields={"VARIABLE": ["hod", "hod"]})
        _hc2.add("hs_b", "data_setvariableto",
                 inputs={"VALUE": ITEM("hsc", ADD(V_("hpf"), NUM(1)))},
                 fields={"VARIABLE": ["has", "has"]})
        il("hcn", "control_if", inputs={"CONDITION": AND(
            EQ(V_("hpv"), NUM(1)), EQ(V_("drg"), NUM(1)))})
        _hn = Nest("hcn", "SUBSTACK")
        _hn.add("hcn_a", "data_setvariableto",
                inputs={"VALUE": V_("dra")}, fields={"VARIABLE": ["ra", "ra"]})
        _hn.add("hcn_b", "data_setvariableto",
                inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["drg", "drg"]})
        _hn.add("hcn_c", "data_setvariableto",
                inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["lock", "lock"]})
        _hn.add("hcn_d", "data_setvariableto",
                inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["snp", "snp"]})

    #  把手槽被 AutoRotator 触发时（Intro evr 的 AutoRotateForRise 180->0），
    #  仍走原来的 snp/rt 缓动：锁住把手、把 ra 在 dur 帧内缓到 ang1，收尾后还把手。
    _HANDLE_TRIG = HANDLE_G is not None and any(
        HANDLE_G in _t[2][1] for _t in TRIGGERS)
    if _HANDLE_TRIG:
        _hi2 = SLOT[HANDLE_G]
        _hta = "ta%d" % _hi2
        il("ar_0", "control_if",
           inputs={"CONDITION": GT(V_("frm"), SUB(V_(_hta), NUM(1)))})
        ARB_ = Nest("ar_0", "SUBSTACK")
        ARB_.add("ar_1", "data_setvariableto", inputs={"VALUE": NUM(1000000000)},
                 fields={"VARIABLE": [_hta, _hta]})
        ARB_.add("ar_2", "data_setvariableto", inputs={"VALUE": NUM(0)},
                 fields={"VARIABLE": ["drg", "drg"]})
        ARB_.add("ar_3", "data_setvariableto", inputs={"VALUE": NUM(1)},
                 fields={"VARIABLE": ["lock", "lock"]})
        ARB_.add("ar_4", "data_setvariableto",
                 inputs={"VALUE": NUM("%.6f" % SLOT_A1[_hi2])},
                 fields={"VARIABLE": ["rt", "rt"]})
        ARB_.add("ar_5", "data_setvariableto",
                 inputs={"VALUE": NUM("%.4f" % SLOT_DF[_hi2])},
                 fields={"VARIABLE": ["snp", "snp"]})

    # A) 热区内按下 -> 进入拖动，记基准角
    def hotspot_cond():
        """mpx/mpy 是否落在把手热区（中心逐帧跟随机关；无把手时永假）。"""
        if HANDLE_G is None:
            return EQ(NUM(0), NUM(1))
        return AND(
            AND(GT(V_("mpx"), SUB(V_("hcx"), NUM("%.1f" % HBW))),
                LT(V_("mpx"), ADD(V_("hcx"), NUM("%.1f" % HBW)))),
            AND(GT(V_("mpy"), SUB(V_("hcy"), NUM("%.1f" % HBH))),
                LT(V_("mpy"), ADD(V_("hcy"), NUM("%.1f" % HBH)))))

    _hp_a = AND(AND(EQ(V_("drg"), NUM(0)), EQ(V_("lock"), NUM(0))),
                AND(EQ(V_("ended"), NUM(0)), NOT(EQ(V_("hpv"), NUM(1)))))
    il("hp", "control_if", inputs={"CONDITION": AND(
        AND(_hp_a, rep("sensing_mousedown")), hotspot_cond())})
    HBP = Nest("hp", "SUBSTACK")
    HBP.add("hp_d0", "data_setvariableto", inputs={"VALUE": NUM(1)},
            fields={"VARIABLE": ["drg", "drg"]})
    HBP.add("hp_d1", "data_setvariableto", inputs={"VALUE": NUM(1)},
            fields={"VARIABLE": ["lock", "lock"]})
    HBP.add("hp_d2", "data_setvariableto", inputs={"VALUE": V_("ra")},
            fields={"VARIABLE": ["dra", "dra"]})
    emit_atan2(HBP, "hp_a")
    HBP.add("hp_d3", "data_setvariableto", inputs={"VALUE": V_("dda")},
            fields={"VARIABLE": ["dba", "dba"]})
    HBP.add("hp_d4", "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": ["snp", "snp"]})   # 重新按下：中断吸附缓动

    # B) 拖动中 -> 逐帧角增量改 ra（跨 ±180° 边界时增量不会跳 360°）
    il("dg", "control_if", inputs={"CONDITION": AND(
        EQ(V_("drg"), NUM(1)), rep("sensing_mousedown"))})
    HBD = Nest("dg", "SUBSTACK")
    emit_atan2(HBD, "dg_a")
    HBD.add("dg_l", "data_setvariableto",
            inputs={"VALUE": SUB(V_("dda"), V_("dba"))},
            fields={"VARIABLE": ["dlt", "dlt"]})
    HBD.add("dg_w1", "control_if", inputs={"CONDITION": GT(V_("dlt"), NUM(180))})
    Nest("dg_w1", "SUBSTACK").add(
        "dg_w2", "data_changevariableby", inputs={"VALUE": NUM(-360)},
        fields={"VARIABLE": ["dlt", "dlt"]})
    HBD.add("dg_w3", "control_if", inputs={"CONDITION": LT(V_("dlt"), NUM(-180))})
    Nest("dg_w3", "SUBSTACK").add(
        "dg_w4", "data_changevariableby", inputs={"VALUE": NUM(360)},
        fields={"VARIABLE": ["dlt", "dlt"]})
    HBD.add("dg_r", "data_setvariableto",
            inputs={"VALUE": ADD(V_("ra"), MUL(V_("dlt"), NUM(DRG_SGN)))},
            fields={"VARIABLE": ["ra", "ra"]})
    #  归一化用取模而不是夹到 0..360：夹住后某一侧会被吃掉，手感就变成「只能单向转」。
    #  360 与 0 是同一姿态，取模不会产生可见跳变。
    HBD.add("dg_wp", "data_setvariableto",
            inputs={"VALUE": rep("operator_mod", {"NUM1": V_("ra"), "NUM2": NUM(360)})},
            fields={"VARIABLE": ["ra", "ra"]})
    HBD.add("dg_b", "data_setvariableto", inputs={"VALUE": V_("dda")},
            fields={"VARIABLE": ["dba", "dba"]})

    # C) 松手 -> 吸附到最近的 90° 档位。原版 Rotatable 的序列化参数（Intro 场景）：
    #  snapAngle: 90、limitRotation: 0、customSnapPositions: 空 —— 也就是 0/90/180/270
    #  四个停靠位，不是只有 0/180 两态。吸附用 0.15 s 缓动（9 帧 @60fps），
    #  原版是 snapAnimation 曲线；这里按「剩余帧数」线性逼近，天然先快后慢。
    SNAP_FRAMES = 9
    il("hu", "control_if", inputs={"CONDITION": AND(
        EQ(V_("drg"), NUM(1)), NOT(rep("sensing_mousedown")))})
    HBU = Nest("hu", "SUBSTACK")
    HBU.add("hu_0", "data_setvariableto",
            inputs={"VALUE": MUL(NUM(90), rep(
                "operator_mathop",
                {"NUM": ADD(DIV(V_("ra"), NUM(90)), NUM(0.5))},
                {"OPERATOR": ["floor", None]}))},
            fields={"VARIABLE": ["dfin", "dfin"]})
    HBU.add("hu_1", "data_setvariableto",
            inputs={"VALUE": rep("operator_mod",
                                 {"NUM1": V_("dfin"), "NUM2": NUM(360)})},
            fields={"VARIABLE": ["rt", "rt"]})
    HBU.add("hu_2", "data_setvariableto", inputs={"VALUE": NUM(SNAP_FRAMES)},
            fields={"VARIABLE": ["snp", "snp"]})
    HBU.add("hu_6", "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": ["drg", "drg"]})
    HBU.add("hu_7", "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": ["lock", "lock"]})

    # D) 吸附缓动：每帧走「到目标角差的 1/剩余帧」，最后一帧正好落到 rt
    il("sn", "control_if", inputs={"CONDITION": GT(V_("snp"), NUM(0))})
    SNE = Nest("sn", "SUBSTACK")
    SNE.add("sn_d", "data_setvariableto",
            inputs={"VALUE": SUB(V_("rt"), V_("ra"))},
            fields={"VARIABLE": ["dlt", "dlt"]})
    SNE.add("sn_w1", "control_if", inputs={"CONDITION": GT(V_("dlt"), NUM(180))})
    Nest("sn_w1", "SUBSTACK").add(
        "sn_w2", "data_changevariableby", inputs={"VALUE": NUM(-360)},
        fields={"VARIABLE": ["dlt", "dlt"]})
    SNE.add("sn_w3", "control_if", inputs={"CONDITION": LT(V_("dlt"), NUM(-180))})
    Nest("sn_w3", "SUBSTACK").add(
        "sn_w4", "data_changevariableby", inputs={"VALUE": NUM(360)},
        fields={"VARIABLE": ["dlt", "dlt"]})
    SNE.add("sn_r", "data_setvariableto",
            inputs={"VALUE": ADD(V_("ra"), DIV(V_("dlt"), V_("snp")))},
            fields={"VARIABLE": ["ra", "ra"]})
    SNE.add("sn_c", "data_changevariableby", inputs={"VALUE": NUM(-1)},
            fields={"VARIABLE": ["snp", "snp"]})
    SNE.add("sn_e", "control_if", inputs={"CONDITION": EQ(V_("snp"), NUM(0))})
    SNE2 = Nest("sn_e", "SUBSTACK")
    SNE2.add("sn_e2", "data_setvariableto",
             inputs={"VALUE": rep("operator_mod", {"NUM1": V_("rt"), "NUM2": NUM(360)})},
             fields={"VARIABLE": ["ra", "ra"]})
    SNE2.add("sn_e3", "data_setvariableto", inputs={"VALUE": NUM(0)},
             fields={"VARIABLE": ["lock", "lock"]})   # AutoRotator 缓动结束 -> 还把手
    #  ---- 竖琴音符：越过 90° 档位的那一刻发一声（与第一章同一套 MoverAudio 逻辑） ----
    #  原版 Rotator 的 MoverAudio：audioEvent=World/Instruments/Harp、chordName=Intro4Hit
    #  （Audio.prefab 里 Intro4Hit 的 semitones=[7,11,14,16]，不是 Prelude 的 0/2/4/7）、
    #  motionType=3：每帧拿 angle 与最近档位比较，sign(上次-noteNPos) != sign(本次-noteNPos)
    #  就播 harp<chord[档位 mod 4 + 1]>；响过之后 15° 内不再响应（_cooldown）。
    #  拖动过程中就要连续响，所以这一段是每帧执行，不挂在松手吸附里。
    if AUDIO_MANIFEST:

        def _notch(a):
            """档位号 = round(角度/90) mod 4（0..3），对应 chord 里的第几个音。"""
            return rep("operator_mod", {
                "NUM1": rep("operator_round", {"NUM": DIV(a, NUM(90))}),
                "NUM2": NUM(4)})

        #  档位号变了才响：ra 归一化在 0..360，用角度差取符号在跨 359→0 时会漏掉
        #  那一档，所以改成比「档位号」；15° 冷却沿用第一章的 _cooldown。
        il("nt_if", "control_if", inputs={"CONDITION": AND(
            GT(ABS(SUB(V_("ra"), V_("lastNoteNotch"))), NUM(15)),
            NOT(EQ(_notch(V_("ra")), _notch(V_("lastAngleRot")))))})
        NT_ = Nest("nt_if", "SUBSTACK")
        #  音名不能再走变量：SOUND_MENU 里塞变量时 VM 会把它求值成下拉的
        #  默认 shadow "0"，于是每次都播声音表的第 0 个（环境音 amb）并把它
        #  restart —— 听感就是"每转一格背景音重头"。这里改成 4 路静态名。
        _hn = ["harp7", "harp11", "harp14", "harp16"]

        def _play_static(nest, bid, sname):
            if AUDIO_MANIFEST.get(sname):
                b = emit_sound(bid, sname, AUDIO_MANIFEST)
                if b:
                    attach_to_nest(nest, b)

        _node = NT_
        for _i in range(3):
            _node.add("nt_h%d" % _i, "control_if_else",
                      inputs={"CONDITION": EQ(_notch(V_("ra")), NUM(_i))})
            _play_static(Nest("nt_h%d" % _i, "SUBSTACK"), "nt_ph%d" % _i, _hn[_i])
            _node = Nest("nt_h%d" % _i, "SUBSTACK2")
        _play_static(_node, "nt_ph3", _hn[3])
        NT_.add("nt_mark", "data_setvariableto", inputs={"VALUE": V_("ra")},
                fields={"VARIABLE": ["lastNoteNotch", "lastNoteNotch"]})
        il("nt_last", "data_setvariableto", inputs={"VALUE": V_("ra")},
           fields={"VARIABLE": ["lastAngleRot", "lastAngleRot"]})

        #  GO620 的原版 MoverAudio：motionType=3、audioEvent=Harp、stopEvent 为空。
        #  因而这里只有越档竖琴，不添加 Dragging / RotateStop。

    # ---- 艾达点击行走 ----
    #  点击 -> 扫一遍瓦片取最近的（屏幕距离，阈值 34 px；只认当前导航态里连得上的）
    #  -> 查 nhop 表逐格走。每格 waypoint = 瓦片当前世界位置（含机构位移/旋转），
    #  到达即写 idat（触发链靠它）。速度和帧率都来自原版数据：
    #    characterVel = 3.0 单位/秒（CharacterLocomotion 序列化值）；
    #    步态 12 帧（Walk_2 片段 0.333 s 一个循环）-> 36 帧/秒；
    #    待机 28 帧铺 9.1667 s（Idle_6 整段，首尾同姿态）。
    if WALK:
        NWALK = int(IDA["walkFrames"])
        NIDLE = int(IDA["idleFrames"])
        IDLE_START = int(IDA["idleStart"])
        WALK_START = int(IDA.get("walkStart", 0))
        LADDER_WALK_START = int(IDA.get("ladderWalkStart") or 0)
        LADDER_IDLE_START = int(IDA.get("ladderIdleStart") or 0)
        LADDER_DN_WALK_START = int(IDA.get("ladderDownWalkStart") or 0)
        LADDER_DN_IDLE_START = int(IDA.get("ladderDownIdleStart") or 0)
        #  Intro 只有 LadderBrush（tiles 0,25），没有 StairsBrush。
        #  如果没有烘 Ladder 帧（旧 ida_frames.json），自动 fallback 到平地帧。
        HAS_LADDER = bool(IDA.get("ladderWalkStart"))
        HAS_LADDER_DN = bool(IDA.get("ladderDownWalkStart"))
        IDLE_SPAN = float(IDA["idleSpan"])
        SU, SV = float(IDA["stepU"]), float(IDA["stepV"])
        SPEED = float((NAV.get("loco") or {}).get("characterVel") or 3.0)
        WALK_FPS = NWALK / 0.3333333
        PICK_R2 = 34.0 * 34.0

        #  楼梯瓦片 id 集合（nav.json tiles.type == "ladder"）。
        _LADDER_TILES = {int(t["i"]) for t in NAV.get("tiles", [])
                         if t.get("type") == "ladder"}
        #  构建 Scratch 列表 tile_is_ladder：1=楼梯, 0=平地，下标 = idat（0 基）。
        _LADDER_LIST = [1 if i in _LADDER_TILES else 0 for i in range(NT)]
        TILE_LADDER = _LADDER_LIST

        def nhop_idx(t1):
            """nhop 下标（1 基）：((nst*NT + idat)*NT + 瓦片) + 1，t1 为 1 基瓦片号。"""
            return ADD(MUL(ADD(MUL(V_("nst"), NUM(NT)), V_("idat")), NUM(NT)), t1)

        def emit_world(pfx, box, idxf):
            """box 里追加：wwx/wwy/wwz = 第 idxf() 块瓦片（1 基）这一帧的世界坐标。

            idxf 是「造表达式」的函数而不是表达式本身：Scratch 的每个表达式块
            只能有一个 parent，同一段下标要在多个槽位复用时必须各造一份。
            """
            box.add(pfx + "w0", "data_setvariableto",
                    inputs={"VALUE": ITEM("tx", idxf())},
                    fields={"VARIABLE": ["wwx", "wwx"]})
            box.add(pfx + "w1", "data_setvariableto",
                    inputs={"VALUE": ITEM("ty", idxf())},
                    fields={"VARIABLE": ["wwy", "wwy"]})
            box.add(pfx + "w2", "data_setvariableto",
                    inputs={"VALUE": ITEM("tz", idxf())},
                    fields={"VARIABLE": ["wwz", "wwz"]})
            box.add(pfx + "j0", "data_setvariableto", inputs={"VALUE": NUM(0)},
                    fields={"VARIABLE": ["wj", "wj"]})
            #  只循环该瓦片实际有位移项的槽数（构建期已把非空项排到最前）。
            box.add(pfx + "jt", "data_setvariableto",
                    inputs={"VALUE": ITEM("tsl", idxf())},
                    fields={"VARIABLE": ["wtl", "wtl"]})
            box.add(pfx + "rp", "control_repeat", inputs={"TIMES": V_("wtl")})
            rb = Nest(pfx + "rp", "SUBSTACK")

            def slot():
                return ADD(MUL(SUB(idxf(), NUM(1)), NUM(4)), ADD(V_("wj"), NUM(1)))

            #  位移槽下标一进循环就存进 wo：本轮的 tg / tdx / tdy / tdz 四处查表
            #  共用同一个值，不必各自再算一遍 (wi-1)*4+wj+1。
            rb.add(pfx + "gs", "data_setvariableto", inputs={"VALUE": slot()},
                   fields={"VARIABLE": ["wo", "wo"]})
            rb.add(pfx + "g0", "data_setvariableto",
                   inputs={"VALUE": ITEM("tg", V_("wo"))},
                   fields={"VARIABLE": ["wg", "wg"]})
            rb.add(pfx + "g1", "control_if", inputs={"CONDITION": GT(V_("wg"), NUM(-1))})
            gb = Nest(pfx + "g1", "SUBSTACK")
            gb.add(pfx + "g2", "data_setvariableto",
                   inputs={"VALUE": ITEM("mv", ADD(V_("wg"), NUM(1)))},
                   fields={"VARIABLE": ["wl", "wl"]})
            for _ax, _nm in ((0, "wwx"), (1, "wwy"), (2, "wwz")):
                gb.add(pfx + "g%d" % (3 + _ax), "data_changevariableby",
                       inputs={"VALUE": MUL(ITEM("td" + "xyz"[_ax], V_("wo")), V_("wl"))},
                       fields={"VARIABLE": [_nm, _nm]})
            rb.add(pfx + "j1", "data_changevariableby", inputs={"VALUE": NUM(1)},
                   fields={"VARIABLE": ["wj", "wj"]})
            if ROT_GROUPS:
                #  嵌套旋转：按瓦片旋转链（叶->根）逐级绕各自 pivot 转；
                #  后一级作用在前一级的结果上，等价于 R_根·…·R_叶。
                box.add(pfx + "nb", "data_setvariableto",
                        inputs={"VALUE": ITEM("trotb", idxf())},
                        fields={"VARIABLE": ["wtb", "wtb"]})
                box.add(pfx + "nn", "data_setvariableto",
                        inputs={"VALUE": ITEM("trotn", idxf())},
                        fields={"VARIABLE": ["wtn", "wtn"]})
                box.add(pfx + "nl", "data_setvariableto", inputs={"VALUE": NUM(0)},
                        fields={"VARIABLE": ["wlv", "wlv"]})
                box.add(pfx + "nr", "control_repeat", inputs={"TIMES": V_("wtn")})
                rb2 = Nest(pfx + "nr", "SUBSTACK")
                rb2.add(pfx + "n0", "data_setvariableto",
                        inputs={"VALUE": ITEM("trot", ADD(V_("wtb"), V_("wlv")))},
                        fields={"VARIABLE": ["wsl", "wsl"]})
                rb2.add(pfx + "n1", "control_if",
                        inputs={"CONDITION": GT(V_("wsl"), NUM(0))})
                nb = Nest(pfx + "n1", "SUBSTACK")
                nb.add(pfx + "n2", "data_setvariableto",
                       inputs={"VALUE": ITEM("rcs", V_("wsl"))},
                       fields={"VARIABLE": ["wrc", "wrc"]})
                nb.add(pfx + "n3", "data_setvariableto",
                       inputs={"VALUE": ITEM("rsn", V_("wsl"))},
                       fields={"VARIABLE": ["wrs", "wrs"]})
                nb.add(pfx + "n4", "data_setvariableto",
                       inputs={"VALUE": ITEM("pax", V_("wsl"))},
                       fields={"VARIABLE": ["wax", "wax"]})
                for _ax, _nm, _lst in ((0, "wqx", "px"), (1, "wqy", "py"),
                                       (2, "wqz", "pz")):
                    nb.add(pfx + "n%d" % (5 + _ax), "data_setvariableto",
                           inputs={"VALUE": ITEM(_lst, V_("wsl"))},
                           fields={"VARIABLE": [_nm, _nm]})
                nb.add(pfx + "n8", "data_setvariableto",
                       inputs={"VALUE": SUB(V_("wwx"), V_("wqx"))},
                       fields={"VARIABLE": ["wdx", "wdx"]})
                nb.add(pfx + "n9", "data_setvariableto",
                       inputs={"VALUE": SUB(V_("wwy"), V_("wqy"))},
                       fields={"VARIABLE": ["wdy", "wdy"]})
                nb.add(pfx + "n10", "data_setvariableto",
                       inputs={"VALUE": SUB(V_("wwz"), V_("wqz"))},
                       fields={"VARIABLE": ["wdz", "wdz"]})
                nb.add(pfx + "ax1", "control_if",
                       inputs={"CONDITION": EQ(V_("wax"), NUM(1))})
                xb1 = Nest(pfx + "ax1", "SUBSTACK")
                xb1.add(pfx + "ax1a", "data_setvariableto",
                        inputs={"VALUE": V_("wdx")}, fields={"VARIABLE": ["wnx", "wnx"]})
                xb1.add(pfx + "ax1b", "data_setvariableto",
                        inputs={"VALUE": SUB(MUL(V_("wdy"), V_("wrc")),
                                             MUL(V_("wdz"), V_("wrs")))},
                        fields={"VARIABLE": ["wny", "wny"]})
                xb1.add(pfx + "ax1c", "data_setvariableto",
                        inputs={"VALUE": ADD(MUL(V_("wdy"), V_("wrs")),
                                             MUL(V_("wdz"), V_("wrc")))},
                        fields={"VARIABLE": ["wnz", "wnz"]})
                nb.add(pfx + "ay1", "control_if",
                       inputs={"CONDITION": EQ(V_("wax"), NUM(2))})
                yb1 = Nest(pfx + "ay1", "SUBSTACK")
                yb1.add(pfx + "ay1a", "data_setvariableto",
                        inputs={"VALUE": ADD(MUL(V_("wdx"), V_("wrc")),
                                             MUL(V_("wdz"), V_("wrs")))},
                        fields={"VARIABLE": ["wnx", "wnx"]})
                yb1.add(pfx + "ay1b", "data_setvariableto",
                        inputs={"VALUE": V_("wdy")}, fields={"VARIABLE": ["wny", "wny"]})
                yb1.add(pfx + "ay1c", "data_setvariableto",
                        inputs={"VALUE": SUB(MUL(V_("wdz"), V_("wrc")),
                                             MUL(V_("wdx"), V_("wrs")))},
                        fields={"VARIABLE": ["wnz", "wnz"]})
                nb.add(pfx + "az1", "control_if",
                       inputs={"CONDITION": EQ(V_("wax"), NUM(3))})
                zb1 = Nest(pfx + "az1", "SUBSTACK")
                zb1.add(pfx + "az1a", "data_setvariableto",
                        inputs={"VALUE": SUB(MUL(V_("wdx"), V_("wrc")),
                                             MUL(V_("wdy"), V_("wrs")))},
                        fields={"VARIABLE": ["wnx", "wnx"]})
                zb1.add(pfx + "az1b", "data_setvariableto",
                        inputs={"VALUE": ADD(MUL(V_("wdx"), V_("wrs")),
                                             MUL(V_("wdy"), V_("wrc")))},
                        fields={"VARIABLE": ["wny", "wny"]})
                zb1.add(pfx + "az1c", "data_setvariableto",
                        inputs={"VALUE": V_("wdz")}, fields={"VARIABLE": ["wnz", "wnz"]})
                nb.add(pfx + "nw0", "data_setvariableto",
                       inputs={"VALUE": ADD(V_("wqx"), V_("wnx"))},
                       fields={"VARIABLE": ["wwx", "wwx"]})
                nb.add(pfx + "nw1", "data_setvariableto",
                       inputs={"VALUE": ADD(V_("wqy"), V_("wny"))},
                       fields={"VARIABLE": ["wwy", "wwy"]})
                nb.add(pfx + "nw2", "data_setvariableto",
                       inputs={"VALUE": ADD(V_("wqz"), V_("wnz"))},
                       fields={"VARIABLE": ["wwz", "wwz"]})
                rb2.add(pfx + "n9l", "data_changevariableby", inputs={"VALUE": NUM(1)},
                        fields={"VARIABLE": ["wlv", "wlv"]})

        def emit_screen(pfx, box):
            """box 里追加：wsx/wsy = (wwx,wwy,wwz) 投到舞台像素。"""
            if DYN_CAM:
                #  分区镜头：系数每帧按当前分量算好放在 ax*/ay* 变量里
                for _ax, _p, _nm in ((0, "ax", "wsx"), (1, "ay", "wsy")):
                    dot = ADD(ADD(MUL(V_(_p + "0"), V_("wwx")),
                                  MUL(V_(_p + "1"), V_("wwy"))),
                              MUL(V_(_p + "2"), V_("wwz")))
                    box.add(pfx + "s%d" % _ax, "data_setvariableto",
                            inputs={"VALUE": ADD(dot, V_(_p + "3"))},
                            fields={"VARIABLE": [_nm, _nm]})
                return
            for _ax, _A, _b, _nm in ((0, AX, BX, "wsx"), (1, AY, BY, "wsy")):
                dot = ADD(ADD(MUL(NUM("%.6f" % _A[0]), V_("wwx")),
                              MUL(NUM("%.6f" % _A[1]), V_("wwy"))),
                          MUL(NUM("%.6f" % _A[2]), V_("wwz")))
                box.add(pfx + "s%d" % _ax, "data_setvariableto",
                        inputs={"VALUE": ADD(dot, NUM("%.6f" % _b))},
                        fields={"VARIABLE": [_nm, _nm]})

        #  ---- warp 自定义积木：一帧内算完一块瓦片的坐标 ----
        #  Scratch 的 repeat 在普通模式下一轮就可能跨到下一帧；emit_world 里有两个
        #  repeat（位移槽 + 旋转链），直接内联会把主循环/点击帧拆成 3~4 帧 ——
        #  这正是「点完要等一下才动」「走起来一顿一顿」的来源。
        #  这里改成构建期把每块动态瓦片的位置公式展开成常量下标（不含任何循环），
        #  运行时按瓦片号分派，一帧内就能算完。

        def _tile_terms(_i):
            out = []
            for _k in range(4):
                _g = TDT[0][_i * 4 + _k]
                if _g >= 0:
                    out.append((_g, TDT[1][_i * 4 + _k], TDT[2][_i * 4 + _k],
                                TDT[3][_i * 4 + _k]))
            return out

        def _tile_chain(_i):
            if not ROT_GROUPS:
                return []
            return [TROT[TROTB[_i] - 1 + _j] - 1 for _j in range(TROTN[_i])]

        def emit_tile_exact(pfx, box, _i):
            """第 _i 块瓦片的位置：位移项 + 旋转链全部展开，无 repeat。"""
            for _nm, _v in (("wwx", TX[_i]), ("wwy", TY[_i]), ("wwz", TZ[_i])):
                box.add(pfx + "t" + _nm, "data_setvariableto",
                        inputs={"VALUE": NUM("%.6f" % _v)},
                        fields={"VARIABLE": [_nm, _nm]})
            for _j, (_g, _dx, _dy, _dz) in enumerate(_tile_terms(_i)):
                box.add("%sm%d" % (pfx, _j), "data_setvariableto",
                        inputs={"VALUE": ITEM("mv", NUM(_g + 1))},
                        fields={"VARIABLE": ["wl", "wl"]})
                for _nm, _c in (("wwx", _dx), ("wwy", _dy), ("wwz", _dz)):
                    if abs(_c) > 1e-9:
                        box.add("%sa%s%d" % (pfx, _nm, _j), "data_changevariableby",
                                inputs={"VALUE": MUL(V_("wl"), NUM("%.6f" % _c))},
                                fields={"VARIABLE": [_nm, _nm]})
            for _j, _s in enumerate(_tile_chain(_i)):
                _pv = SLOT_PIV[_s]
                _ax = SLOT_AXIS[_s]
                for _d, _di in (("wdx", 0), ("wdy", 1), ("wdz", 2)):
                    _n = "ww" + "xyz"[_di]
                    box.add("%s%s%d" % (pfx, _d, _j), "data_setvariableto",
                            inputs={"VALUE": SUB(V_(_n), NUM("%.6f" % _pv[_di]))},
                            fields={"VARIABLE": [_d, _d]})
                #  Scratch 的表达式块不能共用（每个引用都要独立块），所以这里用
                #  函数每次新建一份 rcs/rsn 的 item-of-list。
                _rc = lambda: ITEM("rcs", NUM(_s + 1))
                _rs = lambda: ITEM("rsn", NUM(_s + 1))
                if _ax == 0:
                    _ex = (("wnx", V_("wdx")),
                           ("wny", SUB(MUL(V_("wdy"), _rc()), MUL(V_("wdz"), _rs()))),
                           ("wnz", ADD(MUL(V_("wdy"), _rs()), MUL(V_("wdz"), _rc()))))
                elif _ax == 1:
                    _ex = (("wnx", ADD(MUL(V_("wdx"), _rc()), MUL(V_("wdz"), _rs()))),
                           ("wny", V_("wdy")),
                           ("wnz", SUB(MUL(V_("wdz"), _rc()), MUL(V_("wdx"), _rs()))))
                else:
                    _ex = (("wnx", SUB(MUL(V_("wdx"), _rc()), MUL(V_("wdy"), _rs()))),
                           ("wny", ADD(MUL(V_("wdx"), _rs()), MUL(V_("wdy"), _rc()))),
                           ("wnz", V_("wdz")))
                for _n, _e in _ex:
                    box.add("%s%s%d" % (pfx, _n, _j), "data_setvariableto",
                            inputs={"VALUE": _e}, fields={"VARIABLE": [_n, _n]})
                for _k, (_n, _c) in enumerate((("wwx", _pv[0]), ("wwy", _pv[1]),
                                               ("wwz", _pv[2]))):
                    box.add("%s%s%d_%d" % (pfx, _n, _j, _k), "data_setvariableto",
                            inputs={"VALUE": ADD(V_("wn" + "xyz"[_k]), NUM("%.6f" % _c))},
                            fields={"VARIABLE": [_n, _n]})
            for _nm, _a, _b in (("wsx", AX, BX), ("wsy", AY, BY)):
                _e = ADD(MUL(NUM("%.6f" % _a[0]), V_("wwx")),
                         ADD(MUL(NUM("%.6f" % _a[1]), V_("wwy")),
                             ADD(MUL(NUM("%.6f" % _a[2]), V_("wwz")), NUM("%.6f" % _b))))
                box.add(pfx + "s" + _nm, "data_setvariableto",
                        inputs={"VALUE": _e}, fields={"VARIABLE": [_nm, _nm]})

        DYN_TILES = [i + 1 for i in range(NT) if TDYN[i] == 1]

        def emit_dyn_dispatch(pfx, box, idxf, inner):
            """按瓦片号把动态瓦片分派到各自的展开代码（分支链，无循环）。"""
            if not DYN_TILES:
                return box
            _cur = box
            for _n, _t in enumerate(DYN_TILES):
                _last = _n == len(DYN_TILES) - 1
                _op = "control_if" if _last else "control_if_else"
                _cur.add("%sd%d" % (pfx, _n), _op,
                         inputs={"CONDITION": EQ(idxf(), NUM(_t))})
                inner(_t, Nest("%sd%d" % (pfx, _n), "SUBSTACK"))
                if _last:
                    break
                _cur = Nest("%sd%d" % (pfx, _n), "SUBSTACK2")
            return _cur

        def emit_world_fast(pfx, box, idxf):
            """静态瓦片读 tx/ty/tz；动态瓦片走各自的展开公式（无循环）。"""
            box.add(pfx + "tb", "control_if_else", inputs={"CONDITION": EQ(
                ITEM("tdyn", idxf()), NUM(0))})
            _fs = Nest(pfx + "tb", "SUBSTACK")
            for _nm, _lst in (("wwx", "tx"), ("wwy", "ty"), ("wwz", "tz")):
                _fs.add(pfx + "f" + _nm, "data_setvariableto",
                        inputs={"VALUE": ITEM(_lst, idxf())},
                        fields={"VARIABLE": [_nm, _nm]})
            emit_dyn_dispatch(pfx + "w", Nest(pfx + "tb", "SUBSTACK2"), idxf,
                              lambda _t, _b: emit_tile_exact(pfx + "x%d_" % _t, _b, _t - 1))

        def pick_test(pfx, box):
            """wdl = 点击点到 (wsx,wsy) 的距离平方；更近就更新 wbd/bt。"""
            box.add(pfx + "d0", "data_setvariableto",
                    inputs={"VALUE": ADD(MUL(SUB(V_("wsx"), V_("mpx")),
                                             SUB(V_("wsx"), V_("mpx"))),
                                         MUL(SUB(V_("wsy"), V_("mpy")),
                                             SUB(V_("wsy"), V_("mpy"))))},
                    fields={"VARIABLE": ["wdl", "wdl"]})
            box.add(pfx + "d1", "control_if",
                    inputs={"CONDITION": LT(V_("wdl"), V_("wbd"))})
            _b = Nest(pfx + "d1", "SUBSTACK")
            _b.add(pfx + "d2", "data_setvariableto", inputs={"VALUE": V_("wdl")},
                   fields={"VARIABLE": ["wbd", "wbd"]})
            _b.add(pfx + "d3", "data_setvariableto", inputs={"VALUE": V_("wi")},
                   fields={"VARIABLE": ["bt", "bt"]})

        #  机构进度表：nhop/瓦片位移项用「组号 -> 进度」查 mv，不再按名取变量。
        for _i in range(len(MOV)):
            il("mvp%d" % _i, "data_replaceitemoflist",
               inputs={"INDEX": NUM(_i + 1), "ITEM": V_("m%d" % _i)},
               fields={"LIST": ["mv", "mv"]})
        if RIDE:
            il("mvp_rid", "data_replaceitemoflist",
               inputs={"INDEX": NUM(RID_SLOT + 1), "ITEM": V_("rid")},
               fields={"LIST": ["mv", "mv"]})
            il("mvp_ridm", "data_replaceitemoflist",
               inputs={"INDEX": NUM(RIDM_SLOT + 1),
                       "ITEM": MUL(V_("rid"), V_("m%d" % RID_PAR))},
               fields={"LIST": ["mv", "mv"]})

    #  旋转槽当期角 -> cos/sin（渲染读 rang，导航读 rcs/rsn）。
    #  把手槽先把自己这一帧的角度从 ra 拷进 rang（带 axis 符号）。
    if HANDLE_G is not None and ROT_GROUPS:
        _hi = SLOT[HANDLE_G]
        il("rgh", "data_replaceitemoflist",
           inputs={"INDEX": NUM(_hi + 1),
                   "ITEM": (V_("ra") if SLOT_SGN[_hi] > 0
                            else MUL(NUM(-1), V_("ra")))},
           fields={"LIST": ["rang", "rang"]})
    for _si in range(len(ROT_GROUPS)):
        il("rcc%d" % _si, "data_replaceitemoflist",
           inputs={"INDEX": NUM(_si + 1),
                   "ITEM": rep("operator_mathop",
                               {"NUM": ITEM("rang", NUM(_si + 1))},
                               {"OPERATOR": ["cos", None]})},
           fields={"LIST": ["rcs", "rcs"]})
        il("rss%d" % _si, "data_replaceitemoflist",
           inputs={"INDEX": NUM(_si + 1),
                   "ITEM": rep("operator_mathop",
                               {"NUM": ITEM("rang", NUM(_si + 1))},
                               {"OPERATOR": ["sin", None]})},
           fields={"LIST": ["rsn", "rsn"]})

    if WALK:
        #  帧间隔（秒）：步长和两套动画相位都用它，headless 低帧率也不会走样。
        il("dt0", "data_setvariableto",
           inputs={"VALUE": SUB(rep("sensing_timer"), V_("wtm"))},
           fields={"VARIABLE": ["wdt", "wdt"]})
        il("dt1", "control_if", inputs={"CONDITION": LT(V_("wdt"), NUM(0))})
        Nest("dt1", "SUBSTACK").add("dt2", "data_setvariableto",
                                    inputs={"VALUE": NUM(0)},
                                    fields={"VARIABLE": ["wdt", "wdt"]})
        il("dt3", "control_if", inputs={"CONDITION": GT(V_("wdt"), NUM(0.25))})
        Nest("dt3", "SUBSTACK").add("dt4", "data_setvariableto",
                                    inputs={"VALUE": NUM(0.25)},
                                    fields={"VARIABLE": ["wdt", "wdt"]})
        il("dt5", "data_setvariableto", inputs={"VALUE": rep("sensing_timer")},
           fields={"VARIABLE": ["wtm", "wtm"]})

        if DYN_CAM:
            #  分区镜头：idat -> 所在连通分量 -> 该分量的 (scale, center)，
            #  再按 VIEW 重算投影系数。每帧执行，代价是 13 个乘法级别的标量运算。
            _K = W / (2.0 * mvgeo.ASPECT)
            _VX, _VY = mvgeo.VIEW[0], mvgeo.VIEW[1]
            il("cv_c", "data_setvariableto",
               inputs={"VALUE": ITEM("comp_tl", ADD(V_("idat"), NUM(1)))},
               fields={"VARIABLE": ["cvc", "cvc"]})
            for _nm, _lst in (("cv_sc", "cs_sc"), ("cv_cx", "cs_cx"),
                              ("cv_cy", "cs_cy"), ("cv_cz", "cs_cz")):
                il("cv_" + _nm, "data_setvariableto",
                   inputs={"VALUE": ITEM(_lst, V_("cvc"))},
                   fields={"VARIABLE": [_nm, _nm]})
            #  分量的裁剪面：默认章节 near/far，覆盖表可单独给。
            il("cv_sp", "xeltallivSimple3D_matSelect",
               fields={"TRANSFORM": ["viewToProjected", None]})
            il("cv_pp", "xeltallivSimple3D_matStartWithOrthographic",
               inputs={"NEAR": ITEM("cs_nr", V_("cvc")),
                       "FAR": ITEM("cs_fr", V_("cvc"))})
            for _i in range(3):
                il("ax%d" % _i, "data_setvariableto",
                   inputs={"VALUE": MUL(NUM("%.8f" % (_K * _VX[_i])), V_("cv_sc"))},
                   fields={"VARIABLE": ["ax%d" % _i, "ax%d" % _i]})
                il("ay%d" % _i, "data_setvariableto",
                   inputs={"VALUE": MUL(NUM("%.8f" % (-(H / 2.0) * _VY[_i])),
                                         V_("cv_sc"))},
                   fields={"VARIABLE": ["ay%d" % _i, "ay%d" % _i]})
            _dot = lambda p: ADD(ADD(MUL(V_(p + "0"), V_("cv_cx")),
                                     MUL(V_(p + "1"), V_("cv_cy"))),
                                 MUL(V_(p + "2"), V_("cv_cz")))
            il("ax3", "data_setvariableto",
               inputs={"VALUE": SUB(NUM("%.1f" % (W / 2.0)), _dot("ax"))},
               fields={"VARIABLE": ["ax3", "ax3"]})
            il("ay3", "data_setvariableto",
               inputs={"VALUE": SUB(NUM("%.1f" % (H / 2.0)), _dot("ay"))},
               fields={"VARIABLE": ["ay3", "ay3"]})

        #  A) 点下去的那一帧挑瓦片。热区（把手）里的按下不算走路。
        il("pk0", "control_if", inputs={"CONDITION": AND(
            AND(AND(EQ(V_("ended"), NUM(0)), EQ(V_("mclk"), NUM(0))),
                rep("sensing_mousedown")),
            NOT(hotspot_cond()))})
        PK = Nest("pk0", "SUBSTACK")
        if ISO_TELEPORT:
            #  出生台只和 (6,0,-2) 相连，与主可走区没有共用边界（nav.json spawnEntry）。
            #  原版用 Checkpoint0 的 CameraLookAtPoint 过场盖住这段位移；这里第一次
            #  点击时直接落到 landing，位移量已在 nav.json 里单列（本章唯一近似）。
            #  先量点击点到出生台各瓦片的屏幕距离：点在台上（含脚下）就不瞬移，
            #  只有点到台外、台内确实没有可走目标时才落 landing（原版靠过场遮这段）。
            _isl = [t for t in (_SE.get("island") or []) if isinstance(t, int)] or [LAND]
            for _k, _it in enumerate(_isl):
                emit_world("pklw%d" % _k, PK, lambda _t=_it: NUM(_t + 1))
                emit_screen("pkls%d" % _k, PK)
                _dst = ADD(MUL(SUB(V_("wsx"), V_("mpx")), SUB(V_("wsx"), V_("mpx"))),
                           MUL(SUB(V_("wsy"), V_("mpy")), SUB(V_("wsy"), V_("mpy"))))
                if _k == 0:
                    PK.add("pkl_d0", "data_setvariableto", inputs={"VALUE": _dst},
                           fields={"VARIABLE": ["wnd", "wnd"]})
                else:
                    PK.add("pkl_d%d" % _k, "data_setvariableto", inputs={"VALUE": _dst},
                           fields={"VARIABLE": ["wdl", "wdl"]})
                    PK.add("pkl_m%d" % _k, "control_if",
                           inputs={"CONDITION": LT(V_("wdl"), V_("wnd"))})
                    Nest("pkl_m%d" % _k, "SUBSTACK").add(
                        "pkl_m%d_b" % _k, "data_setvariableto",
                        inputs={"VALUE": V_("wdl")}, fields={"VARIABLE": ["wnd", "wnd"]})
            PK.add("pkl0", "control_if", inputs={"CONDITION": AND(
                EQ(V_("wland"), NUM(0)), GT(V_("wnd"), NUM("%.1f" % PICK_R2)))})
            LB = Nest("pkl0", "SUBSTACK")
            LB.add("pkl1", "data_setvariableto", inputs={"VALUE": NUM(LAND)},
                   fields={"VARIABLE": ["idat", "idat"]})
            emit_world("pklw", LB, lambda: NUM(LAND + 1))
            for _nm, _src in (("ix", "wwx"), ("iy", "wwy"), ("iz", "wwz")):
                LB.add("pkl_" + _nm, "data_setvariableto", inputs={"VALUE": V_(_src)},
                       fields={"VARIABLE": [_nm, _nm]})
            LB.add("pkl9", "data_setvariableto", inputs={"VALUE": NUM(1)},
                   fields={"VARIABLE": ["wland", "wland"]})
        PK.add("pks0", "data_setvariableto", inputs={"VALUE": NUM(1000000000)},
               fields={"VARIABLE": ["wbd", "wbd"]})
        PK.add("pks1", "data_setvariableto", inputs={"VALUE": NUM(0)},
               fields={"VARIABLE": ["bt", "bt"]})
        PK.add("pks2", "data_setvariableto", inputs={"VALUE": NUM(1)},
               fields={"VARIABLE": ["wi", "wi"]})
        PK.add("pkr", "control_repeat", inputs={"TIMES": NUM(NT)})
        PKR = Nest("pkr", "SUBSTACK")
        #  本态不可达的瓦片直接跳过（nhop=0 的瓦片原本也选不中），
        #  连位置都不必算 —— 点击那一帧里省掉的正是最贵的那部分。
        PKR.add("pkn", "control_if", inputs={"CONDITION": GT(
            ITEM("nhop", nhop_idx(V_("wi"))), NUM(0))})
        PKN = Nest("pkn", "SUBSTACK")
        #  静态瓦片查 tsx/tsy（构建期投影），动态瓦片才跑 emit_world + emit_screen。
        #  分区镜头下预计算值只对「当前分量」有效，故再要求 comp_tl[wi]==cvc。
        _pkc = EQ(ITEM("tdyn", V_("wi")), NUM(0))
        if DYN_CAM:
            _pkc = AND(_pkc, EQ(ITEM("comp_tl", V_("wi")), V_("cvc")))
        PKN.add("pktb", "control_if_else", inputs={"CONDITION": _pkc})
        PKQ = Nest("pktb", "SUBSTACK")
        for _nm, _lst in (("wsx", "tsx"), ("wsy", "tsy")):
            PKQ.add("pkq_" + _nm, "data_setvariableto",
                    inputs={"VALUE": ITEM(_lst, V_("wi"))},
                    fields={"VARIABLE": [_nm, _nm]})
        pick_test("pkq", PKQ)
        PKDY = Nest("pktb", "SUBSTACK2")
        emit_dyn_dispatch("pk", PKDY, lambda: V_("wi"),
                          lambda _t, _b: emit_tile_exact("pkx%d_" % _t, _b, _t - 1))
        pick_test("pkk", PKDY)
        PKR.add("pki", "data_changevariableby", inputs={"VALUE": NUM(1)},
                fields={"VARIABLE": ["wi", "wi"]})
        PK.add("pkt0", "control_if", inputs={"CONDITION": AND(
            GT(V_("bt"), NUM(0)), LT(V_("wbd"), NUM("%.1f" % PICK_R2)))})
        PKT = Nest("pkt0", "SUBSTACK")
        PKT.add("pkt1", "data_setvariableto",
                inputs={"VALUE": ITEM("nhop", nhop_idx(V_("bt")))},
                fields={"VARIABLE": ["wn", "wn"]})
        PKT.add("pkt2", "control_if", inputs={"CONDITION": GT(V_("wn"), NUM(0))})
        Nest("pkt2", "SUBSTACK").add("pkt3", "data_setvariableto",
                                     inputs={"VALUE": NUM(1)},
                                     fields={"VARIABLE": ["wrun", "wrun"]})

        #  点地涟漪：与第一章同一广播机制 —— 记录点击那一帧的舞台鼠标坐标
        #  （pressX/pressY，sensing 原生坐标系），广播给 Ripple/RippleDot 精灵。
        if RIPPLE_ENABLED:
            PKT.add("rip_x", "data_setvariableto",
                    inputs={"VALUE": rep("sensing_mousex")},
                    fields={"VARIABLE": ["pressX", "pressX"]})
            PKT.add("rip_y", "data_setvariableto",
                    inputs={"VALUE": rep("sensing_mousey")},
                    fields={"VARIABLE": ["pressY", "pressY"]})
            PKT.add("rip_bc", "event_broadcast",
                    inputs={"BROADCAST_INPUT": [1, [11, "ripple", "rip1"]]})

        #  B) 走向下一个瓦片中心：每帧重算 waypoint，平台动了也追得上。
        il("wk0", "control_if", inputs={"CONDITION": EQ(V_("wrun"), NUM(1))})
        WK = Nest("wk0", "SUBSTACK")
        emit_world_fast("wkw", WK, lambda: V_("wn"))
        for _nm, _src, _dst in (("ix", "wwx", "wdx"), ("iy", "wwy", "wdy"),
                                ("iz", "wwz", "wdz")):
            WK.add("wkd_" + _dst, "data_setvariableto",
                   inputs={"VALUE": SUB(V_(_src), V_(_nm))},
                   fields={"VARIABLE": [_dst, _dst]})
        WK.add("wkl0", "data_setvariableto",
               inputs={"VALUE": rep("operator_mathop", {"NUM": ADD(ADD(
                   MUL(V_("wdx"), V_("wdx")), MUL(V_("wdy"), V_("wdy"))),
                   MUL(V_("wdz"), V_("wdz")))}, {"OPERATOR": ["sqrt", None]})},
               fields={"VARIABLE": ["wln", "wln"]})
        WK.add("wks0", "data_setvariableto",
               inputs={"VALUE": MUL(NUM("%.4f" % SPEED), V_("wdt"))},
               fields={"VARIABLE": ["wstep", "wstep"]})
        WK.add("wki", "control_if_else", inputs={"CONDITION": LT(
            V_("wln"), ADD(V_("wstep"), NUM(0.0001)))})
        WKA = Nest("wki", "SUBSTACK")
        WKB = Nest("wki", "SUBSTACK2")
        for _nm, _src in (("ix", "wwx"), ("iy", "wwy"), ("iz", "wwz")):
            WKA.add("wka_" + _nm, "data_setvariableto", inputs={"VALUE": V_(_src)},
                    fields={"VARIABLE": [_nm, _nm]})
        WKA.add("wka_i", "data_setvariableto",
                inputs={"VALUE": SUB(V_("wn"), NUM(1))},
                fields={"VARIABLE": ["idat", "idat"]})
        WKA.add("wka_c", "control_if_else",
                inputs={"CONDITION": EQ(V_("wn"), V_("bt"))})
        Nest("wka_c", "SUBSTACK").add("wka_s", "data_setvariableto",
                                      inputs={"VALUE": NUM(0)},
                                      fields={"VARIABLE": ["wrun", "wrun"]})
        WKN = Nest("wka_c", "SUBSTACK2")
        WKN.add("wka_n", "data_setvariableto",
                inputs={"VALUE": ITEM("nhop", nhop_idx(V_("bt")))},
                fields={"VARIABLE": ["wn", "wn"]})
        WKN.add("wka_z", "control_if", inputs={"CONDITION": LT(V_("wn"), NUM(1))})
        Nest("wka_z", "SUBSTACK").add("wka_z2", "data_setvariableto",
                                      inputs={"VALUE": NUM(0)},
                                      fields={"VARIABLE": ["wrun", "wrun"]})
        #  到格不是停靠点：把本帧没用完的步长继续走进下一段。旧实现这里只
        #  吸附到中心，等下一帧才重新起步，导致每隔一格短顿一下，步态相位也停。
        WKN.add("wka_cont", "control_if", inputs={"CONDITION": GT(V_("wrun"), NUM(0))})
        WRC = Nest("wka_cont", "SUBSTACK")
        WRC.add("wkr_rem", "data_setvariableto",
                inputs={"VALUE": SUB(V_("wstep"), V_("wln"))},
                fields={"VARIABLE": ["wrem", "wrem"]})
        emit_world_fast("wkr", WRC, lambda: V_("wn"))
        for _nm, _src, _dst in (("ix", "wwx", "wdx"), ("iy", "wwy", "wdy"),
                                ("iz", "wwz", "wdz")):
            WRC.add("wkr_d" + _dst, "data_setvariableto",
                    inputs={"VALUE": SUB(V_(_src), V_(_nm))},
                    fields={"VARIABLE": [_dst, _dst]})
        WRC.add("wkr_len", "data_setvariableto",
                inputs={"VALUE": rep("operator_mathop", {"NUM": ADD(ADD(
                    MUL(V_("wdx"), V_("wdx")), MUL(V_("wdy"), V_("wdy"))),
                    MUL(V_("wdz"), V_("wdz")))}, {"OPERATOR": ["sqrt", None]})},
                fields={"VARIABLE": ["wln", "wln"]})
        #  极端长帧最多只跨到下一格中心附近，剩余量下一帧继续；不越过路点。
        WRC.add("wkr_cap", "control_if_else",
                inputs={"CONDITION": LT(V_("wrem"), V_("wln"))})
        Nest("wkr_cap", "SUBSTACK").add("wkr_cap1", "data_setvariableto",
                                        inputs={"VALUE": V_("wrem")},
                                        fields={"VARIABLE": ["wmove", "wmove"]})
        Nest("wkr_cap", "SUBSTACK2").add("wkr_cap2", "data_setvariableto",
                                         inputs={"VALUE": MUL(V_("wln"), NUM("0.999"))},
                                         fields={"VARIABLE": ["wmove", "wmove"]})
        for _nm, _d in (("ix", "wdx"), ("iy", "wdy"), ("iz", "wdz")):
            WRC.add("wkr_" + _nm, "data_changevariableby",
                    inputs={"VALUE": MUL(DIV(V_(_d), V_("wln")), V_("wmove"))},
                    fields={"VARIABLE": [_nm, _nm]})
        for _nm, _d in (("ix", "wdx"), ("iy", "wdy"), ("iz", "wdz")):
            WKB.add("wkm_" + _nm, "data_changevariableby",
                    inputs={"VALUE": MUL(DIV(V_(_d), V_("wln")), V_("wstep"))},
                    fields={"VARIABLE": [_nm, _nm]})
        #  普通移动和跨格移动共用朝向与步态相位；最终到达（wrun=0）不推进。
        il("wk_face", "control_if", inputs={"CONDITION": EQ(V_("wrun"), NUM(1))})
        WFACE = Nest("wk_face", "SUBSTACK")
        emit_atan2(WFACE, "wk_a", lambda: V_("wdx"), lambda: V_("wdz"), out="wda")
        #  图集朝向与实际位移的 bucket 相差半圈：统一 +4，避免艾达背向行进。
        WFACE.add("wk_f", "data_setvariableto",
                  inputs={"VALUE": rep("operator_mod", {
                      "NUM1": rep("operator_round", {
                          "NUM": DIV(SUB(NUM(360), V_("wda")), NUM(45))}),
                      "NUM2": NUM(8)})},
                  fields={"VARIABLE": ["wvw", "wvw"]})
        WFACE.add("wk_p", "data_changevariableby", inputs={"VALUE": V_("wdt")},
                  fields={"VARIABLE": ["wpv", "wpv"]})
        WFACE.add("wk_q", "data_setvariableto", inputs={"VALUE": NUM(0)},
                  fields={"VARIABLE": ["ipv", "ipv"]})

        #  C) 站着：跟着脚下的平台走（原版动平台会带着角色），待机相位累加。
        il("wi0", "control_if", inputs={"CONDITION": EQ(V_("wrun"), NUM(0))})
        WID = Nest("wi0", "SUBSTACK")
        WID.add("wi1", "data_changevariableby", inputs={"VALUE": V_("wdt")},
                fields={"VARIABLE": ["ipv", "ipv"]})
        WID.add("wi2", "control_if", inputs={"CONDITION": EQ(V_("wland"), NUM(1))})
        WIR = Nest("wi2", "SUBSTACK")
        emit_world_fast("wiw", WIR, lambda: ADD(V_("idat"), NUM(1)))
        for _nm, _src in (("ix", "wwx"), ("iy", "wwy"), ("iz", "wwz")):
            WIR.add("wi_" + _nm, "data_setvariableto", inputs={"VALUE": V_(_src)},
                    fields={"VARIABLE": [_nm, _nm]})

        #  E0) 脚步跟步态，不跟瓦片。压力开关的 Press/Release 音由开关自己的
        #  Down/Up 动画第 0 帧发出（见下面 PSW 段），不按瓦片离开猜。
        if AUDIO_MANIFEST:
            # Walk_2 在 0.333 s 循环内发两次 Default；Ladder clip 也是每半循环
            # 一次落地事件。12 帧步态因此每 6 帧触发，而不是每走一格才响。
            il("sd_tick", "data_setvariableto", inputs={"VALUE": rep(
                "operator_mathop", {"NUM": MUL(V_("wpv"), NUM(WALK_FPS / 6.0))},
                {"OPERATOR": ["floor", None]})},
               fields={"VARIABLE": ["stepIdx", "stepIdx"]})
            il("sd_if", "control_if", inputs={"CONDITION": AND(AND(
                EQ(V_("ended"), NUM(0)), EQ(V_("wrun"), NUM(1))),
                NOT(EQ(V_("stepIdx"), V_("lastStepIdx"))))})
            SDN = Nest("sd_if", "SUBSTACK")
            SDN.add("sd_lad", "control_if_else",
                    inputs={"CONDITION": EQ(V_("wseg"), NUM(0))})
            SDS = Nest("sd_lad", "SUBSTACK")
            SDL = Nest("sd_lad", "SUBSTACK2")
            SDS.add("sd_next", "data_setvariableto", inputs={"VALUE": ADD(
                rep("operator_mod", {"NUM1": V_("stepVariant"), "NUM2": NUM(6)}),
                NUM(1))}, fields={"VARIABLE": ["stepVariant", "stepVariant"]})
            SDL.add("ld_next", "data_setvariableto", inputs={"VALUE": ADD(
                rep("operator_mod", {"NUM1": V_("ladderVariant"), "NUM2": NUM(19)}),
                NUM(1))}, fields={"VARIABLE": ["ladderVariant", "ladderVariant"]})

            def _variant_chain(owner, tag, base, count, varname):
                """静态声音菜单组成的 1 基变体链，轮询且避免同名重启。"""
                node = owner
                for i in range(1, count + 1):
                    if i < count:
                        bid = "%s_if%d" % (tag, i)
                        node.add(bid, "control_if_else",
                                 inputs={"CONDITION": EQ(V_(varname), NUM(i))})
                        dest = Nest(bid, "SUBSTACK")
                    else:
                        dest = node
                    b = emit_sound("%s_p%d" % (tag, i), base + str(i), AUDIO_MANIFEST)
                    if b:
                        attach_to_nest(dest, b)
                    if i < count:
                        node = Nest(bid, "SUBSTACK2")

            _variant_chain(SDS, "sd_s", "step", 6, "stepVariant")
            _variant_chain(SDL, "sd_l", "ladder", 19, "ladderVariant")
            SDN.add("sd_mark", "data_setvariableto", inputs={"VALUE": V_("stepIdx")},
                    fields={"VARIABLE": ["lastStepIdx", "lastStepIdx"]})

        #  E) 通关：踏上 Exit 刷子（原版 ProximityTrigger.haltPlayer）→ 锁输入。
        #  原版此后跑 ArtifactSequence / PlaceIdol / LevelComplete 页；Scratch 侧
        #  只复刻「玩家输入锁死」，与第一章收尾同一个做法。
        if EXIT_TILES:
            _ec = None
            for _et in EXIT_TILES:
                _c = EQ(V_("idat"), NUM(_et))
                _ec = _c if _ec is None else rep(
                    "operator_or", {"OPERAND1": _ec, "OPERAND2": _c})
            il("ex0", "control_if", inputs={"CONDITION": AND(
                EQ(V_("ended"), NUM(0)), _ec)})
            EXN = Nest("ex0", "SUBSTACK")
            #  原版 Exit 序列里 ParticlePlayer 的 sound = Ida/Idol/Loop，踩上底座就播。
            _ide = emit_sound("ex_idol", "idol", AUDIO_MANIFEST) if AUDIO_MANIFEST else None
            if _ide:
                attach_to_nest(EXN, _ide)
            EXN.add("ex1", "data_setvariableto", inputs={"VALUE": NUM(1)},
                    fields={"VARIABLE": ["ended", "ended"]})
            EXN.add("ex2", "data_setvariableto", inputs={"VALUE": NUM(0)},
                    fields={"VARIABLE": ["wrun", "wrun"]})

        #  D) 图集帧：走 = 视角基址 + 步态相位；站 = 待机段 + 9.17 s 环视相位。
        #  wseg 是「粘性」的：只有离开梯子才归 0；首次上梯（0 -> 梯子）取 1；
        #  方向（上/下）由 B 段的行进方向决定并保持，这样站在梯子上仍能播对
        #  LadderUpIdle / LadderDownIdle（原版是两套独立 idle clip）。
        il("uvw0", "control_if", inputs={"CONDITION": EQ(
            ITEM("tile_is_ladder", ADD(V_("idat"), NUM(1))), NUM(0))})
        Nest("uvw0", "SUBSTACK").add(
            "uvw0a", "data_setvariableto", inputs={"VALUE": NUM(0)},
            fields={"VARIABLE": ["wseg", "wseg"]})
        il("uvw1", "control_if", inputs={"CONDITION": EQ(V_("wseg"), NUM(0))})
        Nest("uvw1", "SUBSTACK").add(
            "uvw1a", "data_setvariableto",
            inputs={"VALUE": ITEM("tile_is_ladder", ADD(V_("idat"), NUM(1)))},
            fields={"VARIABLE": ["wseg", "wseg"]})
        #  上/下梯方向：踩在梯子上、且目标瓦片（wwy，B 段已更新为 wn 的当期世界 y）
        #  比当前 Ida 世界 y 低时，改走 LadderDown 帧段（wseg=2）。原版上下梯是
        #  两套独立 clip（LadderUpClimb / LadderDownClimb），只按「是否梯子」分不出方向。
        if HAS_LADDER_DN:
            il("uvdd", "control_if", inputs={"CONDITION": AND(
                AND(EQ(V_("wrun"), NUM(1)), GT(V_("wseg"), NUM(0))),
                LT(V_("wwy"), SUB(V_("iy"), NUM("0.01"))))})
            Nest("uvdd", "SUBSTACK").add(
                "uvdd1", "data_setvariableto", inputs={"VALUE": NUM(2)},
                fields={"VARIABLE": ["wseg", "wseg"]})
            #  上梯：目标比当前高时回到 1（否则下梯完成后 wseg 会一直粘在 2）
            il("uvdu", "control_if", inputs={"CONDITION": AND(
                AND(EQ(V_("wrun"), NUM(1)), GT(V_("wseg"), NUM(0))),
                GT(V_("wwy"), ADD(V_("iy"), NUM("0.01"))))})
            Nest("uvdu", "SUBSTACK").add(
                "uvdu1", "data_setvariableto", inputs={"VALUE": NUM(1)},
                fields={"VARIABLE": ["wseg", "wseg"]})

        def walk_in_seg():
            """每次调用造新表达式（Scratch 每 block 只能一个 parent）。"""
            return rep("operator_mod", {
                "NUM1": rep("operator_mathop", {
                    "NUM": MUL(V_("wpv"), NUM("%.4f" % WALK_FPS))},
                    {"OPERATOR": ["floor", None]}),
                "NUM2": NUM(NWALK)})

        def idle_in_seg():
            return rep("operator_mod", {
                "NUM1": rep("operator_mathop", {
                    "NUM": DIV(MUL(V_("ipv"), NUM(NIDLE)),
                               NUM("%.7f" % IDLE_SPAN))},
                    {"OPERATOR": ["floor", None]}),
                "NUM2": NUM(NIDLE)})

        il("uv0", "control_if_else", inputs={"CONDITION": EQ(V_("wrun"), NUM(1))})
        UV1 = Nest("uv0", "SUBSTACK")   # wrun=1 走
        UV2 = Nest("uv0", "SUBSTACK2")  # wrun=0 站

        #  wrun=1 走：wseg 0=Walk 1=LadderUpClimb 2=LadderDownClimb
        if HAS_LADDER_DN:
            UV1.add("uv1", "control_if_else",
                    inputs={"CONDITION": EQ(V_("wseg"), NUM(0))})
            UV1F = Nest("uv1", "SUBSTACK")     # wseg=0 走+平地
            UV1X = Nest("uv1", "SUBSTACK2")    # wseg!=0 走+梯子
            UV1X.add("uv1x", "control_if_else",
                     inputs={"CONDITION": EQ(V_("wseg"), NUM(1))})
            UV1L = Nest("uv1x", "SUBSTACK")    # 上梯
            UV1D = Nest("uv1x", "SUBSTACK2")   # 下梯
        else:
            UV1.add("uv1", "control_if_else",
                    inputs={"CONDITION": EQ(V_("wseg"), NUM(1))})
            UV1L = Nest("uv1", "SUBSTACK")
            UV1F = Nest("uv1", "SUBSTACK2")
            UV1D = None
        if HAS_LADDER:
            UV1L.add("uv1L", "data_setvariableto",
                     inputs={"VALUE": ADD(NUM(LADDER_WALK_START),
                                          ADD(MUL(V_("wvw"), NUM(NWALK)),
                                              walk_in_seg()))},
                     fields={"VARIABLE": ["wuv", "wuv"]})
        else:
            UV1L.add("uv1L", "data_setvariableto",
                     inputs={"VALUE": ADD(NUM(WALK_START),
                                          ADD(MUL(V_("wvw"), NUM(NWALK)),
                                              walk_in_seg()))},
                     fields={"VARIABLE": ["wuv", "wuv"]})
        UV1F.add("uv1F", "data_setvariableto",
                 inputs={"VALUE": ADD(NUM(WALK_START),
                                      ADD(MUL(V_("wvw"), NUM(NWALK)),
                                          walk_in_seg()))},
                 fields={"VARIABLE": ["wuv", "wuv"]})
        if UV1D is not None:
            UV1D.add("uv1D", "data_setvariableto",
                     inputs={"VALUE": ADD(NUM(LADDER_DN_WALK_START),
                                          ADD(MUL(V_("wvw"), NUM(NWALK)),
                                              walk_in_seg()))},
                     fields={"VARIABLE": ["wuv", "wuv"]})

        #  wrun=0 站：wseg 0=Idle 1=LadderUpIdle 2=LadderDownIdle
        if HAS_LADDER_DN:
            UV2.add("uv2", "control_if_else",
                    inputs={"CONDITION": EQ(V_("wseg"), NUM(0))})
            UV2F = Nest("uv2", "SUBSTACK")     # wseg=0 站+平地
            UV2X = Nest("uv2", "SUBSTACK2")    # wseg!=0 站+梯子
            UV2X.add("uv2x", "control_if_else",
                     inputs={"CONDITION": EQ(V_("wseg"), NUM(1))})
            UV2L = Nest("uv2x", "SUBSTACK")    # 上梯
            UV2D = Nest("uv2x", "SUBSTACK2")   # 下梯
        else:
            UV2.add("uv2", "control_if_else",
                    inputs={"CONDITION": EQ(V_("wseg"), NUM(1))})
            UV2L = Nest("uv2", "SUBSTACK")
            UV2F = Nest("uv2", "SUBSTACK2")
            UV2D = None
        if HAS_LADDER:
            UV2L.add("uv2L", "data_setvariableto",
                     inputs={"VALUE": ADD(NUM(LADDER_IDLE_START),
                                          ADD(MUL(V_("wvw"), NUM(NIDLE)),
                                              idle_in_seg()))},
                     fields={"VARIABLE": ["wuv", "wuv"]})
        else:
            UV2L.add("uv2L", "data_setvariableto",
                     inputs={"VALUE": ADD(NUM(IDLE_START),
                                          ADD(MUL(V_("wvw"), NUM(NIDLE)),
                                              idle_in_seg()))},
                     fields={"VARIABLE": ["wuv", "wuv"]})
        UV2F.add("uv2F", "data_setvariableto",
                 inputs={"VALUE": ADD(NUM(IDLE_START),
                                      ADD(MUL(V_("wvw"), NUM(NIDLE)),
                                          idle_in_seg()))},
                 fields={"VARIABLE": ["wuv", "wuv"]})
        if UV2D is not None:
            UV2D.add("uv2D", "data_setvariableto",
                     inputs={"VALUE": ADD(NUM(LADDER_DN_IDLE_START),
                                          ADD(MUL(V_("wvw"), NUM(NIDLE)),
                                              idle_in_seg()))},
                     fields={"VARIABLE": ["wuv", "wuv"]})
        il("uv3", "xeltallivSimple3D_setMeshTexCoordOffsetUV",
           inputs={"NAME": STR("ida"),
                   "U": MUL(rep("operator_mod", {"NUM1": V_("wuv"), "NUM2": NUM(NWALK)}),
                            NUM("%.9f" % SU)),
                   "V": MUL(rep("operator_mathop", {"NUM": DIV(V_("wuv"), NUM(NWALK))},
                                {"OPERATOR": ["floor", None]}),
                            NUM("%.9f" % SV))})

        #  E) 记下这一帧的鼠标状态，下一次按下才算新的点击。
        il("mk0", "control_if_else", inputs={"CONDITION": rep("sensing_mousedown")})
        Nest("mk0", "SUBSTACK").add("mk1", "data_setvariableto",
                                    inputs={"VALUE": NUM(1)},
                                    fields={"VARIABLE": ["mclk", "mclk"]})
        Nest("mk0", "SUBSTACK2").add("mk2", "data_setvariableto",
                                     inputs={"VALUE": NUM(0)},
                                     fields={"VARIABLE": ["mclk", "mclk"]})

    # ---- 压力开关形变：踩住播 Down、离开播 Up ----
    #  原版 clip 只在第 0 帧切材质、其余全是 localPosition.y 曲线；这里
    #  逐帧查表（21 帧 × 上/下两段），不引入 repeat，也不碰机关触发器的一次性语义。
    #  驱动源按 ProximityTrigger.isMultiTrigger 分流：
    #    * 0（本章两块）：Down 由触发事件驱动（_triggered 锁存），播完永久按下；
    #      离开不进 ExitTrigger，所以永远不播 Up、也不再响 Release。
    #    * 1：按脚下重量进出刷子反复播 Down/Up（原版是唯一会 ResetButtonVisual 的分支）。
    for _i, _ps in enumerate(PSW):
        _n = len(_ps["down"]) - 1
        _p = "ps%d" % _i
        if _ps["multi"]:
            _held = lambda: EQ(V_("idat"), NUM(_ps["tile"]))
        elif _ps.get("ev"):
            _held = lambda: GT(V_(_ps["ev"]), NUM(0))
        else:
            _held = lambda: EQ(V_("idat"), NUM(_ps["tile"]))
        il(_p + "_dn", "control_if", inputs={"CONDITION": AND(
            _held(), EQ(V_("pswp%d" % _i), NUM(0)))})
        _b = Nest(_p + "_dn", "SUBSTACK")
        _b.add(_p + "_dn1", "data_setvariableto", inputs={"VALUE": NUM(1)},
               fields={"VARIABLE": ["pswp%d" % _i, "pswp%d" % _i]})
        _b.add(_p + "_dn2", "data_setvariableto", inputs={"VALUE": NUM(0)},
               fields={"VARIABLE": ["pswf%d" % _i, "pswf%d" % _i]})
        if AUDIO_MANIFEST:
            #  原版开关下的 AudioEvents：Down 第 0 帧 -> World/PressureSwitch。
            _prs = emit_sound(_p + "_prs", "pressed", AUDIO_MANIFEST)
            if _prs:
                attach_to_nest(_b, _prs)
        il(_p + "_up", "control_if", inputs={"CONDITION": AND(
            NOT(_held()), EQ(V_("pswp%d" % _i), NUM(1)))})
        _b = Nest(_p + "_up", "SUBSTACK")
        _b.add(_p + "_up1", "data_setvariableto", inputs={"VALUE": NUM(0)},
               fields={"VARIABLE": ["pswp%d" % _i, "pswp%d" % _i]})
        _b.add(_p + "_up2", "data_setvariableto", inputs={"VALUE": NUM(0)},
               fields={"VARIABLE": ["pswf%d" % _i, "pswf%d" % _i]})
        if AUDIO_MANIFEST:
            #  原版开关 GO 下的 AudioEvents 组件：Down 第 0 帧 -> World/PressureSwitch，
            #  Up 第 0 帧 -> World/PressureSwitch_Release。所以松开音只在真的播 Up
            #  （isMultiTrigger=1，或外部 ResetButton 动作）时才响；本章两个开关都是
            #  单次触发、锁存按下，人走开不响 Release。
            _rel = emit_sound(_p + "_rel", "released", AUDIO_MANIFEST)
            if _rel:
                attach_to_nest(_b, _rel)
        #  表布局（pswtab）：每开关 [Up 0..n][Down 0..n]，下标 1 基
        il(_p + "_y", "data_setvariableto", inputs={"VALUE": ITEM(
            "pswtab", ADD(NUM(_i * 2 * (_n + 1) + 1),
                          ADD(MUL(V_("pswp%d" % _i), NUM(_n + 1)),
                              V_("pswf%d" % _i))))},
           fields={"VARIABLE": ["pswy%d" % _i, "pswy%d" % _i]})
        il(_p + "_f", "control_if",
           inputs={"CONDITION": LT(V_("pswf%d" % _i), NUM(_n))})
        Nest(_p + "_f", "SUBSTACK").add(
            _p + "_f1", "data_changevariableby", inputs={"VALUE": NUM(1)},
            fields={"VARIABLE": ["pswf%d" % _i, "pswf%d" % _i]})

    il("clr", "xeltallivSimple3D_clear", inputs={})
    B["clr"]["inputs"]["LAYERS"] = [1, "clrlay"]
    blk("clrlay", "xeltallivSimple3D_menu_clearLayers",
        fields={"clearLayers": ["color and depth", None]}, shadow=True)
    B["clrlay"]["parent"] = "clr"

    def emit_level_mat(suf):
        """关卡矩阵 = S · T(-CENTER)。静态层延后到机关之后，需要重设一次。"""
        il("ms" + suf, "xeltallivSimple3D_matSelect",
           fields={"TRANSFORM": ["modelToWorld", None]})
        il("mi_lvl" + suf, "xeltallivSimple3D_matStartWithIdentity")
        if DYN_CAM:
            il("msc" + suf, "xeltallivSimple3D_matScale",
               inputs={"X": V_("cv_sc"), "Y": V_("cv_sc"), "Z": V_("cv_sc")})
            il("mct" + suf, "xeltallivSimple3D_matMove",
               inputs={"X": MUL(NUM(-1.0), V_("cv_cx")),
                       "Y": MUL(NUM(-1.0), V_("cv_cy")),
                       "Z": MUL(NUM(-1.0), V_("cv_cz"))})
        else:
            il("msc" + suf, "xeltallivSimple3D_matScale",
               inputs={"X": NUM("%.8f" % cam_scale), "Y": NUM("%.8f" % cam_scale),
                       "Z": NUM("%.8f" % cam_scale)})
            il("mct" + suf, "xeltallivSimple3D_matMove",
               inputs={"X": NUM("%.6f" % -cam_center[0]),
                       "Y": NUM("%.6f" % -cam_center[1]),
                       "Z": NUM("%.6f" % -cam_center[2])})

    emit_level_mat("")
    #  天空背景层：先画、不测深度、不写深度，后面所有关卡几何都盖在上面。
    if SKY_KEYS:
        il("skd0", "xeltallivSimple3D_depth",
           inputs={"TEST": [1, "sk_dt"], "WRITE": [1, "sk_dw"]})
        blk("sk_dt", "xeltallivSimple3D_menu_depthTest",
            fields={"depthTest": ["everything", None]}, shadow=True)
        blk("sk_dw", "xeltallivSimple3D_menu_onOff",
            fields={"onOff": ["false", None]}, shadow=True)
        B["sk_dt"]["parent"] = "skd0"
        B["sk_dw"]["parent"] = "skd0"
        for k in order:
            if k in SKY_KEYS:
                il("dms_" + k, "xeltallivSimple3D_drawMesh", inputs={"NAME": STR(k)})
        il("skd1", "xeltallivSimple3D_depth",
           inputs={"TEST": [1, "sk_dt2"], "WRITE": [1, "sk_dw2"]})
        blk("sk_dt2", "xeltallivSimple3D_menu_depthTest",
            fields={"depthTest": ["closer", None]}, shadow=True)
        blk("sk_dw2", "xeltallivSimple3D_menu_onOff",
            fields={"onOff": ["true", None]}, shadow=True)
        B["sk_dt2"]["parent"] = "skd1"
        B["sk_dw2"]["parent"] = "skd1"
    for k in order:
        if k in ROT_MATS or k in LIVE_MATS or k == FLAG_KEY or k in SKY_KEYS \
                or k in PSW_MATS:
            continue
        il("dm_" + k, "xeltallivSimple3D_drawMesh", inputs={"NAME": STR(k)})

    #  机关 pass：每组按自己这一帧的位移出矩阵，material 全是不透明，先后无所谓。
    #  分区镜头下必须和关卡 pass 用同一套 cv_* 相机，否则机关会被画到起始相机处。
    _cam_sc = lambda: (V_("cv_sc") if DYN_CAM else NUM("%.8f" % cam_scale))
    _cam_c = lambda ax: (V_(("cv_cx", "cv_cy", "cv_cz")[ax]) if DYN_CAM
                         else NUM("%.6f" % cam_center[ax]))

    def emit_off(grp):
        c, terms = off_terms(grp)
        out = []
        for _ax in range(3):
            e = NUM("%.6f" % c[_ax])          # 世界坐标，相机居中在调用处再减
            for _i, _d in terms:
                if abs(_d[_ax]) > 1e-12:
                    e = ADD(e, MUL(NUM("%.6f" % _d[_ax]), V_("m%d" % _i)))
            out.append(e)
        #  被 Reparenter 挂到别的组下面的随附组：常量残差 + rid * m父 * d
        if grp in RIDE:
            _i2, _d2, _c2 = RIDE[grp]
            for _ax in range(3):
                e = out[_ax]
                if abs(_c2[_ax]) > 1e-9:
                    e = ADD(e, MUL(V_("rid"), NUM("%.6f" % _c2[_ax])))
                if abs(_d2[_ax]) > 1e-12:
                    e = ADD(e, MUL(MUL(V_("rid"), V_("m%d" % _i2)),
                                   NUM("%.6f" % _d2[_ax])))
                out[_ax] = e
        return out

    def emit_move(e3, bid):
        il(bid, "xeltallivSimple3D_matMove",
           inputs={"X": SUB(e3[0], _cam_c(0)),
                   "Y": SUB(e3[1], _cam_c(1)),
                   "Z": SUB(e3[2], _cam_c(2))})

    for g in sorted(LIVE):
        _p = "mv" + g.lower()
        il(_p + "_s", "xeltallivSimple3D_matSelect",
           fields={"TRANSFORM": ["modelToWorld", None]})
        il(_p + "_i", "xeltallivSimple3D_matStartWithIdentity")
        il(_p + "_c", "xeltallivSimple3D_matScale",
           inputs={"X": _cam_sc(), "Y": _cam_sc(), "Z": _cam_sc()})
        emit_move(emit_off(g), _p + "_m")
        for k in LIVE[g]:
            il("dm_" + k, "xeltallivSimple3D_drawMesh", inputs={"NAME": STR(k)})

    #  旗子：静止旗不画，按 ffi 画对应相位帧（模型矩阵仍是关卡矩阵）
    if FLAG_KEY:
        for fi in range(FLAG_FRAMES):
            _fb = il("ffeq%d" % fi, "control_if",
                     inputs={"CONDITION": EQ(V_("ffi"), NUM(fi))})
            Nest(_fb, "SUBSTACK").add(
                "dmf%d" % fi, "xeltallivSimple3D_drawMesh",
                inputs={"NAME": STR("flag_f%d" % fi)})

    #  旋转组：每组一套 modelToWorld，矩阵按祖先旋转链复合：
    #    S · T(位移 - CENTER) · R_根 · … · R_叶
    #  调用顺序决定复合顺序（后调用的先作用于顶点），所以从根到叶依次追加
    #  T(pivot)·R(轴, 角)·T(-pivot)；角直接读 rang 槽（已带 axis 符号）。
    for _si, _g in enumerate(ROT_GROUPS):
        _mats = SLOT_MATS[_si]
        if not _mats:
            continue
        _p = "rot%d" % _si
        il(_p + "s", "xeltallivSimple3D_matSelect",
           fields={"TRANSFORM": ["modelToWorld", None]})
        il(_p + "i", "xeltallivSimple3D_matStartWithIdentity")
        il(_p + "c", "xeltallivSimple3D_matScale",
           inputs={"X": _cam_sc(), "Y": _cam_sc(), "Z": _cam_sc()})
        emit_move(emit_off(_g), _p + "m")
        for _q in reversed(SLOT_CHAIN[_si]):        # 根 -> 叶
            _qi = SLOT[_q]
            _pv = SLOT_PIV[_qi]
            _axn = ("X", "Y", "Z")[SLOT_AXIS[_qi]]
            il("%s_%dp" % (_p, _qi), "xeltallivSimple3D_matMove",
               inputs={"X": NUM("%.6f" % _pv[0]), "Y": NUM("%.6f" % _pv[1]),
                       "Z": NUM("%.6f" % _pv[2])})
            il("%s_%dr" % (_p, _qi), "xeltallivSimple3D_matRotate",
               inputs={"ANGLE": ITEM("rang", NUM(_qi + 1))},
               fields={"AXIS": [_axn, None]})
            il("%s_%dn" % (_p, _qi), "xeltallivSimple3D_matMove",
               inputs={"X": NUM("%.6f" % -_pv[0]), "Y": NUM("%.6f" % -_pv[1]),
                       "Z": NUM("%.6f" % -_pv[2])})
        for k in _mats:
            il("dm_" + k, "xeltallivSimple3D_drawMesh", inputs={"NAME": STR(k)})

    #  把手 Open/Close：矩阵 = 槽位矩阵（含 ra 旋转）× 子物体局部变换。
    #  局部变换在原版是 4Arms 的子物体：端帽沿径向平移 d，四臂绕 pivot 沿径向缩放 s；
    #  两者都作用在烘死的静置顶点上，所以接在旋转链之后（最贴近顶点）。
    if HPARTS:
        _hsi = SLOT[HANDLE_G]
        for _pi, _pt in enumerate(HPARTS):
            _p = "hpt%d" % _pi
            il(_p + "s", "xeltallivSimple3D_matSelect",
               fields={"TRANSFORM": ["modelToWorld", None]})
            il(_p + "i", "xeltallivSimple3D_matStartWithIdentity")
            il(_p + "c", "xeltallivSimple3D_matScale",
               inputs={"X": _cam_sc(), "Y": _cam_sc(), "Z": _cam_sc()})
            emit_move(emit_off(HANDLE_G), _p + "m")
            for _q in reversed(SLOT_CHAIN[_hsi]):
                _qi = SLOT[_q]
                _pv = SLOT_PIV[_qi]
                _axn = ("X", "Y", "Z")[SLOT_AXIS[_qi]]
                il("%s_%dp" % (_p, _qi), "xeltallivSimple3D_matMove",
                   inputs={"X": NUM("%.6f" % _pv[0]), "Y": NUM("%.6f" % _pv[1]),
                           "Z": NUM("%.6f" % _pv[2])})
                il("%s_%dr" % (_p, _qi), "xeltallivSimple3D_matRotate",
                   inputs={"ANGLE": ITEM("rang", NUM(_qi + 1))},
                   fields={"AXIS": [_axn, None]})
                il("%s_%dn" % (_p, _qi), "xeltallivSimple3D_matMove",
                   inputs={"X": NUM("%.6f" % -_pv[0]), "Y": NUM("%.6f" % -_pv[1]),
                           "Z": NUM("%.6f" % -_pv[2])})
            _pt_ax = _pt["ax"]
            _pt_sg = _pt["sgn"]
            if _pt["kind"] == "cap":
                #  原版 clip 的值是 0 -> +1.0625（沿各自径向朝外），照抄会让四个
                #  端帽飞出平台边缘悬空；实机表现是端帽跟四臂一起朝中心收。
                #  这里取同一条曲线的量、方向取反（向内 1.0），见交付说明的近似计量。
                _mv = [NUM(0), NUM(0), NUM(0)]
                _mv[_pt_ax] = MUL(NUM("%.6f" % (-_pt_sg)), V_("hod"))
                il(_p + "t", "xeltallivSimple3D_matMove",
                   inputs={"X": _mv[0], "Y": _mv[1], "Z": _mv[2]})
            else:
                #  沿径向缩放：绕 pivot 做单轴缩放（其余两轴 1）
                _pv = SLOT_PIV[_hsi]
                il(_p + "u", "xeltallivSimple3D_matMove",
                   inputs={"X": NUM("%.6f" % _pv[0]), "Y": NUM("%.6f" % _pv[1]),
                           "Z": NUM("%.6f" % _pv[2])})
                _sc = [NUM(1), NUM(1), NUM(1)]
                _sc[_pt_ax] = V_("has")
                il(_p + "v", "xeltallivSimple3D_matScale",
                   inputs={"X": _sc[0], "Y": _sc[1], "Z": _sc[2]})
                il(_p + "w", "xeltallivSimple3D_matMove",
                   inputs={"X": NUM("%.6f" % -_pv[0]), "Y": NUM("%.6f" % -_pv[1]),
                           "Z": NUM("%.6f" % -_pv[2])})
            il(_p + "d", "xeltallivSimple3D_drawMesh",
               inputs={"NAME": STR(_pt["mat"])})

    #  压力开关：矩阵 = S · T(所属组当期位移 + 曲线位移 - CENTER)。
    #  两个开关的祖先链只有平移（ProximityTrigger 的旋转是 1e-7 量级），
    #  原版动画改的是 localPosition.y，父级 Y 就是世界 Y，所以直接叠加在 Y 上。
    #  材质：踩住时画 Off 贴图网格，抬起时画原材质网格（与 clip 第 0 帧的事件同刻）。
    for _i, _ps in enumerate(PSW):
        _p = "psw%d" % _i
        _e3 = emit_off(_ps["grp"]) if _ps["grp"] else [NUM(0), NUM(0), NUM(0)]
        il(_p + "s", "xeltallivSimple3D_matSelect",
           fields={"TRANSFORM": ["modelToWorld", None]})
        il(_p + "i", "xeltallivSimple3D_matStartWithIdentity")
        il(_p + "c", "xeltallivSimple3D_matScale",
           inputs={"X": _cam_sc(), "Y": _cam_sc(), "Z": _cam_sc()})
        il(_p + "m", "xeltallivSimple3D_matMove",
           inputs={"X": SUB(_e3[0], _cam_c(0)),
                   "Y": SUB(ADD(_e3[1], V_("pswy%d" % _i)), _cam_c(1)),
                   "Z": SUB(_e3[2], _cam_c(2))})
        il(_p + "j", "control_if_else",
           inputs={"CONDITION": EQ(V_("pswp%d" % _i), NUM(1))})
        Nest(_p + "j", "SUBSTACK").add(
            _p + "do", "xeltallivSimple3D_drawMesh",
            inputs={"NAME": STR("psw%d_off" % _i)})
        Nest(_p + "j", "SUBSTACK2").add(
            _p + "dn", "xeltallivSimple3D_drawMesh", inputs={"NAME": STR(_ps["mat"])})

    #  飘絮：pos = spawn + k * age，age = mod(timer + phase, life)。
    #  与关卡 pass 相同使用 S·T(pos-CENTER)，粒子深度可参与场景遮挡。
    if PART:
        _life = float(PART["life"])
        for i, s in enumerate(PART["slots"]):
            il("mo%d_a" % i, "data_setvariableto",
               inputs={"VALUE": rep("operator_mod", {
                   "NUM1": ADD(rep("sensing_timer"), NUM("%.3f" % s["phase"])),
                   "NUM2": NUM("%.3f" % _life)})},
               fields={"VARIABLE": ["page", "page"]})
            il("mo%d_s" % i, "xeltallivSimple3D_matSelect",
               fields={"TRANSFORM": ["modelToWorld", None]})
            il("mo%d_i" % i, "xeltallivSimple3D_matStartWithIdentity")
            il("mo%d_c" % i, "xeltallivSimple3D_matScale",
               inputs={"X": _cam_sc(), "Y": _cam_sc(), "Z": _cam_sc()})
            coords = []
            for ax in range(3):
                coords.append(ADD(SUB(NUM("%.4f" % s["spawn"][ax]), _cam_c(ax)),
                                  MUL(NUM("%.4f" % s["k"][ax]), V_("page"))))
            il("mo%d_m" % i, "xeltallivSimple3D_matMove",
               inputs={"X": coords[0], "Y": coords[1], "Z": coords[2]})
            il("mo%d_d" % i, "xeltallivSimple3D_drawMesh", inputs={"NAME": STR("mote")})

    if spawn:
        SHADOW_SIZE = 1.86
        SHADOW_LIFT = 0.02
        IDA_DEPTH = 0.6
        SHIFT = np.asarray(mvgeo.VIEW[2]) * IDA_DEPTH
        p = np.asarray(spawn["pos"], dtype=np.float64)
        #  行走版：位置走 ix/iy/iz；静态版：仍用出生点常量（数值等价，便于对照）。
        if WALK:
            PX, PY, PZ = V_("ix"), V_("iy"), V_("iz")
        else:
            PX, PY, PZ = (NUM("%.6f" % p[0]), NUM("%.6f" % p[1]),
                          NUM("%.6f" % p[2]))

        def world_off(var, add, ax):
            """((p + add) - CENTER[ax]) * scale，p 用变量或常量都行；
            分区镜头下 CENTER/scale 取 cv_*，与关卡 pass 一致。"""
            return MUL(_cam_sc(), ADD(SUB(var, _cam_c(ax)), NUM("%.6f" % add)))

        #  投影（贴地四边形，抬高一点避免与地面共面）
        il("sh_ms", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["modelToWorld", None]})
        il("sh_id", "xeltallivSimple3D_matStartWithIdentity")
        il("sh_mv", "xeltallivSimple3D_matMove",
           inputs={"X": world_off(PX, 0.0, 0),
                   "Y": world_off(PY, SHADOW_LIFT, 1),
                   "Z": world_off(PZ, 0.0, 2)})
        il("sh_sc", "xeltallivSimple3D_matScale",
           inputs={"X": NUM(SHADOW_SIZE), "Y": NUM(SHADOW_SIZE), "Z": NUM(SHADOW_SIZE)})
        il("sh_dm", "xeltallivSimple3D_drawMesh", inputs={"NAME": STR("shadow")})

        il("i_ms", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["modelToWorld", None]})
        il("i_id", "xeltallivSimple3D_matStartWithIdentity")
        il("i_mv", "xeltallivSimple3D_matMove",
           inputs={"X": world_off(PX, float(SHIFT[0]), 0),
                   "Y": world_off(PY, float(SHIFT[1]), 1),
                   "Z": world_off(PZ, float(SHIFT[2]), 2)})
        il("i_sc", "xeltallivSimple3D_matScale",
           inputs={"X": _cam_sc(), "Y": _cam_sc(), "Z": _cam_sc()})
        il("i_dm", "xeltallivSimple3D_drawMesh", inputs={"NAME": STR("ida")})

    # ---------------------------------------------------------------- 打包
    lists = {}
    for k in order:
        obj = mats[k]["obj"]
        lines = (dest / obj).read_text(encoding="utf-8").splitlines()
        if k in XFORM:
            lines = bake_mech(lines, *XFORM[k])
        lists[obj] = [obj, lines]
    if FLAG_KEY:
        for fi in range(FLAG_FRAMES):
            nm = "flag_f%d.obj" % fi
            lists[nm] = [nm, (dest / nm).read_text(encoding="utf-8").splitlines()]
    if PSW:
        #  按下态网格：复用开关材质已烘好的顶点（同几何），顶点色置白；
        #  曲线表 pswtab = 每开关 [Up 0..n][Down 0..n]。
        _tab = []
        for _i, _ps in enumerate(PSW):
            _nm = "psw%d_off.obj" % _i
            _src = lists[mats[_ps["mat"]]["obj"]][1]
            _lines = []
            for _ln in _src:
                if _ln.startswith("v "):
                    _f = _ln.split()
                    _lines.append("v %s %s %s 1.000000 1.000000 1.000000"
                                  % tuple(_f[1:4]))
                else:
                    _lines.append(_ln)
            lists[_nm] = [_nm, _lines]
            _tab += [round(v, 6) for v in _ps["up"]]
            _tab += [round(v, 6) for v in _ps["down"]]
        lists["pswtab"] = ["pswtab", _tab]
    if HPARTS:
        #  把手曲线表（60 fps 采样）：hdo/hso = Open 的端帽位移/四臂缩放，
        #  hdc/hsc = Close。运行时按 hst 选表、hpf 取帧。
        for _nm, _tab in (("hdo", HOPEN_D), ("hso", HOPEN_S),
                          ("hdc", HCLOSE_D), ("hsc", HCLOSE_S)):
            lists[_nm] = [_nm, [round(v, 6) for v in _tab]]
    lists["ida.obj"] = ["ida.obj", (BUILD / "ida.obj").read_text(encoding="utf-8").splitlines()]
    lists["shadow.obj"] = ["shadow.obj",
                           (BUILD / "shadow.obj").read_text(encoding="utf-8").splitlines()]
    if PART:
        lists["mote.obj"] = ["mote.obj",
                             (dest / "mote.obj").read_text(encoding="utf-8").splitlines()]
    #  行走用的导航表（数值列表，不走 Simple3D 的文件读取）：
    #    tx/ty/tz  每块瓦片 m=0 时的位置（中心 + 链上 dy0）
    #    tg/tdx/tdy/tdz  每块瓦片 4 个位移槽（组号 + dy1-dy0；-1 = 空槽）
    #    trot/trotb/trotn  每块瓦片的旋转链：扁平槽位号 + 1 基起点 + 长度
    #    mv        各平移组进度 m0.. + rid + rid*m父（供组号索引）
    #    nhop      每态每对瓦片的最短路径下一跳（0 = 不连通）
    if WALK:
        lists["tx"] = ["tx", [round(v, 6) for v in TX]]
        lists["ty"] = ["ty", [round(v, 6) for v in TY]]
        lists["tz"] = ["tz", [round(v, 6) for v in TZ]]
        lists["tg"] = ["tg", TDT[0]]
        lists["tdx"] = ["tdx", [round(v, 6) for v in TDT[1]]]
        lists["tdy"] = ["tdy", [round(v, 6) for v in TDT[2]]]
        lists["tdz"] = ["tdz", [round(v, 6) for v in TDT[3]]]
        lists["trot"] = ["trot", TROT]
        lists["trotb"] = ["trotb", TROTB]
        lists["trotn"] = ["trotn", TROTN]
        lists["mv"] = ["mv", [0] * MV_LEN]
        lists["nhop"] = ["nhop", [int(v) + 1 if v >= 0 else 0 for v in NHOP]]
        #  静态瓦片查询表：tdyn[瓦片]=0 时 tsx/tsy 是构建期算好的屏幕坐标，
        #  1 表示这一块会随机关动，必须按帧实时投影。
        lists["tsx"] = ["tsx", [round(v, 4) for v in TSX]]
        lists["tsy"] = ["tsy", [round(v, 4) for v in TSY]]
        lists["tdyn"] = ["tdyn", TDYN]
        #  位移槽项数：运行时按这个次数跑位移槽循环，空槽不再逐个判空。
        lists["tsl"] = ["tsl", TSL]
        #  楼梯瓦片 type 查表：tile_is_ladder[idat] = 1 时用爬梯帧段。
        lists["tile_is_ladder"] = ["tile_is_ladder", TILE_LADDER]
        #  竖琴和弦：Rotator 的 MoverAudio chordName=Intro4Hit
        #  （Audio.prefab semitones = 7/11/14/16），越档时按档位取其中一个。
        lists["chord"] = ["chord", [7, 11, 14, 16]]
        if DYN_CAM:
            #  分区镜头查表：comp_tl[瓦片] = 分量号（1 基）；cs_*[分量] = 相机参数
            lists["comp_tl"] = ["comp_tl", COMP_TILE]
            for _nm, _ix in (("cs_sc", 0), ("cs_cx", 1), ("cs_cy", 2), ("cs_cz", 3)):
                lists[_nm] = [_nm, [p[_ix] for p in COMP_PARAM]]
            lists["cs_nr"] = ["cs_nr", COMP_NEAR]
            lists["cs_fr"] = ["cs_fr", COMP_FAR]
    if ROT_GROUPS:
        #  旋转槽静态表：pivot / 轴号 / 当期角（带符号）/ cos / sin；
        #  运行时逐帧刷新 rang/rcs/rsn。
        _nslot = len(ROT_GROUPS)
        _r0 = [SLOT_SGN[i] * SLOT_A0[i] for i in range(_nslot)]
        lists["px"] = ["px", [round(float(SLOT_PIV[i][0]), 6) for i in range(_nslot)]]
        lists["py"] = ["py", [round(float(SLOT_PIV[i][1]), 6) for i in range(_nslot)]]
        lists["pz"] = ["pz", [round(float(SLOT_PIV[i][2]), 6) for i in range(_nslot)]]
        lists["pax"] = ["pax", [SLOT_AXIS[i] + 1 for i in range(_nslot)]]
        lists["rang"] = ["rang", [round(v, 6) for v in _r0]]
        lists["rcs"] = ["rcs", [round(float(np.cos(np.radians(v))), 9) for v in _r0]]
        lists["rsn"] = ["rsn", [round(float(np.sin(np.radians(v))), 9) for v in _r0]]

    fbuf = io.BytesIO()
    Im.new("RGB", (2 * W, 2 * H), (0, 0, 0)).save(fbuf, "PNG")
    fade_png = fbuf.getvalue()
    fmd5 = hashlib.md5(fade_png).hexdigest()
    asset_files[fmd5 + ".png"] = fade_png
    fade_costume = {"name": "fade_black", "bitmapResolution": 2, "dataFormat": "png",
                    "assetId": fmd5, "md5ext": fmd5 + ".png",
                    "rotationCenterX": W, "rotationCenterY": H}

    fade_blocks = build_sprite_script("fd", [
        {"op": "event_whenflagclicked"},
        {"op": "looks_gotofrontback", "fields": {"FRONT_BACK": ["front", None]}},
        {"op": "motion_gotoxy", "inputs": {"X": NUM(0), "Y": NUM(0)}},
        {"op": "looks_show"},
        {"op": "looks_seteffectto", "inputs": {"VALUE": NUM(0)},
         "fields": {"EFFECT": ["GHOST", None]}},
        {"op": "control_repeat", "inputs": {"TIMES": [1, [6, "26"]]},
         "body": []},
        {"op": "looks_hide"},
    ])
    # 淡入：每圈 +4.2 ghost（26 圈 ≈ 1 秒）
    fade_blocks["fd_5"]["inputs"]["SUBSTACK"] = [2, "fd_fade"]
    fade_blocks["fd_fade"] = {"opcode": "looks_changeeffectby", "next": None, "parent": "fd_5",
                              "inputs": {"CHANGE": NUM("4.2")},
                              "fields": {"EFFECT": ["GHOST", None]},
                              "shadow": False, "topLevel": False}

    #  通关淡出：艾达踏上终点（ended=1）后把黑幕淡到全黑，对应原版 Exit 过完
    #  ArtifactSequence 之后的 FadeToLoading / LevelComplete 转场；否则玩家到顶后
    #  画面毫无变化，会以为卡死。ghost 100（全透）-> 0（全黑），26 圈 ≈ 1 秒。
    fade_out = build_sprite_script("fo", [
        {"op": "event_whenflagclicked"},
        {"op": "looks_seteffectto", "inputs": {"VALUE": NUM(100)},
         "fields": {"EFFECT": ["GHOST", None]}},
        {"op": "control_wait_until", "inputs": {"CONDITION": [2, "fo_eq"]}},
        {"op": "motion_gotoxy", "inputs": {"X": NUM(0), "Y": NUM(0)}},
        {"op": "looks_gotofrontback", "fields": {"FRONT_BACK": ["front", None]}},
        {"op": "looks_show"},
        {"op": "control_repeat", "inputs": {"TIMES": [1, [6, "26"]]}, "body": []},
    ])
    fade_out["fo_eq"] = {"opcode": "operator_equals", "next": None, "parent": "fo_2",
                         "inputs": {"OPERAND1": [3, [12, "ended", "ended"], [4, "0"]],
                                    "OPERAND2": [1, [4, "1"]]},
                         "fields": {}, "shadow": False, "topLevel": False}
    fade_out["fo_6"]["inputs"]["SUBSTACK"] = [2, "fo_fade"]
    fade_out["fo_fade"] = {"opcode": "looks_changeeffectby", "next": None, "parent": "fo_6",
                           "inputs": {"CHANGE": NUM("-4.2")},
                           "fields": {"EFFECT": ["GHOST", None]},
                           "shadow": False, "topLevel": False}
    fade_blocks.update(fade_out)

    config = ('Configuration for https://turbowarp.org/\n'
              "You can move, resize, and minimize this comment, but don't edit it by hand. "
              'This comment can be deleted to remove the stored settings.\n'
              '{"width":%d,"height":%d,"runtimeOptions":{"fps":60}} // _twconfig_'
              % (W, H))

    #  变量表：id 与名字相同，初值与开头 ini_* 一致
    stage_vars = {}
    for _vn, _vv in VARS.items():
        stage_vars[_vn] = [_vn, _vv]

    project = {
        "meta": {"semver": "3.0.0", "vm": "0.2.0", "agent": ""},
        "extensions": ["xeltallivSimple3D"],
        "extensionURLs": {"xeltallivSimple3D":
                          "https://extensions.turbowarp.org/Xeltalliv/simple3D.js"},
        "monitors": [],
        "targets": [
            {"isStage": True, "name": "Stage", "variables": stage_vars,
             "lists": lists,
             "broadcasts": {"rip1": "ripple"}, "blocks": B,
             "comments": {"twconfig*comment/id/": {
                 "blockId": None, "x": 50, "y": 50, "width": 350, "height": 170,
                 "minimized": False, "text": config}},
             "currentCostume": 0, "costumes": stage_costumes,
             "sounds": stage_sounds,
             "volume": 100, "layerOrder": 0, "tempo": 60,
             "videoTransparency": 50, "videoState": "on", "textToSpeechLanguage": None},
            {"isStage": False, "name": "Fade", "variables": {}, "lists": {},
             "broadcasts": {}, "blocks": fade_blocks, "comments": {},
             "currentCostume": 0, "costumes": [fade_costume], "sounds": [],
             "volume": 100, "layerOrder": 2, "visible": False,
             "x": 0, "y": 0, "size": 100, "direction": 90, "draggable": False,
             "rotationStyle": "all around"},
        ],
    }

    #  点地涟漪精灵：与第一章完全同构（build_prelude.py 的 Ripple/RippleDot）。
    #  收到 rip1 广播 → goto 点击处（pressX/pressY）→ 扩散淡出后隐藏。
    #  repeat 每次迭代让出一帧：Ripple 10 帧 ≈ 0.17s、RippleDot 5 帧。
    def _ripple_sprite(name, costume, size, times, dsize, dghost, layer, tag, y):
        blocks = {
            tag + "0": {"opcode": "event_whenbroadcastreceived", "next": tag + "1",
                        "parent": None, "inputs": {},
                        "fields": {"BROADCAST_OPTION": ["ripple", "rip1"]},
                        "shadow": False, "topLevel": True, "x": 60, "y": y},
            tag + "1": {"opcode": "motion_gotoxy", "next": tag + "2",
                        "parent": tag + "0",
                        "inputs": {"X": V_("pressX"), "Y": V_("pressY")},
                        "fields": {}, "shadow": False, "topLevel": False},
            tag + "2": {"opcode": "looks_show", "next": tag + "3",
                        "parent": tag + "1", "inputs": {}, "fields": {},
                        "shadow": False, "topLevel": False},
            tag + "3": {"opcode": "looks_setsizeto", "next": tag + "4",
                        "parent": tag + "2", "inputs": {"SIZE": NUM(size)},
                        "fields": {}, "shadow": False, "topLevel": False},
            tag + "4": {"opcode": "looks_seteffectto", "next": tag + "5",
                        "parent": tag + "3", "inputs": {"VALUE": NUM(0)},
                        "fields": {"EFFECT": ["GHOST", None]},
                        "shadow": False, "topLevel": False},
            tag + "5": {"opcode": "control_repeat", "next": tag + "8",
                        "parent": tag + "4",
                        "inputs": {"TIMES": [1, [6, str(times)]],
                                   "SUBSTACK": [2, tag + "6"]},
                        "fields": {}, "shadow": False, "topLevel": False},
            tag + "6": {"opcode": "looks_changesizeby", "next": tag + "7",
                        "parent": tag + "5", "inputs": {"CHANGE": NUM(dsize)},
                        "fields": {}, "shadow": False, "topLevel": False},
            tag + "7": {"opcode": "looks_changeeffectby", "next": None,
                        "parent": tag + "6", "inputs": {"CHANGE": NUM(dghost)},
                        "fields": {"EFFECT": ["GHOST", None]},
                        "shadow": False, "topLevel": False},
            tag + "8": {"opcode": "looks_hide", "next": None,
                        "parent": tag + "5", "inputs": {}, "fields": {},
                        "shadow": False, "topLevel": False},
        }
        return {"isStage": False, "name": name, "variables": {}, "lists": {},
                "broadcasts": {}, "blocks": blocks, "comments": {},
                "currentCostume": 0, "costumes": [costume], "sounds": [],
                "volume": 100, "layerOrder": layer, "visible": False,
                "x": 0, "y": 0, "size": 100, "direction": 90,
                "draggable": False, "rotationStyle": "all around"}

    project["targets"].append(
        _ripple_sprite("Ripple", RIPPLE_COSTUME, 58, 10, 25, 9, 4, "rp_", 200))
    project["targets"].append(
        _ripple_sprite("RippleDot", RIPPLE_DOT_COSTUME, 111, 5, 13, 19, 5, "rd_", 260))

    #  与第一章相同的音频角色：底噪有独立 soundBank / 音量，不和机关音挤在
  #  Stage。until-done 只让 Ambience 自己的脚本等待，播完立即续播。
    if ambience_sound is not None:
        ambience_blocks = {
            "au_flag": {"opcode": "event_whenflagclicked", "next": "au_vol",
                        "parent": None, "inputs": {}, "fields": {},
                        "shadow": False, "topLevel": True, "x": 60, "y": 60},
            "au_vol": {"opcode": "sound_setvolumeto", "next": "au_loop",
                       "parent": "au_flag", "inputs": {"VOLUME": NUM(100)},
                       "fields": {}, "shadow": False, "topLevel": False},
            "au_loop": {"opcode": "control_forever", "next": None,
                        "parent": "au_vol",
                        "inputs": {"SUBSTACK": [2, "au_play"]}, "fields": {},
                        "shadow": False, "topLevel": False},
            "au_play": {"opcode": "sound_playuntildone", "next": None,
                        "parent": "au_loop", "inputs": {"SOUND_MENU": [1, "au_menu"]},
                        "fields": {}, "shadow": False, "topLevel": False},
            "au_menu": {"opcode": "sound_sounds_menu", "next": None,
                        "parent": "au_play", "inputs": {},
                        "fields": {"SOUND_MENU": ["amb", None]},
                        "shadow": True, "topLevel": False},
        }
        project["targets"].append({
            "isStage": False, "name": "Ambience", "variables": {}, "lists": {},
            "broadcasts": {}, "blocks": ambience_blocks, "comments": {},
            "currentCostume": 0,
            "costumes": [{"name": "blank", "bitmapResolution": 1,
                          "dataFormat": "png", "assetId": blank_md5,
                          "md5ext": blank_md5 + ".png",
                          "rotationCenterX": W // 2, "rotationCenterY": H // 2}],
            "sounds": [ambience_sound], "volume": 100, "layerOrder": 3,
            "visible": False, "x": 0, "y": 0, "size": 100, "direction": 90,
            "draggable": False, "rotationStyle": "all around"})

    out = dest / "chapter.sb3"
    with zipfile.ZipFile(out, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("project.json", json.dumps(project))
        for name, data in asset_files.items():
            z.writestr(name, data)
    print("written", out, os.path.getsize(out), "bytes")
    print("meshes", len(order), "scale", cam_scale, "center", cam_center)
    print("order", order)


if __name__ == "__main__":
    target = sys.argv[1] if len(sys.argv) > 1 else "Intro Export"
    main(target)
