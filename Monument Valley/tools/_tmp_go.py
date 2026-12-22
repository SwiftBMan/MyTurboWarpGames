"""grep Keep .unity 里所有 GameObject 名含 Brush/Tile/Ladder/Stairs 的。"""
from pathlib import Path

def parse_unity(path):
    txt = Path(path).read_text(errors="replace")
    # 按 --- !u! &--- 切 block
    blocks = {}
    cur_type = None
    cur_fid = None
    cur_name = None
    cur_body = []
    
    for line in txt.splitlines():
        if line.startswith("--- !u! "):
            if cur_fid and cur_body:
                blocks[cur_fid] = {"type": cur_type, "name": cur_name, "body": "\n".join(cur_body)}
            cur_type, fid = line[8:].split()
            cur_fid = fid[1:]  # 去掉 &
            cur_name = None
            cur_body = []
        elif cur_fid and line.startswith("  m_Name: "):
            cur_name = line.split(": ", 1)[1]
        elif cur_fid:
            cur_body.append(line)
    if cur_fid and cur_body:
        blocks[cur_fid] = {"type": cur_type, "name": cur_name, "body": "\n".join(cur_body)}
    return blocks

for ch in ("Intro Export", "Keep Export"):
    path = Path(f"iOS/AssetRipper_UnityProject_IL2CPP/ExportedProject/Assets/Scenes/Final/{ch}/{ch}.unity")
    blocks = parse_unity(path)
    
    # 找所有 MonoBehaviour + GameObject
    mons = {fid: b for fid, b in blocks.items() if b["type"] == "114"}
    gos = {fid: b for fid, b in blocks.items() if b["type"] == "1"}
    
    print(f"\n=== {ch}: {len(mons)} MonoBehaviours, {len(gos)} GameObjects ===")
    
    # 找 brush 相关组件
    brush_names = set()
    brush_gos = {}
    for fid, mon in mons.items():
        body = mon["body"]
        # 脚本名在 m_Script 里有 guid
        for kw in ("NavBrush", "TileBrush", "StairsBrush", "LadderBrush", "HoleBrush", "NavBoundary", "NavChunk"):
            if kw in body:
                # 看挂在哪个 go 上
                go_fid = None
                for line in body.splitlines():
                    if line.strip().startswith("m_GameObject:"):
                        go_fid = line.split(":",1)[1].strip().split("&")[-1]
                name = mon["name"] or gos.get(go_fid, {}).get("name", f"fid{go_fid}")
                brush_names.add(kw)
                brush_gos.setdefault(kw, []).append((name, go_fid))
    
    for kw, items in brush_gos.items():
        print(f"  {kw}: {len(items)}")
        for n, g in items[:5]:
            print(f"    {n[:60]}  go={g}")
    
    # 看所有 GameObject 名字含 Brush 的
    print(f"\n  All GameObjects with 'Brush' in name:")
    for fid, go in gos.items():
        n = go["name"] or ""
        if "Brush" in n or "brush" in n.lower():
            print(f"    fid={fid}  name={n}")
