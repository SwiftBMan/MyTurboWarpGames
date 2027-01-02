# -*- coding: utf-8 -*-
"""高档工程通用「长栈封装」外科工具（只搬移积木，不改任何逻辑/坐标/表达式）。

被两处复用：
  · build_course.py  —— 课程初始/完成版在内存里做封装，并把本课 hole 对应段清空成
                        带【学生·第 N 课】标签的空自制积木定义；
  · 本文件 CLI --all —— 对 build/high/ctr_high.sb3 与 levels/ctr_high_1_N.sb3
                        做完整封装（整包/单关对照版）。

封装后的结构（与 build_high.py 生成时的 5 个 warp 过程严格对应）：
  step         14 个直接子块 → 14 只 S01..S14 段积木（名字带课号标签）
  render       36 个直接子块 → 保留 tick-if + cr2d_begin，其后接 10 只「画…」图层积木
  setup_level  53 个直接子块 → 9 只 init01..init09 初始化积木
  anim_update   6 个直接子块 → 2 只 anim01/anim02 积木
  fall          1 个大循环   → 1 只 fall01 积木
  主循环 ready-if 的 8 个子块 → 4 只 frame01..frame04 积木（render 调用保留在主循环）

所有新过程均为 warp=true（与 step/render 等原过程一致，同帧原子执行）。
"""
import glob
import json
import os
import sys
import zipfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
HIGH = os.path.join(ROOT, "build", "high")
FULL = os.path.join(HIGH, "ctr_high.sb3")
LEVELS = os.path.join(HIGH, "levels")

# ---------------------------------------------------------------- 命名表（唯一事实来源）
# step 14 段 → 标签。课号来自 build_course.LESSONS 的 holes 映射：
# 11→L1, 6→L2, 2→L3, 1→L4, 3→L5, 5→L6, 14→L7, 4→L8, 13→L9, 12→L10
STEP_UNITS = [
    "S01·Verlet积分与30轮松弛【学生·第4课】",
    "S02·径向硬约束【学生·第3课】",
    "S03·泡泡吸附糖果【学生·第5课】",
    "S04·泡泡跟随糖果【学生·第8课】",
    "S05·点击戳破泡泡【学生·第6课】",
    "S06·滑动切绳与断绳处理【学生·第2课】",
    "S07·鼠标按下状态记录【框架】",
    "S08·记录prevMX【框架】",
    "S09·记录prevMY【框架】",
    "S10·星星循环计数复位【框架】",
    "S11·星星收集【学生·第1课】",
    "S12·目标距离cd2【学生·第10课】",
    "S13·OmNom张嘴判定【学生·第9课】",
    "S14·胜负判定【学生·第7课】",
]

# render 36 子块的 10 个图层组（1 基序号，与 build_course 旧 RENDER_UNITS 一致）。
# pat=(X 列表, 下标变量, Y 列表)：仅课程第 1 课参数化时使用，把匹配 draw 的 X/Y 换参数。
RENDER_LAYERS = [
    {"name": "画背景",     "idxs": [3]},
    {"name": "画OmNom",    "idxs": [4, 5, 6], "pat": ("targetX", "level", "targetY")},
    {"name": "画提示",     "idxs": [7, 8, 9, 10, 11]},
    {"name": "画绳子",     "idxs": [12, 13, 14, 15, 16, 17]},
    {"name": "画星星",     "idxs": [18, 19]},
    {"name": "画糖果",     "idxs": [20], "pat": ("pX", "tailIdx", "pY")},
    {"name": "画泡泡",     "idxs": [21, 22, 23]},
    {"name": "画引导",     "idxs": [24, 25, 26]},
    {"name": "画星星特效", "idxs": [27, 28]},
    {"name": "画HUD",      "idxs": [29, 30, 31, 32, 33, 34, 35, 36]},
]
BUBBLE_LAYER = "画泡泡"

