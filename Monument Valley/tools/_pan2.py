import sys, json
import numpy as np
sys.path.insert(0, "tools")
import nav_chapter as nc

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
inv = nc.pan_matrix("Intro Export")

def rect(center, u, v):
    c = np.asarray(center, float)
    uu = np.asarray(u, float)
    vv = np.asarray(v, float)
    pts = []
    for su, sv in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
        p = inv @ np.array([*(c + su * uu + sv * vv), 1.0], float)
        pts.append((p[0], p[1]))
    xs = [p[0] for p in pts]
    ys = [p[1] for p in pts]
    return min(xs), min(ys), max(xs), max(ys)

# Check tile 12 (Automover4) vs tile 33 (Rotator, x=3) in state 1
for si in range(3):
    s = nav["states"][si]
    t12 = s["tiles"][11]
    t33 = s["tiles"][32]  # tile 33, idx 32
    r12 = rect(t12["center"], t12["u"], t12["v"])
    r33 = rect(t33["center"], t33["u"], t33["v"])
    ox = not (r12[0] > r33[2] + 1e-3 or r33[0] > r12[2] + 1e-3)
    oy = not (r12[1] > r33[3] + 1e-3 or r33[1] > r12[3] + 1e-3)
    print("state %d:" % si)
    print("  tile 12 center=%s rect=(%.3f,%.3f,%.3f,%.3f)" % (t12["center"], *r12))
    print("  tile 33 center=%s rect=(%.3f,%.3f,%.3f,%.3f)" % (t33["center"], *r33))
    print("  overlap x=%s y=%s edge=%s" % (ox, oy, ox and oy))
