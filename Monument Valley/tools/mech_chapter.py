# -*- coding: utf-8 -*-
"""从原版场景抽出机关与触发链，写成 mech.json。

数据全部来自场景序列化字段，不做推断：
  * AutoMover     -> startPoint / endPoint 两个 Transform 的世界位姿（关卡坐标）
  * AutoRotator   -> 目标 Rotatable + 角度 / 时长 / Mode
  * Rotatable     -> 当前世界旋转角（绕 axis 的度数）+ 吸附角
  * Checkpoint    -> priorCheckpoints 链（关卡推进顺序）
  * ProximityTrigger / 其它带 actions 的组件 -> 动作表（目标组件 + 方法 + 动画剪辑）
  * StartupSequence / TriggerableActionSequence -> 开局与剧情动作表

关卡坐标 = GLB 空间 = Unity 世界 x 取反（与 export_chapter / nav_chapter 一致）。

用法（工程根 = Monument Valley/）：
  .venv\\Scripts\\python.exe tools\\mech_chapter.py "Intro Export"
输出：build/prelude/chapters/<slug>/mech.json
"""
import json
import math
import re
import sys

import numpy as np

import export_chapter as E
import nav_chapter as N
import mvpaths

CH_ROOT = mvpaths.BUILD / "chapters"

#  会驱动几何运动的脚本：动作表里出现它们的 TriggerableAction 才接
MECH_SCRIPTS = {"AutoMover", "AutoRotator", "Rotatable", "Reparenter",
                "TriggerObjectActive", "PressureSwitchMatSwap", "TriggerableActionSequence",
                "Checkpoint", "ProximityTrigger", "StartupSequence",
                "CameraLookAtPoint", "PlayerInput", "Nav_RotateMe",
                "ParticlePlayer", "DoorComponent", "PickableItem"}

#  带动作表的组件：名字 -> 字段里的动作表键
ACTION_FIELDS = {
    "TriggerableActionSequence": ["actions"],
    "StartupSequence": ["sequence"],
    "Checkpoint": ["startupActions"],
    "ProximityTrigger": ["actions", "exitActions"],
    "PressureSwitch": ["actions"],
    "TriggerObjectActive": ["actions"],
    "DoorComponent": ["openActions", "closeActions"],
    "PickableItem": ["actions"],
}


def slug(name):
    return re.sub(r"[^0-9A-Za-z_]+", "_", name).strip("_")


def scripts():
    m = {}
    for p in (E.IL / "Scripts").rglob("*.cs.meta"):
        t = p.read_text(encoding="utf-8", errors="replace")
        g = re.search(r"^guid: (\w+)", t, re.M)
        if g:
            m[g.group(1)] = p.name[:-len(".cs.meta")]
    return m


def anim_clips():
    """AnimationClip guid -> 资源名（.anim 文件名）。"""
    m = {}
    for p in (E.IL / "AnimationClip").glob("*.anim.meta"):
        t = p.read_text(encoding="utf-8", errors="replace")
        g = re.search(r"^guid: (\w+)", t, re.M)
        if g:
            m[g.group(1)] = p.name[:-len(".anim.meta")]
    return m


def level(p):
    return [-float(p[0]), float(p[1]), float(p[2])]


def vec3(text):
    m = re.search(r"x: ([^,]+), y: ([^,]+), z: ([^}]+)", text or "")
    return [float(x) for x in m.groups()] if m else None


def yaw_deg(W):
    """绕 +Y 的世界偏航角（度），取旋转矩阵的 X 轴方向。"""
    x = W[:3, 0]
    return math.degrees(math.atan2(-x[2], x[0])) % 360.0


def angle_about(W, axis):
    """绕给定轴（世界，含符号）的有符号旋转角：用轴角分解。"""
    a = np.asarray(axis, float)
    a = a / max(np.linalg.norm(a), 1e-9)
    R = W[:3, :3]
    #  以 a 为轴，取 R 在垂直于 a 的平面上的旋转角
    c = (np.trace(R) - (a @ R @ a)) / 2.0
    v = np.array([R[2, 1] - R[1, 2], R[0, 2] - R[2, 0], R[1, 0] - R[0, 1]]) / 2.0
    s = float(v @ a)
    return math.degrees(math.atan2(s, c))


def reflist(body, key):
    """字段值是多行 fileID 列表（- {fileID: N} 每行一项）。"""
    m = re.search(r"^\s+%s:(.*)$" % re.escape(key), body, flags=re.M)
    if not m:
        return []
    tail = body[m.end():]
    out = []
    for line in tail.splitlines():
        s = line.strip()
        if not s:
            continue
        if s.startswith("- {fileID:"):
            out.append(int(re.search(r"-?\d+", s).group(0)))
        elif s.startswith("- "):
            continue
        else:
            break
    return out


