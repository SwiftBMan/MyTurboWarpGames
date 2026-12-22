import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

for fid in [1645, 1653]:
    tf = tfs.get(fid)
    if tf:
        go = gos.get(tf["go"], {})
        print("fid %d -> go %s name=%s" % (fid, tf["go"], go.get("name")))
        print("  path:", E.go_path(gos, tfs, fid))
        W = E.world(tfs, fid)
        print("  world pos:", [round(float(x), 4) for x in W[:3, 3]])
    else:
        go = gos.get(fid)
        if go:
            print("fid %d is GO name=%s" % (fid, go.get("name")))
    print()
