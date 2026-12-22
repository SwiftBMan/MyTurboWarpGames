# -*- coding: utf-8 -*-
"""将 Cut the Rope iOS 的 .caf 音频转换为 Scratch/TurboWarp 可用的 WAV (16-bit PCM)。

原始 .caf 为 IMA4 (22050Hz 单声道)，其 pakt 块里 numPackets 写为 0，
ffmpeg 的 caf 解复用器会直接拒绝，这里先修补 pakt.numPackets 再交给 ffmpeg 解码。
"""
import glob
import json
import os
import struct
import subprocess
import tempfile

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "iOS", "extracted")
DST_SFX = os.path.join(ROOT, "assets", "audio", "sfx")
DST_MUSIC = os.path.join(ROOT, "assets", "audio", "music")

MUSIC = {"game_music.caf", "menu_music.caf"}


def parse_chunks(b):
    chunks = {}
    off = 8
    while off + 12 <= len(b):
        tag = bytes(b[off:off + 4])
        size = struct.unpack(">q", b[off + 4:off + 12])[0]
        if size < 0 or off + 12 + size > len(b):
            break
        chunks[tag] = (off, size)
        off += 12 + size
    return chunks


def patch_caf(path):
    b = bytearray(open(path, "rb").read())
    if b[:4] != b"caff":
        raise ValueError("不是 CAF 文件")
    chunks = parse_chunks(b)
    desc_off, _ = chunks[b"desc"]
    sr, fid, flags, bpp, fpp, ch, bits = struct.unpack(">d4sIIIII", b[desc_off + 12:desc_off + 44])
    data_off, data_size = chunks[b"data"]
    info = {"format": fid.decode("latin1").strip("\0"), "sample_rate": sr, "channels": ch,
            "bytes_per_packet": bpp, "frames_per_packet": fpp}
    if fid == b"ima4" and b"pakt" in chunks:
        pakt_off, _ = chunks[b"pakt"]
        num_packets = struct.unpack(">q", b[pakt_off + 12:pakt_off + 20])[0]
        real_packets = (data_size + bpp - 1) // bpp
        if num_packets == 0:
            b[pakt_off + 12:pakt_off + 20] = struct.pack(">q", real_packets)
            info["patched_num_packets"] = real_packets
    return bytes(b), info


def main():
    os.makedirs(DST_SFX, exist_ok=True)
    os.makedirs(DST_MUSIC, exist_ok=True)
    items = []
    errors = []
    tmpdir = tempfile.mkdtemp(prefix="ctr_caf_")
    for p in sorted(glob.glob(os.path.join(SRC, "*.caf"))):
        name = os.path.basename(p)
        stem = os.path.splitext(name)[0]
        is_music = name in MUSIC
        dst_dir = DST_MUSIC if is_music else DST_SFX
        out = os.path.join(dst_dir, stem + ".wav")
        try:
            patched, info = patch_caf(p)
            tmp = os.path.join(tmpdir, stem + ".caf")
            open(tmp, "wb").write(patched)
            r = subprocess.run(
                ["ffmpeg", "-y", "-v", "error", "-i", tmp,
                 "-ac", "1", "-c:a", "pcm_s16le", out],
                capture_output=True, text=True)
            if r.returncode != 0:
                raise RuntimeError(r.stderr.strip()[:300])
            pr = subprocess.run(
                ["ffprobe", "-v", "error", "-show_entries",
                 "stream=sample_rate,channels,duration", "-of", "json", out],
                capture_output=True, text=True)
            s = json.loads(pr.stdout)["streams"][0]
            info.update({
                "source": name,
                "output": os.path.relpath(out, ROOT).replace("\\", "/"),
                "wav_sample_rate": int(s.get("sample_rate", 0)),
                "wav_duration": round(float(s.get("duration", 0)), 4),
                "wav_bytes": os.path.getsize(out),
                "kind": "music" if is_music else "sfx",
            })
            items.append(info)
        except Exception as e:
            errors.append({"source": name, "error": str(e)})
    try:
        for f in os.listdir(tmpdir):
            os.remove(os.path.join(tmpdir, f))
        os.rmdir(tmpdir)
    except OSError:
        pass
    meta = {"count": len(items), "errors": errors, "items": items}
    with open(os.path.join(ROOT, "assets", "audio", "_manifest.json"), "w", encoding="utf-8") as f:
        json.dump(meta, f, ensure_ascii=False, indent=1)
    print("caf -> wav:", len(items), "errors:", len(errors))
    for e in errors:
        print("  ", e)


if __name__ == "__main__":
    main()
