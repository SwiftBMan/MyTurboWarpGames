import json, zipfile, hashlib, os, math, re

import numpy as np

from mvpaths import BUILD as _BUILD, ASSETS, IL2CPP_ASSETS
from mvgeo import W, H, ASPECT, SCALE, CENTER, CAM_PITCH, CAM_YAW, CAM_Z, VIEW
import mvgeo
BUILD = str(_BUILD)
TMP = str(ASSETS)          # texturesUV.sb3 模板所在目录
OUT = os.path.join(BUILD, "prelude.sb3")

# ---------------------------------------------------------------- parameters
#  原版机关：立柱绕水平轴 (1,0,-4) 的世界 Z 轴上下翻转；轮盘固定在同一根轴上，
#  圆心 (1,0,-5.884)，与立柱共用同一个 Z 旋转（轮盘平面 = XY，转轴 = Z）。
PIVOT = (1.0, 0.0, -4.0)
HANDLE_PIVOT = (1.0, 0.0, -5.884)
NEAR, FAR = 1.0, 3.0
#  原版 Handle(796) 上挂的是 SphereCollider radius=3（Prelude Export.unity &2852），
#  世界半径 3 单位 -> 3 * mvgeo.PPU 舞台像素；触点落在球体投影圆内即可抓住。
GRAB_R = 3.0 * mvgeo.PPU
GRAB_R2 = GRAB_R * GRAB_R
TAP_MARGIN = (22.5 * mvgeo.PPU / 13.5) ** 2   # 原 480x360 舞台上的 22.5 px 容忍半径
SNAP_STEP = 90.0
WALK_SPEED = 3.0       # Prelude Export: CharacterLocomotion.characterVel
STAIR_SPEED = 1.0      # Prelude Export: CharacterLocomotion.stairSpeed
STAIR_SEG = 6
FPS = 60.0
#  终点摇镜：原版由 CameraLookAtPoint 触发 7 秒镜头动作（导出资产里只有时长，
#  没有关键帧），这里按「7 秒内缓慢把镜头抬高」还原，抬升量是拟合量。
PAN_DUR = 7.0
#  视空间 y ∈ [-1,1] 正好是一屏（背景板四角就在 ±1），所以这里 0.06 = 6% 屏高 ≈ 24 px。
PAN_Y = 0.06
#  背景板四角正好卡在屏幕边缘（gen_bg_obj.py 的 corners = ±1），深度 7 的远景位移
#  （1/8 × 0.06 = 3 px）会露出背景板边缘，所以背景按静止处理：镜头动、背景不动。
BG_PARALLAX = 0.0

#  提示文字在原版里是屏幕空间 UI：贴屏幕左下、两行左对齐。锚点由 ref 实测
#  （墨迹左缘 x=-90.4、底边 y=-83.1），提示块尺寸由 make_hints.py 写进 hint_layout.json。
_HL = json.load(open(os.path.join(BUILD, "hint_layout.json")))
HINT_MOVE_POS = tuple(_HL["sizes"]["hint_move"]["pos"])
HINT_ROT_POS = (100.0, 2.0)
#  提示图按 4 倍舞台分辨率出图，但 TurboWarp 里 sprite 的 bitmapResolution 只按 2 生效，
#  所以用 size=50 把 4 倍图缩回它该有的舞台尺寸。
HINT_SIZE = 50

MESHES = [                       # name, obj list, costume
    ("bg",     "bg.obj",     "bg_plate"),
    ("level",  "level.obj",  "tex0"),
    ("pool",   "pool.obj",   "tex1"),
    #  原生 UV + 原版图集：主体/终点平台/转台共用 Prelude_Mat 的图集，
    #  把手使用 Prelude_RotatorAnimated 的独立图集。
    ("rotor",  "rotor.obj",  "tex0"),
    ("handle", "handle.obj", "tex4"),
    #  艾达脚下投影：原版 Player/DropShadow 在 Start 里运行时生成 14 顶点软影网格，
    #  挂在 BaseLocomotion.shadow 上，每个刷子节点由 PosParentUpdate 贴地更新。
    #  这里等价成「一个贴地四边形 + 径向 alpha 贴图」。
    ("shadow", "shadow.obj", "shadow"),
]
SHADOW_SIZE = 1.86      # 世界单位直径：原版贴图半衰半径 0.16(UV)，要还原 ref 里 0.298 世界单位的软影半径
SHADOW_LIFT = 0.02      # 抬离地面，避免与水平刷子共面 z-fighting
SHADOW_ALPHA = 0.13     # 中心不透明度：ref 里地面 135 -> 118（约 13%）

# --- Ida: one billboard quad, the sprite frame is picked with a uv offset ----
IDA = json.load(open(os.path.join(BUILD, "ida_frames.json")))
IDA_STEP_U, IDA_STEP_V = IDA["stepU"], IDA["stepV"]
IDA_COLS = IDA["cols"]
NWALK = IDA["walkFrames"]        # walk frames per view bucket
NIDLE = IDA["idleFrames"]        # idle frames per view bucket
NVIEW = IDA["views"]             # yaw buckets in the atlas
IDLE_START = IDA["idleStart"]    # first idle frame slot
IDLE_SPAN = IDA.get("idleSpan", 2.083)   # 待机循环时长：Idle_6 全段 9.17 s
#  the walk route: one pre-sampled position per animation step
P = json.load(open(os.path.join(BUILD, "ida_path.json")))
DYN = json.load(open(os.path.join(BUILD, "dynamic_light.json")))
DYN_GROUPS, DYN_MATS = DYN["groups"], DYN["materials"]
P_PTS = P["points"]
NPTS = len(P_PTS)
# Prelude Export：Floor/WhiteBox/BridgeCrossed_Trigger 在 Unity (-1,1,0)，
# 目标是 Floor/WhiteBox/TopFlatBrush (-1,0.5,0)；导出到 GLB 只做 x 取反 -> (1,0.5,0)。
# 原版用 ProximityTrigger 判定“已过桥”，这里取离该刷子最近的路径采样点。
BRIDGE_TRIGGER = (1.0, 0.5, 0.0)
BRIDGE_END = min(range(NPTS),
                 key=lambda i: sum((P_PTS[i]["p"][k] - BRIDGE_TRIGGER[k]) ** 2
                                   for k in range(3))) + 1
# 最后一个「可点击 / 可见」的路线采样点 = 终点刷子；再往后是不动的收尾采样。
LAST_VIS = max(i + 1 for i, p in enumerate(P_PTS) if p.get("vis", True))

# Walk_2.anim 是 0.333s 一个完整步循环；原版 characterVel=3 -> 一个循环走 1.0 单位。
# 按这个距离分配帧相位，动画推进和位移就严格同步，脚不再打滑。
WALK_CYCLE = WALK_SPEED * 0.3333333
FR_PER_STEP = NWALK * P["step"] / WALK_CYCLE   # animation frames per path sample
IDA_ZOOM = 1.0
# 出生朝向：场景里 Player 的旋转是绕 Y -90°，模型正面 +Z_unity（转过来 = +x 关卡坐标），
# 也就是 bucket 0 —— ref1/2/3 三张原版截图里她起手就是这个姿势（帽子朝右上）。
SPAWN_VIEW = 0
# 竖直公告板的深度补偿：沿“物体指向相机”的方向移动，正交投影下屏幕位置不变。
# 实测 0.6 世界单位可消除楼梯和柱子处的平面相交，同时仍保留更远前景的遮挡。
IDA_DEPTH = 0.6

#  screen projection of every route sample -> tap picking in the runtime
IDA_SHIFT = np.asarray(VIEW[2]) * IDA_DEPTH
stage_xy = mvgeo.stage_xy


# 轮盘圆心（抓取点）与立柱枢轴分开：拖动角度绕枢轴算
HANDLE_SCREEN = stage_xy(HANDLE_PIVOT)
PIVOT_SCREEN = stage_xy(PIVOT)

# 原版 Rotatable / NotchedSlider 参数（Prelude Export.unity + Rotatable..ctor 常量）：
#   snapAngle=90, maxRotationSpeed=1080, limitRotation=0,
#   notchedSlider: interval=90, damping=1, notchForce=360, wrap 0..360,
#   捕获阈值 360 / 选择阈值 35 / 吸附容差 interval*0.01 / 边角反弹 0.3，
#   固定子步 1/120s；dragHistory.historyTime=0.2。
MAX_ROT_SPEED = 1080.0
NOTCH_STEP = 90.0
SUB_DT = 1.0 / 120.0
SUBSTEP_MAX = 4          # 展开份数：一帧最多跑 4 个 1/120 s 子步
CAPTURE_VEL = 360.0
SELECT_VEL = 35.0
SETTLE_POS = 0.9
NOTCH_FORCE = 360.0
NOTCH_DAMP = 1.0
EDGE_BOUNCE = 0.3
HISTORY_T = 0.2

#  RotatorHandle.StartDrag 的拖拽平面：法线 = 旋转轴(世界 Z)，取点 =
#  本组件 GameObject 上 SphereCollider 的 center 经 TransformPoint 得到的世界坐标，
#  也就是轮盘圆心（Handle 的 transform 位置）—— 不是立柱枢轴。
_det = VIEW[0][0] * VIEW[1][1] - VIEW[0][1] * VIEW[1][0]
_scl = 1.0 / mvgeo.PPU
_rc = sum(VIEW[0][i] * CENTER[i] for i in range(3)) - VIEW[0][2] * HANDLE_PIVOT[2]
_uc = sum(VIEW[1][i] * CENTER[i] for i in range(3)) - VIEW[1][2] * HANDLE_PIVOT[2]
KX = (round((_rc * VIEW[1][1] - VIEW[0][1] * _uc) / _det, 5),
      round(_scl * VIEW[1][1] / _det, 6), round(-_scl * VIEW[0][1] / _det, 6))
KY = (round((VIEW[0][0] * _uc - _rc * VIEW[1][0]) / _det, 5),
      round(-_scl * VIEW[1][0] / _det, 6), round(_scl * VIEW[0][0] / _det, 6))


# 屏幕拾取表：make_path.py 把 level/plate/rotor 的朝上刷子面投影到舞台像素，
# 每个格子里存「最近的路线采样点 + 横向偏移」。这样点落在可行走面上的任意位置都能走，
# 而不是只在中心线附近的一圈内有效（原版点的是刷子面的碰撞体）。
_PICK = P["pick"]
GRID = _PICK["grid"]
GW, GH = _PICK["gw"], _PICK["gh"]
GPICK_I = _PICK["i"]
GPICK_T = _PICK["t"]
SX = [stage_xy(p["p"])[0] for p in P_PTS]
SY = [stage_xy(p["p"])[1] for p in P_PTS]
VIS = [1 if p.get("vis", True) else 0 for p in P_PTS]

def read_lines(path):
    with open(path, encoding="utf-8") as f:
        return [ln.rstrip("\n") for ln in f]

# ---------------------------------------------------------------- scenes
#  整包是「多场景容器」：舞台变量 scene 决定这一帧画哪个场景。
#    scene = 0  封面 LevelSelect（静态 diorama，点任意处进第一章）
#    scene = 1  Prelude 第一章（原有全部玩法）
#  每个场景自带一套几何 / 贴图 / 相机；几何都是世界坐标，靠 modelToWorld 的
#  S*T(-CENTER) 与共用的 worldToView 投影到屏幕，所以切换场景只需要换一组矩阵。
CV = json.load(open(os.path.join(BUILD, "cover_manifest.json"), encoding="utf-8"))
CV_SCALE = CV["camera"]["scale"]
CV_CENTER = tuple(CV["camera"]["center"])
#  封面的近远裁剪面与第一章取并集，两场景共用同一个正交投影。
NEAR_ALL = min(NEAR, CV["camera"]["near"])
FAR_ALL = max(FAR, CV["camera"]["far"])
CV_MESHES = CV["meshes"]

