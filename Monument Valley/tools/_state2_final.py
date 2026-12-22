import json
import numpy as np

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

s2 = nav["states"][2]
adj = {i: [] for i in range(NT)}
for e in s2["edges"]:
    adj[e["a"]].append(e["b"])
    adj[e["b"]].append(e["a"])

# Find exit component
exit_tiles = []
for i, t in enumerate(nav["tiles"]):
    if "Exit" in t["path"]:
        exit_tiles.append(i)
print("Exit tiles:", [i + 1 for i in exit_tiles])

# BFS from exit
from collections import deque
visited = set()
for e in exit_tiles:
    if e not in visited:
        visited.add(e)
        q = deque([e])
        while q:
            n = q.popleft()
            for m in adj[n]:
                if m not in visited:
                    visited.add(m)
                    q.append(m)

print("\nState 2 exit component tiles:")
for i in sorted(visited):
    t = nav["tiles"][i]
    c = s2["tiles"][i]["center"]
    print("  tile %d: %s  center=%s" % (i + 1, t["path"], c))

# Now compute where tile 4 would be if it followed IllusionMover by (6,6,-6)
tile4_idx = 3  # 0-based
t4 = nav["tiles"][tile4_idx]
t4_s0 = nav["states"][0]["tiles"][tile4_idx]["center"]
illusion_dy1 = [6, 6, -6]
t4_final = [t4_s0[k] + illusion_dy1[k] for k in range(3)]
print("\nTile 4 (Automover6) state 0:", t4_s0)
print("Tile 4 after IllusionMover dy1=(6,6,-6):", [round(x, 4) for x in t4_final])

# Check distance to nearest exit component tile
min_dist = None
min_tile = None
for i in visited:
    c = s2["tiles"][i]["center"]
    d = sum((t4_final[k] - c[k]) ** 2 for k in range(3)) ** 0.5
    if min_dist is None or d < min_dist:
        min_dist = d
        min_tile = i + 1
print("Nearest exit component tile: %d, distance=%.3f" % (min_tile, min_dist))
