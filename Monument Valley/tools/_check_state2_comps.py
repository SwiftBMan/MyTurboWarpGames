import sys
sys.path.insert(0, "tools")
import nav_chapter as nc
from pathlib import Path

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)

orig_paths = {t["i"]: t["path"] for t in ts}
s2 = states[2]
N = len(s2["tiles"])
adj = [[] for _ in range(N)]
for e in s2["edges"]:
    adj[e["a"]].append(e["b"])
    adj[e["b"]].append(e["a"])

def components():
    seen = [False]*N
    comps = []
    for i in range(N):
        if seen[i]:
            continue
        comp = []
        stack = [i]
        seen[i] = True
        while stack:
            x = stack.pop()
            comp.append(x)
            for y in adj[x]:
                if not seen[y]:
                    seen[y] = True
                    stack.append(y)
        comps.append(sorted(comp))
    return comps

comps = components()
print(f"State 2 has {len(comps)} components")
for ci, comp in enumerate(comps):
    print(f"\nComponent {ci} ({len(comp)} tiles):")
    for i in comp:
        t = s2["tiles"][i]
        p = orig_paths.get(i, "").split("/")[-1]
        print(f"  i={i} center=({t['center'][0]:.1f},{t['center'][1]:.1f},{t['center'][2]:.1f}) {p}")
