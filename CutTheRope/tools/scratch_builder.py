# -*- coding: utf-8 -*-
"""极简 Scratch 3 (.sb3) 项目构建器：积木 DSL + 造型/声音/打包。

只依赖标准库 + PIL（由调用方传入图片字节）。
积木用 Python 嵌套对象描述，编译为 project.json 里的 blocks 字典：
  Cmd(opcode, inputs={slot: raw/expr}, fields={...}, sub={slot: [Cmd,...]})
  Expr(opcode, inputs={...}, fields={...})  -> 自动生成 reporter 块并回填 parent
"""
import hashlib
import json
import zipfile

# 返回布尔值的 opcode：作为输入时使用 [2, blockId]
BOOL_OPS = {
    "operator_equals", "operator_lt", "operator_gt", "operator_not",
    "operator_and", "operator_or", "sensing_mousedown", "sensing_keypressed",
    "sensing_touchingobject", "data_listcontainsitem", "operator_contains",
    "control_repeat_until", "operator_gt",
    "cr2d_ready",
}


class Expr:
    __slots__ = ("op", "inputs", "fields", "shadow")

    def __init__(self, op, inputs=None, fields=None, shadow=False):
        self.op = op
        self.inputs = inputs or {}
        self.fields = fields or {}
        self.shadow = shadow


class Cmd:
    __slots__ = ("op", "inputs", "fields", "sub", "mutation")

    def __init__(self, op, inputs=None, fields=None, sub=None, mutation=None):
        self.op = op
        self.inputs = inputs or {}
        self.fields = fields or {}
        self.sub = sub or {}
        self.mutation = mutation


class ObscuredMenu:
    """菜单输入被动态表达式遮挡（如 play sound (join ...)）：保留 menu 影子块。"""
    __slots__ = ("expr", "shadow_op", "shadow_fields")

    def __init__(self, expr, shadow_op, shadow_fields):
        self.expr = expr
        self.shadow_op = shadow_op
        self.shadow_fields = shadow_fields


class Blocks:
    """一个 target 的全部积木。"""

    def __init__(self, prefix):
        self.prefix = prefix
        self.n = 0
        self.blocks = {}

    def _new(self, opcode, inputs=None, fields=None, shadow=False, top=False,
             x=0, y=0):
        bid = "%s%d" % (self.prefix, self.n)
        self.n += 1
        b = {
            "opcode": opcode, "next": None, "parent": None,
            "inputs": {}, "fields": fields or {},
            "shadow": bool(shadow), "topLevel": bool(top),
        }
        if top:
            b["x"] = x
            b["y"] = y
        self.blocks[bid] = b
        for slot, val in (inputs or {}).items():
            b["inputs"][slot] = self._attach(bid, val)
        return bid

    def _attach(self, parent, val):
        if isinstance(val, ObscuredMenu):
            sid = self._new(val.shadow_op, {}, dict(val.shadow_fields), shadow=True)
            self.blocks[sid]["parent"] = parent
            rep = val.expr
            if isinstance(rep, Expr):
                rid = self._new(rep.op, rep.inputs, rep.fields, rep.shadow)
                self.blocks[rid]["parent"] = parent
                return [3, rid, sid]
            # 变量等原始 input 形式 [3, [12, name, name], [10, ""]] -> 用 menu 影子块替换影子槽
            return [3, rep[1] if isinstance(rep, list) and len(rep) >= 2 else rep, sid]
        if isinstance(val, Expr):
            cid = self._new(val.op, val.inputs, val.fields, val.shadow)
            self.blocks[cid]["parent"] = parent
            if val.shadow:
                return [1, cid]
            if val.op in BOOL_OPS:
                return [2, cid]
            return [3, cid, [4, "0"]]
        if isinstance(val, list):
            return val
        if isinstance(val, bool):
            return [1, [4, "1" if val else "0"]]
        if isinstance(val, (int, float)):
            return [1, [4, ("%g" % val)]]
        if isinstance(val, str):
            return [1, [10, val]]
        raise TypeError("bad input %r" % (val,))

    def script(self, cmds, x=60, y=60):
        """把一串 Cmd 编译成顶层脚本。"""
        first = self._seq(cmds, None)
        if first is not None:
            self.blocks[first]["topLevel"] = True
            self.blocks[first]["x"] = x
            self.blocks[first]["y"] = y
        return first

    def proc(self, name, body, warp=True, x=60, y=60):
        """定义无参数自定义积木（warp=True 即运行时不刷新屏幕，循环不按帧让步）。"""
        def_id = self._new("procedures_definition", top=True, x=x, y=y)
        proto_id = self._new("procedures_prototype", shadow=True)
        self.blocks[proto_id]["parent"] = def_id
        self.blocks[proto_id]["mutation"] = {
            "tagName": "mutation", "children": [], "proccode": name,
            "argumentids": "[]", "argumentnames": "[]",
            "argumentdefaults": "[]", "warp": "true" if warp else "false",
        }
        self.blocks[def_id]["inputs"]["custom_block"] = [1, proto_id]
        first = self._seq(body, def_id)
        if first is not None:
            self.blocks[def_id]["next"] = first
            self.blocks[first]["parent"] = def_id
        return def_id

    def _seq(self, cmds, parent):
        prev = None
        first = None
        for c in cmds:
            if c is None:
                continue
            bid = self._new(c.op, c.inputs, c.fields)
            if c.mutation:
                self.blocks[bid]["mutation"] = c.mutation
            self.blocks[bid]["parent"] = parent if prev is None else prev
            if first is None:
                first = bid
            if prev is not None:
                self.blocks[prev]["next"] = bid
            for slot, subs in c.sub.items():
                cf = self._seq(subs, bid)
                if cf is not None:
                    self.blocks[bid]["inputs"][slot] = [2, cf]
                    self.blocks[cf]["parent"] = bid
            prev = bid
        return first