# ---------------------------------------------------------------- assets
asset_files = {}
#  Stage 默认背景是白底：3D 初始化完成前会白闪一下（贴图还没上传）。
#  换成与雾光背景同色的深蓝底，加载期就直接是最终底色。
from PIL import Image as _Im
_io = __import__("io")
_buf = _io.BytesIO()
_Im.new("RGB", (W, H), (3, 24, 32)).save(_buf, "PNG")
BLANK_PNG = _buf.getvalue()
BLANK_MD5 = hashlib.md5(BLANK_PNG).hexdigest()
asset_files[BLANK_MD5 + ".png"] = BLANK_PNG
stage_costumes = [{"name": "", "bitmapResolution": 1, "dataFormat": "png",
                   "assetId": BLANK_MD5, "md5ext": BLANK_MD5 + ".png",
                   "rotationCenterX": W // 2, "rotationCenterY": H // 2}]
for name in ("tex0", "tex1", "tex4", "ida", "bg_plate"):
    data = open(os.path.join(BUILD, name + ".png"), "rb").read()
    md5 = hashlib.md5(data).hexdigest()
    asset_files[md5 + ".png"] = data
    stage_costumes.append({"name": name, "bitmapResolution": 2, "dataFormat": "png",
                           "assetId": md5, "md5ext": md5 + ".png",
                           "rotationCenterX": 0, "rotationCenterY": 0})
#  封面场景的图集：塔体/台座/投影/两张天空板 + 10 个关卡徽记。
for _cm in CV_MESHES:
    data = open(os.path.join(BUILD, _cm["texture"] + ".png"), "rb").read()
    md5 = hashlib.md5(data).hexdigest()
    asset_files[md5 + ".png"] = data
    stage_costumes.append({"name": _cm["texture"], "bitmapResolution": 2,
                           "dataFormat": "png", "assetId": md5,
                           "md5ext": md5 + ".png",
                           "rotationCenterX": 0, "rotationCenterY": 0})

#  脚下投影：原版 Custom/ShadowShader 片元是
#      out = mix(vec4(1), tex * 顶点色, 顶点色.a)
#  再与场景做乘法混合（白=不变、暗=压暗）。这里用等价的 alpha 混合写法：
#  颜色取黑、alpha = 1 - 贴图亮度，于是 dst*(1-alpha) = dst*亮度 —— 结果完全一致，
#  而投影的形状/衰减直接来自原版 CharacterShadow.png，不再是自画的径向衰减。
#  唯一保留的拟合量是整体强度 SHADOW_ALPHA（按原版截图地面压暗量度量）。
_shadow_src = _Im.open(str(IL2CPP_ASSETS / "Texture2D" / "CharacterShadow.png")).convert("RGB")
_lum = np.asarray(_shadow_src, dtype=np.float64).mean(2) / 255.0
_k = float((1.0 - _lum).max()) or 1.0
_alpha = np.clip((1.0 - _lum) / _k * SHADOW_ALPHA, 0.0, 1.0)
_zeros = np.zeros_like(_alpha)
_blob = _Im.fromarray(np.dstack([_zeros, _zeros, _zeros, _alpha * 255.0]).astype(np.uint8), "RGBA")
_blob.save(os.path.join(BUILD, "shadow.png"), "PNG")
open(os.path.join(BUILD, "shadow.obj"), "w", newline="\n").write("\n".join([
    "v -0.5 0.0 -0.5 1 1 1",
    "v -0.5 0.0  0.5 1 1 1",
    "v  0.5 0.0  0.5 1 1 1",
    "v  0.5 0.0 -0.5 1 1 1",
    "vt 0.0 0.0", "vt 0.0 1.0", "vt 1.0 1.0", "vt 1.0 0.0",
    "f 1/1 2/2 3/3", "f 1/1 3/3 4/4",
]) + "\n")
_sdata = open(os.path.join(BUILD, "shadow.png"), "rb").read()
_smd5 = hashlib.md5(_sdata).hexdigest()
asset_files[_smd5 + ".png"] = _sdata
stage_costumes.append({"name": "shadow", "bitmapResolution": 2, "dataFormat": "png",
                       "assetId": _smd5, "md5ext": _smd5 + ".png",
                       "rotationCenterX": 0, "rotationCenterY": 0})

import wave as _wave
sounds = []
# 原版 Ida/Footstep/Default 与 Ida/Footstep/Stairs：各 6 个采样。
for prefix, stem in (("step", "mv_sock_foot"), ("stair", "mv_sock_stairs")):
    for i in range(1, 7):
        name = "%s%d" % (prefix, i)
        path = IL2CPP_ASSETS / "Resources" / "ida" / "socksteps" / ("%s%02d.wav" % (stem, i))
        data = open(path, "rb").read()
        md5 = hashlib.md5(data).hexdigest()
        asset_files[md5 + ".wav"] = data
        with _wave.open(str(path)) as wf:
            nframes, rate = wf.getnframes(), wf.getframerate()
        sounds.append({"name": name, "assetId": md5, "dataFormat": "wav",
                       "rate": rate, "sampleCount": nframes, "md5ext": md5 + ".wav"})
# 原版机关：World/Instruments/Harp，chordName=Prelude，和弦音为 0/2/4/7。
for semi in (0, 2, 4, 7):
    name = "harp%d" % semi
    path = IL2CPP_ASSETS / "Resources" / "world" / "instruments" / "harp" / ("%02d-Harp.wav" % semi)
    data = open(path, "rb").read()
    md5 = hashlib.md5(data).hexdigest()
    asset_files[md5 + ".wav"] = data
    with _wave.open(str(path)) as wf:
        nframes, rate = wf.getnframes(), wf.getframerate()
    sounds.append({"name": name, "assetId": md5, "dataFormat": "wav",
                   "rate": rate, "sampleCount": nframes, "md5ext": md5 + ".wav"})

#  注意：原版转轮盘只发竖琴音符，没有落停音、也没有持续旋转轰鸣：
#  Rotator 的 MoverAudio 是 motionType=3(RotateInteractive) + overrideEvents=1，
#  反编译分支里只 PostEvent "<audioEvent>_<半音>"（见 MoverAudio__UpdateValue），
#  PlayStopSound 只有 AutoRotator 会调用；World/Movers/Global/Rotating/Auto 那套
#  preset 也仅在 overrideEvents==0 时才套用，本关不会播。

# 原版 PreludeAmbience 根事件的 fadeInTime=2 已用 ffmpeg 烘进文件，
# 运行时不再做线性淡入近似；环境音改用 PCM WAV 才能无缝循环。
MUSIC_SOUNDS = []
for name, fn, fmt in (("prelude_music", "prelude_music.mp3", "mp3"),
                      ("prelude_amb", "prelude_amb.wav", "wav")):
    path = os.path.join(BUILD, fn)
    data = open(path, "rb").read()
    md5 = hashlib.md5(data).hexdigest()
    asset_files[md5 + "." + fmt] = data
    if fmt == "wav":
        with _wave.open(path) as wf:
            rate, nsamples = wf.getframerate(), wf.getnframes()
    else:
        rate, nsamples = 48000, 2326897
    MUSIC_SOUNDS.append({"name": name, "assetId": md5, "dataFormat": fmt,
                         "rate": rate, "sampleCount": nsamples,
                         "md5ext": md5 + "." + fmt})


import io as _io2
import math as _math

#  全屏黑幕（开场淡入）与点地涟漪的素材
def _png_asset(name, img):
    buf = _io2.BytesIO()
    img.save(buf, "PNG")
    data = buf.getvalue()
    md5 = hashlib.md5(data).hexdigest()
    asset_files[md5 + ".png"] = data
    return {"name": name, "bitmapResolution": 2, "dataFormat": "png",
            "assetId": md5, "md5ext": md5 + ".png",
            "rotationCenterX": img.width // 2, "rotationCenterY": img.height // 2}


FADE_COSTUME = _png_asset("fade_black", _Im.new("RGB", (2 * W, 2 * H), (0, 0, 0)))
# 原版落点是刷子上的世界空间粒子，躺在地面上；正交相机俯角 35.264° 把它压成
# 竖轴 = sin(35.264°) = 0.577 的椭圆，所以贴图直接画成椭圆，别再在画面上是个正圆。
_SQ = _math.sin(_math.radians(CAM_PITCH))
_ring = _Im.new("RGBA", (64, 64), (0, 0, 0, 0))
_rp = _ring.load()
for _y in range(64):
    for _x in range(64):
        _d = _math.hypot(_x - 31.5, (_y - 31.5) / _SQ)
        _a = max(0.0, min(1.0, (1.0 - abs(_d - 26.0) / 3.2)))
        _rp[_x, _y] = (232, 240, 246, int(235 * _a * _a))
RIPPLE_COSTUME = _png_asset("ripple", _ring)
# 原版 NavIndicator 落点是「中心亮点 + 外扩光环」两层（ref2 截图可见），
# 光环比艾达略高（≈1.6 倍身高），亮点直径约 1.9 个舞台像素/世界单位。
_dot = _Im.new("RGBA", (64, 64), (0, 0, 0, 0))
_dp = _dot.load()
for _y in range(64):
    for _x in range(64):
        _d = _math.hypot(_x - 31.5, (_y - 31.5) / _SQ)
        _a = max(0.0, min(1.0, 1.0 - _d / 15.0))
        _dp[_x, _y] = (255, 255, 255, int(235 * _a * _a))
RIPPLE_DOT_COSTUME = _png_asset("ripple_dot", _dot)


def costume_entry(name, fn, res=2):
    data = open(os.path.join(BUILD, fn), "rb").read()
    md5 = hashlib.md5(data).hexdigest()
    asset_files[md5 + ".png"] = data
    from PIL import Image
    w, h = Image.open(os.path.join(BUILD, fn)).size
    return {"name": name, "bitmapResolution": res, "dataFormat": "png",
            "assetId": md5, "md5ext": md5 + ".png",
            "rotationCenterX": w // 2, "rotationCenterY": h // 2}


#  把手「禁用态」网格：与 handle.obj 同形同 UV，只把顶点色压暗。
#  原版 AxisDragger.Update 在 AllowDrag()=false 时给子 Animator 换状态、
#  并把发光材质参数 GlowDecrease 到 0（Dragger._glowAmount，2/s）。这里用一张
#  预烘焙的暗色网格切换，避免运行时 setMeshTexture（坑位 D3）。
_HDIM = 0.45
_hd = read_lines(os.path.join(BUILD, "handle.obj"))
_hout = []
for _ln in _hd:
    if _ln.startswith("v "):
        _p = _ln.split()
        _r, _g, _b = float(_p[4]), float(_p[5]), float(_p[6])
        _ln = "v %s %s %s %.4f %.4f %.4f" % (_p[1], _p[2], _p[3],
                                             _r * _HDIM, _g * _HDIM, _b * _HDIM)
    _hout.append(_ln)
open(os.path.join(BUILD, "handle_dim.obj"), "w", newline="\n").write(
    "\n".join(_hout) + "\n")
MESHES.append(("handle_dim", "handle_dim.obj", "tex4"))


# ---------------------------------------------------------------- helpers
B = {}

def blk(bid, opcode, **kw):
    b = {"opcode": opcode, "next": kw.get("next"), "parent": kw.get("parent"),
         "inputs": kw.get("inputs", {}), "fields": kw.get("fields", {}),
         "shadow": kw.get("shadow", False), "topLevel": kw.get("topLevel", False)}
    if "x" in kw:
        b["x"] = kw["x"]; b["y"] = kw["y"]
    B[bid] = b
    return bid

NUM = lambda v: [1, [4, str(v)]]
STR = lambda v: [1, [10, str(v)]]
ANG = lambda v: [1, [8, str(v)]]
VAR = lambda vid: [3, [12, vid, vid], [4, "0"]]

prev = None

def cmd(bid, opcode, **kw):
    global prev
    blk(bid, opcode, **kw)
    link_cmd(bid)
    return bid

def link_cmd(bid):
    global prev
    B[bid]["parent"] = prev
    B[prev]["next"] = bid
    prev = bid

class Seq:
    def __init__(self, parent, slot):
        self.parent = parent
        self.slot = slot
        self.last = None

    def add(self, bid):
        if self.last is None:
            B[self.parent]["inputs"][self.slot] = [2, bid]
            B[bid]["parent"] = self.parent
        else:
            B[self.last]["next"] = bid
            B[bid]["parent"] = self.last
        self.last = bid
        return bid

def seq_in(parent, slot):
    return Seq(parent, slot)

def C(seq, bid, opcode, **kw):
    blk(bid, opcode, **kw)
    seq.add(bid)
    return bid

LOOP = None

def il(bid, opcode, **kw):
    blk(bid, opcode, **kw)
    LOOP.add(bid)
    return bid

def EX(bid, opcode, parent, inputs=None, fields=None):
    blk(bid, opcode, inputs=inputs or {}, fields=fields or {})
    B[bid]["parent"] = parent
    return [2, bid]

def setvar(bid, vid, value, parent):
    blk(bid, "data_setvariableto", inputs={"VALUE": value},
        fields={"VARIABLE": [vid, vid]})
    B[bid]["parent"] = parent
    return bid

def binop(bid, op, a, b, parent):
    return EX(bid, op, parent, {"NUM1": a, "NUM2": b})

def abs_mouse(bid, axis, centre, parent):
    return EX(bid, "operator_mathop", parent, {
        "NUM": EX(bid + "_sub", "operator_subtract", bid, {
            "NUM1": EX(bid + "_m", "sensing_mouse" + axis, bid + "_sub"),
            "NUM2": [1, [4, str(centre)]]})
    }, {"OPERATOR": ["abs", None]})

def item(bid, lst, index, parent):
    blk(bid, "data_itemoflist", inputs={"INDEX": index},
        fields={"LIST": [lst, lst]})
    B[bid]["parent"] = parent
    return [2, bid]

def dist2(bid, parent, idx):
    # (mx - sx[i])^2 + (my - sy[i])^2, mx/my are variables (cheap to repeat)
    a1 = EX(bid + "_dx1", "operator_subtract", bid + "_mx", {
        "NUM1": VAR("mx"), "NUM2": item(bid + "_ix1", "sx", idx, bid + "_dx1")})
    a2 = EX(bid + "_dx2", "operator_subtract", bid + "_mx", {
        "NUM1": VAR("mx"), "NUM2": item(bid + "_ix2", "sx", idx, bid + "_dx2")})
    b1 = EX(bid + "_dy1", "operator_subtract", bid + "_my", {
        "NUM1": VAR("my"), "NUM2": item(bid + "_iy1", "sy", idx, bid + "_dy1")})
    b2 = EX(bid + "_dy2", "operator_subtract", bid + "_my", {
        "NUM1": VAR("my"), "NUM2": item(bid + "_iy2", "sy", idx, bid + "_dy2")})
    return EX(bid + "_add", "operator_add", parent, {
        "NUM1": EX(bid + "_mx", "operator_multiply", bid + "_add", {"NUM1": a1, "NUM2": a2}),
        "NUM2": EX(bid + "_my", "operator_multiply", bid + "_add", {"NUM1": b1, "NUM2": b2})})

def var_set(bid, vid, value, parent):
    return setvar(bid, vid, value, parent)

# ---------------------------------------------------------------- setup
flag = blk("flag", "event_whenflagclicked", topLevel=True, x=60, y=60)
prev = "flag"

INIT = [
    ("scene", 0), ("cvPress", 0),
    ("angleId", 0), ("dragging", 0), ("snapping", 0), ("frameDt", 0),
    ("camPX", 0), ("camPY", 0), ("panT", 0), ("panF", 0), ("panE", 0),
    ("lastPhi", 0), ("phi", 0), ("dphi", 0), ("rotSpeed", 0),
    ("svgVel", 0), ("svgV1", 0), ("svgV2", 0), ("svgF", 0),
    ("svgHold", 0), ("svgTgt", 0), ("svgDir", 1), ("svgStat", 0),
    ("svgN", 0), ("svgNear", 0), ("svgT", 0), ("svgA", 0), ("subDt", 0),
    ("rotAligned", 0), ("hF", 0), ("lastIdaMoved", 0), ("lastRotMoved", 0),
    ("hMoveVal", 0), ("hRotVal", 0), ("hMoveT", 0), ("hRotT", 0),
    ("hMoveDir", 0), ("hRotDir", 0),
    ("idaI", 1), ("idaDirI", 1), ("idaDirEff", 0), ("idaTarget", 1),
    ("idaMoving", 0), ("idaBase", SPAWN_VIEW * NWALK), ("idaIdle", 0), ("idaSlot", 0),
    ("uvSlotId", -1), ("stepN", 2),
    ("prevDown", 0), ("hasMoved", 0), ("atGate", 0), ("gateT", 0),
    ("pressX", 0), ("pressY", 0), ("ended", 0), ("rotLock", 0),
    ("idaT", 0), ("idaT0", 0), ("idaT1", 0), ("idaI0", 1),
    ("idaRamp", 1), ("idaFrac", 0),
    ("lastAngleRot", 0), ("noteNPos", 0), ("lastNoteNotch", 0),
    ("pickBest", 1), ("pickD", 999999), ("pickI", 1),
]
for vid, val in INIT:
    cmd("init_" + vid, "data_setvariableto", inputs={"VALUE": NUM(val)},
        fields={"VARIABLE": [vid, vid]})

#  3D 画布默认按舞台分辨率渲染再放大 -> 画面发糊。用 2 倍分辨率 + 抗锯齿，
#  边缘才和原版一样干净；竖屏舞台 805 高，3 倍会到 2415（超 2048 更容易掉帧），
#  2 倍 = 960x1610，像素量与原来的 480x360 三倍画布相同。
cmd("aa_reset", "xeltallivSimple3D_resetEverythingWithAntialias",
    inputs={"ANTIALIAS": [1, [10, "true"]]})
cmd("cs_res", "xeltallivSimple3D_setCanvasSize",
    inputs={"X": NUM(2 * W), "Y": NUM(2 * H)},
    fields={"SIZE": ["resolution", None]})

cmd("c1", "xeltallivSimple3D_clearColor",
    inputs={"RED": NUM("0.045"), "GREEN": NUM("0.100"), "BLUE": NUM("0.115"), "ALPHA": NUM("1")})

for i, (mesh, obj, tex) in enumerate(MESHES):
    cmd("cm%d" % i, "xeltallivSimple3D_createMesh", inputs={"NAME": STR(mesh)})
    cmd("im%d" % i, "xeltallivSimple3D_setMeshFromFile",
        inputs={"NAME": STR(mesh)},
        fields={"FILETYPE": ["obj mtl", None], "SRCLIST": [obj, None]})

cmd("cm_ida", "xeltallivSimple3D_createMesh", inputs={"NAME": STR("ida")})
cmd("im_ida", "xeltallivSimple3D_setMeshFromFile",
    inputs={"NAME": STR("ida")},
    fields={"FILETYPE": ["obj mtl", None], "SRCLIST": ["ida.obj", None]})

#  封面场景的网格：静态 diorama，一次装载后不再改顶点。
for _cm in CV_MESHES:
    cmd("ccm_" + _cm["name"], "xeltallivSimple3D_createMesh",
        inputs={"NAME": STR("cover_" + _cm["name"])})
    cmd("cim_" + _cm["name"], "xeltallivSimple3D_setMeshFromFile",
        inputs={"NAME": STR("cover_" + _cm["name"])},
        fields={"FILETYPE": ["obj mtl", None], "SRCLIST": [_cm["obj"], None]})

for mesh in ("rotor", "handle", "handle_dim"):
    cmd("bu_" + mesh, "xeltallivSimple3D_setBufferUsageHint",
        inputs={"NAME": STR(mesh)}, fields={"USAGE": ["frequently fully", None]})

for i, (mesh, obj, tex) in enumerate(MESHES):
    blk("tf%d" % i, "xeltallivSimple3D_textureFromCostume")
    blk("cost%d" % i, "looks_costume", fields={"COSTUME": [tex, None]}, shadow=True)
    B["tf%d" % i]["inputs"]["NAME"] = [1, "cost%d" % i]
    B["cost%d" % i]["parent"] = "tf%d" % i
    #  贴图导入设置（.meta）：Prelude.png Point/Clamp/无 mip；把手 Bilinear/Repeat/无 mip；
    #  光池 Bilinear/Clamp/有 mip。
    wrap = "repeat" if tex == "tex4" else "clamp to edge"
    filter_mode = "pixelated" if tex == "tex0" else "blurred"
    blk("tx%d" % i, "xeltallivSimple3D_setMeshTexture",
        inputs={"NAME": STR(mesh), "TEXTURE": [2, "tf%d" % i]},
        fields={"WRAP": [wrap, None], "FILTER": [filter_mode, None]})
    B["tf%d" % i]["parent"] = "tx%d" % i
    link_cmd("tx%d" % i)
    if tex == "tex1":
        # 原版 PreludeLightPool：Bilinear + mipmap，即 LINEAR_MIPMAP_NEAREST。
        cmd("mip%d" % i, "xeltallivSimple3D_setMeshTextureMipmap",
            inputs={"NAME": STR(mesh)},
            fields={"MIPMAPPING": ["sharp transitions", None]})

#  原版引擎默认背面剔除。Simple3D 的 drawMesh 默认两面都画，会把关卡底部
#  朝下的面也投出来；以前是手工删面（_cull_down），但转子/把手转过 90° 后
#  那些面会变成可见面。这里直接打开背面剔除，与原版一致。
for _cm in ("level", "pool", "rotor", "handle", "handle_dim"):
    cmd("cu_" + _cm, "xeltallivSimple3D_setMeshCulling",
        inputs={"NAME": STR(_cm)}, fields={"CULLING": ["back faces", None]})

#  封面网格的贴图 / 剔除 / 混合，全部照原版材质设置：
#    tower/ped/icon_*  Bilinear，bga/bgb Point；混合按材质 shader 的 Blend 模式。
def _tex_filter(name):
    """按原版 TextureImporter 的 filterMode（0=Point / 1=Bilinear）选 Simple3D 过滤。"""
    path = os.path.join(str(IL2CPP_ASSETS), "Texture2D", name + ".png.meta")
    mode = int(re.search(r"filterMode: (\d)", open(path, encoding="utf-8",
                                                   errors="replace").read()).group(1))
    return "pixelated" if mode == 0 else "blurred"


for _cm in CV_MESHES:
    _n = _cm["name"]
    blk("ctf_" + _n, "xeltallivSimple3D_textureFromCostume")
    blk("ccost_" + _n, "looks_costume", fields={"COSTUME": [_cm["texture"], None]},
        shadow=True)
    B["ctf_" + _n]["inputs"]["NAME"] = [1, "ccost_" + _n]
    B["ccost_" + _n]["parent"] = "ctf_" + _n
    blk("ctx_" + _n, "xeltallivSimple3D_setMeshTexture",
        inputs={"NAME": STR("cover_" + _n), "TEXTURE": [2, "ctf_" + _n]},
        fields={"WRAP": ["clamp to edge", None],
                "FILTER": [_tex_filter(_cm["texture_src"]), None]})
    B["ctf_" + _n]["parent"] = "ctx_" + _n
    link_cmd("ctx_" + _n)
    cmd("ccu_" + _n, "xeltallivSimple3D_setMeshCulling",
        inputs={"NAME": STR("cover_" + _n)},
        fields={"CULLING": ["back faces" if _cm["cull"] else "nothing", None]})
    if _cm["blend"] != "default":
        cmd("cbd_" + _n, "xeltallivSimple3D_setMeshBlending",
            inputs={"NAME": STR("cover_" + _n)},
            fields={"BLENDING": [_cm["blend"], None]})

blk("itf", "xeltallivSimple3D_textureFromCostume")
blk("icost", "looks_costume", fields={"COSTUME": ["ida", None]}, shadow=True)
B["itf"]["inputs"]["NAME"] = [1, "icost"]
B["icost"]["parent"] = "itf"
blk("itx", "xeltallivSimple3D_setMeshTexture",
    inputs={"NAME": STR("ida"), "TEXTURE": [2, "itf"]},
    fields={"WRAP": ["clamp to edge", None], "FILTER": ["blurred", None]})
B["itf"]["parent"] = "itx"
link_cmd("itx")

cmd("wu", "control_wait_until", inputs={})
B["wu"]["inputs"]["CONDITION"] = [2, "notall"]

# 等待所有 mesh 的贴图加载完成（两个场景的全部网格；mesh 数量可变）
_ALL_MESH = [m[0] for m in MESHES] + [m["name"] for m in CV_MESHES]
_acc = "mi0"
_p = "notall"
for _i in range(1, len(_ALL_MESH)):
    _cur = "or%d" % _i
    blk(_cur, "operator_or", inputs={"OPERAND1": [2, _acc], "OPERAND2": [2, "mi%d" % _i]})
    _acc = _cur
blk("notall", "operator_not", inputs={"OPERAND": [2, _acc]})
B["notall"]["parent"] = "wu"
for _i in range(len(_ALL_MESH) - 1, 0, -1):
    B["or%d" % _i]["parent"] = _p
    _p = "or%d" % _i
for _i, _mesh in enumerate(_ALL_MESH):
    _info_name = ("cover_" + _mesh) if _i >= len(MESHES) else _mesh
    blk("mi%d" % _i, "xeltallivSimple3D_meshInfo",
        inputs={"NAME": STR(_info_name)}, fields={"PROP": ["texture is loading", None]})
    B["mi%d" % _i]["parent"] = "or%d" % _i if _i > 0 else "or1"

cmd("wui", "control_wait_until", inputs={})
B["wui"]["inputs"]["CONDITION"] = [2, "noti"]
blk("noti", "operator_not", inputs={"OPERAND": [2, "mii"]})
blk("mii", "xeltallivSimple3D_meshInfo",
    inputs={"NAME": STR("ida")},
    fields={"PROP": ["texture is loading", None]})
B["noti"]["parent"] = "wui"
B["mii"]["parent"] = "noti"

#  原版在关卡开始渲染的那一刻才从 Idle_6 的 0 秒起播；绿旗到首帧之间要等
#  贴图上传（约 1.5 s），待机计时若照走，首帧就会停在低头/转头的中段姿势上，
#  看起来像出生朝向不对。这里在首帧前把待机相位归零。
cmd("idl0", "data_setvariableto", inputs={"VALUE": NUM(0)},
    fields={"VARIABLE": ["idaIdle", "idaIdle"]})

# camera: fixed orthographic isometric view
cmd("s_proj", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["viewToProjected", None]})
cmd("p_proj", "xeltallivSimple3D_matStartWithOrthographic",
    inputs={"NEAR": NUM(NEAR_ALL), "FAR": NUM(FAR_ALL)})
cmd("s_view", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["worldToView", None]})
cmd("p_id", "xeltallivSimple3D_matStartWithIdentity")
cmd("p_mv", "xeltallivSimple3D_matMove", inputs={"X": NUM(0), "Y": NUM(0), "Z": NUM(CAM_Z)})
cmd("p_rx", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_PITCH)},
    fields={"AXIS": ["X", None]})
cmd("p_ry", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_YAW)},
    fields={"AXIS": ["Y", None]})

# ---------------------------------------------------------------- forever loop
blk("forever", "control_forever", inputs={"SUBSTACK": [2, None]})
B["forever"]["parent"] = prev
B[prev]["next"] = "forever"
LOOP = seq_in("forever", "SUBSTACK")

#  注意：清屏不在帧首，而是挪到「开画之前」（见 draw 段）。Scratch 的
#  repeat / repeat_until 每圈都会让出一帧，如果先清屏再让出，那些让出的帧就是
#  「已清屏、还没画」的空白帧 —— 表现就是整层关卡一闪一闪（拖轮盘、吸附时最明显）。
C(LOOP, "fdt", "data_setvariableto",
  inputs={"VALUE": EX("fdt_v", "operator_subtract", "fdt", {
      "NUM1": EX("fdt_t", "sensing_timer", "fdt_v"),
      "NUM2": VAR("fpsLast")})},
  fields={"VARIABLE": ["frameDt", "frameDt"]})

# --- 场景分流：scene=0 封面 / scene=1 第一章 ---------------------------------
#  切场景时画面上是黑幕（Fade 角色），所以这里只需要保证「同一帧只画一个场景」，
#  两个分支各自携带自己的几何、相机与输入；舞台其余部分（fdt、淡入淡出）共用。
C(LOOP, "cv_if", "control_if")
B["cv_if"]["inputs"]["CONDITION"] = EX("cv_eq", "operator_equals", "cv_if", {
    "OPERAND1": VAR("scene"), "OPERAND2": NUM(0)})
COVER_LOOP = seq_in("cv_if", "SUBSTACK")


def emit_cover(seq):
    """封面帧：静态 diorama + 点任意处进第一章。

    相机与第一章只差 SCALE/CENTER（原版两张场景的相机旋转逐元素相同），
    几何全部是世界坐标，所以这里重设一次 worldToView 与 modelToWorld 即可。
    """
    global LOOP
    saved = LOOP
    LOOP = seq
    #  清屏紧贴开画，理由同第一章：让出的帧上仍是上一帧完整画面。
    il("cvclr", "xeltallivSimple3D_clear", inputs={})
    B["cvclr"]["inputs"]["LAYERS"] = [1, "cv_menu_clr"]
    blk("cv_menu_clr", "xeltallivSimple3D_menu_clearLayers",
        fields={"clearLayers": ["color and depth", None]}, shadow=True)
    B["cv_menu_clr"]["parent"] = "cvclr"

    il("cv_vs", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["worldToView", None]})
    il("cv_vi", "xeltallivSimple3D_matStartWithIdentity")
    il("cv_vm", "xeltallivSimple3D_matMove",
       inputs={"X": NUM(0), "Y": NUM(0), "Z": NUM(CAM_Z)})
    il("cv_vx", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_PITCH)},
       fields={"AXIS": ["X", None]})
    il("cv_vy", "xeltallivSimple3D_matRotate", inputs={"ANGLE": ANG(CAM_YAW)},
       fields={"AXIS": ["Y", None]})

    #  模型矩阵 = S_cover * T(-CENTER_cover)；顶点本身就是世界坐标。
    il("cv_ms", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["modelToWorld", None]})
    il("cv_mi", "xeltallivSimple3D_matStartWithIdentity")
    il("cv_msc", "xeltallivSimple3D_matScale",
       inputs={"X": NUM(CV_SCALE), "Y": NUM(CV_SCALE), "Z": NUM(CV_SCALE)})
    il("cv_mmv", "xeltallivSimple3D_matMove",
       inputs={"X": NUM(-CV_CENTER[0]), "Y": NUM(-CV_CENTER[1]), "Z": NUM(-CV_CENTER[2])})
    #  绘制顺序 = 原版渲染顺序：天空板 -> 地面投影（乘法） -> 塔体/台座 -> 徽记（加法）。
    for _cm in CV_MESHES:
        il("cv_dm_" + _cm["name"], "xeltallivSimple3D_drawMesh",
           inputs={"NAME": STR("cover_" + _cm["name"])})

    #  点击任意处 -> 交给 Fade 角色做黑场切换（原版点的是第一章门户图标）。
    il("cv_in", "control_if")
    B["cv_in"]["inputs"]["CONDITION"] = EX("cv_in_and", "operator_and", "cv_in", {
        "OPERAND1": [2, "cv_in_down"],
        "OPERAND2": EX("cv_in_eq", "operator_equals", "cv_in_and", {
            "OPERAND1": VAR("cvPress"), "OPERAND2": NUM(0)})})
    blk("cv_in_down", "sensing_mousedown", parent="cv_in_and")
    _in = seq_in("cv_in", "SUBSTACK")
    C(_in, "cv_in_set", "data_setvariableto", inputs={"VALUE": NUM(1)},
      fields={"VARIABLE": ["cvPress", "cvPress"]})
    C(_in, "cv_in_fire", "event_broadcast",
      inputs={"BROADCAST_INPUT": [1, [11, "chap1", "chp1"]]})
    il("cv_out", "control_if")
    B["cv_out"]["inputs"]["CONDITION"] = EX("cv_out_not", "operator_not", "cv_out", {
        "OPERAND": [2, "cv_out_down"]})
    blk("cv_out_down", "sensing_mousedown", parent="cv_out_not")
    C(seq_in("cv_out", "SUBSTACK"), "cv_out_set", "data_setvariableto",
      inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["cvPress", "cvPress"]})
    LOOP = saved


emit_cover(COVER_LOOP)

C(LOOP, "pl_if", "control_if")
B["pl_if"]["inputs"]["CONDITION"] = EX("pl_eq", "operator_equals", "pl_if", {
    "OPERAND1": VAR("scene"), "OPERAND2": NUM(1)})
LOOP = seq_in("pl_if", "SUBSTACK")

# --- 终点摇镜：到终点后 7 秒内把视空间 Y 缓慢抬高（ease-out） -------------
C(LOOP, "pan_if", "control_if")
B["pan_if"]["inputs"]["CONDITION"] = EX("pan_c", "operator_and", "pan_if", {
    "OPERAND1": VAR("ended"),
    "OPERAND2": EX("pan_lt", "operator_lt", "pan_c", {
        "OPERAND1": VAR("panT"), "OPERAND2": NUM(PAN_DUR)})})
PAN = seq_in("pan_if", "SUBSTACK")
C(PAN, "pan_t", "data_setvariableto",
  inputs={"VALUE": EX("pan_ta", "operator_add", "pan_t", {
      "NUM1": VAR("panT"), "NUM2": VAR("frameDt")})},
  fields={"VARIABLE": ["panT", "panT"]})
C(PAN, "pan_f", "data_setvariableto",
  inputs={"VALUE": EX("pan_fd", "operator_divide", "pan_f", {
      "NUM1": VAR("panT"), "NUM2": NUM(PAN_DUR)})},
  fields={"VARIABLE": ["panF", "panF"]})
