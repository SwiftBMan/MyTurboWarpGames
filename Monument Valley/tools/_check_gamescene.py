import sys
sys.path.insert(0, "tools")
import re
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])
sn = nc.script_names()

print("All GameScene scripts:")
for fid, (cls, body) in docs.items():
    if cls != 114:
        continue
    m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
    if not m or sn.get(m.group(1)) != "GameScene":
        continue
    go_fid = int(re.search(r"m_GameObject: \{fileID: (-?\d+)\}", body).group(1))
    go = gos.get(go_fid, {})
    # find transform
    tf_of_go = {t["go"]: f for f, t in tfs.items()}
    tf = tf_of_go.get(go_fid)
    path = E.go_path(gos, tfs, tf) if tf else "?"
    pt = nc.ref(body, "scenePanSpaceTransform")
    print("  fid=%d go=%s path=%s panSpaceTransform=%s" % (fid, go.get("name"), path, pt))
    if pt in tfs:
        W = E.world(tfs, pt)
        print("    pan transform world pos:", [round(float(x), 4) for x in W[:3, 3]])
