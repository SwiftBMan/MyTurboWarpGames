# -*- coding: utf-8 -*-
"""从 IL2CPP 二进制里读导航连接判据（反汇编，不猜）。

目标：
  * NavManager.DefaultConnectionTolerance 的立即数值（.cctor 里写 static_fields[0]）
  * NavManager.TestConnection / NavBoundaryComponent.ConnectTo 的比较与写入

用法（工程根 = Monument Valley/）：
  .venv\\Scripts\\python.exe tools\\probe_nav_il2cpp.py .cctor TestConnection
  .venv\\Scripts\\python.exe tools\\probe_nav_il2cpp.py --list NavManager
参数是 script.json 里的方法名（可省略类型前缀），或 --list 关键字。
"""
import bisect
import json
import re
import struct
import sys

import capstone
import mvpaths

BIN = mvpaths.ROOT / "iOS" / "il2cpp_bin"
DUMP = mvpaths.ROOT / "iOS" / "il2cpp_dump"


# ------------------------------------------------------------------ Mach-O
def load_text(path):
    """读 Mach-O（含 fat），返回 (文件字节, 虚拟基址, (text_off, text_addr))。"""
    data = path.read_bytes()
    magic = struct.unpack_from(">I", data, 0)[0]
    if magic in (0xCAFEBABE, 0xCAFEBABF):
        n = struct.unpack_from(">I", data, 4)[0]
        for i in range(n):
            cpu, sub, off, size, align = struct.unpack_from(">IIIII", data, 8 + 20 * i)
            if cpu == 0x0100000C:          # arm64
                return data[off:off + size]
        raise SystemExit("no arm64 slice")
    return data


def segments(b):
    """Mach-O 全部 LC_SEGMENT_64：[(name, vmaddr, vmsize, fileoff, filesize)]。"""
    magic = struct.unpack_from("<I", b, 0)[0]
    if magic not in (0xFEEDFACF, 0xFEEDFACE):
        raise SystemExit("not a thin arm64 mach-o: %08x" % magic)
    ncmds = struct.unpack_from("<I", b, 16)[0]
    off, out = 32, []
    for _ in range(ncmds):
        cmd, size = struct.unpack_from("<II", b, off)
        if cmd == 0x19:                    # LC_SEGMENT_64
            name = b[off + 8:off + 24].rstrip(b"\0").decode("ascii", "replace")
            vmaddr, vmsize = struct.unpack_from("<QQ", b, off + 24)
            fileoff, filesize = struct.unpack_from("<QQ", b, off + 40)
            out.append((name, vmaddr, vmsize, fileoff, filesize))
        off += size
    return out


class Image:
    def __init__(self, path):
        self.b = load_text(path)
        self.segs = segments(self.b)
        text = next(s for s in self.segs if s[0] == "__TEXT")
        self.vmaddr, self.fileoff = text[1], text[3]
        self.base = self.vmaddr               # 通常 0x100000000
        self.md = capstone.Cs(capstone.CS_ARCH_ARM64, capstone.CS_MODE_ARM)
        self.md.detail = True
        self.md.skipdata = True

    def off(self, rva):
        return self.base + rva - self.vmaddr + self.fileoff

    def dis(self, rva, size=0x400):
        start = self.off(rva)
        chunk = self.b[start:start + size]
        return list(self.md.disasm(chunk, self.vmaddr + rva))

    def read(self, va, n):
        for _, vm, vs, fo, fs in self.segs:
            if vm <= va < vm + max(fs, vs):
                k = fo + (va - vm)
                return self.b[k:k + n]
        return b""

    def f32(self, va):
        d = self.read(va, 4)
        return struct.unpack("<f", d)[0] if len(d) == 4 else None

    def f64(self, va):
        d = self.read(va, 8)
        return struct.unpack("<d", d)[0] if len(d) == 8 else None


# ------------------------------------------------------------------ 方法表
def methods():
    d = json.loads((DUMP / "script.json").read_text(encoding="utf-8"))
    out, addrs = {}, []
    for m in d["ScriptMethod"]:
        out.setdefault(m["Name"], m["Address"])
        addrs.append(m["Address"])
    addrs.sort()
    return out, addrs


def pick(name, table):
    if name in table:
        return name, table[name]
    hit = [(k, v) for k, v in table.items() if k.endswith("$$" + name)]
    if len(hit) == 1:
        return hit[0]
    if not hit:
        hit = [(k, v) for k, v in table.items() if name.lower() in k.lower()]
    return hit[0] if len(hit) == 1 else (None, None)


def f32(v):
    return struct.unpack("<f", struct.pack("<I", v & 0xFFFFFFFF))[0]


