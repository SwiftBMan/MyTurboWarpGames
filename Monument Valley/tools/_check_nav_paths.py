import json
import sys
sys.path.insert(0, "tools")
import export_chapter as E

with open("build/prelude/chapters/Intro_Export/nav.json") as f:
    nav = json.load(f)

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

# Print all tiles with their paths
print(f"Total tiles: {len(nav['tiles'])}")
for i, t in enumerate(nav["tiles"]):
    c = t["center"]
    # Find matching GO
    matching = None
    for gfid, g in gos.items():
        if g["name"] != "TopFlatBrush":
            continue
        tf = tf_of_go.get(gfid)
        if not tf:
            continue
        W = E.world(tfs, tf)
        pos = W[:3, 3]
        lvl = [-round(pos[0]), round(pos[1]), round(pos[2])]
        if abs(lvl[0]-c[0]) < 0.1 and abs(lvl[1]-c[1]) < 0.1 and abs(lvl[2]-c[2]) < 0.1:
            matching = gfid
            break
    path = path_of(matching) if matching else "???"
    print(f"  tile {i}: center=({c[0]},{c[1]},{c[2]}) GO={matching} path={path}")
