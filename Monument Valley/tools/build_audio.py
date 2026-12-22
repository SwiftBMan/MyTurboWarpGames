# -*- coding: utf-8 -*-
"""构建章节音效：从原版资源转码到 build/prelude/chapters/<chapter>/sounds/。

对 Intro Export 打包的音效：
    harp0/harp2/harp4/harp7    — 竖琴 4 半音 chord（旋转档位）
    step1/step2               — 平地脚步随机
    ladder1..ladder6          — 爬梯脚步随机
    amb                       — Garden 环境音（循环）
    sting1/sting2             — Intro sting 音效

输出 sounds.json（name → md5ext），供 build_chapter.py 读。
"""
import os, sys, json, hashlib, shutil, wave, struct

sys.path.insert(0, os.path.join(os.path.dirname(__file__), ".."))
from mvpaths import BUILD, UNITY_ASSETS

PRELUDE = str(BUILD)  # BUILD 已经是 build/prelude/
RES = str(UNITY_ASSETS / "Resources")


def _scan_wav(path):
    """返回 (sample_rate, channels, bit_depth)，或 None 表示非标准 WAV。"""
    try:
        with wave.open(path, "rb") as w:
            return w.getframerate(), w.getnchannels(), w.getsampwidth() * 8
    except wave.Error:
        return None


def _ensure_pcm16(src, dst):
    """转成 44100Hz mono 16-bit PCM WAV。已经是就复制。"""
    info = _scan_wav(src)
    if info and info[0] == 44100 and info[1] == 1 and info[2] == 16:
        shutil.copy2(src, dst)
        return True
    # 用 ffmpeg 转（如果有），否则用 wave + struct 手动转
    import subprocess
    try:
        subprocess.run(
            ["ffmpeg", "-y", "-i", src, "-ar", "44100", "-ac", "1",
             "-sample_fmt", "s16", dst],
            check=True, capture_output=True, timeout=30)
        return True
    except (FileNotFoundError, subprocess.CalledProcessError):
        # 手动：读任意 WAV，重采样到 44100 mono 16-bit
        return _manual_pcm16(src, dst)


def _manual_pcm16(src, dst):
    with wave.open(src, "rb") as r:
        fr, ch, sw, nframes, comptype, _ = r.getparams()
        if comptype != "NONE":
            raise RuntimeError(f"{src}: 非 PCM 压缩 ({comptype})，需要 ffmpeg")
        raw = r.readframes(nframes)

    # 解包
    fmt = {1: "b", 2: "h", 4: "i", 8: "q"}[sw]
    total = nframes * ch
    samples = list(struct.unpack("<" + fmt * total, raw))

    # 多声道 → mono
    if ch > 1:
        mono = [sum(samples[i:i+ch]) / ch for i in range(0, total, ch)]
    else:
        mono = samples

    # 归一化（8-bit 无符号要减 128）
    if sw == 1:
        mono = [s - 128 for s in mono]

    # 线性重采样到 44100
    if fr != 44100:
        ratio = 44100 / fr
        new_n = int(round(len(mono) * ratio))
        resampled = []
        for i in range(new_n):
            src_f = i / ratio
            i0 = int(src_f)
            t = src_f - i0
            i1 = min(i0 + 1, len(mono) - 1)
            resampled.append(mono[i0] + (mono[i1] - mono[i0]) * t)
        mono = resampled

    # 裁剪到 [-32768, 32767]
    lo, hi = min(mono), max(mono)
    peak = max(abs(lo), abs(hi))
    if peak > 32767:
        mono = [s * 32767 / peak for s in mono]

    data = struct.pack("<" + "h" * len(mono),
                       *[max(-32768, min(32767, int(s))) for s in mono])

    with wave.open(dst, "wb") as w:
        w.setnchannels(1); w.setsampwidth(2); w.setframerate(44100)
        w.writeframes(data)
    return True


