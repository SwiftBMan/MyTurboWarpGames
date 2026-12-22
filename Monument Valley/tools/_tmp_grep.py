"""直接 grep Keep .unity 看 NavBrushComponent 在哪里挂的。"""
import re
from pathlib import Path

def grep_component(path_str, comp_name):
    txt = Path(path_str).read_text(errors="replace")
    lines = txt.splitlines()
    
    # 找所有 m_Script: 行含目标组件 guid
    hits = []
    i = 0
    while i < len(lines):
        line = lines[i]
        if comp_name in line or (comp_name.replace("Component","") in line and "m_Name" in line):
            hits.append((i+1, line.strip()[:100]))
        i += 1
    
    # 同时找含 NavBrush 的 MonoBehaviour block
    mons = []
    i = 0
    while i < len(lines):
        if "--- !u! 114" in lines[i] and i+1 < len(lines):
            fid_line = lines[i+1] if i+1 < len(lines) else ""
            body = []
            j = i + 2
            while j < len(lines) and not lines[j].startswith("--- !u!"):
                body.append(lines[j])
                j += 1
            body_text = "\n".join(body)
            if comp_name in body_text or "NavBrush" in body_text or "TileBrush" in body_text or "StairsBrush" in body_text or "LadderBrush" in body_text:
                # 取 name 和 path
                name = "?"
                for bl in body:
                    if "m_Name:" in bl:
                        name = bl.split(":",1)[1].strip()
                mons.append((i+1, name, body_text[:200]))
            i = j
        else:
            i += 1
    
    return hits, mons

import sys
ch = "Keep Export"
path = f"iOS/AssetRipper_UnityProject_IL2CPP/ExportedProject/Assets/Scenes/Final/{ch}/{ch}.unity"

print(f"=== {ch} ===")
hits, mons = grep_component(path, "NavBrushComponent")
print(f"\n含 NavBrush 的 MonoBehaviour blocks: {len(mons)}")
for ln, name, body in mons[:10]:
    print(f"  L{ln}: {name[:50]}")

print(f"\n所有 NavBrush 相关行: {len(hits)}")
for ln, l in hits[:15]:
    print(f"  L{ln}: {l}")
