import sys
sys.path.insert(0, "tools")
import re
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

# Find ProximityTrigger_RIGHT by path
for gfid, g in gos.items():
    tf = tf_of_go.get(gfid)
    if not tf:
        continue
    path = E.go_path(gos, tfs, tf)
    if path == "Chunk/RIGHT/Automover6/Mover/6/ProximityTrigger_RIGHT":
        print("Found:", path, "GO fid:", gfid)
        print("  components:", g["components"])
        for c in g["components"]:
            if c in docs:
                cls, body = docs[c]
                if cls == 114:
                    m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
                    name = sn.get(m.group(1), "?") if m else "?"
                    print("  comp %d: MonoBehaviour %s" % (c, name))
                else:
                    print("  comp %d: class %d" % (c, cls))
                    for line in body.split("\n")[:8]:
                        print("    ", line.strip())
        break