# setup_level 53 子块的归组（1 基、连续区间）。
# 1..2 是 level 越界收敛；与原 1..9 个参数读取块一起归入 init01。
SETUP_UNITS = [
    ("init01·读取本关参数（数量与起点下标）【框架】", list(range(1, 12))),   # 1..11
    ("init02·质点坐标与初速度【框架】", [12]),
    ("init03·约束开关初始化【框架】", [13, 14]),
    ("init04·绳链挂钩与自动绳【框架】", [15, 16]),
    ("init05·三颗星与相位【框架】", [17, 18]),
    ("init06·吃星特效槽【框架】", [19, 20]),
    ("init07·泡泡初始状态【框架】", [21]),
    ("init08·游戏动画提示状态复位【框架】", list(range(22, 49))),           # 22..48
    ("init09·输入HUD复位并置ready【框架】", [49, 50, 51, 52, 53]),
]

# anim_update 6 子块
ANIM_UNITS = [
    ("anim01·计时眨眼与闲置【框架】", [1, 2, 3, 4, 5]),
    ("anim02·OmNom表情时间线状态机【框架】", [6]),
]

# 主循环 ready-if SUBSTACK 的 8 个直接子块；第 8 块是 render 调用，保留在主循环
FRAME_UNITS = [
    ("frame01·鼠标坐标与点击标记【框架】", [1, 2, 3]),
    ("frame02·自动绳靠近抓取【框架】", [4]),
    ("frame03·HUD按钮点击处理【框架】", [5, 6]),
    ("frame04·暂停态物理与动画调度【框架】", [7]),
]
FRAME_KEEP_LAST = 8

WOFF = 44  # 设计坐标 → 画面坐标固定偏移（仅课程 1 参数化调用的 Y 表达式使用）

# 第 1 课课程包专用：S11 吃星循环黑盒化（只搬移，不改逻辑）
# 把「星星上下飘 + 距离平方」和「吃掉后的 5 件事」各包成一只带参数的框架积木，
# 学生在 S11 里只搭循环/判星/阈值/调用，参数填 si。
STAR_HELPER_A = "S11a·算糖果离星星多远 %s"
STAR_HELPER_B = "S11b·吃掉这颗星星 %s"
STAR_ARG = "第几颗星"


# ---------------------------------------------------------------- 基础访问
def game_blocks(pj):
    for t in pj["targets"]:
        if t.get("name") == "Game":
            return t, t["blocks"]
    raise SystemExit("project.json 里找不到 Game 角色")


def find_proc(B, name):
    for k, v in B.items():
        if isinstance(v, dict) and v.get("opcode") == "procedures_definition":
            cb = v.get("inputs", {}).get("custom_block")
            if isinstance(cb, list) and len(cb) > 1 and isinstance(cb[1], str):
                proto = B.get(cb[1])
                if isinstance(proto, dict) and proto.get("mutation", {}).get("proccode") == name:
                    return k
    raise SystemExit("找不到过程定义：%s" % name)


def chain(B, first):
    out, k = [], first
    while k and isinstance(B.get(k), dict):
        out.append(k)
        k = B[k].get("next")
    return out


def def_children(B, def_id):
    return chain(B, B[def_id].get("next"))


def substack_first(block, key="SUBSTACK"):
    arr = block.get("inputs", {}).get(key)
    if isinstance(arr, list) and len(arr) > 1 and isinstance(arr[1], str):
        return arr[1]
    return None


def make_uid(B):
    n = [1000]

    def uid(tag):
        while True:
            n[0] += 1
            bid = "rh_%s_%d" % (tag, n[0])
            if bid not in B:
                return bid
    return uid


# ---------------------------------------------------------------- 表达式工具（render 参数化）
def _is_item(B, bid, lst):
    v = B.get(bid)
    return (isinstance(v, dict) and v.get("opcode") == "data_itemoflist"
            and v.get("fields", {}).get("LIST", [None])[0] == lst)