def annotate(ins, img=None, addrs=None, names=None):
    """标注立即数：mov/movk 拼出的浮点模式，以及 adrp+ldr 读到的常量、bl 目标方法。"""
    reg = {}
    for i in ins:
        ops = i.op_str.split(",")[0].strip()
        note = ""
        parts = [p.strip() for p in i.op_str.split(",")]
        if i.mnemonic in ("bl", "b") and i.op_str.startswith("#0x") and addrs:
            tgt = int(i.op_str[1:], 16) - (img.base if img else 0)
            note = "%s%s" % ("call " if i.mnemonic == "bl" else "-> ",
                             owner(tgt, addrs, names))
        if i.mnemonic == "mov" and ops.startswith("w") and " #0x" in i.op_str:
            try:
                reg[ops] = int(i.op_str.split("#")[1], 16)
            except ValueError:
                reg.pop(ops, None)
        elif i.mnemonic == "movk" and ops.startswith("w"):
            try:
                shift = int(i.op_str.rsplit("#", 1)[1]) if "lsl" in i.op_str else 0
                v = int(i.op_str.split("#")[1].split(",")[0], 16)
                reg[ops] = (reg.get(ops, 0) & ~(0xFFFF << shift)) | (v << shift)
            except ValueError:
                pass
        elif i.mnemonic == "fmov" and ops.startswith("s") and "#" in i.op_str:
            try:
                note = "= %g" % f32(int(i.op_str.split("#")[1], 16))
            except ValueError:
                pass
        elif i.mnemonic == "adrp" and len(parts) == 2 and "#" in parts[1]:
            reg[ops] = ("page", int(parts[1].split("#")[1], 16))
        elif i.mnemonic == "add" and len(parts) == 3 and "#" in parts[2]:
            src = reg.get(parts[1])
            if isinstance(src, tuple) and src[0] == "page":
                reg[ops] = ("va", src[1] + int(parts[2].split("#")[1], 16))
        elif i.mnemonic in ("ldr", "ldrb", "ldrsw", "ldur") and "," in i.op_str:
            tail = i.op_str.split(",", 1)[1]
            m = re.search(r"\[(x\d+)(?:, #(0x[0-9a-f]+|\d+))?\]", tail)
            src = reg.get(m.group(1)) if m else None
            if m and isinstance(src, tuple) and src[0] in ("page", "va"):
                va = src[1] + (int(m.group(2), 0) if m.group(2) else 0)
                if parts[0].startswith("s") and img:
                    v = img.f32(va)
                    if v is not None:
                        note = "= %g  @0x%x" % (v, va)
                elif parts[0].startswith("w") and img:
                    d = img.read(va, 4)
                    if len(d) == 4:
                        note = "= %d  @0x%x" % (struct.unpack("<i", d)[0], va)
                if parts[0].startswith("x"):
                    reg[parts[0]] = ("va", va)
        if ops in reg and not note:
            w = reg[ops]
            if isinstance(w, int):
                note = "= %g (0x%08x)" % (f32(w), w)
            elif w[0] == "va":
                note = "@0x%x" % w[1]
        yield i, note


def owner(va, addrs, names):
    """地址属于哪个方法（script.json 的 RVA 上界）。"""
    k = bisect.bisect_right(addrs, va) - 1
    return names.get(addrs[k], "?") if k >= 0 else "?"


def dump(img, rva, end, addrs, names):
    print("\n=== %s  rva=0x%x  (%d bytes)" %
          (owner(rva, addrs, names), rva, end - rva))
    for i, note in annotate(img.dis(rva, end - rva), img, addrs, names):
        print("  %06x  %-8s %-40s %s" % (i.address, i.mnemonic, i.op_str, note))


def main(argv):
    binp = BIN / "monumentvalley"
    img = Image(binp)
    table, addrs = methods()
    names = {v: k for k, v in table.items()}
    if not argv or argv[0] == "--list":
        kw = argv[1] if len(argv) > 1 else "Nav"
        for k, v in sorted(table.items(), key=lambda kv: kv[1]):
            if kw.lower() in k.lower():
                print("%9d %s" % (v, k))
        return
    if argv[0] == "--find":
        #  在全 __TEXT 里按正则找指令，报告所属方法
        text = next(s for s in img.segs if s[0] == "__TEXT")
        vm, fo, size = text[1], text[3], text[4]
        pat = re.compile(argv[1])
        body = img.b[fo:fo + size]
        for i in img.md.disasm(body, vm):
            line = "%s %s" % (i.mnemonic, i.op_str)
            if pat.search(line):
                print("  %06x  %-46s %s" % (i.address - img.base,
                                            line, owner(i.address - img.base,
                                                        addrs, names)))
        return
    if argv[0] == "--at":
        rva = int(argv[1], 0)
        nxt = next((a for a in addrs if a > rva), rva + 0x100)
        dump(img, rva, nxt, addrs, names)
        return
    for q in argv:
        name, rva = pick(q, table)
        if rva is None:
            print("!! %s: not found" % q)
            continue
        nxt = next((a for a in addrs if a > rva), rva + 0x100)
        dump(img, rva, nxt, addrs, names)


if __name__ == "__main__":
    main(sys.argv[1:])
