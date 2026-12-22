import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

# check tiles 28 and 34 (WhiteBox at x=1,2 z=-6)
for idx in [27, 33]:  # tiles 28, 34
    t = nav["tiles"][idx]
    print("tile %d: %s" % (idx + 1, t["path"]))
    print("  top center:", t["center"])
    for si, s in enumerate(nav["states"]):
        st = s["tiles"][idx]
        adj = {i: [] for i in range(NT)}
        for e in s["edges"]:
            adj[e["a"]].append(e["b"])
            adj[e["b"]].append(e["a"])
        nbrs = sorted([n + 1 for n in adj[idx]])
        print("  state %d center=%s neighbors=%s" % (si, st["center"], nbrs))
    print()

# Check if tile 28/34 connect main area to Automover in state 1
s1 = nav["states"][1]
adj1 = {i: [] for i in range(NT)}
for e in s1["edges"]:
    adj1[e["a"]].append(e["b"])
    adj1[e["b"]].append(e["a"])

from collections import deque
# BFS from tile 28 (idx 27)
visited = {27: None}
q = deque([27])
while q:
    n = q.popleft()
    for m in adj1[n]:
        if m not in visited:
            visited[m] = n
            q.append(m)
reach28 = sorted([n + 1 for n in visited])
print("state 1: tiles reachable from tile 28:", reach28)

# BFS from tile 34 (idx 33)
visited = {33: None}
q = deque([33])
while q:
    n = q.popleft()
    for m in adj1[n]:
        if m not in visited:
            visited[m] = n
            q.append(m)
reach34 = sorted([n + 1 for n in visited])
print("state 1: tiles reachable from tile 34:", reach34)