def _match_xy(B, draw, pat):
    lx, _, ly = pat
    x = draw["inputs"].get("X")
    y = draw["inputs"].get("Y")
    if not (isinstance(x, list) and len(x) > 1 and isinstance(x[1], str) and _is_item(B, x[1], lx)):
        return False
    if not (isinstance(y, list) and len(y) > 1 and isinstance(y[1], str)):
        return False
    yb = B.get(y[1])
    if not (isinstance(yb, dict) and yb.get("opcode") == "operator_add"):
        return False
    n1 = yb["inputs"].get("NUM1")
    return isinstance(n1, list) and len(n1) > 1 and _is_item(B, n1[1], ly)


def _list_item(B, uid, parent, lst, idxvar):
    bid = uid("item")
    vid = uid("var")
    B[bid] = {"opcode": "data_itemoflist", "next": None, "parent": parent,
              "inputs": {"INDEX": [3, vid, [4, "0"]]},
              "fields": {"LIST": [lst, lst]}, "shadow": False, "topLevel": False}
    B[vid] = {"opcode": "data_variable", "next": None, "parent": bid, "inputs": {},
              "fields": {"VARIABLE": [idxvar, idxvar]}, "shadow": False, "topLevel": False}
    return bid


def _add_woff(B, uid, parent, lst, idxvar):
    aid = uid("add")
    item = _list_item(B, uid, aid, lst, idxvar)
    B[aid] = {"opcode": "operator_add", "next": None, "parent": parent, "fields": {},
              "inputs": {"NUM1": [3, item, [4, "0"]],
                         "NUM2": [1, [4, str(WOFF)]]},
              "shadow": False, "topLevel": False}
    return aid


def iter_group(B, first, last):
    """一组连续积木（含内部 SUBSTACK/SUBSTACK2），用于查找组内 draw。"""
    out, stack = [], [first]
    seen = set()
    while stack:
        k = stack.pop()
        while k:
            v = B.get(k)
            if not isinstance(v, dict) or k in seen:
                break
            seen.add(k)
            out.append(k)
            for key in ("SUBSTACK", "SUBSTACK2"):
                arr = v.get("inputs", {}).get(key)
                if isinstance(arr, list) and len(arr) > 1 and isinstance(arr[1], str):
                    stack.append(arr[1])
            if k == last:
                break
            k = v.get("next")
    return out


# ---------------------------------------------------------------- 过程/调用构造
def make_proc(B, uid, proccode, x, y, argnames=(), warp="true"):
    did = uid("def")
    pid = uid("proto")
    argids = [uid("argid") for _ in argnames]
    B[did] = {"opcode": "procedures_definition", "next": None, "parent": None,
              "inputs": {"custom_block": [1, pid]}, "fields": {},
              "shadow": False, "topLevel": True, "x": x, "y": y}
    B[pid] = {"opcode": "procedures_prototype", "next": None, "parent": did,
              "inputs": {}, "fields": {}, "shadow": True, "topLevel": False,
              "mutation": {"tagName": "mutation", "children": [], "proccode": proccode,
                           "argumentids": json.dumps(argids),
                           "argumentnames": json.dumps(list(argnames)),
                           "argumentdefaults": json.dumps([""] * len(argnames)),
                           "warp": warp}}
    for an, aid in zip(argnames, argids):
        sh = uid("argshadow")
        B[sh] = {"opcode": "argument_reporter_string_number", "next": None, "parent": pid,
                 "inputs": {}, "fields": {"VALUE": [an, None]},
                 "shadow": True, "topLevel": False}
        B[pid]["inputs"][aid] = [1, sh]
    return did, pid, argids


def make_call(B, uid, proccode, argids, warp="true"):
    cid = uid("call")
    B[cid] = {"opcode": "procedures_call", "next": None, "parent": None,
              "inputs": {}, "fields": {}, "shadow": False, "topLevel": False,
              "mutation": {"tagName": "mutation", "children": [], "proccode": proccode,
                           "argumentids": json.dumps(argids), "warp": warp}}
    return cid


