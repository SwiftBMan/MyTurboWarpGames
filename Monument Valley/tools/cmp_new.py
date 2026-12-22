"""生成「复刻 vs 原版」同角度对比图（左=复刻，右=ref1）。"""
from PIL import Image
from mvpaths import BUILD, REF, SHOTS

stage = Image.open(SHOTS / "v2_stage.png").convert("RGB").resize((480, 360), Image.LANCZOS)
ref = Image.open(REF / "ref1.png").convert("RGB")
ref = ref.resize((int(ref.width * 360 / ref.height), 360), Image.LANCZOS)
out = Image.new("RGB", (480 + ref.width + 8, 360), (0, 0, 0))
out.paste(stage, (0, 0))
out.paste(ref, (488, 0))
out.save(BUILD / "compare.png")
print(out.size, "->", BUILD / "compare.png")