C(PAN, "pan_fc", "control_if")
B["pan_fc"]["inputs"]["CONDITION"] = EX("pan_fce", "operator_gt", "pan_fc", {
    "OPERAND1": VAR("panF"), "OPERAND2": NUM(1)})
C(seq_in("pan_fc", "SUBSTACK"), "pan_fs", "data_setvariableto",
  inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["panF", "panF"]})
#  ease-out：e = f * (2 - f)
C(PAN, "pan_e", "data_setvariableto",
  inputs={"VALUE": EX("pan_em", "operator_multiply", "pan_e", {
      "NUM1": VAR("panF"),
      "NUM2": EX("pan_es", "operator_subtract", "pan_em", {
          "NUM1": NUM(2), "NUM2": VAR("panF")})})},
  fields={"VARIABLE": ["panE", "panE"]})
C(PAN, "pan_y", "data_setvariableto",
  inputs={"VALUE": EX("pan_ym", "operator_multiply", "pan_y", {
      "NUM1": VAR("panE"), "NUM2": NUM(PAN_Y)})},
  fields={"VARIABLE": ["camPY", "camPY"]})

# --- 1. pointer: hold near the handle to rotate, short tap to walk ----------
#  rotLock = 艾达当前所在采样点属于机关立柱（DragSample.g）。
#  原版 Abstrakt：CharacterNavDetector.IsCharacterPresent 判断「角色当前刷子是不是
#  Rotator 的子节点」，是则 Draggable.AllowDrag() 返回 false —— 站在机关上不许转。
C(LOOP, "rl_set", "data_setvariableto",
  inputs={"VALUE": item("rl_it", "pg", VAR("idaI"), "rl_set")},
  fields={"VARIABLE": ["rotLock", "rotLock"]})
#  AxisDragger.Update：AllowDrag 变 false 的瞬间 CancelDrag，然后走正常吸附流程
C(LOOP, "rl_cancel", "control_if")
B["rl_cancel"]["inputs"]["CONDITION"] = EX("rl_and", "operator_and", "rl_cancel", {
    "OPERAND1": EX("rl_dr", "operator_equals", "rl_and", {
        "OPERAND1": VAR("dragging"), "OPERAND2": NUM(1)}),
    "OPERAND2": EX("rl_lk", "operator_equals", "rl_and", {
        "OPERAND1": VAR("rotLock"), "OPERAND2": NUM(1)})})
RLC = seq_in("rl_cancel", "SUBSTACK")
C(RLC, "rl_c1", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["dragging", "dragging"]})
C(RLC, "rl_c2", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["snapping", "snapping"]})
C(RLC, "rl_c3", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["svgVel", "svgVel"]})
C(RLC, "rl_c4", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["svgStat", "svgStat"]})
C(RLC, "rl_c5", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["svgHold", "svgHold"]})
C(RLC, "rl_c6", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["svgDir", "svgDir"]})
C(RLC, "rl_c7", "data_setvariableto",
  inputs={"VALUE": EX("rl_c7r", "operator_round", "rl_c7", {
      "NUM": EX("rl_c7d", "operator_divide", "rl_c7r", {
          "NUM1": VAR("angle"), "NUM2": NUM(NOTCH_STEP)})})},
  fields={"VARIABLE": ["svgTgt", "svgTgt"]})

C(LOOP, "if_down", "control_if_else")
#  到达终点后 TouchHandler.DisableInput：轮盘与点击全部失效
B["if_down"]["inputs"]["CONDITION"] = EX("m_down", "operator_and", "if_down", {
    "OPERAND1": EX("m_dn", "sensing_mousedown", "m_down"),
    "OPERAND2": EX("m_end", "operator_equals", "m_down", {
        "OPERAND1": VAR("ended"), "OPERAND2": NUM(0)})})

#   pressed
PL = seq_in("if_down", "SUBSTACK")
C(PL, "if_edge", "control_if")
B["if_edge"]["inputs"]["CONDITION"] = EX(
    "eq_press0", "operator_equals", "if_edge",
    {"OPERAND1": VAR("prevDown"), "OPERAND2": NUM(0)})
PE = seq_in("if_edge", "SUBSTACK")
C(PE, "prs_x", "data_setvariableto",
  inputs={"VALUE": EX("prs_mx", "sensing_mousex", "prs_x")},
  fields={"VARIABLE": ["pressX", "pressX"]})
C(PE, "prs_y", "data_setvariableto",
  inputs={"VALUE": EX("prs_my", "sensing_mousey", "prs_y")},
  fields={"VARIABLE": ["pressY", "pressY"]})
C(PE, "prs_dx", "data_setvariableto",
  inputs={"VALUE": EX("prs_dxv", "operator_subtract", "prs_dx", {
      "NUM1": EX("prs_mx2", "sensing_mousex", "prs_dxv"),
      "NUM2": NUM(HANDLE_SCREEN[0])})},
  fields={"VARIABLE": ["dx", "dx"]})
C(PE, "prs_dy", "data_setvariableto",
  inputs={"VALUE": EX("prs_dyv", "operator_subtract", "prs_dy", {
      "NUM1": EX("prs_my2", "sensing_mousey", "prs_dyv"),
      "NUM2": NUM(HANDLE_SCREEN[1])})},
  fields={"VARIABLE": ["dy", "dy"]})
#  Draggable.AllowDrag()：dragEnabled && !(lockWhenCharacterPresent && 角色在机关上)
C(PE, "prs_near", "control_if")
B["prs_near"]["inputs"]["CONDITION"] = EX(
    "near", "operator_and", "prs_near",
    {"OPERAND1": EX("near_lt", "operator_lt", "near", {
        "OPERAND1": EX("near_d2", "operator_add", "near_lt", {
            "NUM1": EX("near_m1", "operator_multiply", "near_d2", {
                "NUM1": VAR("dx"), "NUM2": VAR("dx")}),
            "NUM2": EX("near_m2", "operator_multiply", "near_d2", {
                "NUM1": VAR("dy"), "NUM2": VAR("dy")})}),
        "OPERAND2": NUM(GRAB_R2)}),
     "OPERAND2": EX("near_lock", "operator_equals", "near", {
         "OPERAND1": VAR("rotLock"), "OPERAND2": NUM(0)})})
PN = seq_in("prs_near", "SUBSTACK")
C(PN, "pn1", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["dragging", "dragging"]})
C(PN, "pn2", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["snapping", "snapping"]})
C(PN, "pn3", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["rotSpeed", "rotSpeed"]})


def emit_phi(seq, tag):
    """当前鼠标点反投到轮盘平面，phi=atan2(命中点-轮心)，单位度。

    正交相机下视线只与平面 z=HANDLE_PIVOT.z 交于一点，所以 wx/wy 是屏幕坐标的
    仿射函数；这与原版 RotatorHandle.DragLever 的射线求交结果一致。
    """
    C(seq, tag + "_wx", "data_setvariableto",
      inputs={"VALUE": EX(tag + "wxa", "operator_add", tag + "_wx", {
          "NUM1": NUM(KX[0]),
          "NUM2": EX(tag + "wxb", "operator_add", tag + "wxa", {
              "NUM1": EX(tag + "wx1", "operator_multiply", tag + "wxb", {
                  "NUM1": NUM(KX[1]),
                  "NUM2": EX(tag + "mx", "sensing_mousex", tag + "wx1")}),
              "NUM2": EX(tag + "wx2", "operator_multiply", tag + "wxb", {
                  "NUM1": NUM(KX[2]),
                  "NUM2": EX(tag + "my", "sensing_mousey", tag + "wx2")})})})},
      fields={"VARIABLE": ["wx", "wx"]})
    C(seq, tag + "_wy", "data_setvariableto",
      inputs={"VALUE": EX(tag + "wya", "operator_add", tag + "_wy", {
          "NUM1": NUM(KY[0]),
          "NUM2": EX(tag + "wyb", "operator_add", tag + "wya", {
              "NUM1": EX(tag + "wy1", "operator_multiply", tag + "wyb", {
                  "NUM1": NUM(KY[1]),
                  "NUM2": EX(tag + "mx2", "sensing_mousex", tag + "wy1")}),
              "NUM2": EX(tag + "wy2", "operator_multiply", tag + "wyb", {
                  "NUM1": NUM(KY[2]),
                  "NUM2": EX(tag + "my2", "sensing_mousey", tag + "wy2")})})})},
      fields={"VARIABLE": ["wy", "wy"]})
    C(seq, tag + "_dx", "data_setvariableto",
      inputs={"VALUE": EX(tag + "dxa", "operator_subtract", tag + "_dx", {
          "NUM1": VAR("wx"), "NUM2": NUM(HANDLE_PIVOT[0])})},
      fields={"VARIABLE": ["dx", "dx"]})
    C(seq, tag + "_gx", "control_if")
    B[tag + "_gx"]["inputs"]["CONDITION"] = EX(tag + "gx", "operator_lt", tag + "_gx", {
        "OPERAND1": EX(tag + "ax", "operator_mathop", tag + "gx", {"NUM": VAR("dx")},
                       {"OPERATOR": ["abs", None]}),
        "OPERAND2": NUM("0.000001")})
    C(seq_in(tag + "_gx", "SUBSTACK"), tag + "_gxs", "data_setvariableto",
      inputs={"VALUE": NUM("0.000001")}, fields={"VARIABLE": ["dx", "dx"]})
    C(seq, tag + "_dy", "data_setvariableto",
      inputs={"VALUE": EX(tag + "dya", "operator_subtract", tag + "_dy", {
          "NUM1": VAR("wy"), "NUM2": NUM(HANDLE_PIVOT[1])})},
      fields={"VARIABLE": ["dy", "dy"]})
    C(seq, tag + "_at", "data_setvariableto",
      inputs={"VALUE": EX(tag + "ata", "operator_mathop", tag + "_at", {
          "NUM": EX(tag + "atd", "operator_divide", tag + "ata", {
              "NUM1": VAR("dy"), "NUM2": VAR("dx")})},
          {"OPERATOR": ["atan", None]})},
      fields={"VARIABLE": ["phi", "phi"]})
    C(seq, tag + "_q", "control_if")
    B[tag + "_q"]["inputs"]["CONDITION"] = EX(tag + "qq", "operator_lt", tag + "_q", {
        "OPERAND1": VAR("dx"), "OPERAND2": NUM(0)})
    C(seq_in(tag + "_q", "SUBSTACK"), tag + "_qs", "data_setvariableto",
      inputs={"VALUE": EX(tag + "qsa", "operator_add", tag + "_qs", {
          "NUM1": VAR("phi"), "NUM2": NUM(180)})},
      fields={"VARIABLE": ["phi", "phi"]})


def wrap180(bid, parent, make):
    """把角度差折算到 (-180,180]，等价于 Unity Mathf.DeltaAngle 的取短弧。

    make(bid, parent) 会被调用两次：同一个表达式要分别接在使用处和 round 前，
    Scratch 的积木块不能有两个父级。
    """
    return EX(bid, "operator_subtract", parent, {
        "NUM1": make(bid + "_o", bid),
        "NUM2": EX(bid + "_m", "operator_multiply", bid, {
            "NUM1": NUM(360),
            "NUM2": EX(bid + "_r", "operator_round", bid + "_m", {
                "NUM": EX(bid + "_d", "operator_divide", bid + "_r", {
                    "NUM1": make(bid + "_i", bid + "_d"), "NUM2": NUM(360)})})})})


def delta_phi(bid, parent):
    return wrap180(bid, parent, lambda b, p: EX(b, "operator_subtract", p, {
        "NUM1": VAR("phi"), "NUM2": VAR("lastPhi")}))


emit_phi(PN, "pn")
#  RotatorHandle.CalcInitialPushAngle：按下瞬间朝手指方向补一个 ≤5° 的起手推角
C(PN, "pn4", "data_setvariableto",
  inputs={"VALUE": wrap180("pnw", "pn4", lambda b, p: EX(
      b, "operator_subtract", p, {"NUM1": VAR("phi"), "NUM2": VAR("angle")}))},
  fields={"VARIABLE": ["dphi", "dphi"]})
C(PN, "pn5", "control_if")
B["pn5"]["inputs"]["CONDITION"] = EX("pn5c", "operator_gt", "pn5", {
    "OPERAND1": VAR("dphi"), "OPERAND2": NUM(5)})
C(seq_in("pn5", "SUBSTACK"), "pn5s", "data_setvariableto",
  inputs={"VALUE": NUM(5)}, fields={"VARIABLE": ["dphi", "dphi"]})
C(PN, "pn6", "control_if")
B["pn6"]["inputs"]["CONDITION"] = EX("pn6c", "operator_lt", "pn6", {
    "OPERAND1": VAR("dphi"), "OPERAND2": NUM(-5)})
C(seq_in("pn6", "SUBSTACK"), "pn6s", "data_setvariableto",
  inputs={"VALUE": NUM(-5)}, fields={"VARIABLE": ["dphi", "dphi"]})
C(PN, "pn7", "data_setvariableto",
  inputs={"VALUE": EX("pn7a", "operator_add", "pn7", {
      "NUM1": VAR("angle"), "NUM2": VAR("dphi")})},
  fields={"VARIABLE": ["angle", "angleId"]})
C(PN, "pn8", "data_setvariableto", inputs={"VALUE": VAR("phi")},
  fields={"VARIABLE": ["lastPhi", "lastPhi"]})

#   while dragging: 轮盘跟着手指走（绝对角度 = 命中点相对轮心的方位角）
C(PL, "drag_if", "control_if")
B["drag_if"]["inputs"]["CONDITION"] = EX(
    "eq_drag0", "operator_equals", "drag_if",
    {"OPERAND1": VAR("dragging"), "OPERAND2": NUM(1)})
DR = seq_in("drag_if", "SUBSTACK")
emit_phi(DR, "dg")
#  dphi = 本帧手指扫过的角度（取短弧），再由 ApplyIntendedAngle 限速到 1080°/s
C(DR, "dg1", "data_setvariableto",
  inputs={"VALUE": delta_phi("dg1w", "dg1")},
  fields={"VARIABLE": ["dphi", "dphi"]})
C(DR, "dg2", "data_setvariableto", inputs={"VALUE": VAR("phi")},
  fields={"VARIABLE": ["lastPhi", "lastPhi"]})
C(DR, "dg3", "control_if")
B["dg3"]["inputs"]["CONDITION"] = EX("dg3c", "operator_gt", "dg3", {
    "OPERAND1": VAR("dphi"),
    "OPERAND2": EX("dg3m", "operator_multiply", "dg3c", {
        "NUM1": NUM(MAX_ROT_SPEED), "NUM2": VAR("frameDt")})})
C(seq_in("dg3", "SUBSTACK"), "dg3s", "data_setvariableto",
  inputs={"VALUE": EX("dg3sm", "operator_multiply", "dg3s", {
      "NUM1": NUM(MAX_ROT_SPEED), "NUM2": VAR("frameDt")})},
  fields={"VARIABLE": ["dphi", "dphi"]})
C(DR, "dg4", "control_if")
B["dg4"]["inputs"]["CONDITION"] = EX("dg4c", "operator_lt", "dg4", {
    "OPERAND1": VAR("dphi"),
    "OPERAND2": EX("dg4m", "operator_multiply", "dg4c", {
        "NUM1": NUM(-MAX_ROT_SPEED), "NUM2": VAR("frameDt")})})
C(seq_in("dg4", "SUBSTACK"), "dg4s", "data_setvariableto",
  inputs={"VALUE": EX("dg4sm", "operator_multiply", "dg4s", {
      "NUM1": NUM(-MAX_ROT_SPEED), "NUM2": VAR("frameDt")})},
  fields={"VARIABLE": ["dphi", "dphi"]})
C(DR, "dg5", "data_setvariableto",
  inputs={"VALUE": EX("dg5a", "operator_add", "dg5", {
      "NUM1": VAR("angle"), "NUM2": VAR("dphi")})},
  fields={"VARIABLE": ["angle", "angleId"]})
#  拖动角速度（°/s）：落停音按它分 soft/med/hard
C(DR, "dg6", "data_setvariableto",
  inputs={"VALUE": EX("dg6d", "operator_divide", "dg6", {
      "NUM1": EX("dg6a", "operator_mathop", "dg6d", {"NUM": VAR("dphi")},
                 {"OPERATOR": ["abs", None]}),
      "NUM2": VAR("frameDt")})},
  fields={"VARIABLE": ["rotSpeed", "rotSpeed"]})
#  DragHistory.AddDatum：只保留最近 0.2s 的 (时间, 角度) 样本
C(DR, "dh_t", "data_addtolist", inputs={"ITEM": EX("dh_tv", "sensing_timer", "dh_t")},
  fields={"LIST": ["dht", "dht"]})
C(DR, "dh_a", "data_addtolist", inputs={"ITEM": VAR("angle")},
  fields={"LIST": ["dha", "dha"]})
C(DR, "dh_tr", "control_repeat_until")
B["dh_tr"]["inputs"]["CONDITION"] = EX("dh_c", "operator_or", "dh_tr", {
    "OPERAND1": EX("dh_c1", "operator_lt", "dh_c", {
        "OPERAND1": EX("dh_cn", "data_lengthoflist", "dh_c1", None,
                       {"LIST": ["dht", "dht"]}),
        "OPERAND2": NUM(2)}),
    "OPERAND2": EX("dh_c2", "operator_gt", "dh_c", {
        "OPERAND1": item("dh_i1", "dht", NUM(1), "dh_c2"),
        "OPERAND2": EX("dh_c3", "operator_subtract", "dh_c2", {
            "NUM1": EX("dh_c4", "sensing_timer", "dh_c3"),
            "NUM2": NUM(HISTORY_T)})})})
DHD = seq_in("dh_tr", "SUBSTACK")
C(DHD, "dh_d1", "data_deleteoflist", inputs={"INDEX": NUM(1)},
  fields={"LIST": ["dht", "dht"]})
C(DHD, "dh_d2", "data_deleteoflist", inputs={"INDEX": NUM(1)},
  fields={"LIST": ["dha", "dha"]})

C(PL, "set_prev", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["prevDown", "prevDown"]})

#   released
RL = seq_in("if_down", "SUBSTACK2")
C(RL, "rel_if", "control_if")
B["rel_if"]["inputs"]["CONDITION"] = EX(
    "eq_prev1", "operator_and", "rel_if",
    {"OPERAND1": EX("rel_p1", "operator_equals", "eq_prev1", {
        "OPERAND1": VAR("prevDown"), "OPERAND2": NUM(1)}),
     "OPERAND2": EX("rel_e0", "operator_equals", "eq_prev1", {
        "OPERAND1": VAR("ended"), "OPERAND2": NUM(0)})})
RE = seq_in("rel_if", "SUBSTACK")
C(RE, "rel_drag", "control_if_else")
B["rel_drag"]["inputs"]["CONDITION"] = EX(
    "eq_drag1", "operator_equals", "rel_drag",
    {"OPERAND1": VAR("dragging"), "OPERAND2": NUM(1)})
RD = seq_in("rel_drag", "SUBSTACK")
C(RD, "rd1", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["dragging", "dragging"]})
#  DragHistory.DecayMomentum：松手速度 = 最近 0.2s 内的平均角速度
C(RD, "rd_len", "data_setvariableto",
  inputs={"VALUE": EX("rd_lenv", "data_lengthoflist", "rd_len", None,
                      {"LIST": ["dht", "dht"]})},
  fields={"VARIABLE": ["svgN", "svgN"]})
C(RD, "rd_vel", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["svgVel", "svgVel"]})
C(RD, "rd_calc", "control_if")
B["rd_calc"]["inputs"]["CONDITION"] = EX("rd_calcg", "operator_gt", "rd_calc", {
    "OPERAND1": VAR("svgN"), "OPERAND2": NUM(1)})
RC = seq_in("rd_calc", "SUBSTACK")
C(RC, "rd_t2", "data_setvariableto",
  inputs={"VALUE": item("rd_t2i", "dht", VAR("svgN"), "rd_t2")},
  fields={"VARIABLE": ["svgT", "svgT"]})
C(RC, "rd_a2", "data_setvariableto",
  inputs={"VALUE": item("rd_a2i", "dha", VAR("svgN"), "rd_a2")},
  fields={"VARIABLE": ["svgA", "svgA"]})
C(RC, "rd_span", "control_if")
B["rd_span"]["inputs"]["CONDITION"] = EX("rd_spang", "operator_gt", "rd_span", {
    "OPERAND1": EX("rd_spand", "operator_subtract", "rd_spang", {
        "NUM1": VAR("svgT"), "NUM2": item("rd_span1", "dht", NUM(1), "rd_spand")}),
    "OPERAND2": NUM("0.001")})
C(seq_in("rd_span", "SUBSTACK"), "rd_vsets", "data_setvariableto",
  inputs={"VALUE": EX("rd_vd", "operator_divide", "rd_vsets", {
      "NUM1": EX("rd_vn", "operator_subtract", "rd_vd", {
          "NUM1": VAR("svgA"), "NUM2": item("rd_vna", "dha", NUM(1), "rd_vn")}),
      "NUM2": EX("rd_vdd", "operator_subtract", "rd_vd", {
          "NUM1": VAR("svgT"), "NUM2": item("rd_vdda", "dht", NUM(1), "rd_vdd")})})},
  fields={"VARIABLE": ["svgVel", "svgVel"]})
C(RD, "rd_clr1", "data_deletealloflist", fields={"LIST": ["dht", "dht"]})
C(RD, "rd_clr2", "data_deletealloflist", fields={"LIST": ["dha", "dha"]})
C(RD, "rd3", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["snapping", "snapping"]})
C(RD, "rd_stat", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["svgStat", "svgStat"]})
#  NotchedSlider.Start：松手速度低于捕获阈值就直接锁定最近档位
C(RD, "rd_cap", "control_if_else")
B["rd_cap"]["inputs"]["CONDITION"] = EX("rd_capc", "operator_lt", "rd_cap", {
    "OPERAND1": EX("rd_capv", "operator_mathop", "rd_capc", {"NUM": VAR("svgVel")},
                   {"OPERATOR": ["abs", None]}),
    "OPERAND2": NUM(CAPTURE_VEL)})
RCAP = seq_in("rd_cap", "SUBSTACK")
C(RCAP, "rd_cap1", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["svgHold", "svgHold"]})
C(RCAP, "rd_cap2", "data_setvariableto",
  inputs={"VALUE": EX("rd_cap2r", "operator_round", "rd_cap2", {
      "NUM": EX("rd_cap2d", "operator_divide", "rd_cap2r", {
          "NUM1": VAR("angle"), "NUM2": NUM(NOTCH_STEP)})})},
  fields={"VARIABLE": ["svgTgt", "svgTgt"]})