def _replace_var_with_arg(B, uid, first, var_name, arg_name):
    """把从 first 起整条子树里对变量 var_name 的引用换成参数 arg_name。"""
    stack = [first]
    seen = set()
    while stack:
        k = stack.pop()
        while k and isinstance(B.get(k), dict) and k not in seen:
            seen.add(k)
            v = B[k]
            if (v.get("opcode") == "data_variable"
                    and v.get("fields", {}).get("VARIABLE", [None])[0] == var_name):
                v["opcode"] = "argument_reporter_string_number"
                v["fields"] = {"VALUE": [arg_name, None]}
                v["inputs"] = {}
            for arr in v.get("inputs", {}).values():
                if not isinstance(arr, list):
                    continue
                for pos in range(1, len(arr)):
                    it = arr[pos]
                    if isinstance(it, list) and len(it) > 1 and it[0] == 12 and it[1] == var_name:
                        rep = uid("argval")
                        B[rep] = {"opcode": "argument_reporter_string_number", "next": None,
                                  "parent": k, "inputs": {},
                                  "fields": {"VALUE": [arg_name, None]},
                                  "shadow": False, "topLevel": False}
                        arr[pos] = rep
                    elif isinstance(it, str) and it in B:
                        stack.append(it)
            k = v.get("next")


def split_star_collect(B, uid, did, col_x=1720):
    """第 1 课课程包：S11 黑盒拆分（纯搬移，不改逻辑）。

    拆成：
      S11a·算糖果离星星多远 (第几颗星)  星飘高度 sbOff + 距离平方 cd2
      S11b·吃掉这颗星星 (第几颗星)      starFlags=1 + 爆星特效 + 计分 + HUD + 音效
    S11 本体只剩：重复 3 次 → 如果 starFlags[si]=0 → 调 S11a → 如果 cd2<1024 → 调 S11b → si+1
    """
    kids = def_children(B, did)
    if len(kids) != 1 or B[kids[0]].get("opcode") != "control_repeat":
        raise SystemExit("S11 黑盒拆分失败：定义体应为 1 个重复执行，实际 %d 块" % len(kids))
    rep = kids[0]
    rk = chain(B, substack_first(B[rep]))
    if len(rk) != 2 or B[rk[1]].get("opcode") != "data_changevariableby":
        raise SystemExit("S11 黑盒拆分失败：重复体应为 如果 + si增加，实际 %d 块" % len(rk))
    ifb, si_inc = rk
    ifb = substack_first(B[rep])
    if not ifb or B[ifb].get("opcode") != "control_if":
        raise SystemExit("S11 黑盒拆分失败：重复里不是 如果")
    inner = chain(B, substack_first(B[ifb]))
    if len(inner) != 4:
        raise SystemExit("S11 黑盒拆分失败：星判内应为 4 块，实际 %d" % len(inner))
    bob1, bob2, cd2_set, eat_if = inner
    if B[bob2].get("opcode") != "control_if_else":
        raise SystemExit("S11 黑盒拆分失败：第 2 块不是 如果否则（星飘）")
    if B[cd2_set].get("opcode") != "data_setvariableto":
        raise SystemExit("S11 黑盒拆分失败：第 3 块不是 设 cd2")
    if B[eat_if].get("opcode") != "control_if":
        raise SystemExit("S11 黑盒拆分失败：第 4 块不是 如果（吃星）")
    eat_kids = chain(B, substack_first(B[eat_if]))
    if len(eat_kids) < 10:
        raise SystemExit("S11 黑盒拆分失败：吃星分支块数异常 %d" % len(eat_kids))

    # 脱链：A 过程体 = bob1→bob2→cd2_set；B 过程体 = eat_kids
    B[cd2_set]["next"] = None
    B[eat_kids[-1]]["next"] = None

    row_y = 40 + len(STEP_UNITS) * 250 + 40
    didA, _, argidsA = make_proc(B, uid, STAR_HELPER_A, col_x, row_y,
                                 argnames=(STAR_ARG,))
    B[didA]["next"] = bob1
    B[bob1]["parent"] = didA
    _replace_var_with_arg(B, uid, bob1, "si", STAR_ARG)

    didB, _, argidsB = make_proc(B, uid, STAR_HELPER_B, col_x, row_y + 280,
                                 argnames=(STAR_ARG,))
    B[didB]["next"] = eat_kids[0]
    B[eat_kids[0]]["parent"] = didB
    _replace_var_with_arg(B, uid, eat_kids[0], "si", STAR_ARG)

    def call_with_si(proccode, argids, parent):
        cid = make_call(B, uid, proccode, argids)
        vsi = uid("sivar")
        B[vsi] = {"opcode": "data_variable", "next": None, "parent": cid, "inputs": {},
                  "fields": {"VARIABLE": ["si", "si"]}, "shadow": False, "topLevel": False}
        B[cid]["inputs"][argids[0]] = [3, vsi, [4, "0"]]
        B[cid]["parent"] = parent
        return cid

    callA = call_with_si(STAR_HELPER_A, argidsA, ifb)
    callB = call_with_si(STAR_HELPER_B, argidsB, eat_if)
    B[ifb]["inputs"]["SUBSTACK"] = [2, callA]
    B[callA]["next"] = eat_if
    B[eat_if]["parent"] = callA
    B[eat_if]["inputs"]["SUBSTACK"] = [2, callB]
    B[callB]["next"] = None
    return {"a": didA, "b": didB}


