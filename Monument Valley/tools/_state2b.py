import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

s2 = nav["states"][2]
adj = {i: [] for i in range(NT)}
for e in s2["edges"]:
    adj[e["a"]].append(e["b"])
    adj[e["b"]].append(e["a"])

print("=== state 2: tile 5 (Rotator trigger) ===")
t5 = s2["tiles"][4]
print("  center=%s" % t5["center"])
print("  neighbors=%s" % sorted([n + 1 for n in adj[4]]))

print("\n=== state 2: exit component (from tile 19) ===")
from collections import deque
prev = {18: None}
q = deque([18])
while q:
    n = q.popleft()
    for m in adj[n]:
        if m not in prev:
            prev[m] = n
            q.append(m)
exit_comp = sorted([n + 1 for n in prev])
print("  tiles:", exit_comp)
for t in exit_comp:
    c = s2["tiles"][t - 1]["center"]
    print("    tile %2d (%.1f, %.1f, %.1f)" % (t, c[0], c[1], c[2]))
