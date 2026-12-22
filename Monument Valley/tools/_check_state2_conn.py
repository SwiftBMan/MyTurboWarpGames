import sys
sys.path.insert(0, "tools")
import json
import numpy as np
import nav_chapter as nc

d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
states = d["states"]
tiles = d["tiles"]
N = len(tiles)

s2 = states[2]
print("State 2 tiles (y=6):")
for t in s2["tiles"]:
    if abs(t["center"][1] - 6) < 0.1:
        print(f"  i={t['i']} center={t['center']}")

print()
# Find tile at (6.01, 6, -8)
for t in s2["tiles"]:
    c = t["center"]
    if abs(c[0]-6) < 0.1 and abs(c[1]-6) < 0.1 and abs(c[2]+8) < 0.1:
        print(f"Tile at (6,6,-8): i={t['i']} center={c}")

print()
# Find tile at (6, 6, -9)
for t in s2["tiles"]:
    c = t["center"]
    if abs(c[0]-6) < 0.1 and abs(c[1]-6) < 0.1 and abs(c[2]+9) < 0.1:
        print(f"Tile at (6,6,-9): i={t['i']} center={c}")

# Check adjacency in state 2
adj = [[] for _ in range(N)]
for e in s2["edges"]:
    a, b = e["a"], e["b"]
    adj[a].append(b)
    adj[b].append(a)

print()
print("Tile 5 (i=4) neighbors in state 2:")
for n in adj[4]:
    t = s2["tiles"][n]
    print(f"  i={n} center={t['center']}")

print()
print("Tile i=6 (6,6,-6) neighbors:")
for n in adj[6]:
    t = s2["tiles"][n]
    print(f"  i={n} center={t['center']}")

print()
print("Tile i=29 (exit, 0,6,-1) neighbors:")
for n in adj[29]:
    t = s2["tiles"][n]
    print(f"  i={n} center={t['center']}")

print()
print("Tile i=30 (4,6,0) neighbors:")
for n in adj[30]:
    t = s2["tiles"][n]
    print(f"  i={n} center={t['center']}")