#  dir = sign(notchPos - pos)，Unity Mathf.Sign 在 0 处返回 1
C(RCAP, "rd_dir", "data_setvariableto",
  inputs={"VALUE": EX("rd_dirs", "operator_subtract", "rd_dir", {
      "NUM1": NUM(1),
      "NUM2": EX("rd_dirm", "operator_multiply", "rd_dirs", {
          "NUM1": NUM(2),
          "NUM2": EX("rd_dirl", "operator_lt", "rd_dirm", {
              "OPERAND1": EX("rd_dirv", "operator_subtract", "rd_dirl", {
                  "NUM1": EX("rd_dirn", "operator_multiply", "rd_dirv", {
                      "NUM1": VAR("svgTgt"), "NUM2": NUM(NOTCH_STEP)}),
                  "NUM2": VAR("angle")}),
              "OPERAND2": NUM(0)})})})},
  fields={"VARIABLE": ["svgDir", "svgDir"]})
C(seq_in("rd_cap", "SUBSTACK2"), "rd_cap3", "data_setvariableto",
  inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["svgHold", "svgHold"]})

#   a release that did not drag the wheel is a tap
RT = seq_in("rel_drag", "SUBSTACK2")
C(RT, "tap_if", "control_if")
B["tap_if"]["inputs"]["CONDITION"] = EX(
    "tap_true", "operator_equals", "tap_if",
    {"OPERAND1": NUM(1), "OPERAND2": NUM(1)})
TAP = seq_in("tap_if", "SUBSTACK")

#   screen-position -> route sample lookup grid (built offline)
C(TAP, "pk1", "data_setvariableto",
  inputs={"VALUE": EX("pk1_f", "operator_mathop", "pk1", {
      "NUM": EX("pk1_d", "operator_divide", "pk1_f", {
          "NUM1": EX("pk1_a", "operator_add", "pk1_d", {
              "NUM1": EX("pk1_mx", "sensing_mousex", "pk1_a"),
              "NUM2": NUM(W / 2)}),
          "NUM2": NUM(GRID)})},
      {"OPERATOR": ["floor", None]})},
  fields={"VARIABLE": ["pickI", "pickI"]})
C(TAP, "pk2", "control_if")
B["pk2"]["inputs"]["CONDITION"] = EX("pk2_lt", "operator_lt", "pk2",
    {"OPERAND1": VAR("pickI"), "OPERAND2": NUM(0)})
C(seq_in("pk2", "SUBSTACK"), "pk3", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["pickI", "pickI"]})
C(TAP, "pk4", "control_if")
B["pk4"]["inputs"]["CONDITION"] = EX("pk4_gt", "operator_gt", "pk4",
    {"OPERAND1": VAR("pickI"), "OPERAND2": NUM(GW - 1)})
C(seq_in("pk4", "SUBSTACK"), "pk5", "data_setvariableto", inputs={"VALUE": NUM(GW - 1)},
  fields={"VARIABLE": ["pickI", "pickI"]})
C(TAP, "pk6", "data_setvariableto",
  inputs={"VALUE": EX("pk6_f", "operator_mathop", "pk6", {
      "NUM": EX("pk6_d", "operator_divide", "pk6_f", {
          "NUM1": EX("pk6_a", "operator_add", "pk6_d", {
              "NUM1": EX("pk6_my", "sensing_mousey", "pk6_a"),
              "NUM2": NUM(H / 2)}),
          "NUM2": NUM(GRID)})},
      {"OPERATOR": ["floor", None]})},
  fields={"VARIABLE": ["pickRow", "pickRow"]})
C(TAP, "pk7", "control_if")
B["pk7"]["inputs"]["CONDITION"] = EX("pk7_lt", "operator_lt", "pk7",
    {"OPERAND1": VAR("pickRow"), "OPERAND2": NUM(0)})
C(seq_in("pk7", "SUBSTACK"), "pk8", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["pickRow", "pickRow"]})
C(TAP, "pk9", "control_if")
B["pk9"]["inputs"]["CONDITION"] = EX("pk9_gt", "operator_gt", "pk9",
    {"OPERAND1": VAR("pickRow"), "OPERAND2": NUM(GH - 1)})
C(seq_in("pk9", "SUBSTACK"), "pk10", "data_setvariableto", inputs={"VALUE": NUM(GH - 1)},
  fields={"VARIABLE": ["pickRow", "pickRow"]})
C(TAP, "pk11", "data_setvariableto",
  inputs={"VALUE": EX("pk11_a", "operator_add", "pk11", {
      "NUM1": EX("pk11_m", "operator_multiply", "pk11_a", {
          "NUM1": VAR("pickRow"), "NUM2": NUM(GW)}),
      "NUM2": EX("pk11_c", "operator_add", "pk11_a", {
          "NUM1": VAR("pickI"), "NUM2": NUM(1)})})},
  fields={"VARIABLE": ["pickI", "pickI"]})
C(TAP, "hit_if", "control_if")
B["hit_if"]["inputs"]["CONDITION"] = EX(
    "hit_gt", "operator_gt", "hit_if",
    {"OPERAND1": item("hit_i", "gpicki", VAR("pickI"), "hit_gt"),
     "OPERAND2": NUM(0)})
HI = seq_in("hit_if", "SUBSTACK")
#  记录起点，横向偏移在行走过程中按弧长线性插值到目标值
C(HI, "hi0a", "data_setvariableto",
  inputs={"VALUE": VAR("idaT")}, fields={"VARIABLE": ["idaT0", "idaT0"]})
C(HI, "hi0b", "data_setvariableto",
  inputs={"VALUE": VAR("idaI")}, fields={"VARIABLE": ["idaI0", "idaI0"]})
#  点哪就沿路径走到最近的采样点，不做横向偏移：人物始终走在路径中心线上。
C(HI, "hi0c", "data_setvariableto",
  inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["idaT1", "idaT1"]})
C(HI, "hi1", "data_setvariableto",
  inputs={"VALUE": item("hi_i", "gpicki", VAR("pickI"), "hi1")},
  fields={"VARIABLE": ["idaTarget", "idaTarget"]})
#  横向偏移只允许在「目标所在的那条折线段」内生效（原版是逐块刷子面移动，
#  偏移属于落点那块面）。否则点一个远处靠边的格子，整条路都会斜着漂出路面。
C(HI, "hi_ramp", "control_if_else")
B["hi_ramp"]["inputs"]["CONDITION"] = EX("hi_ramp_c", "operator_gt", "hi_ramp",
    {"OPERAND1": VAR("idaTarget"), "OPERAND2": VAR("idaI")})
HRF = seq_in("hi_ramp", "SUBSTACK")
C(HRF, "hi_ramp_f", "data_setvariableto",
  inputs={"VALUE": item("hi_ramp_i", "pss", VAR("idaTarget"), "hi_ramp_f")},
  fields={"VARIABLE": ["idaRamp", "idaRamp"]})
C(HRF, "hi_ramp_c1", "control_if")
B["hi_ramp_c1"]["inputs"]["CONDITION"] = EX("hi_ramp_c1e", "operator_lt", "hi_ramp_c1",
    {"OPERAND1": VAR("idaRamp"), "OPERAND2": VAR("idaI")})
C(seq_in("hi_ramp_c1", "SUBSTACK"), "hi_ramp_c1s", "data_setvariableto",
  inputs={"VALUE": VAR("idaI")}, fields={"VARIABLE": ["idaRamp", "idaRamp"]})
HRB = seq_in("hi_ramp", "SUBSTACK2")
C(HRB, "hi_ramp_r", "data_setvariableto",
  inputs={"VALUE": item("hi_ramp_ri", "pse", VAR("idaTarget"), "hi_ramp_r")},
  fields={"VARIABLE": ["idaRamp", "idaRamp"]})
C(HRB, "hi_ramp_c2", "control_if")
B["hi_ramp_c2"]["inputs"]["CONDITION"] = EX("hi_ramp_c2e", "operator_gt", "hi_ramp_c2",
    {"OPERAND1": VAR("idaRamp"), "OPERAND2": VAR("idaI")})
C(seq_in("hi_ramp_c2", "SUBSTACK"), "hi_ramp_c2s", "data_setvariableto",
  inputs={"VALUE": VAR("idaI")}, fields={"VARIABLE": ["idaRamp", "idaRamp"]})
C(HI, "hi2", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["idaMoving", "idaMoving"]})
C(HI, "hi3", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["hasMoved", "hasMoved"]})
#  点地涟漪：原版点桥面会有一圈软环扩散
C(HI, "hi_rip", "event_broadcast",
  inputs={"BROADCAST_INPUT": [1, [11, "ripple", "rip1"]]})

C(RE, "rel_prev", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["prevDown", "prevDown"]})

# --- 2. 转台吸附：原版 NotchedSlider 的 1/120s 固定子步物理 -------------------
#  AdvanceFixed(dt)：档位弹簧(notchForce=360°/s²) + 阻尼(damping=1/s)，
#  越过目标档位时速度乘 0.3(edgeBounce)，速度小于 35°/s 且落在 0.9° 容差内才停住。
def sign_expr(bid, parent, make):
    """Unity Mathf.Sign：x >= 0 -> 1，x < 0 -> -1（0 也算正）。"""
    return EX(bid, "operator_subtract", parent, {
        "NUM1": NUM(1),
        "NUM2": EX(bid + "_m", "operator_multiply", bid, {
            "NUM1": NUM(2),
            "NUM2": EX(bid + "_l", "operator_lt", bid + "_m", {
                "OPERAND1": make(bid + "_x", bid + "_l"), "OPERAND2": NUM(0)})})})


def notch_pos(bid, parent, tgt_var):
    return EX(bid, "operator_multiply", parent, {
        "NUM1": VAR(tgt_var), "NUM2": NUM(NOTCH_STEP)})


C(LOOP, "if_snap", "control_if_else")
B["if_snap"]["inputs"]["CONDITION"] = EX(
    "eq_snap1", "operator_equals", "if_snap",
    {"OPERAND1": VAR("snapping"), "OPERAND2": NUM(1)})

SN = seq_in("if_snap", "SUBSTACK")
C(SN, "svg_n", "data_setvariableto",
  inputs={"VALUE": EX("svg_nr", "operator_round", "svg_n", {
      "NUM": EX("svg_nd", "operator_multiply", "svg_nr", {
          "NUM1": VAR("frameDt"), "NUM2": NUM(120)})})},
  fields={"VARIABLE": ["svgN", "svgN"]})
#  掉帧时最多补 8 个子步，避免一次卡住（66ms 的物理量）
C(SN, "svg_ncap", "control_if")
B["svg_ncap"]["inputs"]["CONDITION"] = EX("svg_ncapc", "operator_gt", "svg_ncap", {
    "OPERAND1": VAR("svgN"), "OPERAND2": NUM(8)})
C(seq_in("svg_ncap", "SUBSTACK"), "svg_ncaps", "data_setvariableto",
  inputs={"VALUE": NUM(SUBSTEP_MAX)}, fields={"VARIABLE": ["svgN", "svgN"]})
#  Scratch 的 repeat 每圈都会让出一帧，子步数只能在「这一帧」里跑完；
#  所以一个子步的时长取 frameDt/svgN（≈1/120s），否则物理会慢成 1/4 速，
#  表现就是轮盘吸附一顿一顿、还拖很久。上限 1/60 防止掉帧时弹簧炸掉。
C(SN, "svg_nmin", "control_if")
B["svg_nmin"]["inputs"]["CONDITION"] = EX("svg_nminc", "operator_lt", "svg_nmin", {
    "OPERAND1": VAR("svgN"), "OPERAND2": NUM(1)})
C(seq_in("svg_nmin", "SUBSTACK"), "svg_nmins", "data_setvariableto",
  inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["svgN", "svgN"]})
C(SN, "sub_dt", "data_setvariableto",
  inputs={"VALUE": EX("sub_dtv", "operator_divide", "sub_dt", {
      "NUM1": VAR("frameDt"), "NUM2": VAR("svgN")})},
  fields={"VARIABLE": ["subDt", "subDt"]})
C(SN, "sub_dtc", "control_if")
B["sub_dtc"]["inputs"]["CONDITION"] = EX("sub_dtcc", "operator_gt", "sub_dtc", {
    "OPERAND1": VAR("subDt"), "OPERAND2": NUM(1.0 / 60.0)})
C(seq_in("sub_dtc", "SUBSTACK"), "sub_dtcs", "data_setvariableto",
  inputs={"VALUE": NUM(1.0 / 60.0)}, fields={"VARIABLE": ["subDt", "subDt"]})
#  子步不再用 repeat：Scratch 的 repeat 每圈都会让出一帧，一帧物理被摊成 svgN 个
#  渲染 tick，画只发生在最后一个 tick（中间几帧画面冻结），吸附看着就是一顿一顿。
#  改成「展开 4 份 + if 串」：if 不让出，4 个子步在同一帧里跑完，总推进量仍是 frameDt。
SUBSTEP_UNROLL = SUBSTEP_MAX
C(SN, "svg_rep", "control_if")
B["svg_rep"]["inputs"]["CONDITION"] = EX("svg_u0c", "operator_gt", "svg_rep", {
    "OPERAND1": VAR("svgN"), "OPERAND2": NUM(0)})
#  原版 Advance 在 slider 变成 stationary 时 break；Scratch 没有 break，
#  用 svgStat 把剩下的子步屏蔽掉，避免停稳后又被弹簧推离档位。
C(seq_in("svg_rep", "SUBSTACK"), "svg_guard", "control_if")
B["svg_guard"]["inputs"]["CONDITION"] = EX("svg_guardc", "operator_equals", "svg_guard", {
    "OPERAND1": VAR("svgStat"), "OPERAND2": NUM(0)})
SB = seq_in("svg_guard", "SUBSTACK")
#  nearest = GetNearestNotch(pos)
C(SB, "svg_near", "data_setvariableto",
  inputs={"VALUE": EX("svg_nr2", "operator_round", "svg_near", {
      "NUM": EX("svg_nd2", "operator_divide", "svg_nr2", {
          "NUM1": VAR("angle"), "NUM2": NUM(NOTCH_STEP)})})},
  fields={"VARIABLE": ["svgNear", "svgNear"]})
#  |v| < 捕获阈值 -> 重新锁定最近档位，并记住方向
C(SB, "svg_cap", "control_if")
B["svg_cap"]["inputs"]["CONDITION"] = EX("svg_capc", "operator_lt", "svg_cap", {
    "OPERAND1": EX("svg_capv", "operator_mathop", "svg_capc", {"NUM": VAR("svgVel")},
                   {"OPERATOR": ["abs", None]}),
    "OPERAND2": NUM(CAPTURE_VEL)})
SC = seq_in("svg_cap", "SUBSTACK")
C(SC, "svg_cap1", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["svgHold", "svgHold"]})
C(SC, "svg_cap2", "data_setvariableto", inputs={"VALUE": VAR("svgNear")},
  fields={"VARIABLE": ["svgTgt", "svgTgt"]})
C(SC, "svg_cap3", "data_setvariableto",
  inputs={"VALUE": sign_expr("svg_cap3s", "svg_cap3", lambda b, p: EX(
      b, "operator_subtract", p, {
          "NUM1": notch_pos(b + "_n", b, "svgTgt"),
          "NUM2": VAR("angle")}))},
  fields={"VARIABLE": ["svgDir", "svgDir"]})
#  档位弹簧力：GetNotchForce = -sign(pos - notchPos) * notchForce
C(SB, "svg_f0", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["svgF", "svgF"]})
C(SB, "svg_f1", "control_if")
B["svg_f1"]["inputs"]["CONDITION"] = EX("svg_f1c", "operator_equals", "svg_f1", {
    "OPERAND1": VAR("svgHold"), "OPERAND2": NUM(1)})
C(seq_in("svg_f1", "SUBSTACK"), "svg_f1s", "data_setvariableto",
  inputs={"VALUE": EX("svg_f1v", "operator_multiply", "svg_f1s", {
      "NUM1": EX("svg_f1n", "operator_subtract", "svg_f1v", {
          "NUM1": NUM(0),
          "NUM2": sign_expr("svg_f1g", "svg_f1n", lambda b, p: EX(
              b, "operator_subtract", p, {
                  "NUM1": VAR("angle"),
                  "NUM2": notch_pos(b + "_p", b, "svgTgt")}))}),
      "NUM2": NUM(NOTCH_FORCE)})},
  fields={"VARIABLE": ["svgF", "svgF"]})
#  v1 = v + F*dt ; v2 = v1 - damping*v1*dt ; 若与 v1 变号则归零
C(SB, "svg_v1", "data_setvariableto",
  inputs={"VALUE": EX("svg_v1a", "operator_add", "svg_v1", {
      "NUM1": VAR("svgVel"),
      "NUM2": EX("svg_v1b", "operator_multiply", "svg_v1a", {
          "NUM1": VAR("svgF"), "NUM2": VAR("subDt")})})},
  fields={"VARIABLE": ["svgV1", "svgV1"]})
C(SB, "svg_v2", "data_setvariableto",
  inputs={"VALUE": EX("svg_v2a", "operator_subtract", "svg_v2", {
      "NUM1": VAR("svgV1"),
      "NUM2": EX("svg_v2b", "operator_multiply", "svg_v2a", {
          "NUM1": NUM(NOTCH_DAMP),
          "NUM2": EX("svg_v2c", "operator_multiply", "svg_v2b", {
              "NUM1": VAR("svgV1"), "NUM2": VAR("subDt")})})})},
  fields={"VARIABLE": ["svgV2", "svgV2"]})
C(SB, "svg_vs", "control_if")
B["svg_vs"]["inputs"]["CONDITION"] = EX("svg_vsor", "operator_or", "svg_vs", {
    "OPERAND1": EX("svg_vsa", "operator_and", "svg_vsor", {
        "OPERAND1": EX("svg_vsa1", "operator_lt", "svg_vsa", {
            "OPERAND1": VAR("svgV1"), "OPERAND2": NUM(0)}),
        "OPERAND2": EX("svg_vsa2", "operator_gt", "svg_vsa", {
            "OPERAND1": VAR("svgV2"), "OPERAND2": NUM(0)})}),
    "OPERAND2": EX("svg_vsb", "operator_and", "svg_vsor", {
        "OPERAND1": EX("svg_vsb1", "operator_gt", "svg_vsb", {
            "OPERAND1": VAR("svgV1"), "OPERAND2": NUM(0)}),
        "OPERAND2": EX("svg_vsb2", "operator_lt", "svg_vsb", {
            "OPERAND1": VAR("svgV2"), "OPERAND2": NUM(0)})})})
C(seq_in("svg_vs", "SUBSTACK"), "svg_vss", "data_setvariableto",
  inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["svgV2", "svgV2"]})
#  pos += (v + v2) * 0.5 * dt
C(SB, "svg_pos", "data_setvariableto",
  inputs={"VALUE": EX("svg_posa", "operator_add", "svg_pos", {
      "NUM1": VAR("angle"),
      "NUM2": EX("svg_posb", "operator_multiply", "svg_posa", {
          "NUM1": EX("svg_posh", "operator_multiply", "svg_posb", {
              "NUM1": NUM(0.5), "NUM2": VAR("subDt")}),
          "NUM2": EX("svg_posc", "operator_add", "svg_posb", {
              "NUM1": VAR("svgVel"), "NUM2": VAR("svgV2")})})})},
  fields={"VARIABLE": ["angle", "angleId"]})
C(SB, "svg_vel", "data_setvariableto", inputs={"VALUE": VAR("svgV2")},
  fields={"VARIABLE": ["svgVel", "svgVel"]})
#  HitNotch：越过目标档位后速度乘 edgeBounce
C(SB, "svg_hit", "control_if")
B["svg_hit"]["inputs"]["CONDITION"] = EX("svg_horca", "operator_and", "svg_hit", {
    "OPERAND1": EX("svg_hold1", "operator_equals", "svg_horca", {
        "OPERAND1": VAR("svgHold"), "OPERAND2": NUM(1)}),
    "OPERAND2": EX("svg_horb", "operator_or", "svg_horca", {
        "OPERAND1": EX("svg_hd1", "operator_and", "svg_horb", {
            "OPERAND1": EX("svg_hd1d", "operator_equals", "svg_hd1", {
                "OPERAND1": VAR("svgDir"), "OPERAND2": NUM(1)}),
            "OPERAND2": EX("svg_hd1v", "operator_gt", "svg_hd1", {
                "OPERAND1": VAR("svgVel"), "OPERAND2": NUM(0)})}),
        "OPERAND2": EX("svg_hd2", "operator_and", "svg_horb", {
            "OPERAND1": EX("svg_hd2d", "operator_equals", "svg_hd2", {
                "OPERAND1": VAR("svgDir"), "OPERAND2": NUM(-1)}),
            "OPERAND2": EX("svg_hd2v", "operator_lt", "svg_hd2", {
                "OPERAND1": VAR("svgVel"), "OPERAND2": NUM(0)})})})})
SH = seq_in("svg_hit", "SUBSTACK")
C(SH, "svg_cross", "control_if")
B["svg_cross"]["inputs"]["CONDITION"] = EX("svg_xc", "operator_or", "svg_cross", {
    "OPERAND1": EX("svg_xa", "operator_and", "svg_xc", {
        "OPERAND1": EX("svg_xa1", "operator_gt", "svg_xa", {
            "OPERAND1": VAR("svgVel"), "OPERAND2": NUM(0)}),
        "OPERAND2": EX("svg_xa2", "operator_lt", "svg_xa", {
            "OPERAND1": notch_pos("svg_xan", "svg_xa2", "svgTgt"),
            "OPERAND2": VAR("angle")})}),
    "OPERAND2": EX("svg_xb", "operator_and", "svg_xc", {
        "OPERAND1": EX("svg_xb1", "operator_lt", "svg_xb", {
            "OPERAND1": VAR("svgVel"), "OPERAND2": NUM(0)}),
        "OPERAND2": EX("svg_xb2", "operator_lt", "svg_xb", {
            "OPERAND1": VAR("angle"),
            "OPERAND2": notch_pos("svg_xbn", "svg_xb2", "svgTgt")})})})
SCROSS = seq_in("svg_cross", "SUBSTACK")
C(SCROSS, "svg_bnc", "data_setvariableto",
  inputs={"VALUE": EX("svg_bnca", "operator_multiply", "svg_bnc", {
      "NUM1": VAR("svgVel"), "NUM2": NUM(EDGE_BOUNCE)})},
  fields={"VARIABLE": ["svgVel", "svgVel"]})
