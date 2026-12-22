import sys
sys.path.insert(0, "tools")
import numpy as np
import nav_chapter as nc

pan = nc.pan_matrix("Intro Export")
print("Pan matrix:")
print(pan)
print()

# Project some points
points = [
    (6, 6, -2),  # exit tile
    (6, 6, -3),  # rotator tile (if 90 deg)
    (6, 6, -6),  # rotator tile
    (6, 6, -9),  # rotator tile (180 deg)
    (6, 0, -1),  # spawn
]
for p in points:
    # pan-space = point @ pan_matrix (or similar)
    v = np.array([p[0], p[1], p[2], 1.0])
    proj = pan @ v
    print(f"  {p} -> pan=({proj[0]:.2f}, {proj[1]:.2f}, {proj[2]:.2f})")
