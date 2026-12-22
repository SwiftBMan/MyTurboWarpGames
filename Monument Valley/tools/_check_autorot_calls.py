import sys
sys.path.insert(0, "tools")
import json
import re
import export_chapter as E
import nav_chapter as nc

mj = json.load(open("build/prelude/chapters/Intro_Export/mech.json", encoding="utf-8"))

# Check all AutoRotator calls in action tables
print("AutoRotator calls in action tables:")
for fid, entries in mj.get("action_tables", {}).items():
    for e in entries:
        for a in e.get("actions", []):
            if a.get("component") == "AutoRotator":
                print(f"  target={a.get('target_path')} method={a.get('method')}")

print()
print("All Rotatables:")
for r in mj.get("rotatables", []):
    print(f"  {r['path']}: axis={r['axis']} angle_now={r['angle_now']} pos={r['pos']}")

print()
print("All AutoRotators:")
for ar in mj.get("autorotators", []):
    print(f"  target={ar['target']} startAngle={ar['startAngle']} endAngle={ar['endAngle']} mode={ar['mode']}")
