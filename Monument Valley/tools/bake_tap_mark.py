import os, sys, json, argparse
import numpy as np
from PIL import Image

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
from mvpaths import UNITY_ASSETS, BUILD
import mvgeo

RIPPLE_PNG = UNITY_ASSETS / "Texture2D" / "Ripple128.png"
NFRAMES = 8
COLS = 4
FRAME_PX = 128
GAP = 2
TAP_SIZE = 0.55


def bake_atlas(out_dir):
    rimg = Image.open(str(RIPPLE_PNG)).convert("RGBA")
    rimg = rimg.resize((FRAME_PX, FRAME_PX), Image.LANCZOS)
    rows = (NFRAMES + COLS - 1) // COLS
    AW = COLS * (FRAME_PX + GAP) + GAP
    AH = rows * (FRAME_PX + GAP) + GAP
    atlas = Image.new("RGBA", (AW, AH), (0, 0, 0, 0))
    frames_info = []
    for k in range(NFRAMES):
        t = k / max(NFRAMES - 1, 1)
        scale = 0.2 + t * 1.8
        alpha = int((1.0 - t) * 255)
        sz = int(FRAME_PX * scale)
        fr = rimg.resize((sz, sz), Image.LANCZOS)
        a = fr.split()[3]
        a = a.point(lambda v: int(v * alpha / 255))
        fr.putalpha(a)
        frame = Image.new("RGBA", (FRAME_PX, FRAME_PX), (0, 0, 0, 0))
        x0 = (FRAME_PX - sz) // 2
        y0 = (FRAME_PX - sz) // 2
        frame.alpha_composite(fr, (x0, y0))
        cx = GAP + (k % COLS) * (FRAME_PX + GAP)
        cy = GAP + (k // COLS) * (FRAME_PX + GAP)
        atlas.alpha_composite(frame, (cx, cy))
        frames_info.append({"scale": scale, "alpha": alpha, "t": round(t, 3)})
    atlas.save(str(out_dir / "tap_mark.png"), optimize=True)
    stepU = (FRAME_PX + GAP) / AW
    stepV = (FRAME_PX + GAP) / AH
    meta = {
        "atlas": [AW, AH], "frame": [FRAME_PX, FRAME_PX],
        "cols": COLS, "gap": GAP,
        "stepU": stepU, "stepV": stepV,
        "frames": NFRAMES, "duration": 0.6,
        "fps": NFRAMES / 0.6,
        "frames_info": frames_info,
    }
    json.dump(meta, open(str(out_dir / "tap_mark.json"), "w"), indent=2)
    print(f"  tap_mark.png: {AW}x{AH}, {NFRAMES} frames")


def bake_obj(out_dir):
    V = np.asarray(mvgeo.VIEW, float)
    u, w = V[0], V[1]
    h = TAP_SIZE / 2.0
    corners = [(-1, -1), (1, -1), (1, 1), (-1, 1)]
    lines = [f"# tap_mark {TAP_SIZE:.3f}", "o tap_mark"]
    for su, sw in corners:
        p = u * su * h + w * sw * h
        lines.append(f"v {p[0]:.6f} {p[1]:.6f} {p[2]:.6f} 1 1 1")
    #  OBJ 基础 UV 必须只是第 0 格；运行时 OffsetUV 再按列/行移动。
    #  原先写成 0..1 会采样整张图集，点击瞬间出现黄色方块。
    aw = COLS * (FRAME_PX + GAP) + GAP
    ah = ((NFRAMES + COLS - 1) // COLS) * (FRAME_PX + GAP) + GAP
    u0, u1 = GAP / aw, (GAP + FRAME_PX) / aw
    vt, vb = 1.0 - GAP / ah, 1.0 - (GAP + FRAME_PX) / ah
    for a, b in [(u0, vb), (u1, vb), (u1, vt), (u0, vt)]:
        lines.append(f"vt {a:.9f} {b:.9f}")
    for f in ((1, 2, 3), (1, 3, 4)):
        lines.append(f"f {f[0]}/{f[0]} {f[1]}/{f[1]} {f[2]}/{f[2]}")
    lines.append("")
    (out_dir / "tap_mark.obj").write_text("\n".join(lines), encoding="utf-8")
    mtl = f"""# tap_mark
newmtl tap_mark
Ka 0 0 0
Kd 1 1 1
Ks 0 0 0
Ns 100
illum 1
"""
    (out_dir / "tap_mark.mtl").write_text(mtl, encoding="utf-8")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("chapter", nargs="?", default="Intro Export")
    args = ap.parse_args()
    chapter = args.chapter.replace(" ", "_")
    out_dir = BUILD / "chapters" / chapter
    os.makedirs(str(out_dir), exist_ok=True)
    bake_atlas(out_dir)
    bake_obj(out_dir)
    print("done.")


if __name__ == "__main__":
    main()