def extract_spine(B, uid, host_kind, host_id, ch, plans, col_x, row_h=280):
    """把 host 主脊 ch（1 基由 plans 覆盖）按 plan 搬成新过程/保留块/丢弃块，
    然后用「调用 + 保留块」重接 host 主脊。

    plan = {"kind": "proc"|"keep"|"drop", "idxs": [...], "code": str,
            "args": ("x","y") 可选, "param_xy": pat 可选}
    返回每个 proc plan 的 {idx0: {"did","cid","code"}}。
    """
    covered = sorted(i for p in plans for i in p["idxs"])
    if covered != list(range(1, len(ch) + 1)):
        raise SystemExit("封装计划未连续覆盖主脊：covered=%s len=%d" % (covered, len(ch)))

    new_spine = []
    proc_info = {}
    for pi, plan in enumerate(plans):
        idxs = plan["idxs"]
        members = [ch[i - 1] for i in idxs]
        first, last = members[0], members[-1]
        for a, b in zip(members, members[1:]):
            if B[a].get("next") != b:
                raise SystemExit("组内主脊不连续：%s -> %s" % (a, b))
        B[last]["next"] = None  # 从原脊脱链（父指针稍后统一改）

        if plan["kind"] == "keep":
            new_spine.extend(members)
            continue
        if plan["kind"] == "drop":
            continue

        argnames = plan.get("args", ())
        pat = plan.get("param_xy")
        if pat:
            if tuple(argnames) != ("x", "y"):
                raise SystemExit("param_xy 必须搭配 x,y 参数：%s" % plan["code"])
            hit = 0
            for bid in iter_group(B, first, last):
                v = B[bid]
                if v.get("opcode") != "cr2d_draw" or not _match_xy(B, v, pat):
                    continue
                ax, ay = uid("ax"), uid("ay")
                B[ax] = {"opcode": "argument_reporter_string_number", "next": None, "parent": bid,
                         "inputs": {}, "fields": {"VALUE": ["x", None]},
                         "shadow": False, "topLevel": False}
                B[ay] = {"opcode": "argument_reporter_string_number", "next": None, "parent": bid,
                         "inputs": {}, "fields": {"VALUE": ["y", None]},
                         "shadow": False, "topLevel": False}
                v["inputs"]["X"] = [3, ax, [4, "0"]]
                v["inputs"]["Y"] = [3, ay, [4, "0"]]
                hit += 1
            if hit == 0:
                raise SystemExit("参数化 %s 失败：组内无匹配 %s 的绘制" % (plan["code"], pat))

        did, pid, argids = make_proc(B, uid, plan["code"], col_x, 40 + pi * row_h, argnames)
        B[did]["next"] = first
        B[first]["parent"] = did

        cid = make_call(B, uid, plan["code"], argids)
        if pat:
            lx, iv, ly = pat
            B[cid]["inputs"][argids[0]] = [3, _list_item(B, uid, cid, lx, iv), [4, "0"]]
            B[cid]["inputs"][argids[1]] = [3, _add_woff(B, uid, cid, ly, iv), [4, "0"]]
        new_spine.append(cid)
        proc_info[idxs[0]] = {"did": did, "cid": cid, "code": plan["code"]}

    if not new_spine:
        raise SystemExit("封装后主脊为空：%s" % host_id)

    if host_kind == "def":
        B[host_id]["next"] = new_spine[0]
    else:  # substack 输入槽
        B[host_id]["inputs"]["SUBSTACK"] = [2, new_spine[0]]
    for pos, bid in enumerate(new_spine):
        B[bid]["parent"] = host_id
        B[bid]["next"] = new_spine[pos + 1] if pos + 1 < len(new_spine) else None
    return proc_info


