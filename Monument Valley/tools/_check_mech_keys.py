import json
d = json.load(open("build/prelude/chapters/Intro_Export/nav.json", encoding="utf-8"))
mech = d["mechanisms"]

print("All mechanism keys:")
for k in mech:
    if "Illusion" in k or "Mover" in k:
        v = mech[k]
        print(f"  {k}: tiles={v.get('tiles')}")
