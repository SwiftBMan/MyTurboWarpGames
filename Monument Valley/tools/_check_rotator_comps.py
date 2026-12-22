import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# Check Rotator GO 620 for all components
g = gos[620]
print(f"Rotator GO 620 components: {g['components']}")
for c in g["components"]:
    if c in docs:
        typ = docs[c][0]
        body = docs[c][1]
        print(f"\n  Component {c} type={typ}")
        if typ == 114:
            # MonoBehaviour
            import re
            m = re.search(r"m_Script: \{fileID: -?\d+(?:, guid: (\w+))?", body)
            print(f"    script guid={m.group(1) if m else '?'}")
            # Print first few lines
            for line in body.split("\n")[:15]:
                print(f"    {line}")
        elif typ == 4:
            print(f"    Transform")
        else:
            print(f"    type={typ}")