# ------------------------------------------------------------------ 字面量
def num(v):
    return [1, [4, str(v)]]


def pos(v):
    return [1, [5, str(v)]]


def whole(v):
    return [1, [6, str(v)]]


def txt(v):
    return [1, [10, str(v)]]


def ang(v):
    return [1, [8, str(v)]]


def var(name, string=False):
    return [3, [12, name, name], [10, ""] if string else [4, "0"]]


# ------------------------------------------------------------------ 表达式
def ex(op, inputs=None, fields=None):
    return Expr(op, inputs, fields)


def menu(op, fields):
    return Expr(op, {}, fields, shadow=True)


def add(a, b):
    return ex("operator_add", {"NUM1": a, "NUM2": b})


def sub(a, b):
    return ex("operator_subtract", {"NUM1": a, "NUM2": b})


def mul(a, b):
    return ex("operator_multiply", {"NUM1": a, "NUM2": b})


def div(a, b):
    return ex("operator_divide", {"NUM1": a, "NUM2": b})


def mod(a, b):
    return ex("operator_mod", {"NUM1": a, "NUM2": b})


def rand(a, b):
    return ex("operator_random", {"FROM": a, "TO": b})


def eq(a, b):
    return ex("operator_equals", {"OPERAND1": a, "OPERAND2": b})


def lt(a, b):
    return ex("operator_lt", {"OPERAND1": a, "OPERAND2": b})


def gt(a, b):
    return ex("operator_gt", {"OPERAND1": a, "OPERAND2": b})


def and_(a, b):
    return ex("operator_and", {"OPERAND1": a, "OPERAND2": b})


def or_(a, b):
    return ex("operator_or", {"OPERAND1": a, "OPERAND2": b})


def not_(a):
    return ex("operator_not", {"OPERAND": a})


def join(a, b):
    return ex("operator_join", {"STRING1": a, "STRING2": b})


def letter(i, s):
    return ex("operator_letter_of", {"LETTER": i, "STRING": s})


def op_len(s):
    return ex("operator_length", {"STRING": s})


def mathop(name, a):
    return ex("operator_mathop", {"NUM": a}, {"OPERATOR": [name, None]})


def sqrt(a):
    return mathop("sqrt", a)


def sin(a):
    return mathop("sin", a)


def cos(a):
    return mathop("cos", a)


def atan(a):
    return mathop("atan", a)


def absv(a):
    return mathop("abs", a)


def roundv(a):
    return mathop("round", a)


def floorv(a):
    return mathop("floor", a)


def ceilv(a):
    return mathop("ceiling", a)


def mx():
    return ex("sensing_mousex")


def my():
    return ex("sensing_mousey")


