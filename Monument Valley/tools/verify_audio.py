"""第一章音频自检：把 sb3 里打进去的声音和原版资源逐项对账。

原版 Rotator 的 MoverAudio 是 motionType=3(RotateInteractive) + overrideEvents=1：
反编译里只会 PostEvent "<audioEvent>_<半音>"（Harp + Prelude 和弦），
PlayStopSound 只有 AutoRotator 调，World/Movers/Global/Rotating/Auto 那套 preset
也只在 overrideEvents==0 时套用 —— 所以本关不该有落停音、也不该有持续旋转轰鸣。

用法: python verify_audio.py
"""
import os, sys, json, zipfile, hashlib
import numpy as np

from mvpaths import BUILD, UNITY_ASSETS

SB3 = os.path.join(str(BUILD), "prelude.sb3")
RES = os.path.join(str(UNITY_ASSETS), "Resources")
FAIL = []


def check(ok, msg, detail=""):
    print(("  PASS  " if ok else "  FAIL  ") + msg + (("  " + detail) if detail else ""))
    if not ok:
        FAIL.append(msg)


print("== 1. sb3 内嵌声音 vs 原版资源")
with zipfile.ZipFile(SB3) as z:
    proj = json.loads(z.read("project.json"))
    names = {}
    for t in proj["targets"]:
        for s in t["sounds"]:
            names[s["name"]] = (t["name"], s["md5ext"], s.get("volume", 100))
    raw_of = {k: z.read(v[1]) for k, v in names.items()}

for semi in (0, 2, 4, 7):
    rel = os.path.join(RES, "world", "instruments", "harp", "%02d-Harp.wav" % semi)
    ok = ("harp%d" % semi) in raw_of and hashlib.md5(open(rel, "rb").read()).hexdigest() == \
        names["harp%d" % semi][1].split(".")[0]
    check(ok, "harp%d == %02d-Harp.wav" % (semi, semi))

print("\n== 2. 不该存在的旋转音（原版 motionType=3 只发音符）")
stray = [n for n in names if n.startswith("mstop") or n == "rot_loop"]
check(not stray, "没有落停音 / 持续轰鸣被打包", str(stray))
played = set()
for t in proj["targets"]:
    for b in t["blocks"].values():
        if isinstance(b, dict) and b.get("opcode") in ("sound_play", "sound_playuntildone"):
            for inp in b["inputs"].values():
                if isinstance(inp, list) and len(inp) > 1 and isinstance(inp[1], list) \
                        and inp[1][0] == 13:
                    played.add(inp[1][1])
check(not (played & set(stray)), "积木里也没有播放它们", str(played & set(stray)))
check(not any(t["name"] == "RotLoop" for t in proj["targets"]), "RotLoop target 已移除")
check("stopSound" not in proj["targets"][0]["variables"], "stopSound 变量已移除")

print("\n== 3. 竖琴音符选择（与积木里同一公式）")
#  档位号 = round(angle/90)，音高 = chord[档位号 mod 4]；越过档位就响一声。
chord = proj["targets"][0]["lists"].get("chord")
vals = [c if isinstance(c, (int, float)) else c[1] for c in chord[1]] if chord else []
check(vals == [0, 2, 4, 7], "chord = 0/2/4/7", str(vals))


def note_for(angle, step=90.0, tones=(0, 2, 4, 7)):
    idx = int(np.floor(abs(angle) / step + 0.5)) % len(tones)
    return "harp%d" % tones[idx]


for angle, want in ((0, "harp0"), (90, "harp2"), (180, "harp4"), (270, "harp7"),
                    (360, "harp0"), (450, "harp2"), (-90, "harp2")):
    got = note_for(angle)
    check(got == want, "angle %+d -> %s" % (angle, want), "got=%s" % got)
    check(got in raw_of, "  %s 已打包" % got)

print("\n== 4. 音量/声道配置")
vol_of = {t["name"]: t.get("volume", 100) for t in proj["targets"]}
check(abs(vol_of["Ambience"] - 42.16965) < 1e-4, "环境音音量 42.16965（PreludeAmbience.prefab）",
      str(vol_of["Ambience"]))
check(vol_of["Music"] == 100, "音乐音量 100")

print("\n%s (%d 项失败)" % ("ALL PASS" if not FAIL else "FAILED", len(FAIL)))
sys.exit(1 if FAIL else 0)
