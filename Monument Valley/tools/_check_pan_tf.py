import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

for fid in [1542]:
    tf = tfs.get(fid)
    if tf:
        go = gos.get(tf["go"], {})
        path = E.go_path(gos, tfs, fid)
        W = E.world(tfs, fid)
        print("transform %d -> go %s name=%s" % (fid, tf["go"], go.get("name")))
        print("  path:", path)
        print("  world pos:", [round(float(x), 4) for x in W[:3, 3]])
        print("  full matrix:")
        for row in W:
            print("   ", [round(float(x), 4) for x in row])