# ---------------------------------------------------------------- 主循环定位
def find_main_ready_if(B):
    """主绿旗脚本：whenflag → forever → 第一个 control_if（ready 门），
    其 SUBSTACK 恰有 8 个直接子块且最后是 call render。"""
    for k, v in B.items():
        if not (isinstance(v, dict) and v.get("opcode") == "event_whenflagclicked"):
            continue
        n = v.get("next")
        while n and isinstance(B.get(n), dict) and B[n].get("opcode") != "control_forever":
            n = B[n].get("next")
        if not n or not isinstance(B.get(n), dict):
            continue
        fb = substack_first(B[n])
        if not fb:
            continue
        for c in chain(B, fb):
            cv = B[c]
            if cv.get("opcode") != "control_if":
                continue
            sb = substack_first(cv)
            kids = chain(B, sb) if sb else []
            if (len(kids) == FRAME_KEEP_LAST
                    and B[kids[-1]].get("opcode") == "procedures_call"
                    and B[kids[-1]].get("mutation", {}).get("proccode") == "render"):
                return c, kids
    return None


# ---------------------------------------------------------------- gc / 校验
def gc(B):
    """从所有顶层块出发保留可达块，删除搬移/清空后的孤儿。"""
    keep = set()
    stack = [k for k, v in B.items() if isinstance(v, dict) and v.get("topLevel")]
    while stack:
        k = stack.pop()
        if k in keep or not isinstance(B.get(k), dict):
            continue
        keep.add(k)
        v = B[k]
        if v.get("next"):
            stack.append(v["next"])
        for arr in v.get("inputs", {}).values():
            if isinstance(arr, list):
                for it in arr[1:]:
                    if isinstance(it, str):
                        stack.append(it)
                    elif isinstance(it, list) and len(it) > 1 and isinstance(it[1], str):
                        stack.append(it[1])
    for k in [k for k in list(B) if k not in keep]:
        del B[k]


def validate(B):
    errs = []
    proto_codes = set()
    for k, v in B.items():
        if not isinstance(v, dict):
            continue
        if v.get("opcode") == "procedures_prototype":
            code = v.get("mutation", {}).get("proccode")
            if code:
                proto_codes.add(code)
        nx = v.get("next")
        if nx and nx not in B:
            errs.append("%s.next 悬空 -> %s" % (k, nx))
        for key, arr in v.get("inputs", {}).items():
            if not (isinstance(arr, list) and len(arr) > 1):
                continue
            it = arr[1]
            if isinstance(it, str) and it not in B:
                errs.append("%s.inputs.%s 悬空 -> %s" % (k, key, it))
    for k, v in B.items():
        if isinstance(v, dict) and v.get("opcode") == "procedures_call":
            code = v.get("mutation", {}).get("proccode")
            if code not in proto_codes:
                errs.append("%s 调用了不存在的过程 %r" % (k, code))
    return errs


