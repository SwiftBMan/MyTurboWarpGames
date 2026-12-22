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

comp2 = [1, 2, 7, 8, 10, 12, 18, 20, 23, 24, 27, 28, 29, 30, 33, 37]  # 0-based for [2,3,8,9,11,13,19,21,24,25,28,29,30,31,34,38]
comp2 = [i - 1 for i in [2, 3, 8, 9, 11, 13, 19, 21, 24, 25, 28, 29, 30, 31, 34, 38]]
print("Component 2 tiles (state 0):")
for i in sorted(comp2):
    t = nav["tiles"][i]
    c = s0["tiles"][i]["center"]
    print("  tile %d: center=%s  %s" % (i + 1, c, t["path"]))

print()
# Check distance from spawn (6,0,-1) to each comp2 tile
spawn = [6.0, 0.0, -1.0]
print("Distance from spawn (6,0,-1):")
for i in sorted(comp2):
    c = s0["tiles"][i]["center"]
    d = sum((c[k] - spawn[k])**2 for k in range(3))**0.5
    print("  tile %d: dist=%.3f center=%s" % (i + 1, d, c))