C(SCROSS, "svg_set", "control_if")
B["svg_set"]["inputs"]["CONDITION"] = EX("svg_setc", "operator_and", "svg_set", {
    "OPERAND1": EX("svg_seta", "operator_lt", "svg_setc", {
        "OPERAND1": EX("svg_setv", "operator_mathop", "svg_seta", {"NUM": VAR("svgVel")},
                       {"OPERATOR": ["abs", None]}),
        "OPERAND2": NUM(SELECT_VEL)}),
    "OPERAND2": EX("svg_setb", "operator_lt", "svg_setc", {
        "OPERAND1": EX("svg_sets", "operator_mathop", "svg_setb", {
            "NUM": EX("svg_setd", "operator_subtract", "svg_sets", {
                "NUM1": VAR("angle"),
                "NUM2": notch_pos("svg_setn", "svg_setd", "svgTgt")})},
            {"OPERATOR": ["abs", None]}),
        "OPERAND2": NUM(SETTLE_POS)})})
SS = seq_in("svg_set", "SUBSTACK")
C(SS, "svg_set1", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["svgVel", "svgVel"]})
C(SS, "svg_set2", "data_setvariableto",
  inputs={"VALUE": notch_pos("svg_set2n", "svg_set2", "svgTgt")},
  fields={"VARIABLE": ["angle", "angleId"]})
C(SS, "svg_set3", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["svgStat", "svgStat"]})

#  子步体再展开 SUBSTEP_UNROLL-1 份：if 不像 repeat 那样让出帧，所以 4 个子步
#  在同一帧里跑完，draw 也就在同一帧发生（total 推进量仍是 frameDt）。
def _clone_chain(head, prefix):
    """深拷从 head 起的整条积木链（含被 inputs 引用的表达式/shadow 块），id 加前缀。"""
    seen, stack = set(), [head]
    while stack:
        bid = stack.pop()
        if bid in seen or bid not in B:
            continue
        seen.add(bid)
        for val in (B[bid].get("inputs") or {}).values():
            for part in (val if isinstance(val, list) else []):
                if isinstance(part, str) and part in B and part not in seen:
                    stack.append(part)
        nxt = B[bid].get("next")
        if nxt:
            stack.append(nxt)
    m = {old: prefix + old for old in seen}
    for old in seen:
        src = B[old]
        blk = {k: v for k, v in src.items()
               if k not in ("inputs", "fields", "parent", "next")}
        blk["next"] = m.get(src.get("next"))
        blk["parent"] = m.get(src.get("parent"))
        blk["fields"] = dict(src.get("fields") or {})
        blk["inputs"] = {}
        for k, val in (src.get("inputs") or {}).items():
            blk["inputs"][k] = [m.get(p, p) if isinstance(p, str) else p
                                for p in (val if isinstance(val, list) else [])]
        B[m[old]] = blk
    return m[head]


for _i in range(1, SUBSTEP_UNROLL):
    _if = "svg_u%d" % _i
    C(SN, _if, "control_if")
    B[_if]["inputs"]["CONDITION"] = EX(_if + "c", "operator_gt", _if, {
        "OPERAND1": VAR("svgN"), "OPERAND2": NUM(_i)})
    _head = _clone_chain("svg_guard", "u%d_" % _i)
    B[_head]["parent"] = _if
    B[_if]["inputs"]["SUBSTACK"] = [2, _head]

#  真正停下：结束吸附（音效由下面的「越档音符」统一负责）
C(SN, "snap_end", "control_if")
B["snap_end"]["inputs"]["CONDITION"] = EX("snap_endc", "operator_equals", "snap_end", {
    "OPERAND1": VAR("svgStat"), "OPERAND2": NUM(1)})
SE = seq_in("snap_end", "SUBSTACK")
C(SE, "c2s", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["snapping", "snapping"]})

# --- 2b. 竖琴音符：越过 90° 档位的那一刻发一声 ------------------------------
#  MoverAudio__UpdateValue 的 motionType=3 分支：每帧拿 angle 与最近档位比较，
#  sign(上次 angle - 档位) != sign(本次 angle - 档位) 就 PostEvent
#  "<audioEvent>_<chord[档位 mod 4]>"；响过之后 15° 内不再响应（_cooldown）。
il("nt_if", "control_if")
B["nt_if"]["inputs"]["CONDITION"] = EX("nt_abs", "operator_gt", "nt_if", {
    "OPERAND1": EX("nt_ab", "operator_mathop", "nt_abs", {
        "NUM": EX("nt_co", "operator_subtract", "nt_ab", {
            "NUM1": VAR("angle"), "NUM2": VAR("lastNoteNotch")})},
        {"OPERATOR": ["abs", None]}),
    "OPERAND2": NUM(15)})
NT = seq_in("nt_if", "SUBSTACK")
C(NT, "nt_np", "data_setvariableto", inputs={"VALUE": EX(
    "nt_npr", "operator_multiply", "nt_np", {
        "NUM1": EX("nt_npd", "operator_round", "nt_npr", {
            "NUM": EX("nt_npq", "operator_divide", "nt_npd", {
                "NUM1": VAR("angle"), "NUM2": NUM(NOTCH_STEP)})}),
        "NUM2": NUM(NOTCH_STEP)})}, fields={"VARIABLE": ["noteNPos", "noteNPos"]})
C(NT, "nt_if2", "control_if")
B["nt_if2"]["inputs"]["CONDITION"] = EX("nt_ne", "operator_not", "nt_if2", {
    "OPERAND": EX("nt_eq", "operator_equals", "nt_ne", {
        "OPERAND1": EX("nt_s1", "operator_subtract", "nt_eq", {
            "NUM1": NUM(1),
            "NUM2": EX("nt_s1m", "operator_multiply", "nt_s1", {
                "NUM1": NUM(2),
                "NUM2": EX("nt_s1l", "operator_lt", "nt_s1m", {
                    "OPERAND1": EX("nt_s1d", "operator_subtract", "nt_s1l", {
                        "NUM1": VAR("lastAngleRot"),
                        "NUM2": VAR("noteNPos")}),
                    "OPERAND2": NUM(0)})})}),
        "OPERAND2": EX("nt_s2", "operator_subtract", "nt_eq", {
            "NUM1": NUM(1),
            "NUM2": EX("nt_s2m", "operator_multiply", "nt_s2", {
                "NUM1": NUM(2),
                "NUM2": EX("nt_s2l", "operator_lt", "nt_s2m", {
                    "OPERAND1": EX("nt_s2d", "operator_subtract", "nt_s2l", {
                        "NUM1": VAR("angle"),
                        "NUM2": VAR("noteNPos")}),
                    "OPERAND2": NUM(0)})})})})})
NO = seq_in("nt_if2", "SUBSTACK")
C(NO, "nt_name", "data_setvariableto", inputs={"VALUE": EX(
    "nt_join", "operator_join", "nt_name", {
        "STRING1": STR("harp"),
        "STRING2": item("nt_item", "chord", EX("nt_idx", "operator_add", "nt_item", {
            "NUM1": EX("nt_mod", "operator_mod", "nt_idx", {
                "NUM1": EX("nt_rd", "operator_round", "nt_mod", {
                    "NUM": EX("nt_dv", "operator_divide", "nt_rd", {
                        "NUM1": VAR("angle"), "NUM2": NUM(NOTCH_STEP)})}),
                "NUM2": NUM(4)}),
            "NUM2": NUM(1)}), "nt_join")})},
  fields={"VARIABLE": ["rotSound", "rotSound"]})
C(NO, "nt_play", "sound_play", inputs={"SOUND_MENU": VAR("rotSound")})
C(NO, "nt_mark", "data_setvariableto", inputs={"VALUE": VAR("noteNPos")},
  fields={"VARIABLE": ["lastNoteNotch", "lastNoteNotch"]})
il("nt_last", "data_setvariableto", inputs={"VALUE": VAR("angle")},
   fields={"VARIABLE": ["lastAngleRot", "lastAngleRot"]})

# --- 3. walk toward the tapped point ----------------------------------------
# 原版参数：characterVel=3，stairSpeed=1。用真实帧间隔累计小数采样点，
# 30fps/60fps 都保持相同世界速度，不再用固定 1/2 格硬凑帧率。
il("stn_if", "control_if")
B["stn_if"]["inputs"]["CONDITION"] = EX("stn_mv", "operator_equals", "stn_if",
    {"OPERAND1": VAR("idaMoving"), "OPERAND2": NUM(1)})
SP = seq_in("stn_if", "SUBSTACK")
C(SP, "spd_seg", "control_if_else")
B["spd_seg"]["inputs"]["CONDITION"] = EX("spd_eq", "operator_equals", "spd_seg", {
    "OPERAND1": item("spd_item", "pseg", VAR("idaI"), "spd_eq"),
    "OPERAND2": NUM(STAIR_SEG)})
C(seq_in("spd_seg", "SUBSTACK"), "spd_stair", "data_setvariableto",
  inputs={"VALUE": NUM(STAIR_SPEED)}, fields={"VARIABLE": ["walkSpeed", "walkSpeed"]})
C(seq_in("spd_seg", "SUBSTACK2"), "spd_walk", "data_setvariableto",
  inputs={"VALUE": NUM(WALK_SPEED)}, fields={"VARIABLE": ["walkSpeed", "walkSpeed"]})
C(SP, "spd_acc", "data_setvariableto", inputs={"VALUE": EX(
    "spd_sum", "operator_add", "spd_acc", {
        "NUM1": VAR("moveCarry"),
        "NUM2": EX("spd_mul", "operator_multiply", "spd_sum", {
            "NUM1": EX("spd_rate", "operator_divide", "spd_mul", {
                "NUM1": VAR("walkSpeed"), "NUM2": NUM(P["step"])}),
            "NUM2": EX("spd_dt", "operator_subtract", "spd_mul", {
                "NUM1": EX("spd_timer", "sensing_timer", "spd_dt"),
                "NUM2": VAR("fpsLast")})})})},
  fields={"VARIABLE": ["moveCarry", "moveCarry"]})
C(SP, "spd_n", "data_setvariableto", inputs={"VALUE": EX(
    "spd_floor", "operator_mathop", "spd_n", {"NUM": VAR("moveCarry")},
    {"OPERATOR": ["floor", None]})}, fields={"VARIABLE": ["stepN", "stepN"]})
C(SP, "spd_rem", "data_setvariableto", inputs={"VALUE": EX(
    "spd_left", "operator_subtract", "spd_rem", {
        "NUM1": VAR("moveCarry"), "NUM2": VAR("stepN")})},
  fields={"VARIABLE": ["moveCarry", "moveCarry"]})

il("mv0", "control_if")
B["mv0"]["inputs"]["CONDITION"] = EX("mv_eqm", "operator_equals", "mv0",
    {"OPERAND1": VAR("idaMoving"), "OPERAND2": NUM(1)})
MV = seq_in("mv0", "SUBSTACK")
C(MV, "mv1", "control_if_else")
B["mv1"]["inputs"]["CONDITION"] = EX("mv_eq", "operator_equals", "mv1",
    {"OPERAND1": VAR("idaI"), "OPERAND2": VAR("idaTarget")})
MV1S = seq_in("mv1", "SUBSTACK")
C(MV1S, "mv2", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["idaMoving", "idaMoving"]})
# 走到路线最后一个采样点 = 原版 TopFlatBrush(3491) 的终点触发：锁输入 + 收提示
FIN = MV1S
C(FIN, "fin_if", "control_if")
B["fin_if"]["inputs"]["CONDITION"] = EX("fin_cond", "operator_and", "fin_if", {
    "OPERAND1": EX("fin_pos", "operator_gt", "fin_cond", {
        "OPERAND1": VAR("idaTarget"), "OPERAND2": NUM(LAST_VIS - 1)}),
    "OPERAND2": EX("fin_e0", "operator_equals", "fin_cond", {
        "OPERAND1": VAR("ended"), "OPERAND2": NUM(0)})})
FIS = seq_in("fin_if", "SUBSTACK")
C(FIS, "fin_set", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["ended", "ended"]})
C(FIS, "fin_drag", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["dragging", "dragging"]})
C(FIS, "fin_prev", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["prevDown", "prevDown"]})
MV2 = seq_in("mv1", "SUBSTACK2")
C(MV2, "mv3", "control_if_else")
B["mv3"]["inputs"]["CONDITION"] = EX("mv_tgt", "operator_gt", "mv3",
    {"OPERAND1": VAR("idaTarget"), "OPERAND2": VAR("idaI")})
C(seq_in("mv3", "SUBSTACK"), "mv4", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["idaDirI", "idaDirI"]})
C(seq_in("mv3", "SUBSTACK2"), "mv5", "data_setvariableto", inputs={"VALUE": NUM(-1)},
  fields={"VARIABLE": ["idaDirI", "idaDirI"]})
# 低帧率一帧可能累计多格；若落点已经进入封闭闸口，本帧只走一格。
# 随后逐帧接近，mv7 会在真正的闸口前停下，不会一次跨过闸口边缘。
C(MV2, "mv_cap", "control_if")
B["mv_cap"]["inputs"]["CONDITION"] = EX("cap_gate", "operator_and", "mv_cap", {
    "OPERAND1": EX("cap_pg", "operator_equals", "cap_gate", {
        "OPERAND1": item("cap_pg_i", "pg", EX("cap_idx", "operator_add", "cap_pg_i", {
            "NUM1": VAR("idaI"),
            "NUM2": EX("cap_steps", "operator_multiply", "cap_idx", {
                "NUM1": VAR("idaDirI"), "NUM2": VAR("stepN")})}), "cap_pg"),
        "OPERAND2": NUM(1)}),
    "OPERAND2": EX("cap_closed", "operator_equals", "cap_gate", {
        "OPERAND1": item("cap_br_i", "pbrg", EX("cap_br_x", "operator_add", "cap_br_i", {
            "NUM1": EX("cap_br_m", "operator_mod", "cap_br_x", {
                "NUM1": EX("cap_br_r", "operator_round", "cap_br_m", {
                    "NUM": EX("cap_br_d", "operator_divide", "cap_br_r", {
                        "NUM1": VAR("angle"), "NUM2": NUM(SNAP_STEP)})}),
                "NUM2": NUM(4)}),
            "NUM2": NUM(1)}), "cap_closed"),
        "OPERAND2": NUM(0)})})
C(seq_in("mv_cap", "SUBSTACK"), "cap_one", "data_setvariableto",
  inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["stepN", "stepN"]})
C(MV2, "mv6", "data_setvariableto", inputs={"VALUE": VAR("idaDirI")},
  fields={"VARIABLE": ["idaDirEff", "idaDirEff"]})

C(MV2, "mv7", "control_if_else")
B["mv7"]["inputs"]["CONDITION"] = EX("mv_gate", "operator_and", "mv7", {
    "OPERAND1": EX("mv_pg", "operator_equals", "mv_gate", {
        "OPERAND1": item("mv_pg_i", "pg", EX("mv_pg_x", "operator_add", "mv_pg_i", {
            "NUM1": VAR("idaI"), "NUM2": VAR("idaDirI")}), "mv_pg"),
        "OPERAND2": NUM(1)}),
    "OPERAND2": EX("mv_br", "operator_equals", "mv_gate", {
        "OPERAND1": item("mv_br_i", "pbrg", EX("mv_br_x", "operator_add", "mv_br_i", {
            "NUM1": EX("mv_br_m", "operator_mod", "mv_br_x", {
                "NUM1": EX("mv_br_r", "operator_round", "mv_br_m", {
                    "NUM": EX("mv_br_d", "operator_divide", "mv_br_r", {
                        "NUM1": VAR("angle"), "NUM2": NUM(SNAP_STEP)})}),
                "NUM2": NUM(4)}),
            "NUM2": NUM(1)}), "mv_br"),
        "OPERAND2": NUM(0)})})

BLK = seq_in("mv7", "SUBSTACK")
C(BLK, "mv8", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["idaDirEff", "idaDirEff"]})
C(BLK, "mv9", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["idaMoving", "idaMoving"]})
C(BLK, "mv10", "data_setvariableto", inputs={"VALUE": VAR("idaI")},
  fields={"VARIABLE": ["idaTarget", "idaTarget"]})
#  被闸口拦住时不要再去追目标的横向偏移，否则会原地横跳一下
C(BLK, "mv10t", "data_setvariableto", inputs={"VALUE": VAR("idaT")},
  fields={"VARIABLE": ["idaT1", "idaT1"]})
C(BLK, "mv11", "control_if")
B["mv11"]["inputs"]["CONDITION"] = EX("mv11_eq", "operator_equals", "mv11",
    {"OPERAND1": VAR("atGate"), "OPERAND2": NUM(0)})
GW = seq_in("mv11", "SUBSTACK")
C(GW, "mv12", "data_setvariableto", inputs={"VALUE": NUM(1)},
  fields={"VARIABLE": ["atGate", "atGate"]})
C(GW, "mv13", "data_setvariableto",
  inputs={"VALUE": EX("mv_t", "sensing_timer", "mv13")},
  fields={"VARIABLE": ["gateT", "gateT"]})

OK = seq_in("mv7", "SUBSTACK2")
C(OK, "mv14", "data_setvariableto", inputs={"VALUE": EX("mv14_a", "operator_add", "mv14", {
    "NUM1": VAR("idaI"), "NUM2": EX("mv14_n", "operator_multiply", "mv14_a", {
        "NUM1": VAR("idaDirEff"), "NUM2": VAR("stepN")})})},
  fields={"VARIABLE": ["idaI", "idaI"]})
#  一帧走 2 格时不要越过目标点
C(OK, "mv16", "control_if_else")
B["mv16"]["inputs"]["CONDITION"] = EX("mv16_d", "operator_gt", "mv16",
    {"OPERAND1": VAR("idaDirEff"), "OPERAND2": NUM(0)})
C(seq_in("mv16", "SUBSTACK"), "mv17", "control_if")
B["mv17"]["inputs"]["CONDITION"] = EX("mv17_c", "operator_gt", "mv17",
    {"OPERAND1": VAR("idaI"), "OPERAND2": VAR("idaTarget")})
C(seq_in("mv17", "SUBSTACK"), "mv18", "data_setvariableto",
  inputs={"VALUE": VAR("idaTarget")}, fields={"VARIABLE": ["idaI", "idaI"]})
C(seq_in("mv16", "SUBSTACK2"), "mv19", "control_if")
B["mv19"]["inputs"]["CONDITION"] = EX("mv19_c", "operator_lt", "mv19",
    {"OPERAND1": VAR("idaI"), "OPERAND2": VAR("idaTarget")})
C(seq_in("mv19", "SUBSTACK"), "mv20", "data_setvariableto",
  inputs={"VALUE": VAR("idaTarget")}, fields={"VARIABLE": ["idaI", "idaI"]})
C(OK, "mv15", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["atGate", "atGate"]})

#  横向偏移：只在目标所在折线段内从 0 线性过渡到目标值 —— 点哪就走到哪，
#  而不会被拉回路线中心线；但也不让远处靠边的点把整条路拖成斜线。
il("lt_if", "control_if_else")
B["lt_if"]["inputs"]["CONDITION"] = EX("lt_ne", "operator_not", "lt_if", {
    "OPERAND": EX("lt_eq", "operator_equals", "lt_ne", {
        "OPERAND1": VAR("idaTarget"), "OPERAND2": VAR("idaRamp")})})
LT1 = seq_in("lt_if", "SUBSTACK")
C(LT1, "lt_f", "data_setvariableto",
  inputs={"VALUE": EX("lt_f_d", "operator_divide", "lt_f", {
      "NUM1": EX("lt_f_s", "operator_subtract", "lt_f_d", {
          "NUM1": VAR("idaI"), "NUM2": VAR("idaRamp")}),
      "NUM2": EX("lt_f_n", "operator_subtract", "lt_f_d", {
          "NUM1": VAR("idaTarget"), "NUM2": VAR("idaRamp")})})},
  fields={"VARIABLE": ["idaFrac", "idaFrac"]})
C(LT1, "lt_c0", "control_if")
B["lt_c0"]["inputs"]["CONDITION"] = EX("lt_c0e", "operator_lt", "lt_c0",
    {"OPERAND1": VAR("idaFrac"), "OPERAND2": NUM(0)})
C(seq_in("lt_c0", "SUBSTACK"), "lt_c0s", "data_setvariableto",
  inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["idaFrac", "idaFrac"]})
C(LT1, "lt_c1", "control_if")
B["lt_c1"]["inputs"]["CONDITION"] = EX("lt_c1e", "operator_gt", "lt_c1",
    {"OPERAND1": VAR("idaFrac"), "OPERAND2": NUM(1)})
C(seq_in("lt_c1", "SUBSTACK"), "lt_c1s", "data_setvariableto",
  inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["idaFrac", "idaFrac"]})
C(LT1, "lt1", "data_setvariableto",
  inputs={"VALUE": EX("lt1_a", "operator_add", "lt1", {
      "NUM1": VAR("idaT0"),
      "NUM2": EX("lt1_m", "operator_multiply", "lt1_a", {
          "NUM1": VAR("idaFrac"),
          "NUM2": EX("lt1_d", "operator_subtract", "lt1_m", {
              "NUM1": VAR("idaT1"), "NUM2": VAR("idaT0")})})})},
  fields={"VARIABLE": ["idaT", "idaT"]})
C(seq_in("lt_if", "SUBSTACK2"), "lt2", "data_setvariableto",
  inputs={"VALUE": VAR("idaT1")}, fields={"VARIABLE": ["idaT", "idaT"]})

#  facing bucket follows the direction of travel
il("fc_if", "control_if")
B["fc_if"]["inputs"]["CONDITION"] = EX("fc_mv", "operator_equals", "fc_if",
    {"OPERAND1": VAR("idaMoving"), "OPERAND2": NUM(1)})
FC = seq_in("fc_if", "SUBSTACK")
C(FC, "fc1", "control_if_else")
B["fc1"]["inputs"]["CONDITION"] = EX("fc_gt", "operator_gt", "fc1",
    {"OPERAND1": VAR("idaDirI"), "OPERAND2": NUM(0)})
C(seq_in("fc1", "SUBSTACK"), "fc2", "data_setvariableto",
  inputs={"VALUE": item("fc2_it", "pvf", VAR("idaI"), "fc2")},
  fields={"VARIABLE": ["idaBase", "idaBase"]})
C(seq_in("fc1", "SUBSTACK2"), "fc3", "data_setvariableto",
  inputs={"VALUE": item("fc3_it", "pvb", VAR("idaI"), "fc3")},
  fields={"VARIABLE": ["idaBase", "idaBase"]})

#  frame slot: walk cycle while moving, breathing loop while standing
il("sl_if", "control_if_else")
B["sl_if"]["inputs"]["CONDITION"] = EX("sl_mv", "operator_equals", "sl_if",
    {"OPERAND1": VAR("idaMoving"), "OPERAND2": NUM(1)})
