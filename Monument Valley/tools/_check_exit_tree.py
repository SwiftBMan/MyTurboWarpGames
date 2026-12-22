import sys
sys.path.insert(0, "tools")
import export_chapter as E
import numpy as np

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}
go_of_tf = {f: t["go"] for f, t in tfs.items()}

def children_of(gfid):
    result = []
    for f, t in tfs.items():
        if go_of_tf.get(t["parent"]) == gfid:
            result.append(t["go"])
    return result

def print_tree(gfid, depth=0):
    g = gos.get(gfid)
    if not g:
        return
    tf = tf_of_go.get(gfid)
    pos = ""
    if tf:
        W = E.world(tfs, tf)
        p = W[:3, 3]
        pos = f" world=({p[0]:.1f},{p[1]:.1f},{p[2]:.1f})"
    print("  " * depth + f"{g['name']} (GO {gfid}){pos}")
    for c in children_of(gfid):
        print_tree(c, depth+1)

# Find Exit GO
for gfid, g in gos.items():
    if g["name"] == "Exit":
        print(f"Exit GO {gfid}:")
        print_tree(gfid)
        break
