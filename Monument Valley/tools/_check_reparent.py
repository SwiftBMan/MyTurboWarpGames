import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

for cid in [1997, 1480, 1151, 1916, 1979, 1894]:
    tf = tfs.get(cid)
    if tf:
        go = gos.get(tf["go"], {})
        print("child", cid, "->", go.get("name"), "|", E.go_path(gos, tfs, cid))
    else:
        print("child", cid, "not found in tfs")