def actions_of(body, key):
    """解析动作表：actions: 下列表项（字段名固定，见 TriggerableAction）。"""
    seg = body[body.find("  %s:" % key):]
    if not seg:
        return []
    out = []
    pat = re.compile(
        r"- type: (\d+)\s*\n"
        r"\s+target: \{fileID: (-?\d+)\}\s*\n"
        r"\s+componentType: ?(.*)\n"
        r"\s+methodName: ?(.*)\n"
        r"\s+animationClip: \{fileID: (-?\d+)(?:, guid: (\w+))?[^}]*\}\s*\n"
        r"\s+waitUntilComplete: (\d+)\s*\n"
        r"\s+waitTime: ([\d.]+)\s*\n"
        r"\s+sceneEvent: (\d+)\s*\n"
        r"\s+singletonName: ?(.*)\n"
        r"\s+soundEventName: ?(.*)")
    for m in pat.finditer(seg):
        t, tgt, ct, mn, clip, guid, wc, wt, se, sing, snd = m.groups()
        out.append({"type": int(t), "target": int(tgt),
                    "component": ct.strip(), "method": mn.strip(),
                    "clip_guid": guid or "", "clip_id": int(clip),
                    "waitUntilComplete": int(wc), "waitTime": float(wt),
                    "sceneEvent": int(se), "singleton": sing.strip(),
                    "sound": snd.strip()})
    return out


