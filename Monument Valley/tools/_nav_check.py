import json, sys
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])
AUTO = [4, 12, 14, 18, 27, 36]
for si, s in enumerate(nav["states"]):
    adj = {i: [] for i in range(NT)}
    for e in s["edges"]:
        adj[e["a"]].append(e["b"])
        adj[e["b"]].append(e["a"])
    # reachable from spawn (tile 17, idx 16)
    visited = set()
    stk = [16]
    while stk:
        n = stk.pop()
        if n in visited:
            continue
        visited.add(n)
        for m in adj[n]:
            if m not in visited:
                stk.append(m)
    auto_r = [t for t in AUTO if t - 1 in visited]
    print("state %d (%s): on=%s reachable=%d auto_reachable=%s" % (
        si, s["name"], s.get("on"), len(visited), auto_r))
    # print neighbors of tile 4 and 12
    print("  tile4 neighbors:", sorted([n + 1 for n in adj[3]]))
    print("  tile12 neighbors:", sorted([n + 1 for n in adj[11]]))

# also check exit reachability in state 2
EXIT = [19, 30]
s2 = nav["states"][2]
adj2 = {i: [] for i in range(NT)}
for e in s2["edges"]:
    adj2[e["a"]].append(e["b"])
    adj2[e["b"]].append(e["a"])
print("\nstate 2: reachable from tile 4:", sorted([n + 1 for n in (
    set([3]) | set(m for m in adj2[3]))]))
# BFS from exit
ex = set()
stk = [e - 1 for e in EXIT]
while stk:
    n = stk.pop()
    if n in ex:
        continue
    ex.add(n)
    for m in adj2[n]:
        if m not in ex:
            stk.append(m)
print("state 2: tiles reachable from exit:", sorted([n + 1 for n in ex]))
