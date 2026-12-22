import sys
sys.path.insert(0, "tools")
import json
import numpy as np
import nav_chapter as nc
from collections import deque

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

s0 = nav["states"][0]
adj0 = {i: [] for i in range(NT)}
for e in s0["edges"]:
    adj0[e["a"]].append(e["b"])
    adj0[e["b"]].append(e["a"])

# tile 23 (idx 22)
for idx in [22, 15]:  # tiles 23, 16
    t = nav["tiles"][idx]
    c = s0["tiles"][idx]["center"]
    print("tile %d: %s" % (idx + 1, t["path"]))
    print("  center:", c)
    print("  neighbors:", sorted([n+1 for n in adj0[idx]]))
    for n in adj0[idx]:
        nt = nav["tiles"][n]
        nc_ = s0["tiles"][n]["center"]
        print("    -> tile %d: %s center=%s" % (n+1, nt["path"], nc_))
    print()

# Full BFS from tile 23
visited = {22}
q = deque([22])
while q:
    n = q.popleft()
    for m in adj0[n]:
        if m not in visited:
            visited.add(m)
            q.append(m)
print("State 0 reachable from tile 23:", sorted(i+1 for i in visited))

# Check if there are multiple components
print()
print("All connected components in state 0:")
all_visited = set()
comp_id = 0
for i in range(NT):
    if i in all_visited:
        continue
    comp_id += 1
    comp = {i}
    q = deque([i])
    while q:
        n = q.popleft()
        for m in adj0[n]:
            if m not in comp:
                comp.add(m)
                q.append(m)
    all_visited.update(comp)
    print("  Component %d: %s" % (comp_id, sorted(i+1 for i in comp)))