SL1 = seq_in("sl_if", "SUBSTACK")
C(SL1, "sl1", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["idaIdle", "idaIdle"]})
C(SL1, "sl2", "data_setvariableto", inputs={"VALUE": EX("sl_sum", "operator_add", "sl2", {
    "NUM1": VAR("idaBase"),
    "NUM2": EX("sl_mod", "operator_mod", "sl_sum", {
        "NUM1": EX("sl_flr", "operator_mathop", "sl_mod", {
            "NUM": EX("sl_mul", "operator_multiply", "sl_flr", {
                "NUM1": EX("sl_sub", "operator_subtract", "sl_mul", {
                    "NUM1": VAR("idaI"), "NUM2": NUM(1)}),
                "NUM2": NUM(FR_PER_STEP)})},
            {"OPERATOR": ["floor", None]}),
        "NUM2": NUM(NWALK)})})},
  fields={"VARIABLE": ["idaSlot", "idaSlot"]})
SL2 = seq_in("sl_if", "SUBSTACK2")
C(SL2, "sl3", "data_setvariableto", inputs={"VALUE": EX("sl3_a", "operator_add", "sl3", {
    "NUM1": VAR("idaIdle"), "NUM2": VAR("frameDt")})},
  fields={"VARIABLE": ["idaIdle", "idaIdle"]})
#  base slot -> view bucket, then the idle phase over the whole 9.17 s clip
C(SL2, "sl4", "data_setvariableto", inputs={"VALUE": EX("sl4_a", "operator_add", "sl4", {
    "NUM1": NUM(IDLE_START),
    "NUM2": EX("sl4_b", "operator_add", "sl4_a", {
        "NUM1": EX("sl4_v", "operator_multiply", "sl4_b", {
            "NUM1": EX("sl4_d", "operator_divide", "sl4_v", {
                "NUM1": VAR("idaBase"), "NUM2": NUM(NWALK)}),
            "NUM2": NUM(NIDLE)}),
        "NUM2": EX("sl4_p", "operator_mod", "sl4_b", {
            "NUM1": EX("sl4_f", "operator_mathop", "sl4_p", {
                "NUM": EX("sl4_t", "operator_divide", "sl4_f", {
                    "NUM1": EX("sl4_m", "operator_multiply", "sl4_t", {
                        "NUM1": VAR("idaIdle"), "NUM2": NUM(NIDLE)}),
                    "NUM2": NUM(IDLE_SPAN)})},
                {"OPERATOR": ["floor", None]}),
            "NUM2": NUM(NIDLE)})})})},
  fields={"VARIABLE": ["idaSlot", "idaSlot"]})

#  过桥判定：Floor/WhiteBox 上的 ProximityTrigger（bridgeCrossed）
il("br_if", "control_if")
B["br_if"]["inputs"]["CONDITION"] = EX("br_ge", "operator_gt", "br_if", {
    "OPERAND1": VAR("idaI"), "OPERAND2": NUM(BRIDGE_END - 1)})
C(seq_in("br_if", "SUBSTACK"), "br_set", "data_setvariableto",
  inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["bridgeCrossed", "bridgeCrossed"]})

# 提示：原版 PreludeLogic.Update（mv_logic.c @1000a6a54）逐行还原，hintTime=5：
#   moving = locoState != 1 && locoState != 18
#   if (dragging && !rotatorInCorrectPosition) _lastTimeRotatorMoved = now
#   if (moving) _lastTimeIdaMoved = now
#   f = (triggered && !dragging) ? now - _lastTimeRotatorMoved : 0
#   if ((!_hasMoved || (!moving && hintTime < f)) && _lastTimeIdaMoved + hintTime < now) {
#       if (moveHint.value == 0 && !moveHint.interping) moveHint.Interp();
#   } else {
#       if (moveHint.value == 1 && !moveHint.reverting) moveHint.ReverseInterp();
#       if (!triggered && !bridgeCrossed) {
#           if (rotateHint.value != 0 || moveHint.interping) return;
#           rotateHint.Interp();
#       } else if (rotateHint.value == 1 && !rotateHint.reverting) rotateHint.ReverseInterp();
#   }
#  rotatorInCorrectPosition 在这里就是「桥口通透」那个档位；AutoInterp 的 snapDuration=1，
#  GetNormalizedAmount 是线性，所以 hMoveVal / hRotVal 直接是两条提示的 alpha。
il("ra_set", "data_setvariableto",
   inputs={"VALUE": item("ra_it", "pbrg", EX("ra_ix", "operator_add", "ra_it", {
       "NUM1": EX("ra_md", "operator_mod", "ra_ix", {
           "NUM1": EX("ra_rd", "operator_round", "ra_md", {
               "NUM": EX("ra_dv", "operator_divide", "ra_rd", {
                   "NUM1": VAR("angle"), "NUM2": NUM(SNAP_STEP)})}),
           "NUM2": NUM(4)}),
       "NUM2": NUM(1)}), "ra_set")},
   fields={"VARIABLE": ["rotAligned", "rotAligned"]})
il("lr_if", "control_if")
B["lr_if"]["inputs"]["CONDITION"] = EX("lr_and", "operator_and", "lr_if", {
    "OPERAND1": EX("lr_dr", "operator_equals", "lr_and", {
        "OPERAND1": VAR("dragging"), "OPERAND2": NUM(1)}),
    "OPERAND2": EX("lr_al", "operator_equals", "lr_and", {
        "OPERAND1": VAR("rotAligned"), "OPERAND2": NUM(0)})})
C(seq_in("lr_if", "SUBSTACK"), "lr_t", "data_setvariableto",
  inputs={"VALUE": EX("lr_tm", "sensing_timer", "lr_t")},
  fields={"VARIABLE": ["lastRotMoved", "lastRotMoved"]})
il("li_if", "control_if")
B["li_if"]["inputs"]["CONDITION"] = EX("li_mv", "operator_equals", "li_if", {
    "OPERAND1": VAR("idaMoving"), "OPERAND2": NUM(1)})
C(seq_in("li_if", "SUBSTACK"), "li_t", "data_setvariableto",
  inputs={"VALUE": EX("li_tm", "sensing_timer", "li_t")},
  fields={"VARIABLE": ["lastIdaMoved", "lastIdaMoved"]})
il("hf_else", "control_if_else")
B["hf_else"]["inputs"]["CONDITION"] = EX("hf_and", "operator_and", "hf_else", {
    "OPERAND1": EX("hf_al", "operator_equals", "hf_and", {
        "OPERAND1": VAR("rotAligned"), "OPERAND2": NUM(1)}),
    "OPERAND2": EX("hf_dr", "operator_equals", "hf_and", {
        "OPERAND1": VAR("dragging"), "OPERAND2": NUM(0)})})
C(seq_in("hf_else", "SUBSTACK"), "hf_sub", "data_setvariableto",
  inputs={"VALUE": EX("hf_dt", "operator_subtract", "hf_sub", {
      "NUM1": EX("hf_t", "sensing_timer", "hf_dt"),
      "NUM2": VAR("lastRotMoved")})},
  fields={"VARIABLE": ["hF", "hF"]})
C(seq_in("hf_else", "SUBSTACK2"), "hf_z", "data_setvariableto",
  inputs={"VALUE": NUM(0)}, fields={"VARIABLE": ["hF", "hF"]})

il("mh_if", "control_if_else")
B["mh_if"]["inputs"]["CONDITION"] = EX("mh_or", "operator_or", "mh_if", {
    "OPERAND1": EX("mh_nm", "operator_equals", "mh_or", {
        "OPERAND1": VAR("hasMoved"), "OPERAND2": NUM(0)}),
    "OPERAND2": EX("mh_idle", "operator_and", "mh_or", {
        "OPERAND1": EX("mh_st", "operator_equals", "mh_idle", {
            "OPERAND1": VAR("idaMoving"), "OPERAND2": NUM(0)}),
        "OPERAND2": EX("mh_f", "operator_gt", "mh_idle", {
            "OPERAND1": VAR("hF"), "OPERAND2": NUM(5)})})})
#  moveHint.Interp()：还要求 (lastIdaMoved + hintTime < now)，且完全透明、没有正在淡入
MHS = seq_in("mh_if", "SUBSTACK")
C(MHS, "mh_wait_if", "control_if")
B["mh_wait_if"]["inputs"]["CONDITION"] = EX("mh_wait", "operator_gt", "mh_wait_if", {
    "OPERAND1": EX("mh_t", "sensing_timer", "mh_wait"),
    "OPERAND2": EX("mh_lim", "operator_add", "mh_wait", {
        "NUM1": VAR("lastIdaMoved"), "NUM2": NUM(5)})})
MW = seq_in("mh_wait_if", "SUBSTACK")
C(MW, "mh_if2", "control_if")
B["mh_if2"]["inputs"]["CONDITION"] = EX("mh2_and", "operator_and", "mh_if2", {
    "OPERAND1": EX("mh2_v", "operator_equals", "mh2_and", {
        "OPERAND1": VAR("hMoveVal"), "OPERAND2": NUM(0)}),
    "OPERAND2": EX("mh2_n", "operator_not", "mh2_and", {
        "OPERAND": EX("mh2_ne", "operator_equals", "mh2_n", {
            "OPERAND1": VAR("hMoveDir"), "OPERAND2": NUM(1)})})})
MH2 = seq_in("mh_if2", "SUBSTACK")
C(MH2, "mh2_t", "data_setvariableto",
  inputs={"VALUE": EX("mh2_tm", "sensing_timer", "mh2_t")},
  fields={"VARIABLE": ["hMoveT", "hMoveT"]})
C(MH2, "mh2_d", "data_setvariableto",
  inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["hMoveDir", "hMoveDir"]})

MH = seq_in("mh_if", "SUBSTACK2")
C(MH, "mh_rv", "control_if")
B["mh_rv"]["inputs"]["CONDITION"] = EX("mh_rv_and", "operator_and", "mh_rv", {
    "OPERAND1": EX("mh_rv_v", "operator_equals", "mh_rv_and", {
        "OPERAND1": VAR("hMoveVal"), "OPERAND2": NUM(1)}),
    "OPERAND2": EX("mh_rv_n", "operator_not", "mh_rv_and", {
        "OPERAND": EX("mh_rv_ne", "operator_equals", "mh_rv_n", {
            "OPERAND1": VAR("hMoveDir"), "OPERAND2": NUM(-1)})})})
MRV = seq_in("mh_rv", "SUBSTACK")
C(MRV, "mh_rv_t", "data_setvariableto",
  inputs={"VALUE": EX("mh_rv_tm", "sensing_timer", "mh_rv_t")},
  fields={"VARIABLE": ["hMoveT", "hMoveT"]})
C(MRV, "mh_rv_d", "data_setvariableto",
  inputs={"VALUE": NUM(-1)}, fields={"VARIABLE": ["hMoveDir", "hMoveDir"]})
#  旋转提示：桥还没对齐、也还没过桥 -> 淡入；否则淡出
C(MH, "mh_rot", "control_if_else")
B["mh_rot"]["inputs"]["CONDITION"] = EX("mh_rot_and", "operator_and", "mh_rot", {
    "OPERAND1": EX("mh_rot_al", "operator_equals", "mh_rot_and", {
        "OPERAND1": VAR("rotAligned"), "OPERAND2": NUM(0)}),
    "OPERAND2": EX("mh_rot_br", "operator_equals", "mh_rot_and", {
        "OPERAND1": VAR("bridgeCrossed"), "OPERAND2": NUM(0)})})
MROT = seq_in("mh_rot", "SUBSTACK")
C(MROT, "mh_rot_in", "control_if")
B["mh_rot_in"]["inputs"]["CONDITION"] = EX("mh_in_and", "operator_and", "mh_rot_in", {
    "OPERAND1": EX("mh_in_v", "operator_equals", "mh_in_and", {
        "OPERAND1": VAR("hRotVal"), "OPERAND2": NUM(0)}),
    "OPERAND2": EX("mh_in_and2", "operator_and", "mh_in_and", {
        "OPERAND1": EX("mh_in_n", "operator_not", "mh_in_and2", {
            "OPERAND": EX("mh_in_ne", "operator_equals", "mh_in_n", {
                "OPERAND1": VAR("hMoveDir"), "OPERAND2": NUM(1)})}),
        "OPERAND2": EX("mh_in_n2", "operator_not", "mh_in_and2", {
            "OPERAND": EX("mh_in_ne2", "operator_equals", "mh_in_n2", {
                "OPERAND1": VAR("hRotDir"), "OPERAND2": NUM(1)})})})})
MIN = seq_in("mh_rot_in", "SUBSTACK")
C(MIN, "mh_in_t", "data_setvariableto",
  inputs={"VALUE": EX("mh_in_tm", "sensing_timer", "mh_in_t")},
  fields={"VARIABLE": ["hRotT", "hRotT"]})
C(MIN, "mh_in_d", "data_setvariableto",
  inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["hRotDir", "hRotDir"]})
MOUT = seq_in("mh_rot", "SUBSTACK2")
C(MOUT, "mh_rot_out", "control_if")
B["mh_rot_out"]["inputs"]["CONDITION"] = EX("mh_out_and", "operator_and", "mh_rot_out", {
    "OPERAND1": EX("mh_out_v", "operator_equals", "mh_out_and", {
        "OPERAND1": VAR("hRotVal"), "OPERAND2": NUM(1)}),
    "OPERAND2": EX("mh_out_n", "operator_not", "mh_out_and", {
        "OPERAND": EX("mh_out_ne", "operator_equals", "mh_out_n", {
            "OPERAND1": VAR("hRotDir"), "OPERAND2": NUM(-1)})})})
MOT = seq_in("mh_rot_out", "SUBSTACK")
C(MOT, "mh_out_t", "data_setvariableto",
  inputs={"VALUE": EX("mh_out_tm", "sensing_timer", "mh_out_t")},
  fields={"VARIABLE": ["hRotT", "hRotT"]})
C(MOT, "mh_out_d", "data_setvariableto",
  inputs={"VALUE": NUM(-1)}, fields={"VARIABLE": ["hRotDir", "hRotDir"]})


def emit_autointerp(seq, tag, val, start, drc):
    """AutoInterp.Update：value = clamp((now-start)/1, 0, 1)，反向则为 1-..."""
    C(seq, tag + "_in", "control_if")
    B[tag + "_in"]["inputs"]["CONDITION"] = EX(tag + "_inc", "operator_equals", tag + "_in", {
        "OPERAND1": VAR(drc), "OPERAND2": NUM(1)})
    SIN = seq_in(tag + "_in", "SUBSTACK")
    C(SIN, tag + "_sv", "data_setvariableto",
      inputs={"VALUE": EX(tag + "_svd", "operator_divide", tag + "_sv", {
          "NUM1": EX(tag + "_svt", "operator_subtract", tag + "_svd", {
              "NUM1": EX(tag + "_svn", "sensing_timer", tag + "_svt"),
              "NUM2": VAR(start)}),
          "NUM2": NUM(1)})},
      fields={"VARIABLE": [val, val]})
    C(SIN, tag + "_cap", "control_if")
    B[tag + "_cap"]["inputs"]["CONDITION"] = EX(tag + "_capc", "operator_gt", tag + "_cap", {
        "OPERAND1": VAR(val), "OPERAND2": NUM(1)})
    SCAP = seq_in(tag + "_cap", "SUBSTACK")
    C(SCAP, tag + "_cap1", "data_setvariableto",
      inputs={"VALUE": NUM(1)}, fields={"VARIABLE": [val, val]})
    C(SCAP, tag + "_cap2", "data_setvariableto",
      inputs={"VALUE": NUM(0)}, fields={"VARIABLE": [drc, drc]})
    C(seq, tag + "_out", "control_if")
    B[tag + "_out"]["inputs"]["CONDITION"] = EX(tag + "_outc", "operator_equals", tag + "_out", {
        "OPERAND1": VAR(drc), "OPERAND2": NUM(-1)})
    SOU = seq_in(tag + "_out", "SUBSTACK")
    C(SOU, tag + "_rv", "data_setvariableto",
      inputs={"VALUE": EX(tag + "_rvd", "operator_subtract", tag + "_rv", {
          "NUM1": NUM(1),
          "NUM2": EX(tag + "_rvs", "operator_divide", tag + "_rvd", {
              "NUM1": EX(tag + "_rvt", "operator_subtract", tag + "_rvs", {
                  "NUM1": EX(tag + "_rvn", "sensing_timer", tag + "_rvt"),
                  "NUM2": VAR(start)}),
              "NUM2": NUM(1)})})},
      fields={"VARIABLE": [val, val]})
    C(SOU, tag + "_low", "control_if")
    B[tag + "_low"]["inputs"]["CONDITION"] = EX(tag + "_lowc", "operator_lt", tag + "_low", {
        "OPERAND1": VAR(val), "OPERAND2": NUM(0)})
    SLOW = seq_in(tag + "_low", "SUBSTACK")
    C(SLOW, tag + "_low1", "data_setvariableto",
      inputs={"VALUE": NUM(0)}, fields={"VARIABLE": [val, val]})
    C(SLOW, tag + "_low2", "data_setvariableto",
      inputs={"VALUE": NUM(0)}, fields={"VARIABLE": [drc, drc]})


emit_autointerp(LOOP, "ai_mv", "hMoveVal", "hMoveT", "hMoveDir")
emit_autointerp(LOOP, "ai_rt", "hRotVal", "hRotT", "hRotDir")

# 通关收尾：原版终点刷子 TopFlatBrush(3491) 上的 ProximityTrigger 会
# AmbienceProgressChanger + TouchHandler.DisableInput + CameraLookAtPoint(7s 摇镜) + Logo 动画。
# Scratch 侧只复刻「输入锁死 + 提示收掉」，摇镜/分层混音/Logo 页见坑位清单。
il("fin_hint", "control_if")
B["fin_hint"]["inputs"]["CONDITION"] = EX("fin_hc", "operator_equals", "fin_hint",
    {"OPERAND1": VAR("ended"), "OPERAND2": NUM(1)})
FH = seq_in("fin_hint", "SUBSTACK")
C(FH, "fin_h1", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["hMoveVal", "hMoveVal"]})
C(FH, "fin_h2", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["hMoveDir", "hMoveDir"]})
C(FH, "fin_h3", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["hRotVal", "hRotVal"]})
C(FH, "fin_h4", "data_setvariableto", inputs={"VALUE": NUM(0)},
  fields={"VARIABLE": ["hRotDir", "hRotDir"]})

#  uv offset = (slot mod cols) * stepU , floor(slot / cols) * stepV
#  只在帧号变化时更新（setMeshTexCoordOffsetUV 只是 uniform，但避免每帧重复调用）
il("uv_if", "control_if")
B["uv_if"]["inputs"]["CONDITION"] = EX(
    "uv_not", "operator_not", "uv_if", {
        "OPERAND": EX("uv_eq", "operator_equals", "uv_not", {
            "OPERAND1": VAR("idaSlot"), "OPERAND2": VAR("uvSlotId")})})
UVS = seq_in("uv_if", "SUBSTACK")
C(UVS, "iuv", "xeltallivSimple3D_setMeshTexCoordOffsetUV",
   inputs={"NAME": STR("ida"),
           "U": EX("iuv_u", "operator_multiply", "iuv", {
               "NUM1": EX("iuv_m", "operator_mod", "iuv_u", {
                   "NUM1": VAR("idaSlot"), "NUM2": NUM(IDA_COLS)}),
               "NUM2": NUM(IDA_STEP_U)}),
           "V": EX("iuv_v", "operator_multiply", "iuv", {
               "NUM1": EX("iuv_f", "operator_mathop", "iuv_v", {
                   "NUM": EX("iuv_d", "operator_divide", "iuv_f", {
                       "NUM1": VAR("idaSlot"), "NUM2": NUM(IDA_COLS)})}),
               "NUM2": NUM(IDA_STEP_V)})})
B["iuv_f"]["fields"]["OPERATOR"] = ["floor", None]
C(UVS, "uv_set", "data_setvariableto",
  inputs={"VALUE": VAR("idaSlot")},
  fields={"VARIABLE": ["uvSlotId", "uvSlotId"]})

#  footstep: one per half gait cycle, two timbres alternating
il("sd_if", "control_if")
B["sd_if"]["inputs"]["CONDITION"] = EX(
    "sd_and", "operator_and", "sd_if", {
        "OPERAND1": EX("sd_lt", "operator_lt", "sd_and", {
            "OPERAND1": EX("sd_mod", "operator_mod", "sd_lt", {
                "NUM1": VAR("idaI"), "NUM2": NUM(30)}),
            "OPERAND2": VAR("stepN")}),
        "OPERAND2": EX("sd_mv", "operator_equals", "sd_and", {
            "OPERAND1": VAR("idaMoving"), "OPERAND2": NUM(1)})})
SD = seq_in("sd_if", "SUBSTACK")
#  原版脚步事件：Default / Stairs 各 6 个采样，循环取样避免连续重复。
C(SD, "sd_variant", "data_setvariableto", inputs={"VALUE": EX(
    "sd_next", "operator_add", "sd_variant", {
        "NUM1": EX("sd_vmod", "operator_mod", "sd_next", {
            "NUM1": VAR("stepVariant"), "NUM2": NUM(6)}),
        "NUM2": NUM(1)})}, fields={"VARIABLE": ["stepVariant", "stepVariant"]})
C(SD, "sd_kind", "control_if_else")
B["sd_kind"]["inputs"]["CONDITION"] = EX("sd_is_stair", "operator_equals", "sd_kind", {
    "OPERAND1": item("sd_seg", "pseg", VAR("idaI"), "sd_is_stair"),
    "OPERAND2": NUM(STAIR_SEG)})
for branch, prefix in (("SUBSTACK", "stair"), ("SUBSTACK2", "step")):
    tag = "stair" if prefix == "stair" else "flat"
    C(seq_in("sd_kind", branch), "sd_name_" + tag, "data_setvariableto",
      inputs={"VALUE": EX("sd_join_" + tag, "operator_join", "sd_name_" + tag, {
          "STRING1": STR(prefix), "STRING2": VAR("stepVariant")})},
      fields={"VARIABLE": ["stepSound", "stepSound"]})
C(SD, "sd_play", "sound_play", inputs={"SOUND_MENU": VAR("stepSound")})

# 原版 shader 的法线光照在世界空间逐帧求值；静态 OBJ 顶点色只能保存 0° 状态。
# 这里用同一公式重算 rotor/handle 的 RGB 顶点色。
il("dl_if", "control_if")
B["dl_if"]["inputs"]["CONDITION"] = EX("dl_changed", "operator_not", "dl_if", {
    "OPERAND": EX("dl_same", "operator_equals", "dl_changed", {
        "OPERAND1": VAR("angle"), "OPERAND2": VAR("lastLightAngle")})})
DLC = seq_in("dl_if", "SUBSTACK")
C(DLC, "dl_call", "procedures_call")
C(DLC, "dl_mark", "data_setvariableto", inputs={"VALUE": VAR("angle")},
  fields={"VARIABLE": ["lastLightAngle", "lastLightAngle"]})