def is_encapsulated(B):
    """幂等保护：step 主脊已是 14 只 S 段调用即视为封装过。"""
    try:
        step = find_proc(B, "step")
    except SystemExit:
        return False
    ch = def_children(B, step)
    return (len(ch) == len(STEP_UNITS)
            and all(B[c].get("opcode") == "procedures_call" for c in ch)
            and B[ch[0]].get("mutation", {}).get("proccode") == STEP_UNITS[0])


# ---------------------------------------------------------------- 主入口
def encapsulate_project(pj, course=None):
    """course=None：完整封装（整包/单关对照版）。
    course={"holes": {段号...}, "lesson1_render": bool, "drop_render": {名},
            "remove_render_calls": bool}：课程版，hole 段定义体被清空（调用保留）。
    """
    course = course or {}
    _, B = game_blocks(pj)
    if is_encapsulated(B):
        return {"skipped": True}

    before = len(B)
    uid = make_uid(B)
    info = {"step_dids": {}, "render_dids": {}, "render_tail": None}

    # 1) step：14 段 → 14 只 S 积木
    step = find_proc(B, "step")
    sch = def_children(B, step)
    if len(sch) != len(STEP_UNITS):
        raise SystemExit("step 直接子块 %d != %d，结构变了，停止" % (len(sch), len(STEP_UNITS)))
    plans = [{"kind": "proc", "idxs": [i], "code": STEP_UNITS[i - 1]}
             for i in range(1, len(STEP_UNITS) + 1)]
    info["step_dids"] = extract_spine(B, uid, "def", step, sch, plans, col_x=760, row_h=250)

    # 1.5) 第 1 课课程包：S11 吃星循环黑盒化（学生只填关键参数）
    if course.get("blackbox_star"):
        split_star_collect(B, uid, info["step_dids"][11]["did"])

    # 2) render：保留 tick-if(1) + cr2d_begin(2)，10 图层组
    render = find_proc(B, "render")
    rch = def_children(B, render)
    if len(rch) != 36:
        raise SystemExit("render 直接子块 %d != 36，结构变了，停止" % len(rch))
    drop_render = course.get("drop_render", set())
    lesson1 = course.get("lesson1_render", False)
    rplans = [{"kind": "keep", "idxs": [1]}, {"kind": "keep", "idxs": [2]}]
    for li, layer in enumerate(RENDER_LAYERS):
        if layer["name"] in drop_render:
            rplans.append({"kind": "drop", "idxs": layer["idxs"]})
            continue
        parametric = bool(lesson1 and layer.get("pat"))
        plan = {"kind": "proc", "idxs": layer["idxs"],
                "code": layer["name"] + (" %s %s" if parametric else "")}
        if parametric:
            plan["args"] = ("x", "y")
            plan["param_xy"] = layer["pat"]
        rplans.append(plan)
    rinfo = extract_spine(B, uid, "def", render, rch, rplans, col_x=1240, row_h=250)
    info["render_dids"] = rinfo
    info["render_tail"] = rch[1]  # cr2d_begin（课程 1 初始版注释锚点）
    if course.get("remove_render_calls"):
        # 课程 1 初始版：移除 render 里对 10 图层的调用，只留 tick + begin；
        # 图层定义保留在自制积木面板，由学生按任务 A 自行拖接。
        B[rch[1]]["next"] = None

    # 3) setup_level：53 子块 → 9 只 init
    setup = find_proc(B, "setup_level")
    uch = def_children(B, setup)
    if len(uch) != 53:
        raise SystemExit("setup_level 直接子块 %d != 53，结构变了，停止" % len(uch))
    splans = [{"kind": "proc", "idxs": idxs, "code": code} for code, idxs in SETUP_UNITS]
    extract_spine(B, uid, "def", setup, uch, splans, col_x=1720, row_h=300)

    # 4) anim_update：6 子块 → 2 只 anim
    anim = find_proc(B, "anim_update")
    ach = def_children(B, anim)
    if len(ach) != 6:
        raise SystemExit("anim_update 直接子块 %d != 6，结构变了，停止" % len(ach))
    aplans = [{"kind": "proc", "idxs": idxs, "code": code} for code, idxs in ANIM_UNITS]
    extract_spine(B, uid, "def", anim, ach, aplans, col_x=2200, row_h=300)

    # 5) fall：1 子块（大 repeat）→ 1 只 fall01
    fall = find_proc(B, "fall")
    fch = def_children(B, fall)
    if len(fch) != 1:
        raise SystemExit("fall 直接子块 %d != 1，结构变了，停止" % len(fch))
    fplans = [{"kind": "proc", "idxs": [1], "code": "fall01·过关吃糖期物理积分【框架】"}]
    extract_spine(B, uid, "def", fall, fch, fplans, col_x=2200, row_h=300)

    # 6) 主循环 ready-if：8 子块 → 4 只 frame（第 8 块 render 调用保留）
    found = find_main_ready_if(B)
    if not found:
        raise SystemExit("找不到主循环 ready-if（预期 8 子块、末块 call render），结构变了")
    rif, kch = found
    frame_plans = [{"kind": "proc", "idxs": idxs, "code": code} for code, idxs in FRAME_UNITS]
    frame_plans.append({"kind": "keep", "idxs": [FRAME_KEEP_LAST]})
    extract_spine(B, uid, "substack", rif, kch, frame_plans, col_x=2680, row_h=300)

    # 7) 课程 hole：把对应 S 段定义体清空（step 里的调用保留，学生在空 define 内补写）
    holes = list(course.get("holes", ()))
    for seg_no in holes:
        did = info["step_dids"][seg_no]["did"]
        B[did]["next"] = None

    # 8) 课程初始版任务聚焦：把本课空定义搬到左上角任务区 (60,60)，
    #    原占左列 (x<320, y<760) 的顶层脚本整体下移 760，给任务腾位（只改坐标，不动逻辑）。
    if course.get("focus_hole") and holes:
        if len(holes) != 1:
            raise SystemExit("focus_hole 只支持单 hole 课程，实际：%r" % holes)
        focus_did = info["step_dids"][holes[0]]["did"]
        for k, v in B.items():
            if (k != focus_did and isinstance(v, dict) and v.get("topLevel")
                    and isinstance(v.get("x"), (int, float)) and v["x"] < 320
                    and isinstance(v.get("y"), (int, float)) and v["y"] < 760):
                v["y"] = v["y"] + 760
        B[focus_did]["x"] = 60
        B[focus_did]["y"] = 60
        info["focus_did"] = focus_did

    gc(B)
    errs = validate(B)
    if errs:
        raise SystemExit("封装后校验失败（前 10 条）：\n  " + "\n  ".join(errs[:10]))

    info.update({"before": before, "after": len(B), "deleted": before - len(B)})
    return info


def encapsulate_file(path):
    with zipfile.ZipFile(path) as z:
        names = z.namelist()
        pj = json.loads(z.read("project.json").decode("utf-8"))
        blobs = {nm: z.read(nm) for nm in names if nm != "project.json"}
    info = encapsulate_project(pj)
    if info.get("skipped"):
        print("  = 已封装过，跳过：%s" % os.path.relpath(path, ROOT))
        return path
    tmp = path + ".tmp"
    with zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("project.json", json.dumps(pj, ensure_ascii=False))
        for nm, data in blobs.items():
            z.writestr(nm, data)
    os.replace(tmp, path)
    print("  ✓ %s：%d → %d 块" % (os.path.relpath(path, ROOT), info["before"], info["after"]))
    return path


def main(argv):
    args = [a for a in argv[1:] if not a.startswith("--")]
    if "--all" in argv:
        paths = [FULL] + sorted(glob.glob(os.path.join(LEVELS, "ctr_high_1_*.sb3")))
    else:
        paths = args
    if not paths:
        print(__doc__)
        print("用法：py refactor_high.py --all | a.sb3 b.sb3 ...")
        return 2
    for p in paths:
        encapsulate_file(os.path.abspath(p))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
