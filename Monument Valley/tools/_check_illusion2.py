import sys
sys.path.insert(0, "tools")
import re
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
sn = nc.script_names()
tf_of_go = {t["go"]: f for f, t in tfs.items()}

def world_pos(tf):
    W = E.world(tfs, tf)
    p = W[:3, 3]
    return (-p[0], p[1], p[2])

# Find IllusionMover
for gfid, g in gos.items():
    if g["name"] != "IllusionMover":
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    print(f"IllusionMover: {path}")
    print(f"  world pos: {world_pos(tf)}")
    
    # Find children
    for cfid, ct in tfs.items():
        if ct["parent"] == tf:
            cgo = ct["go"]
            cname = gos[cgo]["name"]
            cpos = world_pos(cfid)
            print(f"  child: {cname} pos={cpos}")
    break

print()
# Check mech.json IllusionMover
import json
mj = json.load(open("build/prelude/chapters/Intro_Export/mech.json", encoding="utf-8"))
for m in mj.get("movers", []):
    if "IllusionMover" in m.get("path", ""):
        print(f"mech.json IllusionMover:")
        print(f"  path={m['path']}")
        print(f"  startPoint={m.get('startPoint')}")
        print(f"  endPoint={m.get('endPoint')}")
        print(f"  dy0={m.get('dy0')} dy1={m.get('dy1')}")
