import sys
sys.path.insert(0, "tools")
import json
import nav_chapter as nc
from pathlib import Path

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)

s2 = states[2]
N = len(s2["tiles"])
adj = [[] for _ in range(N)]
for e in s2["edges"]:
    adj[e["a"]].append(e["b"])
    adj[e["b"]].append(e["a"])

# Use original tiles for paths
orig_paths = {t["i"]: t["path"] for t in ts}

# BFS from exit
exit_i = None
for t in s2["tiles"]:
    p = orig_paths.get(t["i"], "")
    if "Exit" in p:
        exit_i = t["i"]
        break
print(f"Exit tile: i={exit_i}")

# Find components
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
print(f"\nState 2 components: {[len(c) for c in comps]}")
for ci, comp in enumerate(comps):
    if exit_i in comp:
        print(f"  Exit component ({len(comp)} tiles): {comp}")
        # Print centers
        for i in comp:
            t = s2["tiles"][i]
            print(f"    i={i} center={t['center']} path={orig_paths.get(i,'').split('/')[-1]}")
    elif 4 in comp:  # Rotator tile 5
        print(f"  Rotator component ({len(comp)} tiles): {comp}")
        for i in comp:
            t = s2["tiles"][i]
            print(f"    i={i} center={t['center']} path={orig_paths.get(i,'').split('/')[-1]}")
