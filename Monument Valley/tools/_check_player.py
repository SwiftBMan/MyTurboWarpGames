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

# Find Player/Ida
for gfid, g in gos.items():
    name = g.get("name", "")
    if "Player" in name or "Ida" in name or "ida" in name:
        sc = scripts_of(gfid)
        tf = tf_of_go.get(gfid)
        path = E.go_path(gos, tfs, tf) if tf else "?"
        W = E.world(tfs, tf) if tf else None
        pos = [round(float(x), 4) for x in W[:3, 3]] if W is not None else "?"
        print("GO: %s (%s)" % (name, path))
        print("  world pos:", pos)
        print("  level pos:", nc.level(W[:3, 3]) if W is not None else "?")
        mechs = [s for s in sc if s in nc.MECH or "Player" in s or "Character" in s]
        print("  scripts:", list(sc.keys()))
        print()
