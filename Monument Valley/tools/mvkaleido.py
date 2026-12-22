"""从原版资产还原 LevelSelect 关卡徽章 Kaleidoscope 的静态几何（两个子网格）。

事实来源：
  * LevelSelect.unity：LevelPortal0/Kaleidoscope/Kaleidoscope 的 SkinnedMeshRenderer，
    m_Materials 顺序 = 子网格顺序（[0] Button_I_Mat 八角数字板，[1] Prelude_Panning_Mat 花瓣环）；
  * Mesh/Kaleidoscope.asset：m_BindPose（9 根骨骼，对应 KaleidoscopeArmature 的 1..8 + Root）；
  * Mesh/Kaleidoscope.glb：SubMesh_0（304 顶点，圆盘）/ SubMesh_1（36 顶点，8 瓣环）的
    POSITION / TEXCOORD_0 / JOINTS_0 / WEIGHTS_0。

场景里保存的骨骼姿态是刚体（9 根骨骼的 skin 矩阵最大离散度 1.2e-6），所以蒙皮不会改变
形状，只在世界空间做一次刚体变换；这里仍按标准蒙皮公式逐顶点计算：
    v_world = Σ w_i · (boneWorld_i · bindPose_i · v_mesh)
输出坐标是 GLB 空间（x 轴取反，与 LevelSelect.glb 一致）。
"""
import re

import numpy as np

import mvlogo as M

PORTAL_ROOT = ("LEVELSELECTTOY/45/45Rotator/BoxTilt/RotatorSlave/Floating/"
               "PortalContainer/LevelPortal0/Kaleidoscope/Kaleidoscope")
GROUP_NAMES = ("portal_plate", "portal_petals")   # 与 m_Materials 顺序一致


def _renderer_body():
    for gid, g in M.GOS.items():
        if g["name"] != "Kaleidoscope":
            continue
        tf = M.GO_OF_TF.get(gid)
        if not tf or not M.path_of(tf).endswith(PORTAL_ROOT):
            continue
        for c in g["components"]:
            cls, body = M.DOCS.get(c, (None, ""))
            if cls == 137:
                return body
    raise RuntimeError("LevelPortal0 的 Kaleidoscope SkinnedMeshRenderer 未找到")


BODY = _renderer_body()
MESH_GUID = re.search(r"m_Mesh: \{fileID: \d+, guid: (\w+)", BODY).group(1)
BONES = [int(x) for x in re.findall(
    r"fileID: (\d+)", re.search(r"m_Bones:\s*\n((?:\s*- \{fileID: \d+\}\n)+)", BODY).group(1))]
MESH_ASSET = M.GUID[MESH_GUID]
BINDPOSE = M._bindposes(MESH_ASSET)


def _skin():
    mats = []
    for b in BONES:
        w = M.world(b)
        mats.append(np.asarray(w[0]) if isinstance(w, tuple) else np.asarray(w))
    return [mats[j] @ BINDPOSE[j] for j in range(len(BONES))]


SKIN = _skin()

# ---------------------------------------------------------------- 解锁姿态
#  原版封面上的徽章是「已解锁」状态：花瓣在 Unlocking.anim 末帧张开到外圈
#  （径向 0.711..2.647 -> 0.483..2.494），数字板整块露出、花瓣之间留缝。
#  场景里保存的姿态是闭合态（花瓣压住数字板边缘），与截图不符，所以这里按
#  Unlocking.anim 的骨骼曲线重建张开姿态。曲线只改旋转/位移，深度方向不变。
ANIM = M.ASSETS / "AnimationClip" / "Unlocking.anim"


def _curves(tag):
    text = ANIM.read_text(encoding="utf-8", errors="replace")
    seg = text.split(tag, 1)[1]
    cut = re.search(r"\n  m_[A-Za-z]+:", seg)
    if cut:
        seg = seg[:cut.start()]
    out = {}
    for m in re.finditer(r"- curve:\n(.*?)\n    path: ([^\n]+)", seg, flags=re.S):
        keys = re.findall(r"time: ([^\n]+)\n\s+value: \{([^}]+)\}", m.group(1))
        out[m.group(2).strip()] = [
            (float(t), {k: float(v) for k, v in re.findall(r"(\w): ([^\s,]+)", v)})
            for t, v in keys]
    return out