def mdown():
    return ex("sensing_mousedown")


def xpos():
    return ex("motion_xposition")


def ypos():
    return ex("motion_yposition")


def timer():
    return ex("sensing_timer")


def item(lst, idx):
    return ex("data_itemoflist", {"INDEX": idx}, {"LIST": [lst, lst]})


def llen(lst):
    return ex("data_lengthoflist", {}, {"LIST": [lst, lst]})


def lcontains(lst, v):
    return ex("data_listcontainsitem", {"ITEM": v}, {"LIST": [lst, lst]})


def keypressed(key):
    return ex("sensing_keypressed", {}, {"KEY_OPTION": [key, None]})


# ------------------------------------------------------------------ 命令
def setv(name, val):
    return Cmd("data_setvariableto", {"VALUE": val}, {"VARIABLE": [name, name]})


def chgv(name, val):
    return Cmd("data_changevariableby", {"VALUE": val}, {"VARIABLE": [name, name]})


def show():
    return Cmd("looks_show")


def hide():
    return Cmd("looks_hide")


def gotofront():
    return Cmd("looks_gotofrontback", {}, {"FRONT_BACK": ["front", None]})


def goback():
    return Cmd("looks_gotofrontback", {}, {"FRONT_BACK": ["back", None]})


def gotolayer(n):
    return Cmd("looks_goforwardbackwardlayers", {"NUM": num(n)}, {"FORWARD_BACKWARD": ["forward", None]})


def gotoxy(x, y):
    return Cmd("motion_gotoxy", {"X": x, "Y": y})


def setx(x):
    return Cmd("motion_setx", {"X": x})


def sety(y):
    return Cmd("motion_sety", {"Y": y})


def pointdir(d):
    if isinstance(d, Expr):
        return Cmd("motion_pointindirection", {"DIRECTION": d})
    if isinstance(d, list) and d and d[0] == 3:
        return Cmd("motion_pointindirection", {"DIRECTION": d})
    return Cmd("motion_pointindirection", {"DIRECTION": ang(d)})


def rotate_left(d):
    return Cmd("motion_turnleft", {"DEGREES": d if isinstance(d, Expr) else ang(d)})


def rotate_right(d):
    return Cmd("motion_turnright", {"DEGREES": d if isinstance(d, Expr) else ang(d)})


def point_towards(name):
    return Cmd("motion_pointtowards", {"TOWARDS": menu("motion_pointtowards_menu", {"TOWARDS": [name, None]})})


def setsize(s):
    return Cmd("looks_setsizeto", {"SIZE": s})


def changesize(s):
    return Cmd("looks_changesizeby", {"CHANGE": s})


def set_rotation_style(style):
    return Cmd("motion_setrotationstyle", {}, {"STYLE": [style, None]})


def switch_costume(name):
    return Cmd("looks_switchcostumeto", {"COSTUME": menu("looks_costume", {"COSTUME": [name, None]})})


def switch_costume_expr(expr):
    """动态造型名表达式（如 join("f", tFrame)）。"""
    return Cmd("looks_switchcostumeto", {"COSTUME": expr})


def switch_backdrop(name):
    return Cmd("looks_switchbackdropto", {"BACKDROP": menu("looks_backdrops", {"BACKDROP": [name, None]})})


def next_costume():
    return Cmd("looks_nextcostume")


def set_effect(effect, val):
    return Cmd("looks_seteffectto", {"VALUE": val}, {"EFFECT": [effect, None]})


def change_effect(effect, val):
    return Cmd("looks_changeeffectby", {"CHANGE": val}, {"EFFECT": [effect, None]})


def clear_effects():
    return Cmd("looks_cleargraphiceffects")


def show_var(name):
    return Cmd("data_showvariable", {}, {"VARIABLE": [name, name]})


def hide_var(name):
    return Cmd("data_hidevariable", {}, {"VARIABLE": [name, name]})


def if_(cond, body):
    return Cmd("control_if", {"CONDITION": cond}, sub={"SUBSTACK": body})


def ifelse(cond, a, b):
    return Cmd("control_if_else", {"CONDITION": cond}, sub={"SUBSTACK": a, "SUBSTACK2": b})


def forever(body):
    return Cmd("control_forever", sub={"SUBSTACK": body})


