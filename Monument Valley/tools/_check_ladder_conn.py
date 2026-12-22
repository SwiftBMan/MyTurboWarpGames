import sys
sys.path.insert(0, "tools")
import nav_chapter as nc
from pathlib import Path
import numpy as np

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)

# Find ladder tiles
print("Ladder tiles:")
for t in ts:
    if t["type"] == "ladder":
        print(f"  i={t['i']} center={t['center']} normal={t.get('normal')} path={t['path']}")

# Check state 0 connectivity from spawn
s0 = states[0]
N = len(s0["tiles"])
adj = [[] for _ in range(N)]
for e in s0["edges"]:
    adj[e["a"]].append(e["b"])
    adj[e["b"]].append(e["a"])

# spawn is tile 22 (i=22)
spawn_i = 22
print(f"\nState 0 spawn (i={spawn_i}) neighbors:")
for n in adj[spawn_i]:
    t = s0["tiles"][n]
    print(f"  i={n} center={t['center']}")

# BFS from spawn
seen = [False]*N
stack = [spawn_i]
seen[spawn_i] = True
while stack:
    x = stack.pop()
    for y in adj[x]:
        if not seen[y]:
            seen[y] = True
            stack.append(y)

reachable = [i for i in range(N) if seen[i]]
print(f"\nState 0 reachable from spawn ({len(reachable)} tiles):")
for i in reachable:
    t = s0["tiles"][i]
    print(f"  i={i} center={t['center']}")
