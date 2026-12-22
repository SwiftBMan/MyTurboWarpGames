import json
man = json.load(open("build/prelude/chapters/Intro_Export/manifest.json"))
mg = man.get("mech_groups", {})
for g in sorted(mg):
    v = mg[g]
    print("%s:" % g)
    print("  path:", v.get("path"))
    print("  parent:", v.get("parent"))
    print("  dy0:", v.get("dy0"))
    print("  dy1:", v.get("dy1"))
    if "rot" in v:
        r = v["rot"]
        print("  rot: axis=%s pivot=%s ang0=%s ang1=%s dur=%s" % (
            r.get("axis"), r.get("pivot"), r.get("ang0"), r.get("ang1"), r.get("dur")))
    print()