def repeat(times, body):
    if isinstance(times, (int, float)):
        times = whole(int(times))
    return Cmd("control_repeat", {"TIMES": times}, sub={"SUBSTACK": body})


def repeat_until(cond, body):
    return Cmd("control_repeat_until", {"CONDITION": cond}, sub={"SUBSTACK": body})


def wait(sec):
    return Cmd("control_wait", {"DURATION": pos(sec)})


def wait_until(cond):
    return Cmd("control_wait_until", {"CONDITION": cond})


def broadcast(name):
    return Cmd("event_broadcast", {"BROADCAST_INPUT": [1, [11, name, name]]})


def broadcast_wait(name):
    return Cmd("event_broadcastandwait", {"BROADCAST_INPUT": [1, [11, name, name]]})


def stop_other():
    return Cmd("control_stop", {}, {"STOP_OPTION": ["other scripts in sprite", None]})


def add_list(lst, val):
    return Cmd("data_addtolist", {"ITEM": val}, {"LIST": [lst, lst]})


def clear_list(lst):
    return Cmd("data_deletealloflist", {}, {"LIST": [lst, lst]})


def replace_list(lst, idx, val):
    return Cmd("data_replaceitemoflist", {"INDEX": idx, "ITEM": val}, {"LIST": [lst, lst]})


def delete_list_item(lst, idx):
    return Cmd("data_deleteoflist", {"INDEX": idx}, {"LIST": [lst, lst]})


def create_clone():
    return Cmd("control_create_clone_of", {"CLONE_OPTION": menu("control_create_clone_of_menu", {"CLONE_OPTION": ["_myself_", None]})})


def delete_clone():
    return Cmd("control_delete_this_clone")


def play_sound(name):
    if isinstance(name, str):
        return Cmd("sound_play", {"SOUND_MENU": menu("sound_sounds_menu", {"SOUND_MENU": [name, None]})})
    return Cmd("sound_play", {"SOUND_MENU": ObscuredMenu(
        name, "sound_sounds_menu", {"SOUND_MENU": ["", None]})})


def play_sound_wait(name):
    if isinstance(name, str):
        return Cmd("sound_playuntildone", {"SOUND_MENU": menu("sound_sounds_menu", {"SOUND_MENU": [name, None]})})
    return Cmd("sound_playuntildone", {"SOUND_MENU": ObscuredMenu(
        name, "sound_sounds_menu", {"SOUND_MENU": ["", None]})})


def stop_all_sounds():
    return Cmd("sound_stopallsounds")


# ------------------------------------------------------------------ 事件帽
def proc_call(name, warp=True):
    return Cmd("procedures_call", {}, mutation={
        "tagName": "mutation", "children": [], "proccode": name,
        "argumentids": "[]", "argumentnames": "[]",
        "argumentdefaults": "[]", "warp": "true" if warp else "false",
    })


def when_flag():
    return Cmd("event_whenflagclicked")


def when_broadcast(name):
    return Cmd("event_whenbroadcastreceived", {}, {"BROADCAST_OPTION": [name, name]})


def when_clicked():
    return Cmd("event_whenthisspriteclicked")


def when_key(key):
    return Cmd("event_whenkeypressed", {}, {"KEY_OPTION": [key, None]})


def when_clone():
    return Cmd("control_start_as_clone")


