import sys
sys.path.insert(0, "tools")
import json
import nav_chapter as nc
from collections import deque

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

s0 = nav["states"][0]
adj0 = {i: [] for i in range(NT)}
for e in s0["edges"]:
    adj0[e["a"]].append(e["b"])
    adj0[e["b"]].append(e["a"])

# Find path from tile 23 (spawn) to tile 7 (Rotator)
# BFS
start = 22  # tile 23
target = 6   # tile 7
visited = {start: None}
q = deque([start])
found = False
while q:
    n = q.popleft()
    if n == target:
        found = True
        break
    for m in adj0[n]:
        if m not in visited:
            visited[m] = n
            q.append(m)

if found:
    path = []
    cur = target
    while cur is not None:
        path.append(cur + 1)
        cur = visited[cur]
    print("Path from tile 23 to tile 7:", list(reversed(path)))
else:
    print("No path from tile 23 to tile 7")

# Check neighbors of tiles near spawn
print()
for idx in [22, 15, 5, 6, 36]:  # tiles 23, 16, 6, 7, 37
    t = nav["tiles"][idx]
    c = s0["tiles"][idx]["center"]
    nbrs = sorted([n+1 for n in adj0[idx]])
    print("tile %d (%s) center=%s neighbors=%s" % (idx+1, t["path"].split("/")[-2], c, nbrs))
