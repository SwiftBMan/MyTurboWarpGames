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

perm_count = 0
nonzero = 0
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBoundaryComponent" not in sc:
        continue
    body = sc["NavBoundaryComponent"]
    perm = nc.field(body, "permanentConnection")
    if perm:
        perm_count += 1
        # Check if non-zero
        m = re.search(r"fileID: (-?\d+)", perm)
        if m and m.group(1) != "0":
            nonzero += 1
            tf = tf_of_go.get(gfid)
            path = E.go_path(gos, tfs, tf)
            print("Non-zero permanentConnection:", path, "->", perm)

print(f"\nTotal boundaries: {perm_count}, non-zero permanentConnection: {nonzero}")

# Also check all NavBoundary fields
print("\nNavBoundaryComponent fields:")
for gfid, g in gos.items():
    sc = scripts_of(gfid)
    if "NavBoundaryComponent" not in sc:
        continue
    body = sc["NavBoundaryComponent"]
    # Print all non-m_ fields
    for line in body.split("\n"):
        line = line.strip()
        if line and not line.startswith("m_") and ":" in line and not line.startswith("MonoBehaviour"):
            print(f"  {line}")
    break  # just first one
