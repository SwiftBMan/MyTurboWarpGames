import sys
sys.path.insert(0, "tools")
import json
from pathlib import Path

dest = Path("build/prelude/chapters/Intro_Export")
man = json.loads((dest / "manifest.json").read_text())
mj = json.loads((dest / "mech.json").read_text())
MG = man.get("mech_groups") or {}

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

print("Left switch groups:", sorted(left))
print("Right switch groups:", sorted(right))
print()
print("All mech_groups:")
for g, v in MG.items():
    print(f"  {g}: path={v.get('path')}")
    if v.get("rot"):
        print(f"    rot: ang0={v['rot']['ang0']} ang1={v['rot']['ang1']}")
    print(f"    dy0={v.get('dy0')} dy1={v.get('dy1')}")
