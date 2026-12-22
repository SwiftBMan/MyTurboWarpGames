import sys
sys.path.insert(0, "tools")
import json
import numpy as np
import nav_chapter as nc

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
NT = len(nav["tiles"])

PAN = nc.pan_matrix("Intro Export")

def pan_rect(center, u, v):
    cx, cy, cz = center
    ux, uy, uz = u
    vx, vy, vz = v
    corners = []
    for sx in (-1, 1):
        for sy in (-1, 1):
            p = [cx + sx*ux + sy*vx, cy + sx*uy + sy*vy, cz + sx*uz + sy*vz]
            pp = PAN[:2, :3] @ np.array(p)
            corners.append(pp)
    xs = [c[0] for c in corners]
    ys = [c[1] for c in corners]
    return (min(xs), min(ys), max(xs), max(ys))

def overlap(r1, r2):
    return not (r1[2] < r2[0] or r2[2] < r1[0] or r1[3] < r2[1] or r2[3] < r1[1])

s0 = nav["states"][0]
t4 = s0["tiles"][3]
t5 = s0["tiles"][4]
r4 = pan_rect(t4["center"], t4["u"], t4["v"])
r5 = pan_rect(t5["center"], t5["u"], t5["v"])
print("tile 4 state 0 center:", t4["center"])
print("  pan rect:", [round(float(x), 3) for x in r4])
print("tile 5 state 0 center:", t5["center"])
print("  pan rect:", [round(float(x), 3) for x in r5])
print("  overlap:", overlap(r4, r5))
print()

adj0 = {i: [] for i in range(NT)}
for e in s0["edges"]:
    adj0[e["a"]].append(e["b"])
    adj0[e["b"]].append(e["a"])

spawn_pos = nav["spawn"]["pos"]
# find nearest tile to spawn
spawn_idx = min(range(NT), key=lambda i: sum(
    (s0["tiles"][i]["center"][k] - spawn_pos[k])**2 for k in range(3)))
print("Spawn pos:", spawn_pos, "-> tile", spawn_idx + 1)
from collections import deque
visited = {spawn_idx}
q = deque([spawn_idx])
while q:
    n = q.popleft()
    for m in adj0[n]:
        if m not in visited:
            visited.add(m)
            q.append(m)
print("State 0 reachable from spawn:", sorted(i+1 for i in visited))
print("  tile 4 reachable:", 4 in [i+1 for i in visited])
print("  tile 5 reachable:", 5 in [i+1 for i in visited])
print()
print("Tile 5 neighbors in state 0:", sorted([n+1 for n in adj0[4]]))
print("Tile 4 neighbors in state 0:", sorted([n+1 for n in adj0[3]]))

# Check what tile 4 connects to
print()
for n in adj0[3]:
    t = nav["tiles"][n]
    c = s0["tiles"][n]["center"]
    print("  tile %d: %s center=%s" % (n+1, t["path"], c))
