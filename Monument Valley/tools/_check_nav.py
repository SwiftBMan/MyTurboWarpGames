import json
d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
print("spawn:", d["spawn"])
print()
mech = d["mechanisms"]
print(f"mechanisms type: {type(mech).__name__}")
if isinstance(mech, dict):
    for k, v in list(mech.items())[:3]:
        print(f"  {k}: {v}")
else:
    print(mech[:3])

print()
print("states:")
for i, s in enumerate(d["states"]):
    on = s.get("on") if isinstance(s, dict) else s
    print(f"  state {i}: on={on}")

print()
print("tile count:", len(d["tiles"]))
print("edge count:", len(d["edges"]))