_dl_mutation = {"tagName": "mutation", "children": [],
                "proccode": "update dynamic lighting", "argumentids": "[]",
                "argumentnames": "[]", "argumentdefaults": "[]", "warp": "true"}
B["dl_call"]["mutation"] = dict(_dl_mutation)
blk("dl_def", "procedures_definition", topLevel=True, x=60, y=300)
blk("dl_proto", "procedures_prototype", parent="dl_def", shadow=True)
B["dl_def"]["inputs"]["custom_block"] = [1, "dl_proto"]
B["dl_proto"]["mutation"] = dict(_dl_mutation)


def dl_math(bid, operator, num, parent):
    return EX(bid, "operator_mathop", parent, {"NUM": num},
              {"OPERATOR": [operator, None]})


def dl_compare(bid, opcode, a, b, parent):
    return EX(bid, opcode, parent, {"OPERAND1": a, "OPERAND2": b})


def dl_set(seq, bid, var, value):
    return C(seq, bid, "data_setvariableto", inputs={"VALUE": value},
             fields={"VARIABLE": [var, var]})


def dl_color_value(tag, channel, scale_list, offset_list, parent):
    scale = item(tag + "_scale", scale_list, VAR("dlI"), tag + "_mul")
    mul = binop(tag + "_mul", "operator_multiply", VAR("dlBase"), scale, tag + "_add")
    offset = item(tag + "_offset", offset_list, VAR("dlI"), tag + "_add")
    add = binop(tag + "_add", "operator_add", mul, offset, tag + "_255")
    return binop(tag + "_255", "operator_multiply", NUM(255), add, parent)


def dl_clamp_value(tag, parent):
    # 仅依赖标准 Scratch 运算：clamp(x,0,255)=(abs(x)-abs(x-255)+255)/2。
    absx = dl_math(tag + "_absx", "abs", VAR("dlByte"), tag + "_sub")
    delta = binop(tag + "_delta", "operator_subtract", VAR("dlByte"), NUM(255), tag + "_absdelta")
    absdelta = dl_math(tag + "_absdelta", "abs", delta, tag + "_sub")
    sub = binop(tag + "_sub", "operator_subtract", absx, absdelta, tag + "_add")
    add = binop(tag + "_add", "operator_add", sub, NUM(255), tag + "_div")
    return binop(tag + "_div", "operator_divide", add, NUM(2), parent)


def dl_replace(seq, bid, list_name, value):
    return C(seq, bid, "data_replaceitemoflist",
             inputs={"INDEX": VAR("dlI"), "ITEM": value},
             fields={"LIST": [list_name, list_name]})


def dl_min_one_abs(tag, parent):
    # dlAbs 已非负：min(x,1)=(x+1-abs(x-1))/2。
    delta = binop(tag + "_delta", "operator_subtract", VAR("dlAbs"), NUM(1), tag + "_absdelta")
    absdelta = dl_math(tag + "_absdelta", "abs", delta, tag + "_num")
    plus = binop(tag + "_plus", "operator_add", VAR("dlAbs"), NUM(1), tag + "_num")
    num = binop(tag + "_num", "operator_subtract", plus, absdelta, tag + "_div")
    return binop(tag + "_div", "operator_divide", num, NUM(2), parent)


def emit_dynamic_group(tag, group):
    prefix = "dl_" + tag + "_"
    data_prefix = "dl" + tag + "_"
    mat = DYN_MATS[group]
    count = len(DYN_GROUPS[group]["nx"])
    cmd(prefix + "init", "data_setvariableto", inputs={"VALUE": NUM(1)},
        fields={"VARIABLE": ["dlI", "dlI"]})
    cmd(prefix + "loop", "control_repeat", inputs={"TIMES": NUM(count)})
    seq = seq_in(prefix + "loop", "SUBSTACK")
    nx = item(prefix + "inx", data_prefix + "nx", VAR("dlI"), prefix + "cx")
    ny = item(prefix + "iny", data_prefix + "ny", VAR("dlI"), prefix + "sy")
    cx = binop(prefix + "cx", "operator_multiply", VAR("dlC"), nx, prefix + "rx")
    sy = binop(prefix + "sy", "operator_multiply", VAR("dlS"), ny, prefix + "rx")
    rx = binop(prefix + "rx", "operator_add", cx, sy, prefix + "setrx")
    dl_set(seq, prefix + "setrx", "dlRx", rx)
    nx2 = item(prefix + "inx2", data_prefix + "nx", VAR("dlI"), prefix + "sx")
    ny2 = item(prefix + "iny2", data_prefix + "ny", VAR("dlI"), prefix + "cy")
    sx = binop(prefix + "sx", "operator_multiply", VAR("dlS"), nx2, prefix + "negsx")
    nsx = binop(prefix + "negsx", "operator_subtract", NUM(0), sx, prefix + "ry")
    cy = binop(prefix + "cy", "operator_multiply", VAR("dlC"), ny2, prefix + "ry")
    ry = binop(prefix + "ry", "operator_add", nsx, cy, prefix + "setry")
    dl_set(seq, prefix + "setry", "dlRy", ry)
    dl_set(seq, prefix + "setnz", "dlNz",
           item(prefix + "inz", data_prefix + "nz", VAR("dlI"), prefix + "setnz"))
    xx = binop(prefix + "xx", "operator_multiply", VAR("dlRx"), VAR("dlRx"), prefix + "sumxy")
    yy = binop(prefix + "yy", "operator_multiply", VAR("dlRy"), VAR("dlRy"), prefix + "sumxy")
    xy = binop(prefix + "sumxy", "operator_add", xx, yy, prefix + "sqrt")
    dl_set(seq, prefix + "setlen", "dlLen", dl_math(prefix + "sqrt", "sqrt", xy, prefix + "setlen"))
    C(seq, prefix + "norm_if", "control_if_else")
    B[prefix + "norm_if"]["inputs"]["CONDITION"] = dl_compare(
        prefix + "norm_cond", "operator_gt", VAR("dlLen"), NUM(0.0001), prefix + "norm_if")
    norm = seq_in(prefix + "norm_if", "SUBSTACK")
    normx = binop(prefix + "normx", "operator_divide", VAR("dlRx"), VAR("dlLen"), prefix + "setnx")
    dl_set(norm, prefix + "setnx", "dlNx", normx)
    normy = binop(prefix + "normy", "operator_divide", VAR("dlRy"), VAR("dlLen"), prefix + "setny")
    dl_set(norm, prefix + "setny", "dlNy", normy)
    flat = seq_in(prefix + "norm_if", "SUBSTACK2")
    dl_set(flat, prefix + "flatx", "dlNx", VAR("dlRx"))
    dl_set(flat, prefix + "flaty", "dlNy", VAR("dlRy"))
    dl_set(seq, prefix + "absxv", "dlAbs", dl_math(prefix + "absx", "abs", VAR("dlNx"), prefix + "absxv"))
    asinx = dl_math(prefix + "asinx", "asin", dl_min_one_abs(prefix + "minx", prefix + "asinx"), prefix + "divx")
    dl_set(seq, prefix + "setax", "dlAx",
           binop(prefix + "divx", "operator_divide", asinx, NUM(90), prefix + "setax"))
    dl_set(seq, prefix + "abszv", "dlAbs", dl_math(prefix + "absz", "abs", VAR("dlNz"), prefix + "abszv"))
    asinz = dl_math(prefix + "asinz", "asin", dl_min_one_abs(prefix + "minz", prefix + "asinz"), prefix + "divz")
    dl_set(seq, prefix + "setaz", "dlAz",
           binop(prefix + "divz", "operator_divide", asinz, NUM(90), prefix + "setaz"))

    for channel, (key, light0, light1, light2, ambient) in enumerate(zip(
            ("r", "g", "b"), mat["light0"], mat["light1"], mat["light2"], mat["ambient"])):
        ct = prefix + key + "_"
        condx = dl_compare(ct + "condx", "operator_lt", VAR("dlNx"), NUM(0), ct + "sidex")
        sidex = binop(ct + "sidex", "operator_multiply", NUM(light0), condx, ct + "hx")
        hx = binop(ct + "hx", "operator_multiply", sidex, VAR("dlAx"), ct + "hsum")
        condy = dl_compare(ct + "condy", "operator_gt", VAR("dlNy"), NUM(0), ct + "sidey")
        sidey = binop(ct + "sidey", "operator_multiply", NUM(light1), condy, ct + "hy")
        omax = binop(ct + "omax", "operator_subtract", NUM(1), VAR("dlAx"), ct + "hy")
        hy = binop(ct + "hy", "operator_multiply", sidey, omax, ct + "hsum")
        horizontal = binop(ct + "hsum", "operator_add", hx, hy, ct + "hz")
        omaz = binop(ct + "omaz", "operator_subtract", NUM(1), VAR("dlAz"), ct + "hz")
        hz = binop(ct + "hz", "operator_multiply", horizontal, omaz, ct + "zsum")
        #  与 export_obj.py 的静态顶点色保持同一约定：n.z >= 0 取 LightColour2。
        condz = dl_compare(ct + "condz", "operator_gt", VAR("dlNz"), NUM(0), ct + "sidez")
        sidez = binop(ct + "sidez", "operator_multiply", NUM(light2), condz, ct + "zterm")
        zterm = binop(ct + "zterm", "operator_multiply", sidez, VAR("dlAz"), ct + "zsum")
        zsum = binop(ct + "zsum", "operator_add", hz, zterm, ct + "base")
        base = binop(ct + "base", "operator_add", zsum, NUM(ambient), ct + "setbase")
        dl_set(seq, ct + "setbase", "dlBase", base)
        dl_set(seq, ct + "setbyte", "dlByte",
               dl_color_value(ct + "color", key, data_prefix + "scale",
                              data_prefix + "o" + key, ct + "setbyte"))
        color_list = data_prefix + "c" + key
        dl_replace(seq, ct + "replace", color_list,
                   dl_clamp_value(ct + "clamp", ct + "replace"))
        if group == "handle":
            current = item(ct + "current", color_list, VAR("dlI"), ct + "dim")
            dim = binop(ct + "dim", "operator_multiply", current, NUM(_HDIM), ct + "dimreplace")
            dl_replace(seq, ct + "dimreplace", "dld_c" + key, dim)
    dl_set(seq, prefix + "next", "dlI",
           binop(prefix + "inc", "operator_add", VAR("dlI"), NUM(1), prefix + "next"))
    meshes = ["rotor"] if group == "rotor" else ["handle", "handle_dim"]
    for mesh in meshes:
        color_prefix = "dlr_" if mesh == "rotor" else ("dlh_" if mesh == "handle" else "dld_")
        cmd(prefix + "upload_" + mesh, "xeltallivSimple3D_setMeshColorsRGB",
            inputs={"NAME": STR(mesh)}, fields={"R": [color_prefix + "cr", None],
            "G": [color_prefix + "cg", None], "B": [color_prefix + "cb", None]})


prev = "dl_def"
cmd("dl_cos", "data_setvariableto",
    inputs={"VALUE": dl_math("dl_cosv", "cos", VAR("angle"), "dl_cos")},
    fields={"VARIABLE": ["dlC", "dlC"]})
cmd("dl_sin", "data_setvariableto",
    inputs={"VALUE": dl_math("dl_sinv", "sin", VAR("angle"), "dl_sin")},
    fields={"VARIABLE": ["dlS", "dlS"]})
emit_dynamic_group("r", "rotor")
emit_dynamic_group("h", "handle")

#  draw
def pos_off(tag, parent, coord, perp):
    """coord[i] + idaT * perp[i]：采样点位置 + 横向偏移（原版走整块刷子面）。"""
    return EX(tag + "_sum", "operator_add", parent, {
        "NUM1": item(tag + "_i", coord, VAR("idaI"), tag + "_sum"),
        "NUM2": EX(tag + "_m", "operator_multiply", tag + "_sum", {
            "NUM1": VAR("idaT"),
            "NUM2": item(tag + "_p", perp, VAR("idaI"), tag + "_m")})})


def view_setup(tag, py):
    """每帧重建视矩阵；py 是视空间上移量（终点摇镜）。"""
    il("vs_%s" % tag, "xeltallivSimple3D_matSelect",
       fields={"TRANSFORM": ["worldToView", None]})
    il("vi_%s" % tag, "xeltallivSimple3D_matStartWithIdentity")
    il("vm_%s" % tag, "xeltallivSimple3D_matMove",
       inputs={"X": NUM(0), "Y": py, "Z": NUM(CAM_Z)})
    il("vx_%s" % tag, "xeltallivSimple3D_matRotate",
       inputs={"ANGLE": ANG(CAM_PITCH)}, fields={"AXIS": ["X", None]})
    il("vy_%s" % tag, "xeltallivSimple3D_matRotate",
       inputs={"ANGLE": ANG(CAM_YAW)}, fields={"AXIS": ["Y", None]})


def model_matrix(tag, pivot=False, axis="Y", pivot_pt=None):
    il("sel_%s" % tag, "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["modelToWorld", None]})
    il("id_%s" % tag, "xeltallivSimple3D_matStartWithIdentity")
    il("sc_%s" % tag, "xeltallivSimple3D_matScale",
       inputs={"X": NUM(SCALE), "Y": NUM(SCALE), "Z": NUM(SCALE)})
    il("ct_%s" % tag, "xeltallivSimple3D_matMove",
       inputs={"X": NUM(-CENTER[0]), "Y": NUM(-CENTER[1]), "Z": NUM(-CENTER[2])})
    if pivot:
        #  右乘顺序：M = S * T(-CENTER) * T(P) * R * T(-P)，最右边的 T(-P) 先作用于顶点，
        #  所以网格是「先平移到轴心 -> 旋转 -> 平移回去」，即绕 P 点转。
        P = pivot_pt or PIVOT
        il("pv1_%s" % tag, "xeltallivSimple3D_matMove",
           inputs={"X": NUM(P[0]), "Y": NUM(P[1]), "Z": NUM(P[2])})
        il("rot_%s" % tag, "xeltallivSimple3D_matRotate",
           inputs={"ANGLE": VAR("angle")}, fields={"AXIS": [axis, None]})
        il("pv2_%s" % tag, "xeltallivSimple3D_matMove",
           inputs={"X": NUM(-P[0]), "Y": NUM(-P[1]), "Z": NUM(-P[2])})

#  清屏紧贴开画：这样中间那些 repeat 让出的帧，画面上仍是上一帧完整的关卡，
#  不会出现「清完还没画」的空白帧（那就是整层闪一下的根因）。
il("clr2", "xeltallivSimple3D_clear", inputs={})
B["clr2"]["inputs"]["LAYERS"] = [1, "menu_clr2"]
blk("menu_clr2", "xeltallivSimple3D_menu_clearLayers",
    fields={"clearLayers": ["color and depth", None]}, shadow=True)
B["menu_clr2"]["parent"] = "clr2"

# 背景板：顶点已预变换到与关卡相同的后置空间，用单位矩阵直接画，深度最远。
# 视差：远景层只跟随 camPY 的一小部分（ParallaxShifter depth=7 的近似）。
view_setup("bg", EX("vsp_bg", "operator_multiply", "vm_bg", {
    "NUM1": VAR("camPY"), "NUM2": NUM(BG_PARALLAX)}))
il("sel_bg", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["modelToWorld", None]})
il("id_bg", "xeltallivSimple3D_matStartWithIdentity")
il("dm_bg", "xeltallivSimple3D_drawMesh", inputs={"NAME": STR("bg")})

#  清屏之后按本帧的镜头位置重建视矩阵，关卡整体随 camPY 移动
view_setup("lv", VAR("camPY"))

#  光池（PreludeLightPool）是贴地的原版光斑网格：材质所有灯光为 0、环境色为 1，
#  即顶点色恒为 1，直接显示原版图集本身。先画它，再画关卡地面。
for mesh in ("pool", "level"):
    model_matrix(mesh)
    il("dm_%s" % mesh, "xeltallivSimple3D_drawMesh", inputs={"NAME": STR(mesh)})

# 转台立柱：绕轴心 PIVOT=(1,0,-4) 的世界 Z 轴翻转 -> 视觉上是「上下倒」，
# 竖立的方柱转 90° 后变成水平桥。
model_matrix("rotor", pivot=True, axis="Z")
il("dm_rotor", "xeltallivSimple3D_drawMesh", inputs={"NAME": STR("rotor")})
# 轮盘与立柱同轴刚性连接：handle.obj 厚度方向是 Z（3.0 x 3.0 x 0.75），
# 轮盘平面 = XY，转轴 = Z，圆心 HANDLE_PIVOT=(1,0,-5.884) 正好落在立柱的转轴延长线上。
# 因此它只需要和立柱同一个 Z 轴旋转：既在自身平面内「前后转」，又被立柱带着走。
# （不要再叠加 X 轴自转，那会把轮盘翻成侧立/边缘朝镜头。）
model_matrix("handle", pivot=True, axis="Z", pivot_pt=HANDLE_PIVOT)
#  两种状态：可拖动（发光） / 艾达站在机关上（GlowDecrease -> 暗色）。
#  矩阵相同，只是换一张预烘焙网格画，不涉及运行时改贴图。
il("dm_handle_if", "control_if_else")
B["dm_handle_if"]["inputs"]["CONDITION"] = EX("dmh_eq", "operator_equals", "dm_handle_if", {
    "OPERAND1": VAR("rotLock"), "OPERAND2": NUM(0)})
blk("dm_handle", "xeltallivSimple3D_drawMesh",
    inputs={"NAME": STR("handle")}, parent="dm_handle_if")
B["dm_handle_if"]["inputs"]["SUBSTACK"] = [2, "dm_handle"]
blk("dm_handle_off", "xeltallivSimple3D_drawMesh",
    inputs={"NAME": STR("handle_dim")}, parent="dm_handle_if")
B["dm_handle_if"]["inputs"]["SUBSTACK2"] = [2, "dm_handle_off"]

# 艾达脚下投影（原版 Player/DropShadow）：贴地水平四边形，位置 = 当前路径点，
# 与刷子同面所以抬高 SHADOW_LIFT 避免 z-fighting；Ida 之前画，深度让墙/柱正常遮挡。
il("sh_m", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["modelToWorld", None]})
il("sh_id", "xeltallivSimple3D_matStartWithIdentity")
il("sh_sc", "xeltallivSimple3D_matScale",
   inputs={"X": NUM(SCALE), "Y": NUM(SCALE), "Z": NUM(SCALE)})
il("sh_ct", "xeltallivSimple3D_matMove",
   inputs={"X": NUM(-CENTER[0]), "Y": NUM(-CENTER[1]), "Z": NUM(-CENTER[2])})
il("sh_pv", "xeltallivSimple3D_matMove", inputs={
    "X": pos_off("sh_px", "sh_pv", "px", "ptx"),
    "Y": EX("sh_py", "operator_add", "sh_pv", {
        "NUM1": item("sh_pyt", "py", VAR("idaI"), "sh_py"),
        "NUM2": NUM(SHADOW_LIFT)}),
    "Z": pos_off("sh_pz", "sh_pv", "pz", "ptz")})
il("sh_sz", "xeltallivSimple3D_matScale",
   inputs={"X": NUM(SHADOW_SIZE), "Y": NUM(SHADOW_SIZE), "Z": NUM(SHADOW_SIZE)})
il("sh_dm", "xeltallivSimple3D_drawMesh", inputs={"NAME": STR("shadow")})

# Ida 最后画：透明像素会写深度，放在末尾才不会在背景/关卡上挖洞
il("is_m", "xeltallivSimple3D_matSelect", fields={"TRANSFORM": ["modelToWorld", None]})
il("i_id", "xeltallivSimple3D_matStartWithIdentity")
# matMove / matScale 都是右乘（M = M * T），先 move 再 scale 才是「只缩放网格、不缩放位置」：
# 顶点' = S*v + T。若先 scale，T 会一起被 1.55 放大，Ida 会被推离模型中心。
il("i_mv", "xeltallivSimple3D_matMove", inputs={
    "X": EX("i_mx", "operator_multiply", "i_mv", {
        "NUM1": EX("i_mx_s", "operator_subtract", "i_mx", {
            "NUM1": pos_off("i_mx_p", "i_mx_s", "px", "ptx"),
            "NUM2": NUM(CENTER[0] - IDA_SHIFT[0])}),
        "NUM2": NUM(SCALE)}),
    "Y": EX("i_my", "operator_multiply", "i_mv", {
        "NUM1": EX("i_my_s", "operator_subtract", "i_my", {
            "NUM1": item("i_my_it", "py", VAR("idaI"), "i_my_s"),
            "NUM2": NUM(CENTER[1] - IDA_SHIFT[1])}),
        "NUM2": NUM(SCALE)}),
    "Z": EX("i_mz", "operator_multiply", "i_mv", {
        "NUM1": EX("i_mz_s", "operator_subtract", "i_mz", {
            "NUM1": pos_off("i_mz_p", "i_mz_s", "pz", "ptz"),
            "NUM2": NUM(CENTER[2] - IDA_SHIFT[2])}),
        "NUM2": NUM(SCALE)})})
il("i_sc", "xeltallivSimple3D_matScale",
   inputs={"X": NUM(SCALE * IDA_ZOOM), "Y": NUM(SCALE * IDA_ZOOM),
           "Z": NUM(SCALE * IDA_ZOOM)})
il("i_dm", "xeltallivSimple3D_drawMesh", inputs={"NAME": STR("ida")})

# --- 4. fps counter ---------------------------------------------------------
il("fs1", "data_setvariableto",
   inputs={"VALUE": EX("round_fps", "operator_round", "fs1", {
       "NUM": EX("div_fps", "operator_divide", "round_fps", {
           "NUM1": NUM(1),
           "NUM2": EX("dt", "operator_subtract", "div_fps", {
               "NUM1": EX("t1", "sensing_timer", "dt"),
               "NUM2": VAR("fpsLast")})})})},
   fields={"VARIABLE": ["fps", "fpsId"]})
il("fs2", "data_setvariableto", inputs={"VALUE": EX("t2", "sensing_timer", "fs2")},
   fields={"VARIABLE": ["fpsLast", "fpsLastId"]})

# ---------------------------------------------------------------- list data
lists = {}
for mesh, obj, tex in MESHES:
    lists["obj_" + mesh] = [obj, read_lines(os.path.join(BUILD, obj))]
lists["obj_ida"] = ["ida.obj", read_lines(os.path.join(BUILD, "ida.obj"))]
for _cm in CV_MESHES:
    #  列表名必须与 SRCLIST 里给的文件名一致（setMeshFromFile 按列表名取源）。
    lists["obj_cover_" + _cm["name"]] = [_cm["obj"],
                                         read_lines(os.path.join(BUILD, _cm["obj"]))]