# ------------------------------------------------------------------ 项目
class Project:
    def __init__(self, width=480, height=852, fps=30, extensions=None, ext_urls=None):
        self.width = width
        self.height = height
        self.fps = fps
        self.extensions = list(extensions or [])
        self.ext_urls = dict(ext_urls or {})
        self.stage_vars = {}
        self.stage_lists = {}
        self.stage_broadcasts = []
        self.stage_costumes = []
        self.stage_sounds = []
        self.stage_blocks = Blocks("st")
        self.stage_scripts = []  # (cmds, x, y)
        self.targets = []
        self.assets = {}  # md5ext -> bytes

    def gvar(self, name, init=0):
        self.stage_vars[name] = [name, init]

    def gvars(self, pairs):
        for name, init in pairs:
            self.gvar(name, init)

    def glist(self, name, items=None):
        self.stage_lists[name] = [name, list(items or [])]

    def gbroadcast(self, name):
        if name not in self.stage_broadcasts:
            self.stage_broadcasts.append(name)

    def _asset(self, data, ext):
        md5 = hashlib.md5(data).hexdigest()
        fn = md5 + "." + ext
        self.assets[fn] = data
        return md5, fn

    def costume_png(self, name, png_bytes, w, h, center=None, res=1):
        md5, fn = self._asset(png_bytes, "png")
        cx, cy = center if center else (w / 2.0, h / 2.0)
        return {
            "name": name, "bitmapResolution": res, "dataFormat": "png",
            "assetId": md5, "md5ext": fn,
            "rotationCenterX": cx, "rotationCenterY": cy,
        }

    def sound_wav(self, name, wav_bytes, rate, samples):
        md5, fn = self._asset(wav_bytes, "wav")
        return {
            "name": name, "assetId": md5, "md5ext": fn,
            "dataFormat": "wav", "rate": rate, "sampleCount": samples,
        }

    def add_stage_costume(self, name, png_bytes, w, h, center=None):
        self.stage_costumes.append(self.costume_png(name, png_bytes, w, h, center))

    def add_stage_sound(self, entry):
        self.stage_sounds.append(entry)

    def add_stage_script(self, cmds, x=60, y=60):
        self.stage_scripts.append((cmds, x, y))

    def add_sprite(self, name, costumes, x=0, y=0, visible=True, size=100,
                   layer=1, direction=90, rotation_style="all around",
                   sounds=None, local_vars=None, scripts=None, prefix=None,
                   procs=None):
        """scripts: list of (cmds, x, y); procs: list of (name, body) 无参 warp 自定义积木"""
        blocks = Blocks(prefix or ("s%d_" % (len(self.targets) + 1)))
        for cmds, bx, by in (scripts or []):
            blocks.script(cmds, bx, by)
        for pi, (pname, pbody) in enumerate(procs or []):
            blocks.proc(pname, pbody, True, x=900, y=60 + pi * 1800)
        lvars = {}
        for k, v in (local_vars or {}).items():
            lvars[k] = [k, v]
        target = {
            "isStage": False, "name": name,
            "variables": lvars, "lists": {}, "broadcasts": {},
            "blocks": blocks.blocks, "comments": {},
            "currentCostume": 0, "costumes": costumes, "sounds": sounds or [],
            "volume": 100, "layerOrder": layer,
            "visible": bool(visible), "x": x, "y": y,
            "size": size, "direction": direction,
            "draggable": False, "rotationStyle": rotation_style,
        }
        self.targets.append(target)
        return target

    def build_project(self):
        blocks = self.stage_blocks
        for cmds, x, y in self.stage_scripts:
            blocks.script(cmds, x, y)
        cfg = ('Configuration for https://turbowarp.org/\n'
               "You can move, resize, and minimize this comment, but don't edit it by hand. "
               "This comment can be deleted to remove the stored settings.\n"
               '{"width":%d,"height":%d,"runtimeOptions":{"fps":%d}} // _twconfig_'
               % (self.width, self.height, self.fps))
        stage = {
            "isStage": True, "name": "Stage",
            "variables": self.stage_vars, "lists": self.stage_lists,
            "broadcasts": {b: b for b in self.stage_broadcasts},
            "blocks": blocks.blocks,
            "comments": {
                "twcfg": {
                    "blockId": None, "x": 50, "y": 50, "width": 350, "height": 170,
                    "minimized": False, "text": cfg,
                }
            },
            "currentCostume": 0, "costumes": self.stage_costumes,
            "sounds": self.stage_sounds, "volume": 100, "layerOrder": 0,
            "tempo": 60, "videoTransparency": 50, "videoState": "on",
            "textToSpeechLanguage": None,
        }
        proj = {
            "meta": {"semver": "3.0.0", "vm": "0.2.0", "agent": ""},
            "extensions": self.extensions,
            "monitors": [],
            "targets": [stage] + self.targets,
        }
        if self.ext_urls:
            proj["extensionURLs"] = self.ext_urls
        return proj

    def write(self, path):
        proj = self.build_project()
        with zipfile.ZipFile(path, "w", zipfile.ZIP_DEFLATED) as z:
            z.writestr("project.json", json.dumps(proj, ensure_ascii=False))
            for fn, data in self.assets.items():
                z.writestr(fn, data)
        return proj
