import sys
sys.path.insert(0, "tools")
import re
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
sn = nc.script_names()
tf_of_go = {t["go"]: f for f, t in tfs.items()}

def scripts_of(gfid):
    out = {}
    for c in gos[gfid]["components"]:
        if c in docs and docs[c][0] == 114:
            body = docs[c][1]
            m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
            name = sn.get(m.group(1), "?") if m else "?"
            out[name] = body
    return out

# Find ladder brushes (type=2)
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" not in sc:
        continue
    body = sc["NavBrushComponent"]
    btype = int(nc.field(body, "type") or 0)
    if btype != 2:
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    W = E.world(tfs, tf)
    p = W[:3, 3]
    pos = (-p[0], p[1], p[2])
    # scale
    sc2 = W[:3, :3]
    scale = [round(float(np.linalg.norm(sc2[:, i])), 4) for i in range(3)]
    # u/v vectors
    import numpy as np
    sx, sy, sz = scale
    uz = nc.field(body, "upDirection") or "{x: 0, y: 0, z: 1}"
    fx = nc.field(body, "forwardDirection") or "{x: 1, y: 0, z: 0}"
    u_vec = nc.vec3(uz)
    f_vec = nc.vec3(fx)
    u = tuple(round(x * 0.5 * sy, 4) for x in u_vec)
    v = tuple(round(x * 0.5 * sx, 4) for x in f_vec)
    print(f"Ladder: {path}")
    print(f"  pos (level): {pos}")
    print(f"  scale: {scale}")
    print(f"  upDirection: {u_vec}, forwardDirection: {f_vec}")
    print(f"  u (half extents): {u}")
    print(f"  v (half extents): {v}")
    # corners
    import numpy as np
    c = np.array(pos)
    uu = np.array(u)
    vv = np.array(v)
    for su, sv in ((-1,-1),(1,-1),(1,1),(-1,1)):
        corner = c + su*uu + sv*vv
        print(f"  corner ({su},{sv}): {corner}")
    print()