def main(scene_name):
    docs, gos, tfs, brushes, bounds = N.parse(scene_name)
    sn = scripts()
    clips = anim_clips()
    tf_of_go = {t["go"]: f for f, t in tfs.items()}

    def scr(body):
        m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
        return sn.get(m.group(1), "?") if m else "?"

    def gof(body):
        m = re.search(r"m_GameObject: \{fileID: (\d+)\}", body)
        return int(m.group(1)) if m else None

    def field(body, key):
        m = re.search(r"^\s+%s: (.+)$" % re.escape(key), body, flags=re.M)
        return m.group(1).strip() if m else None

    def ref(body, key):
        m = re.search(r"%s: \{fileID: (-?\d+)" % re.escape(key), body)
        return int(m.group(1)) if m else 0

    def go_path(gfid):
        tf = tf_of_go.get(gfid)
        return E.go_path(gos, tfs, tf) if tf else gos.get(gfid, {}).get("name", "?")

    def comp_path(fid):
        """组件/Transform/GameObject 的 fileID 一概解析成 GameObject 路径。"""
        if fid in gos:
            return go_path(fid)
        if fid in tfs:
            return go_path(tfs[fid]["go"])
        if fid in docs:
            g = gof(docs[fid][1])
            if g in gos:
                return go_path(g)
        return "?"

    def pose(W):
        return {"pos": [round(x, 5) for x in level(W[:3, 3])],
                "yaw": round(yaw_deg(W), 3)}

    #  逐组件归类
    movers, rotors, rotatables, triggers, seqs, switches, reparents, actives = \
        [], [], [], [], [], [], [], []
    raw_actions = {}          # 组件 fid -> [(field, actions)]
    for fid, (cls, body) in sorted(docs.items()):
        if cls != 114:
            continue
        s = scr(body)
        g = gof(body)
        if s not in MECH_SCRIPTS:
            continue
        rec = {"fid": fid, "script": s, "go": g,
               "path": go_path(g) if g else "?"}
        if s == "AutoMover":
            tgt, sp, ep = ref(body, "target"), ref(body, "startPoint"), ref(body, "endPoint")
            if tgt in tfs and sp in tfs and ep in tfs:
                rec.update({
                    "target_tf": tgt, "target_path": go_path(tfs[tgt]["go"]),
                    "cur": pose(E.world(tfs, tgt)),
                    "start": pose(E.world(tfs, sp)), "end": pose(E.world(tfs, ep)),
                    "snapDuration": float(field(body, "snapDuration") or 1),
                    "moveMode": int(field(body, "moveMode") or 0),
                    "refreshNavOnTrigger": field(body, "refreshNavOnTrigger") == "1"})
                movers.append(rec)
        elif s == "Rotatable":
            axis = vec3(field(body, "axis")) or [0, 1, 0]
            tf = tf_of_go.get(g)
            W = E.world(tfs, tf) if tf else None
            rec.update({
                "axis": axis,
                "snapAngle": float(field(body, "snapAngle") or 90),
                "lockWhenCharacterPresent": field(body, "lockWhenCharacterPresent") == "1",
                "angle_now": round(angle_about(W, level(axis)), 3) if W is not None else None,
                "pos": [round(x, 4) for x in level(W[:3, 3])] if W is not None else None})
            rotatables.append(rec)
        elif s == "AutoRotator":
            tgt = ref(body, "target")
            rec.update({
                "target_fid": tgt,
                "target": go_path(tfs[tgt]["go"]) if tgt in tfs else "?",
                "startAngle": float(field(body, "startAngle") or 0),
                "endAngle": float(field(body, "endAngle") or 0),
                "duration": float(field(body, "duration") or 0),
                "mode": int(field(body, "mode") or 0),
                "useNavReconfig": field(body, "useNavReconfig") == "1"})
            rotors.append(rec)
        elif s == "ProximityTrigger":
            tb = ref(body, "targetBrush")
            rec.update({
                "brush": comp_path(tb),
                "brush_fid": tb,
                "isMultiTrigger": field(body, "isMultiTrigger") == "1",
                "haltPlayer": field(body, "haltPlayer") == "1",
                "disableNavOnExit": field(body, "disableNavOnExit") == "1"})
            triggers.append(rec)
        elif s == "Checkpoint":
            tf = tf_of_go.get(g)
            rec.update({"priorCheckpoints": reflist(body, "priorCheckpoints"),
                        "showLevelIntroSequence": field(body, "showLevelIntroSequence") == "1"})
            #  存档点自身没有刷子，位置取它 GameObject 的世界变换（原版由碰撞体判定）
            if tf is not None:
                rec["pos"] = [round(x, 4) for x in level(E.world(tfs, tf)[:3, 3])]
            triggers.append(rec)
        elif s == "PressureSwitchMatSwap":
            rec.update({"originalMat": ref(body, "originalMat"),
                        "alternateMat": ref(body, "alternateMat")})
            switches.append(rec)
        elif s == "Reparenter":
            rec.update({"parentTransform": ref(body, "parentTransform"),
                        "childTransforms": reflist(body, "childTransforms")})
            reparents.append(rec)
        elif s == "TriggerObjectActive":
            rec.update({"affectedObject": ref(body, "affectedObject"),
                        "startActive": field(body, "startActive") == "1"})
            actives.append(rec)
        #  动作表统一收（含 startup sequence / 剧情序列）
        keys = ACTION_FIELDS.get(s, [])
        if s in ("StartupSequence", "TriggerableActionSequence"):
            keys = ["sequence"] if s == "StartupSequence" else ["actions"]
        for k in keys:
            acts = actions_of(body, k)
            if acts:
                raw_actions.setdefault(fid, []).append({"field": k, "actions": acts})
        if s in ("StartupSequence", "TriggerableActionSequence"):
            seqs.append(rec)

    #  动作目标解析成路径
    def resolve(a):
        t = a["target"]
        if t in gos:
            a["target_path"] = go_path(t)
        elif t in tfs:
            a["target_path"] = go_path(tfs[t]["go"])
        else:
            a["target_path"] = "?"
        a["clip"] = clips.get(a["clip_guid"], "")
        a.pop("target", None)
        return a

    for fid, lst in raw_actions.items():
        for e in lst:
            e["actions"] = [resolve(a) for a in e["actions"]]

    #  机关驱动器：哪些动作表调用了哪个机关（按 target_path + component 归并）
    drivers = {}
    for fid, lst in raw_actions.items():
        for e in lst:
            for a in e["actions"]:
                if a["component"] in ("AutoMover", "AutoRotator", "Rotatable"):
                    key = a["target_path"]
                    drivers.setdefault(key, []).append({
                        "from": go_path(gof(docs[fid][1])) if gof(docs[fid][1]) else "?",
                        "component": a["component"], "method": a["method"],
                        "sound": a["sound"]})

    spawn = None
    for gfid, g in gos.items():
        if g["name"] in ("Player", "Ida"):
            tf = tf_of_go.get(gfid)
            if tf:
                spawn = {"go": gfid, "path": go_path(gfid),
                         "pos": [round(x, 4) for x in level(E.world(tfs, tf)[:3, 3])]}
                break

    data = {
        "scene": scene_name,
        "spawn": spawn,
        "movers": movers,
        "rotatables": rotatables,
        "autorotators": rotors,
        "proximity_triggers": triggers,
        "switches": switches,
        "reparents": reparents,
        "object_active": actives,
        "sequences": sorted(seqs, key=lambda r: r["path"]),
        "action_tables": {str(fid): v for fid, v in sorted(raw_actions.items())},
        "drivers": drivers,
        "notes": "关卡坐标；pose.pos = 世界位置（x 取反），yaw = 绕 +Y 的度数；"
                 "angle_now = 绕 rotatable.axis 的当前角度；动作表字段见 TriggerableAction。",
    }
    dest = CH_ROOT / slug(scene_name)
    dest.mkdir(parents=True, exist_ok=True)
    (dest / "mech.json").write_text(json.dumps(data, ensure_ascii=False, indent=1),
                                    encoding="utf-8")
    print("mech:", dest / "mech.json")
    print("movers %d rotatables %d autorotators %d triggers %d switches %d "
          "seqs %d action_tables %d" %
          (len(movers), len(rotatables), len(rotors), len(triggers), len(switches),
           len(seqs), len(raw_actions)))


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "Intro Export")
