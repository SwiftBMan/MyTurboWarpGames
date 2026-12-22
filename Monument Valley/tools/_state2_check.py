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

s2 = nav["states"][2]
adj = {i: [] for i in range(NT)}
for e in s2["edges"]:
    adj[e["a"]].append(e["b"])
    adj[e["b"]].append(e["a"])

prev = bfs(adj, 16)  # spawn
reach = sorted([n + 1 for n in prev])
print("state 2 reachable from spawn(17):", reach)
print()
for t in reach:
    c = s2["tiles"][t - 1]["center"]
    path = nav["tiles"][t - 1]["path"]
    short = "/".join(path.split("/")[-2:])
    print("  tile %2d (%.1f, %.1f, %.1f) %s" % (t, c[0], c[1], c[2], short))

print("\n=== state 2: check exit tiles ===")
for t in [19, 30]:
    c = s2["tiles"][t - 1]["center"]
    nbrs = sorted([n + 1 for n in adj[t - 1]])
    print("  tile %d (%s) neighbors=%s" % (t, c, nbrs))
