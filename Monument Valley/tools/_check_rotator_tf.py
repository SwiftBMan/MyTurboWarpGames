import sys
sys.path.insert(0, "tools")
import re
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
sn = nc.script_names()
tf_of_go = {t["go"]: f for f, t in tfs.items()}

# Find Rotator GO
for gfid, g in gos.items():
    if g["name"] != "Rotator":
        continue
    tf = tf_of_go.get(gfid)
    path = E.go_path(gos, tfs, tf)
    W = E.world(tfs, tf)
    pos = W[:3, 3]
    # Extract rotation
    R = W[:3, :3]
    # Convert rotation matrix to Euler angles (Unity convention)
    sy = np.sqrt(R[0,0]**2 + R[1,0]**2)
    if sy > 1e-6:
        x = np.degrees(np.arctan2(R[2,1], R[2,2]))
        y = np.degrees(np.arctan2(-R[2,0], sy))
        z = np.degrees(np.arctan2(R[1,0], R[0,0]))
    else:
        x = np.degrees(np.arctan2(-R[1,2], R[1,1]))
        y = np.degrees(np.arctan2(-R[2,0], sy))
        z = 0
    print(f"Rotator: {path}")
    print(f"  world pos: {pos}")
    print(f"  world euler (deg): x={x:.2f} y={y:.2f} z={z:.2f}")
    
    # Check local transform
    t = tfs[tf]
    lp = t["pos"]
    lr = t["rot"]
    print(f"  local pos: {lp}")
    print(f"  local rot (euler): {lr}")
    
    # Check AutoRotator script
    sc = {}
    for c in g["components"]:
        if c in docs and docs[c][0] == 114:
            body = docs[c][1]
            m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
            name = sn.get(m.group(1), "?") if m else "?"
            sc[name] = body
    if "AutoRotator" in sc:
        body = sc["AutoRotator"]
        print(f"  AutoRotator startAngle={nc.field(body, 'startAngle')} endAngle={nc.field(body, 'endAngle')}")
    if "Rotatable" in sc:
        body = sc["Rotatable"]
        print(f"  Rotatable axis={nc.field(body, 'axis')} pivot={nc.field(body, 'pivot')}")
    print()
