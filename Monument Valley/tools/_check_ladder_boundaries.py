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

# Find ladder brushes
ladder_gos = []
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBrushComponent" not in sc:
        continue
    body = sc["NavBrushComponent"]
    btype = int(nc.field(body, "type") or 0)
    if btype == 2:
        ladder_gos.append(gfid)

print(f"Ladder brush GOs: {ladder_gos}")
print()

# For each ladder brush, find its NavBoundaryComponents
for lgfid in ladder_gos:
    g = gos[lgfid]
    sc = scripts_of(lgfid)
    tf = tf_of_go.get(lgfid)
    path = E.go_path(gos, tfs, tf)
    W = E.world(tfs, tf)
    c = nc.level(W[:3, 3])
    print(f"Ladder: {path} center={[round(x,4) for x in c]}")
    
    # Find child boundaries
    for bfid, b in gos.items():
        bsc = scripts_of(bfid)
        if "NavBoundaryComponent" not in bsc:
            continue
        # Check if this boundary's brush ancestor is the ladder
        cur = tfs.get(tf_of_go.get(bfid), {}).get("parent")
        found = False
        seen = 0
        while cur and cur in tfs and seen < 64:
            go = tfs[cur]["go"]
            if go == lgfid:
                found = True
                break
            cur = tfs[cur]["parent"]
            seen += 1
        if not found:
            continue
        btf = tf_of_go.get(bfid)
        bpath = E.go_path(gos, tfs, btf)
        bW = E.world(tfs, btf)
        bc = nc.level(bW[:3, 3])
        body = bsc["NavBoundaryComponent"]
        print(f"  Boundary: {bpath} pos={[round(x,4) for x in bc]}")
        print(f"    panSpacePos={nc.field(body, 'panSpacePos')}")
        print(f"    flattenedPanSpaceDir={nc.field(body, 'flattenedPanSpaceDir')}")
        print(f"    hasFrontFace={nc.field(body, 'hasFrontFace')}")
        print(f"    frontFaceEligibility={nc.field(body, 'frontFaceEligibility')}")
        print(f"    permanentConnection={nc.field(body, 'permanentConnection')}")
        print(f"    links={nc.field(body, 'links')}")
    print()
