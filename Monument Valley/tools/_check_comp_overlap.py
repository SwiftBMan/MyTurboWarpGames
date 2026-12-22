import sys
sys.path.insert(0, "tools")
import nav_chapter as nc
from pathlib import Path

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")
ts = nc.tiles(brushes)
dest = Path("build/prelude/chapters/Intro_Export")
states = nc.mech_states(dest, "Intro Export", ts, bounds, brushes)
pan = nc.pan_matrix("Intro Export")

orig_paths = {t["i"]: t["path"] for t in ts}
s2 = states[2]
N = len(s2["tiles"])
adj = [[] for _ in range(N)]
for e in s2["edges"]:
    adj[e["a"]].append(e["b"])
    adj[e["b"]].append(e["a"])

def components():
    seen = [False]*N
    comps = []
    for i in range(N):
        if seen[i]:
            continue
        comp = []
        stack = [i]
        seen[i] = True
        while stack:
            x = stack.pop()
            comp.append(x)
            for y in adj[x]:
                if not seen[y]:
                    seen[y] = True
                    stack.append(y)
        comps.append(sorted(comp))
    return comps

comps = components()

# Find rotator component (contains i=4) and exit component (contains i=18)
rot_comp = None
exit_comp = None
for c in comps:
    if 4 in c:
        rot_comp = c
    if 18 in c:
        exit_comp = c

print(f"Rotator component: {len(rot_comp)} tiles")
print(f"Exit component: {len(exit_comp)} tiles")

# Check pan-space overlap between ALL tiles in rotator and exit components
PAN_EPS = 0.01
overlaps = []
for ri in rot_comp:
    rt = s2["tiles"][ri]
    rr = nc.pan_rect(rt, pan)
    for ei in exit_comp:
        et = ts[ei]  # exit tiles are static, use original
        er = nc.pan_rect(et, pan)
        if rr[0] > er[2] + PAN_EPS or er[0] > rr[2] + PAN_EPS:
            continue
        if rr[1] > er[3] + PAN_EPS or er[1] > rr[3] + PAN_EPS:
            continue
        overlaps.append((ri, ei, rt["center"], et["center"]))

print(f"\nPan-space overlaps between components: {len(overlaps)}")
for ri, ei, rc, ec in overlaps:
    print(f"  rot i={ri} center=({rc[0]:.1f},{rc[1]:.1f},{rc[2]:.1f}) <-> exit i={ei} center=({ec[0]:.1f},{ec[1]:.1f},{ec[2]:.1f})")
