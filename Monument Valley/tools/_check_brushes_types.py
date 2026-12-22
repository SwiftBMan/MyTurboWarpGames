import sys
sys.path.insert(0, "tools")
import numpy as np
import export_chapter as E
import nav_chapter as nc

docs, gos, tfs, brushes, bounds = nc.parse("Intro Export")

print(f"Total brushes: {len(brushes)}")
print(f"Total bounds: {len(bounds)}")

# Check all brush types
from collections import Counter
types = Counter()
discarded = 0
nontouchable = 0
for gfid, b in brushes.items():
    types[b["type"]] += 1
    if b["discarded"]:
        discarded += 1
    if not b["touchable"]:
        nontouchable += 1

print(f"Types: {types}")
print(f"Discarded: {discarded}")
print(f"Non-touchable: {nontouchable}")

# Find ladders
print("\nLadder brushes (type=2):")
for gfid, b in brushes.items():
    if b["type"] == 2:
        W = b["W"]
        c = nc.level(W[:3, 3])
        print(f"  go={gfid} name={b['name']} path={b['path']}")
        print(f"    center={[round(x,4) for x in c]} discarded={b['discarded']} touchable={b['touchable']}")
        print(f"    normal={b['normal']}")

# Check tiles function output count
ts = nc.tiles(brushes)
print(f"\ntiles() count: {len(ts)}")
tile_types = Counter(t["type"] for t in ts)
print(f"tile types: {tile_types}")
