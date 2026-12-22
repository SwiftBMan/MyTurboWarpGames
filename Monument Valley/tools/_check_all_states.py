import sys
sys.path.insert(0, "tools")
import nav_chapter as nc
from pathlib import Path

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)

orig_paths = {t["i"]: t["path"] for t in ts}

for si, s in enumerate(states):
    N = len(s["tiles"])
    adj = [[] for _ in range(N)]
    for e in s["edges"]:
        adj[e["a"]].append(e["b"])
        adj[e["b"]].append(e["a"])
    
    # BFS from spawn (i=22)
    spawn_i = 22
    seen = [False]*N
    stack = [spawn_i]
    seen[spawn_i] = True
    while stack:
        x = stack.pop()
        for y in adj[x]:
            if not seen[y]:
                seen[y] = True
                stack.append(y)
    
    reachable = sorted([i for i in range(N) if seen[i]])
    # Check exit reachable
    exit_reachable = any("Exit" in orig_paths.get(i, "") for i in reachable)
    print(f"State {si} ({s['name']}): {len(reachable)} reachable, exit={'YES' if exit_reachable else 'NO'}")
    
    # Group by y
    from collections import defaultdict
    by_y = defaultdict(list)
    for i in reachable:
        y = round(s["tiles"][i]["center"][1], 1)
        by_y[y].append(i)
    for y in sorted(by_y.keys()):
        tiles = by_y[y]
        centers = [s["tiles"][i]["center"] for i in tiles]
        print(f"  y={y}: {len(tiles)} tiles, e.g. {centers[:3]}")
