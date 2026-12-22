import sys
sys.path.insert(0, "tools")
import json
import numpy as np
import nav_chapter as nc

d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
states = d["states"]
tiles = d["tiles"]
N = len(tiles)

# Build adjacency for each state
def adj_of(state):
    adj = [[] for _ in range(N)]
    for e in state["edges"]:
        a, b = e["a"], e["b"]
        adj[a].append(b)
        adj[b].append(a)
    return adj

# reachable from a tile
def reach(adj, start):
    seen = {start}
    stack = [start]
    while stack:
        x = stack.pop()
        for y in adj[x]:
            if y not in seen:
                seen.add(y)
                stack.append(y)
    return seen

adj0 = adj_of(states[0])
adj1 = adj_of(states[1])
adj2 = adj_of(states[2])

# Find exit tile
exit_tiles = []
for t in tiles:
    if "Exit" in t["path"]:
        exit_tiles.append(t["i"])
print(f"Exit tiles: {exit_tiles}")

# spawn tile
spawn_i = None
for t in tiles:
    if abs(t["center"][0]-6) < 0.1 and abs(t["center"][1]) < 0.1 and abs(t["center"][2]+1) < 0.1:
        spawn_i = t["i"]
print(f"Spawn tile: {spawn_i}")

# reachable from spawn in each state
r0 = reach(adj0, spawn_i)
r1 = reach(adj1, spawn_i)
# reachable from exit in state 2
EXIT_T0 = exit_tiles[0] if exit_tiles else 0
r2_from_exit = reach(adj2, EXIT_T0)

print(f"\nreachable(0) from spawn: {len(r0)} tiles")
print(f"reachable(1) from spawn: {len(r1)} tiles")
print(f"reachable(2) from exit: {len(r2_from_exit)} tiles")

STABLE = r0 & r1 & r2_from_exit
print(f"\nSTABLE: {len(STABLE)} tiles")
print(f"STABLE tiles: {sorted(STABLE)}")

# Check which tiles are in r0 but not r1
print(f"\nIn r0 but not r1: {sorted(r0 - r1)}")
print(f"In r0 but not r2_from_exit: {sorted(r0 - r2_from_exit)}")
print(f"\nr2_from_exit tiles: {sorted(r2_from_exit)}")
print(f"r0 tiles: {sorted(r0)}")