def build_chapter_audio(chapter_name):
    # 章节目录名：space 和 _ 都可能
    ch_root = os.path.join(PRELUDE, "chapters")
    ch_dir = None
    for cand in os.listdir(ch_root):
        if cand in (chapter_name, chapter_name.replace(" ", "_"),
                    chapter_name.replace("_", " ")):
            ch_dir = os.path.join(ch_root, cand); break
    if ch_dir is None:
        print(f"build_audio: no chapter dir for {chapter_name!r} in {ch_root}")
        return
    out_dir = os.path.join(ch_dir, "sounds")
    os.makedirs(out_dir, exist_ok=True)

    # Intro Export 音效清单：(scratch名, 源路径或候选列表)
    HARPDIR = os.path.join(RES, "world", "instruments", "harp")
    SOCKDIR = os.path.join(RES, "ida", "socksteps")
    LADDIR = os.path.join(RES, "ida", "ida_laddersounds")
    AMBDIR = os.path.join(RES, "amb")
    INTRO_STING = os.path.join(AMBDIR, "zstings", "introgarden")

    items = {
        # Rotator/GO620：MoverAudio audioEvent=World/Instruments/Harp、
        # chordName=Intro4Hit，Audio.prefab semitones=[7,11,14,16]。
        "harp7":  os.path.join(HARPDIR, "07-Harp.wav"),
        "harp11": os.path.join(HARPDIR, "11-Harp.wav"),
        "harp14": os.path.join(HARPDIR, "14-Harp.wav"),
        "harp16": os.path.join(HARPDIR, "16-Harp.wav"),
        # Exit 序列 ParticlePlayer：Ida/Idol/Loop。
        "idol": os.path.join(RES, "ida", "idol_loop.wav"),
        # Audio.prefab 的事件到 GUID 直接对应：
        # World/PressureSwitch -> mv_pressureswitch_new.wav
        # World/PressureSwitch_Release -> mv_footswitch_off_new.wav
        "pressed": os.path.join(RES, "world", "pressureswitches",
                                "mv_pressureswitch_new.wav"),
        "released": os.path.join(RES, "world", "pressureswitches",
                                 "mv_footswitch_off_new.wav"),
        # GardenAmbience.prefab GUID 直接对应，不是按文件名猜测。
        "sting1": os.path.join(INTRO_STING, "mv_intro_sting1.wav"),
        "sting2": os.path.join(INTRO_STING, "mv_intro_sting2.wav"),
    }
    # Audio.prefab Ida_footsteps_main：6 个等权变体。
    for i in range(1, 7):
        items["step%d" % i] = os.path.join(SOCKDIR, "mv_sock_foot%02d.wav" % i)
    # Audio.prefab Ida_footsteps_ladder：19 个等权变体。
    for i in range(1, 20):
        items["ladder%d" % i] = os.path.join(LADDIR, "mv_ida_ladder%02d.wav" % i)

    if chapter_name == "Intro Export":
        # GardenAmbience.prefab World/Amb/Garden -> mv_amb_garden.ogg，loop=1。
        items["amb"] = os.path.join(AMBDIR, "garden", "mv_amb_garden.ogg")

    # 玩家可拖 Rotator 只有 Harp，stopEvent 为空：不添加 Dragging/RotateStop。
    # 所有文件保留原始电平，不再用 RMS 拟合增益。
    manifest = {}
    for name, src in items.items():
        dst = os.path.join(out_dir, name + ".wav")
        if not os.path.exists(src):
            print(f"  SKIP {name}: {src} 不存在")
            continue
        try:
            _ensure_pcm16(src, dst)
        except Exception as e:
            print(f"  FAIL {name}: {e}")
            continue
        # 算 md5
        md5 = hashlib.md5(open(dst, "rb").read()).hexdigest()
        ext = os.path.splitext(dst)[1]
        manifest[name] = {"md5ext": md5 + ext, "size": os.path.getsize(dst)}
        print(f"  {name:12s} → {md5[:8]}{ext}  ({manifest[name]['size']} bytes)")

    json.dump(manifest, open(os.path.join(ch_dir, "sounds.json"), "w"),
              indent=2, ensure_ascii=False)
    print(f"\nmanifest: {len(manifest)} sounds → sounds.json")
    return manifest


if __name__ == "__main__":
    ch = sys.argv[1] if len(sys.argv) > 1 else "Intro Export"
    build_chapter_audio(ch)
