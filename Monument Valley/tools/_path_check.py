import json
from collections import deque

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

def bfs(adj, start):
    prev = {start: None}
    q = deque([start])
    while q:
        n = q.popleft()
        for m in adj[n]:
            if m not in prev:
                prev[m] = n
                q.append(m)
    return prev

def path(prev, target):
    if target not in prev:
        return None
    p = []
    n = target
    while n is not None:
        p.append(n + 1)
        n = prev[n]
    return list(reversed(p))

for si, s in enumerate(nav["states"]):
    adj = {i: [] for i in range(NT)}
    for e in s["edges"]:
        adj[e["a"]].append(e["b"])
        adj[e["b"]].append(e["a"])
    prev = bfs(adj, 16)  # spawn tile 17, idx 16
    print("=== state %d (%s) ===" % (si, s["name"]))
    for t in [17, 20, 4, 5, 12, 19, 30]:
        p = path(prev, t - 1)
        print("  to tile %d: %s" % (t, p if p else "UNREACHABLE"))
    print()
