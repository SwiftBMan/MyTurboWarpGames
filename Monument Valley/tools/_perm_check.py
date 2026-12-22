import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
# check all permanent edges
print("=== Permanent edges ===")
for si, s in enumerate(nav["states"]):
    perm = [e for e in s["edges"] if e.get("permanent")]
    if perm:
        print("state %d (%s): %d permanent edges" % (si, s["name"], len(perm)))
        for e in perm:
            pa = nav["tiles"][e["a"]]["path"].split("/")[-1][:25]
            pb = nav["tiles"][e["b"]]["path"].split("/")[-1][:25]
            print("  tile %d <-> tile %d (%s | %s)" % (
                e["a"] + 1, e["b"] + 1, pa, pb))

# Check if any edge connects Automover group to non-Automover in any state
print("\n=== Edges Automover<->non-Automover (state 0) ===")
s0 = nav["states"][0]
for e in s0["edges"]:
    pa = nav["tiles"][e["a"]]["path"]
    pb = nav["tiles"][e["b"]]["path"]
    a_auto = "Automover" in pa
    b_auto = "Automover" in pb
    if a_auto != b_auto:
        print("  tile %d <-> tile %d via=%s perm=%s" % (
            e["a"] + 1, e["b"] + 1, e.get("via"), e.get("permanent")))
