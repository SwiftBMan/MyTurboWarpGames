import sys, json
sys.path.insert(0, "tools")
import numpy as np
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

for si in range(3):
    s = nav["states"][si]
    t12 = s["tiles"][11]  # tile 12
    t5 = s["tiles"][4]    # tile 5
    r12 = rect(t12["center"], t12["u"], t12["v"])
    r5 = rect(t5["center"], t5["u"], t5["v"])
    print("state %d:" % si)
    print("  tile 12 center=%s rect=(%.3f,%.3f,%.3f,%.3f)" % (
        t12["center"], r12[0], r12[1], r12[2], r12[3]))
    print("  tile 5  center=%s rect=(%.3f,%.3f,%.3f,%.3f)" % (
        t5["center"], r5[0], r5[1], r5[2], r5[3]))
    # check overlap
    ox = not (r12[0] > r5[2] + 1e-3 or r5[0] > r12[2] + 1e-3)
    oy = not (r12[1] > r5[3] + 1e-3 or r5[1] > r12[3] + 1e-3)
    print("  overlap x=%s y=%s -> edge=%s" % (ox, oy, ox and oy))
