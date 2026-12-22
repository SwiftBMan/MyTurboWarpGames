import json
nav = json.load(open("build/prelude/chapters/Intro_Export/nav.json"))
s1 = nav["states"][1]
print("All tiles at y~0 in state 1:")
for i, t in enumerate(s1["tiles"]):
    c = t["center"]
    if abs(c[1]) < 0.1:
        path = nav["tiles"][i]["path"]
        short = path.split("/")[-1] if "/" in path else path
        print("  tile %2d (%5.1f, %4.1f, %5.1f) %s" % (
            i + 1, c[0], c[1], c[2], short[:35]))
