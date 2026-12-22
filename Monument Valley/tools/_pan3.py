import sys, json
import numpy as np
sys.path.insert(0, "tools")
import nav_chapter as nc

nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
inv = nc.pan_matrix("Intro Export")
print("PAN matrix (inv(M)@S):")
print(inv)
print()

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

def overlap(a, b):
    if a[0] > b[2] + 1e-3 or b[0] > a[2] + 1e-3:
        return False
    if a[1] > b[3] + 1e-3 or b[1] > a[3] + 1e-3:
        return False
    return True

# state 1
s1 = nav["states"][1]
auto_idx = [3, 11, 13, 17, 26, 35]  # tiles 4,12,14,18,27,36
auto_rects = {i: rect(s1["tiles"][i]["center"], s1["tiles"][i]["u"], s1["tiles"][i]["v"]) for i in auto_idx}

print("=== State 1: Automover pan rects ===")
for i in auto_idx:
    r = auto_rects[i]
    print("  tile %2d center=%s rect=(%.3f,%.3f,%.3f,%.3f)" % (
        i + 1, s1["tiles"][i]["center"], r[0], r[1], r[2], r[3]))

print("\n=== State 1: main-area tiles overlapping any Automover ===")
for i, t in enumerate(s1["tiles"]):
    if i in auto_idx:
        continue
    c = t["center"]
    if abs(c[1]) > 0.1:  # skip non-y=0
        continue
    r = rect(c, t["u"], t["v"])
    for ai, ar in auto_rects.items():
        if overlap(r, ar):
            print("  tile %2d (%s) overlaps tile %d" % (
                i + 1, c, ai + 1))
            print("    tile %d rect=(%.3f,%.3f,%.3f,%.3f)" % (i + 1, r[0], r[1], r[2], r[3]))
            print("    tile %d rect=(%.3f,%.3f,%.3f,%.3f)" % (ai + 1, ar[0], ar[1], ar[2], ar[3]))
            break
