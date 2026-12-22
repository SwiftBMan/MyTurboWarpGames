import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
tf_of_go = {t["go"]: f for f, t in tfs.items()}
go_of_tf = {f: t["go"] for f, t in tfs.items()}

def path_of(gfid):
    parts = []
    cur = gfid
    visited = set()
    while cur is not None and cur not in visited:
        visited.add(cur)
        g = gos.get(cur)
        if not g:
            break
        parts.append(g["name"])
        tf = tf_of_go.get(cur)
        if not tf:
            break
        parent_tf = tfs[tf]["parent"]
        cur = go_of_tf.get(parent_tf) if parent_tf else None
    return " / ".join(reversed(parts))

# Check exit-related tiles
for gfid in [60, 81, 304, 320, 617, 632, 674, 880, 886, 891]:
    g = gos.get(gfid)
    if g:
        print(f"GO {gfid} ({g['name']}): {path_of(gfid)}")