ROT_CURVES = _curves("m_RotationCurves")
POS_CURVES = _curves("m_PositionCurves")
ROOT_PATH = PORTAL_ROOT.rsplit("/", 1)[0]     # Animator 所在的 .../LevelPortal0/Kaleidoscope
ROOT_TF = next(t for t in M.TFS if M.path_of(t).endswith(ROOT_PATH))
T_END = max(max(k[0] for k in v) for v in list(ROT_CURVES.values()) + list(POS_CURVES.values()))


def _rel(tfid):
    p = M.path_of(tfid)
    return p[p.find(ROOT_PATH) + len(ROOT_PATH) + 1:]


def _sample(curve, t):
    return min(curve, key=lambda kv: abs(kv[0] - t))[1]


def _world_at(tfid, t):
    if tfid == ROOT_TF:
        w = M.world(ROOT_TF)
        return np.asarray(w[0]) if isinstance(w, tuple) else np.asarray(w)
    tfs = M.TFS[tfid]
    r = _rel(tfid)
    rot = tfs["rot"] or (0, 0, 0, 1)
    pos = tfs["pos"] or (0, 0, 0)
    if r in ROT_CURVES:
        d = _sample(ROT_CURVES[r], t)
        rot = (d["x"], d["y"], d["z"], d["w"])
    if r in POS_CURVES:
        d = _sample(POS_CURVES[r], t)
        pos = (d["x"], d["y"], d["z"])
    scl = tfs["scale"] or (1, 1, 1)
    local = np.eye(4)
    local[:3, :3] = M._qmat(rot) * np.asarray(scl)[None, :]
    local[:3, 3] = pos
    return _world_at(tfs["parent"], t) @ local


def _skin(pose):
    """pose: "scene" 用场景保存的骨骼世界矩阵；数字 t 用 Unlocking.anim 在 t 秒的姿态。"""
    mats = []
    for j, b in enumerate(BONES):
        if pose == "scene":
            w = M.world(b)
            w = np.asarray(w[0]) if isinstance(w, tuple) else np.asarray(w)
        else:
            w = _world_at(b, float(pose))
        mats.append(w @ BINDPOSE[j])
    return mats


SKIN = _skin("scene")
_SKIN_CACHE = {}


def groups(pose="scene"):
    """返回 {组名: (顶点(N,3) 世界/GLB 空间, UV(N,2), 三角形(M,3))}。"""
    if pose not in _SKIN_CACHE:
        _SKIN_CACHE[pose] = SKIN if pose == "scene" else _skin(pose)
    skin = _SKIN_CACHE[pose]
    js, bn = M._read_glb(M.MESH_GLB / (MESH_ASSET + ".glb"))
    rd = M._accessor_reader(js, bn)
    out = {}
    for mi, mesh in enumerate(js["meshes"]):
        prim = mesh["primitives"][0]
        at = prim["attributes"]
        pos = np.asarray(rd(at["POSITION"]), dtype=np.float64)
        uv = np.asarray(rd(at["TEXCOORD_0"]), dtype=np.float64)
        joints = np.asarray(rd(at["JOINTS_0"]), dtype=np.int32)
        weights = np.asarray(rd(at["WEIGHTS_0"]), dtype=np.float64)
        idx = [t[0] for t in rd(prim["indices"])]
        verts = np.zeros((len(pos), 3))
        for k in range(len(pos)):
            v = np.array([-pos[k][0], pos[k][1], pos[k][2], 1.0])
            acc = np.zeros(3)
            for j in range(4):
                w = float(weights[k][j])
                if w > 0.0:
                    acc += w * (skin[int(joints[k][j])] @ v)[:3]
            verts[k] = (-acc[0], acc[1], acc[2])
        tris = [(idx[t], idx[t + 1], idx[t + 2]) for t in range(0, len(idx), 3)]
        out[GROUP_NAMES[mi]] = (verts, uv, tris)
    return out
