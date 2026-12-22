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

comp1 = [i - 1 for i in [1, 4, 5, 6, 7, 10, 12, 14, 15, 17, 18, 20, 22, 26, 27, 32, 33, 35, 36, 37]]
print("Component 1 tiles (state 0):")
for i in sorted(comp1):
    t = nav["tiles"][i]
    c = s0["tiles"][i]["center"]
    print("  tile %d: center=%s  %s" % (i + 1, c, t["path"]))

print()
print("Component 3 (spawn):")
for i in [15, 22]:  # tiles 16, 23
    t = nav["tiles"][i]
    c = s0["tiles"][i]["center"]
    print("  tile %d: center=%s  %s" % (i + 1, c, t["path"]))

# Check pan overlap between tile 23 and nearest comp1 tiles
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

t23 = s0["tiles"][22]
r23 = pan_rect(t23["center"], t23["u"], t23["v"])
print("\ntile 23 pan rect:", [round(float(x), 3) for x in r23])
print("Checking overlap with comp1 tiles:")
for i in sorted(comp1):
    t = s0["tiles"][i]
    r = pan_rect(t["center"], t["u"], t["v"])
    if overlap(r23, r):
        print("  OVERLAP tile %d: pan rect=%s" % (i + 1, [round(float(x), 3) for x in r]))
