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

# Find Rotator and print its children
for gfid, g in gos.items():
    if g["name"] != "Rotator":
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    print(f"Rotator: {path}")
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
# Find AutoRotateForRise and its position
for gfid, g in gos.items():
    if g["name"] == "AutoRotateForRise":
        tf = tf_of_go.get(gfid)
        path = E.go_path(gos, tfs, tf)
        if "Rotator" in path:
            print(f"AutoRotateForRise: {path}")
            print(f"  world pos: {world_pos(tf)}")
            t = tfs[tf]
            print(f"  local pos: {t['pos']}")
