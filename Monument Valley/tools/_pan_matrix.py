import sys
sys.path.insert(0, "tools")
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
sn = nc.script_names()
import re
for fid, (cls, body) in docs.items():
    if cls != 114:
        continue
    m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
    if not m or sn.get(m.group(1)) != "GameScene":
        continue
    t = nc.ref(body, "scenePanSpaceTransform")
    if t in tfs:
        M = E.world(tfs, t)
        print("scenePanSpaceTransform world matrix M:")
        print(M)
        print()
        S = np.diag([-1.0, 1.0, 1.0, 1.0])
        PAN = np.linalg.inv(M) @ S
        print("PAN = inv(M) @ S:")
        print(PAN)
        print()
        print("PAN row 0 (pan x):", PAN[0, :3])
        print("PAN row 1 (pan y):", PAN[1, :3])
    break