lists["px"] = ["px", [p["p"][0] for p in P_PTS]]
lists["py"] = ["py", [p["p"][1] for p in P_PTS]]
lists["pz"] = ["pz", [p["p"][2] for p in P_PTS]]
lists["pvf"] = ["pvf", [p["vf"] * NWALK for p in P_PTS]]
lists["pvb"] = ["pvb", [p["vb"] * NWALK for p in P_PTS]]
lists["pg"] = ["pg", [p["g"] for p in P_PTS]]
lists["pseg"] = ["pseg", [p["seg"] for p in P_PTS]]
lists["pbrg"] = ["pbrg", [0, 1, 0, 0]]
lists["chord"] = ["chord", [0, 2, 4, 7]]
lists["sx"] = ["sx", SX]
lists["sy"] = ["sy", SY]
lists["pvis"] = ["pvis", VIS]
lists["gpicki"] = ["gpicki", GPICK_I]
lists["gpickt"] = ["gpickt", GPICK_T]


def _run_edges(keys):
    """每个采样点所在「同一条折线段」的首/末下标（1 基，供 Scratch 列表用）。"""
    starts, ends = [], []
    i, n = 0, len(keys)
    while i < n:
        j = i
        while j + 1 < n and keys[j + 1] == keys[i]:
            j += 1
        for _ in range(i, j + 1):
            starts.append(i + 1)
            ends.append(j + 1)
        i = j + 1
    return starts, ends


_pss, _pse = _run_edges([p["seg"] for p in P_PTS])
lists["pss"] = ["pss", _pss]
lists["pse"] = ["pse", _pse]
lists["ptx"] = ["ptx", [p.get("ptx", 0.0) for p in P_PTS]]
lists["ptz"] = ["ptz", [p.get("ptz", 0.0) for p in P_PTS]]
for _tag, _group in (("r", "rotor"), ("h", "handle")):
    _dyn = DYN_GROUPS[_group]
    for _key in ("nx", "ny", "nz", "scale", "or", "og", "ob"):
        lists["dl%s_%s" % (_tag, _key)] = ["dl%s_%s" % (_tag, _key), _dyn[_key]]
    for _key in ("cr", "cg", "cb"):
        lists["dl%s_%s" % (_tag, _key)] = ["dl%s_%s" % (_tag, _key),
                                                   [0] * len(_dyn["nx"])]
for _key in ("cr", "cg", "cb"):
    lists["dld_" + _key] = ["dld_" + _key, [0] * len(DYN_GROUPS["handle"]["nx"])]

CONFIG_TEXT = ('Configuration for https://turbowarp.org/\n'
               "You can move, resize, and minimize this comment, but don't edit it by hand. "
               'This comment can be deleted to remove the stored settings.\n'
               '{"width":%d,"height":%d,"runtimeOptions":{"fps":60}} // _twconfig_'
               % (W, H))

with zipfile.ZipFile(os.path.join(TMP, "texturesUV.sb3")) as z:
    blank = z.read("4fa1276e7b387ed4a10c5e88831bb9b8.png")

STAGE_VARS = {
    #  场景容器：scene 0=封面 1=第一章；cvPress 是封面点击的边沿锁。
    "scene": ["scene", 0], "cvPress": ["cvPress", 0],
    "angleId": ["angle", 0], "fpsId": ["fps", 0], "fpsLastId": ["fpsLast", 0],
    "frameDt": ["frameDt", 0],
    "dragging": ["dragging", 0], "snapping": ["snapping", 0],
    "lastPhi": ["lastPhi", 0], "phi": ["phi", 0], "dphi": ["dphi", 0],
    "wx": ["wx", 0], "wy": ["wy", 0], "dx": ["dx", 0], "dy": ["dy", 0],
    "rotSpeed": ["rotSpeed", 0],
    # NotchedSlider 的状态（原版 1/120s 固定子步物理）
    "svgVel": ["svgVel", 0], "svgV1": ["svgV1", 0], "svgV2": ["svgV2", 0],
    "svgF": ["svgF", 0], "svgHold": ["svgHold", 0], "svgTgt": ["svgTgt", 0],
    "svgDir": ["svgDir", 1], "svgStat": ["svgStat", 0], "svgN": ["svgN", 0],
    "svgNear": ["svgNear", 0], "svgT": ["svgT", 0], "svgA": ["svgA", 0],
    "subDt": ["subDt", 0],
    # PreludeLogic 的提示状态（AutoInterp 值 + 计时）
    "rotAligned": ["rotAligned", 0], "hF": ["hF", 0],
    "lastIdaMoved": ["lastIdaMoved", 0], "lastRotMoved": ["lastRotMoved", 0],
    "hMoveVal": ["hMoveVal", 0], "hRotVal": ["hRotVal", 0],
    "hMoveT": ["hMoveT", 0], "hRotT": ["hRotT", 0],
    "hMoveDir": ["hMoveDir", 0], "hRotDir": ["hRotDir", 0],
    "idaI": ["idaI", 1], "idaDirI": ["idaDirI", 1], "idaDirEff": ["idaDirEff", 0],
    "idaTarget": ["idaTarget", 1], "idaMoving": ["idaMoving", 0],
    # 出生朝向照抄原版：Player 的初始旋转 = bucket 0（见 SPAWN_VIEW），
    # 玩家点路之后才转向行进方向。
    "idaBase": ["idaBase", SPAWN_VIEW * NWALK], "idaIdle": ["idaIdle", 0], "idaSlot": ["idaSlot", 0],
    "uvSlotId": ["uvSlotId", -1],
    "prevDown": ["prevDown", 0], "hasMoved": ["hasMoved", 0],
    "atGate": ["atGate", 0], "gateT": ["gateT", 0],
    "stepN": ["stepN", 0], "moveCarry": ["moveCarry", 0],
    "walkSpeed": ["walkSpeed", WALK_SPEED], "stepVariant": ["stepVariant", 0],
    "stepSound": ["stepSound", ""],
    "bridgeCrossed": ["bridgeCrossed", 0],
    "pressX": ["pressX", 0], "pressY": ["pressY", 0],
    "ended": ["ended", 0],
    # 机关锁定：站在立柱上时禁止拖动轮盘（Draggable.lockWhenCharacterPresent=1）
    "rotLock": ["rotLock", 0],
    # 横向偏移：原版可以走在整个刷子面上，这里用「路线弧长 + 垂直于路线的偏移」表示
    "idaT": ["idaT", 0], "idaT0": ["idaT0", 0], "idaT1": ["idaT1", 0],
    "idaI0": ["idaI0", 1],
    # 竖琴越档音符（MoverAudio motionType=3）
    "lastAngleRot": ["lastAngleRot", 0], "noteNPos": ["noteNPos", 0],
    "lastNoteNotch": ["lastNoteNotch", 0], "rotSound": ["rotSound", ""],
    "mx": ["mx", 0], "my": ["my", 0],
    "pickBest": ["pickBest", 1], "pickD": ["pickD", 999999], "pickI": ["pickI", 1],
    "pickRow": ["pickRow", 0],
    "lastLightAngle": ["lastLightAngle", -999],
    "dlI": ["dlI", 1], "dlC": ["dlC", 1], "dlS": ["dlS", 0],
    "dlRx": ["dlRx", 0], "dlRy": ["dlRy", 0], "dlNz": ["dlNz", 0],
    "dlLen": ["dlLen", 0], "dlNx": ["dlNx", 0], "dlNy": ["dlNy", 0],
    "dlAx": ["dlAx", 0], "dlAz": ["dlAz", 0], "dlBase": ["dlBase", 0],
    "dlByte": ["dlByte", 0], "dlAbs": ["dlAbs", 0],
}

#  DragHistory 的环形样本（松手时算甩动速度用）
lists["dht"] = ["dht", []]
lists["dha"] = ["dha", []]

# ---------------------------------------------------------------- sprites
SPRITES = []


def add_sprite(name, x, y, costumes, blocks, variables, volume=100, layer=1, size=100):
    SPRITES.append({
        "isStage": False, "name": name,
        "variables": variables, "lists": {}, "broadcasts": {},
        "blocks": blocks, "comments": {},
        "currentCostume": 0, "costumes": costumes, "sounds": [],
        "volume": volume, "layerOrder": layer,
        "visible": False, "x": x, "y": y, "size": size, "direction": 90,
        "draggable": False, "rotationStyle": "all around",
    })


def hint_sprite(pos, val_var):
    """原版 AutoInterp.value 就是提示的 alpha：1 秒线性淡入淡出，直接驱动 ghost。"""
    bl = {}

    def add(bid, opcode, nxt=None, parent=None, inputs=None, fields=None,
            top=False, x=60, y=60):
        bl[bid] = {"opcode": opcode, "next": nxt, "parent": parent,
                   "inputs": inputs or {}, "fields": fields or {},
                   "shadow": False, "topLevel": top}
        if top:
            bl[bid]["x"] = x
            bl[bid]["y"] = y
        return bid

    add("hm_flag", "event_whenflagclicked", "hm_go", None, top=True)
    add("hm_go", "motion_gotoxy", "hm_front", "hm_flag",
        {"X": NUM(pos[0]), "Y": NUM(pos[1])})
    add("hm_front", "looks_gotofrontback", "hm_show", "hm_go",
        fields={"FRONT_BACK": ["front", None]})
    add("hm_show", "looks_show", "hm_forever", "hm_front")
    add("hm_forever", "control_forever", None, "hm_show",
        {"SUBSTACK": [2, "hm_apply"]})
    #  ghost = 100 * (1 - value)
    add("hm_apply", "looks_seteffectto", None, "hm_forever",
        {"VALUE": [2, "hm_gv"]}, {"EFFECT": ["GHOST", None]})
    add("hm_gv", "operator_subtract", None, "hm_apply",
        {"NUM1": NUM(100), "NUM2": [2, "hm_g100"]})
    add("hm_g100", "operator_multiply", None, "hm_gv",
        {"NUM1": NUM(100), "NUM2": [3, [12, val_var, val_var], [4, "0"]]})
    return bl


add_sprite("HintMove", HINT_MOVE_POS[0], HINT_MOVE_POS[1],
           [costume_entry("hint_move", "hint_move.png", _HL["ss"])],
           hint_sprite(HINT_MOVE_POS, "hMoveVal"),
           {}, layer=2, size=HINT_SIZE)

add_sprite("HintRotate", HINT_ROT_POS[0], HINT_ROT_POS[1],
           [costume_entry("hint_rotate", "hint_rotate.png", _HL["ss"])],
           hint_sprite(HINT_ROT_POS, "hRotVal"),
           {}, layer=3, size=HINT_SIZE)


def build_script(prefix, ops, top=None):
    """linear script builder: ops = [{op, inputs, fields, body}]"""
    import copy as _copy
    bl = {}
    counter = [0]

    def emit(op):
        bid = "%s_%d" % (prefix, counter[0])
        counter[0] += 1
        bl[bid] = {"opcode": op["op"], "next": None, "parent": None,
                   "inputs": _copy.deepcopy(op.get("inputs", {})),
                   "fields": _copy.deepcopy(op.get("fields", {})),
                   "shadow": False, "topLevel": False}
        return bid

    first, prev = None, None
    for op in ops:
        bid = emit(op)
        if first is None:
            first = bid
            if top:
                bl[bid]["topLevel"] = True
                bl[bid]["x"], bl[bid]["y"] = top
        else:
            bl[prev]["next"] = bid
            bl[bid]["parent"] = prev
        if op.get("body"):
            body_first = build_script(prefix + "b", op["body"])
            bl.update(body_first[1])
            bl[bid]["inputs"]["SUBSTACK"] = [2, body_first[0]]
            body_first[1][body_first[0]]["parent"] = bid
        prev = bid
    return first, bl


# --- 开场淡入 ---------------------------------------------------------------
_fade_first, _fade_blocks = build_script("fd", [
    {"op": "event_whenflagclicked"},
    {"op": "looks_gotofrontback", "fields": {"FRONT_BACK": ["front", None]}},
    {"op": "motion_gotoxy", "inputs": {"X": NUM(0), "Y": NUM(0)}},
    {"op": "looks_show"},
    {"op": "looks_seteffectto", "inputs": {"VALUE": NUM(0)},
     "fields": {"EFFECT": ["GHOST", None]}},
    {"op": "control_repeat", "inputs": {"TIMES": [1, [6, "26"]]},
     "body": [{"op": "looks_changeeffectby", "inputs": {"CHANGE": NUM("4.2")},
               "fields": {"EFFECT": ["GHOST", None]}}]},
    {"op": "looks_hide"},
], top=(60, 60))
# --- 封面 -> 第一章：黑场切换 -----------------------------------------------
#  原版点第一章门户后是淡出到黑、换场景、再淡入。这里黑幕由 Fade 角色承担：
#  黑幕盖住画面后再把 scene 置 1，下一帧舞台画的就是第一章，然后淡回去。
blk("fn_flag", "event_whenbroadcastreceived", next="fn_front", topLevel=True, x=320, y=60,
    fields={"BROADCAST_OPTION": ["chap1", "chp1"]})
blk("fn_front", "looks_gotofrontback", parent="fn_flag", next="fn_go",
    fields={"FRONT_BACK": ["front", None]})
blk("fn_go", "motion_gotoxy", parent="fn_front", next="fn_show",
    inputs={"X": NUM(0), "Y": NUM(0)})
blk("fn_show", "looks_show", parent="fn_go", next="fn_g0")
blk("fn_g0", "looks_seteffectto", parent="fn_show", next="fn_rep1",
    inputs={"VALUE": NUM(0)}, fields={"EFFECT": ["GHOST", None]})
blk("fn_rep1", "control_repeat", parent="fn_g0", next="fn_fps",
    inputs={"TIMES": [1, [6, "10"]], "SUBSTACK": [2, "fn_gplus"]})
blk("fn_gplus", "looks_changeeffectby", parent="fn_rep1",
    inputs={"CHANGE": NUM(10)}, fields={"EFFECT": ["GHOST", None]})
#  黑场期间舞台不跑第一章，frameDt 的上一帧时间戳要重置，否则切进去的第一帧
#  会算出「整个封面时长」的巨大 dt。
blk("fn_fps", "data_setvariableto", parent="fn_rep1", next="fn_scene",
    inputs={"VALUE": [2, "fn_timer"]}, fields={"VARIABLE": ["fpsLast", "fpsLastId"]})
blk("fn_timer", "sensing_timer", parent="fn_fps", shadow=False)
blk("fn_scene", "data_setvariableto", parent="fn_fps", next="fn_wait",
    inputs={"VALUE": NUM(1)}, fields={"VARIABLE": ["scene", "scene"]})
blk("fn_wait", "control_wait", parent="fn_scene", next="fn_rep2",
    inputs={"DURATION": NUM(0.12)})
blk("fn_rep2", "control_repeat", parent="fn_wait", next="fn_hide",
    inputs={"TIMES": [1, [6, "25"]], "SUBSTACK": [2, "fn_gminus"]})
blk("fn_gminus", "looks_changeeffectby", parent="fn_rep2",
    inputs={"CHANGE": NUM(-4)}, fields={"EFFECT": ["GHOST", None]})
blk("fn_hide", "looks_hide", parent="fn_rep2")
#  这些积木属于 Fade 角色，不能留在舞台的 blocks 里（同 id 出现在两个 target 会冲突）。
for _k in [k for k in B if k.startswith("fn_")]:
    _fade_blocks[_k] = B.pop(_k)
add_sprite("Fade", 0, 0, [FADE_COSTUME], _fade_blocks, {}, layer=20)

# --- 点地涟漪 ---------------------------------------------------------------
_rip_first, _rip_blocks = build_script("rp", [
    {"op": "event_whenbroadcastreceived",
     "fields": {"BROADCAST_OPTION": ["ripple", "rip1"]}},
    {"op": "motion_gotoxy", "inputs": {"X": VAR("pressX"), "Y": VAR("pressY")}},
    {"op": "looks_show"},
    {"op": "looks_setsizeto", "inputs": {"SIZE": NUM(58)}},
    {"op": "looks_seteffectto", "inputs": {"VALUE": NUM(0)},
     "fields": {"EFFECT": ["GHOST", None]}},
    {"op": "control_repeat", "inputs": {"TIMES": [1, [6, "10"]]},
     "body": [{"op": "looks_changesizeby", "inputs": {"CHANGE": NUM(25)}},
              {"op": "looks_changeeffectby", "inputs": {"CHANGE": NUM(9)},
               "fields": {"EFFECT": ["GHOST", None]}}]},
    {"op": "looks_hide"},
], top=(60, 200))
add_sprite("Ripple", 0, 0, [RIPPLE_COSTUME], _rip_blocks, {}, layer=4)

# 落点中心的亮点：先亮出来再快速淡掉（原版 worldSpaceParticles 的那颗小光点）
_ripd_first, _ripd_blocks = build_script("rd", [
    {"op": "event_whenbroadcastreceived",
     "fields": {"BROADCAST_OPTION": ["ripple", "rip1"]}},
    {"op": "motion_gotoxy", "inputs": {"X": VAR("pressX"), "Y": VAR("pressY")}},
    {"op": "looks_show"},
    {"op": "looks_setsizeto", "inputs": {"SIZE": NUM(111)}},
    {"op": "looks_seteffectto", "inputs": {"VALUE": NUM(0)},
     "fields": {"EFFECT": ["GHOST", None]}},
    {"op": "control_repeat", "inputs": {"TIMES": [1, [6, "5"]]},
     "body": [{"op": "looks_changesizeby", "inputs": {"CHANGE": NUM(13)}},
              {"op": "looks_changeeffectby", "inputs": {"CHANGE": NUM(19)},
               "fields": {"EFFECT": ["GHOST", None]}}]},
    {"op": "looks_hide"},
], top=(300, 200))
add_sprite("RippleDot", 0, 0, [RIPPLE_DOT_COSTUME], _ripd_blocks, {}, layer=5)


# --- original music + looping ambience ---------------------------------------
# PreludeAmbience.prefab：根事件淡入 2 秒（已烘焙进音频文件）；motif 不循环，
# 环境层循环且 _volume=0.4216965。拆成两个角色，避免共用 Scratch 音量。
def add_audio_sprite(name, sound_name, target_volume, looped, layer, gate=None,
                    start=None):
    """gate: 变量名元组；给了就只在 (v1=1 or v2=1) 期间循环播放。
    start: 广播 (name, id)；给了就等这条广播再出声（第一章从封面切进去才开始）。"""
    prefix = "au_" + name.lower() + "_"
    bl = {}

    def add(bid, opcode, nxt=None, parent=None, inputs=None, fields=None,
            top=False, shadow=False, x=60, y=60):
        bid = prefix + bid
        parent = prefix + parent if parent else None
        nxt = prefix + nxt if nxt else None
        bl[bid] = {"opcode": opcode, "next": nxt, "parent": parent,
                   "inputs": inputs or {}, "fields": fields or {},
                   "shadow": shadow, "topLevel": top}
        if top:
            bl[bid]["x"], bl[bid]["y"] = x, y
        return bid

    if start:
        add("flag", "event_whenbroadcastreceived", "vol0", top=True,
            fields={"BROADCAST_OPTION": list(start)})
    else:
        add("flag", "event_whenflagclicked", "vol0", top=True)
    add("vol0", "sound_setvolumeto", "loop" if looped else "play", "flag",
        {"VOLUME": NUM(target_volume)})
    if looped:
        add("loop", "control_forever", parent="vol0",
            inputs={"SUBSTACK": [2, prefix + ("wait" if gate else "play")]})
    if gate:
        add("wait", "control_wait_until", "play", "loop",
            {"CONDITION": [2, prefix + "c_or"]})
        add("c_or", "operator_or", parent="wait",
            inputs={"OPERAND1": [2, prefix + "c_eq1"],
                    "OPERAND2": [2, prefix + "c_eq2"]})
        for i, gv in enumerate(gate):
            add("c_eq%d" % (i + 1), "operator_equals", parent="c_or",
                inputs={"OPERAND1": [3, [12, gv, gv], [4, "0"]],
                        "OPERAND2": [1, [4, "1"]]})
    add("play", "sound_playuntildone",
        parent="wait" if gate else ("loop" if looped else "vol0"),
        inputs={"SOUND_MENU": [1, prefix + "menu"]})
    add("menu", "sound_sounds_menu", parent="play", shadow=True,
        fields={"SOUND_MENU": [sound_name, None]})

    SPRITES.append({
        "isStage": False, "name": name,
        "variables": {}, "lists": {}, "broadcasts": {},
        "blocks": bl, "comments": {},
        "currentCostume": 0, "costumes": [{"name": "blank", "bitmapResolution": 2,
                                           "dataFormat": "png", "assetId": BLANK_MD5,
                                           "md5ext": BLANK_MD5 + ".png",
                                           "rotationCenterX": 0, "rotationCenterY": 0}],
        "sounds": [s for s in MUSIC_SOUNDS if s["name"] == sound_name],
        "volume": target_volume, "layerOrder": layer,
        "visible": False, "x": 0, "y": 0, "size": 100, "direction": 90,
        "draggable": False, "rotationStyle": "all around",
    })


add_audio_sprite("Music", "prelude_music", 100, False, 10, start=("chap1", "chp1"))
add_audio_sprite("Ambience", "prelude_amb", 42.16965, True, 11, start=("chap1", "chp1"))

project = {
    "meta": {"semver": "3.0.0", "vm": "0.2.0", "agent": ""},
    "extensions": ["xeltallivSimple3D"],
    "extensionURLs": {"xeltallivSimple3D": "https://extensions.turbowarp.org/Xeltalliv/simple3D.js"},
    "monitors": [],
    "targets": [{
        "isStage": True, "name": "Stage",
        "variables": STAGE_VARS,
        "lists": lists, "broadcasts": {"rip1": "ripple", "chp1": "chap1"},
        "blocks": B,
        "comments": {"twconfig*comment/id/": {
            "blockId": None, "x": 50, "y": 50, "width": 350, "height": 170,
            "minimized": False, "text": CONFIG_TEXT}},
        "currentCostume": 0, "costumes": stage_costumes, "sounds": sounds,
        "volume": 100, "layerOrder": 0, "tempo": 60,
        "videoTransparency": 50, "videoState": "on", "textToSpeechLanguage": None,
    }] + SPRITES,
}

with zipfile.ZipFile(OUT, "w", zipfile.ZIP_DEFLATED) as z:
    z.writestr("project.json", json.dumps(project))
    z.writestr("4fa1276e7b387ed4a10c5e88831bb9b8.png", blank)
    for name, data in asset_files.items():
        z.writestr(name, data)

print("written", OUT, os.path.getsize(OUT), "bytes")
print("blocks:", len(B), "sprites:", [s["name"] for s in SPRITES])
print("lists:", {k: len(v[1]) for k, v in lists.items()})
