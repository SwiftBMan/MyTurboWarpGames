# -*- coding: utf-8 -*-
"""解析 CutTheRope (32-bit ARM Mach-O) 的元数据：
    - 段/节、符号表
    - Objective-C 类、父类、实例变量、方法（selector/type/imp）
    - __cstring 字符串、__objc_methname 选择器、__cfstring 常量
输出到 CutTheRope/reverse/ 下的 JSON / TXT，用于复刻时查阅原版逻辑。
"""
import json
import os
import struct

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "iOS", "extracted", "CutTheRope")
OUT = os.path.join(ROOT, "reverse")


class MachO:
    def __init__(self, path):
        self.b = open(path, "rb").read()
        b = self.b
        magic = struct.unpack("<I", b[:4])[0]
        assert magic == 0xFEEDFACE, hex(magic)
        self.cputype, self.cpusub, self.filetype, ncmds, sizeofcmds, flags = struct.unpack("<IIIIII", b[4:28])
        self.segs = []
        self.secs = {}
        self.symtab = None
        self.dysymtab = None
        off = 28
        for _ in range(ncmds):
            cmd, cmdsize = struct.unpack("<II", b[off:off + 8])
            if cmd == 0x1:  # LC_SEGMENT
                name = b[off + 8:off + 24].split(b"\0")[0].decode("latin1")
                vmaddr, vmsize, fileoff, filesize, maxprot, initprot, nsects, sflags = \
                    struct.unpack("<IIIIIIII", b[off + 24:off + 56])
                self.segs.append((name, vmaddr, vmsize, fileoff, filesize))
                soff = off + 56
                for _j in range(nsects):
                    sectname = b[soff:soff + 16].split(b"\0")[0].decode("latin1")
                    segname = b[soff + 16:soff + 32].split(b"\0")[0].decode("latin1")
                    addr, size, offset, align, reloff, nreloc, sflags2, r1, r2 = \
                        struct.unpack("<IIIIIIIII", b[soff + 32:soff + 68])
                    self.secs[(segname, sectname)] = (addr, size, offset)
                    soff += 68
            elif cmd == 0x2:  # LC_SYMTAB
                symoff, nsyms, stroff, strsize = struct.unpack("<IIII", b[off + 8:off + 24])
                self.symtab = (symoff, nsyms, stroff, strsize)
            elif cmd == 0xB:
                self.dysymtab = off
            off += cmdsize

    def vm2off(self, vm):
        for name, vmaddr, vmsize, fileoff, filesize in self.segs:
            if vmaddr <= vm < vmaddr + vmsize:
                if vm - vmaddr < filesize:
                    return vm - vmaddr + fileoff
                return None
        return None

    def read(self, vm, n):
        o = self.vm2off(vm)
        if o is None:
            return b""
        return self.b[o:o + n]

    def u32(self, vm):
        d = self.read(vm, 4)
        return struct.unpack("<I", d)[0] if len(d) == 4 else None

    def cstr(self, vm, limit=4000):
        o = self.vm2off(vm)
        if o is None:
            return None
        end = self.b.find(b"\0", o, o + limit)
        if end < 0:
            end = o + limit
        try:
            return self.b[o:end].decode("utf-8")
        except UnicodeDecodeError:
            return self.b[o:end].decode("latin1")

    def section_bytes(self, seg, sect):
        if (seg, sect) not in self.secs:
            return b""
        addr, size, offset = self.secs[(seg, sect)]
        return self.b[offset:offset + size]

    # ---------- symbols ----------
    def symbols(self):
        res = []
        if not self.symtab:
            return res
        symoff, nsyms, stroff, strsize = self.symtab
        strtab = self.b[stroff:stroff + strsize]
        for i in range(nsyms):
            o = symoff + i * 12
            strx, ntype, nsect, ndesc, nvalue = struct.unpack("<IBBHI", self.b[o:o + 12])
            end = strtab.find(b"\0", strx)
            name = strtab[strx:end].decode("utf-8", "replace")
            if name:
                res.append({"name": name, "type": ntype, "sect": nsect, "value": nvalue})
        return res

    # ---------- objc ----------
    def parse_method_list(self, vm):
        out = []
        if not vm:
            return out
        hdr = self.read(vm, 8)
        if len(hdr) < 8:
            return out
        entsize_flags, count = struct.unpack("<II", hdr)
        entsize = entsize_flags & 0xFFFF
        relative = bool(entsize_flags & 0x80000000)
        if entsize == 0:
            entsize = 12
        base = vm + 8
        for i in range(min(count, 5000)):
            eo = base + i * entsize
            if relative:
                name_off, types_off, imp_off = struct.unpack("<iii", self.read(eo, 12))
                sel = self.cstr(eo + 4 + name_off)
                types = self.cstr(eo + 4 + types_off)
                imp = eo + 4 + imp_off
            else:
                name_ptr, types_ptr, imp = struct.unpack("<III", self.read(eo, 12))
                sel = self.cstr(name_ptr)
                types = self.cstr(types_ptr)
            out.append({"selector": sel, "types": types, "imp": imp})
        return out

    def parse_ivars(self, vm):
        out = []
        if not vm:
            return out
        hdr = self.read(vm, 8)
        if len(hdr) < 8:
            return out
        entsize, count = struct.unpack("<II", hdr)
        if not entsize:
            return out
        base = vm + 8
        for i in range(min(count, 500)):
            eo = base + i * entsize
            d = self.read(eo, 20)
            if len(d) < 20:
                break
            off_ptr, name_ptr, type_ptr, align, size = struct.unpack("<IIIII", d)
            out.append({
                "offset_ptr": off_ptr,
                "name": self.cstr(name_ptr),
                "type": self.cstr(type_ptr),
                "size": size,
            })
        return out

    def objc_classes(self):
        sec = self.section_bytes("__DATA", "__objc_classlist")
        ptrs = struct.unpack("<%dI" % (len(sec) // 4), sec)
        classes = []
        for cp in ptrs:
            d = self.read(cp, 20)
            if len(d) < 20:
                continue
            isa, superclass, cache, vtable, data = struct.unpack("<IIIII", d)
            # class_ro_t
            ro_addr = data & ~3
            ro = self.read(ro_addr, 40)
            if len(ro) < 40:
                continue
            flags, instStart, instSize, ivarLayout, name_ptr, baseMethods, baseProtocols, ivars, weakIvarLayout, baseProps = \
                struct.unpack("<IIIIIIIIII", ro)
            name = self.cstr(name_ptr)
            methods = self.parse_method_list(baseMethods)
            ivars_l = self.parse_ivars(ivars)
            super_name = None
            if superclass:
                sd = self.read(superclass, 20)
                if len(sd) == 20:
                    sdata = struct.unpack("<IIIII", sd)[4] & ~3
                    sro = self.read(sdata, 40)
                    if len(sro) == 40:
                        sname_ptr = struct.unpack("<IIIIIIIIII", sro)[4]
                        super_name = self.cstr(sname_ptr)
            classes.append({
                "name": name,
                "address": cp,
                "superclass": super_name,
                "instance_size": instSize,
                "methods": methods,
                "ivars": ivars_l,
            })
        return classes

    def cfstrings(self):
        out = []
        sec = self.section_bytes("__DATA", "__cfstring")
        for i in range(0, len(sec) - 15, 16):
            pad, flags, data_ptr, length = struct.unpack("<IIII", sec[i:i + 16])
            if length > 8192 or data_ptr == 0:
                continue
            if flags & 0x10:
                raw = self.read(data_ptr, length * 2)
                s = raw[:length * 2].decode("utf-16-le", "replace")
            else:
                raw = self.read(data_ptr, length)
                s = raw[:length].decode("utf-8", "replace")
            out.append({"address": self.secs[("__DATA", "__cfstring")][0] + i, "string": s, "flags": flags})
        return out


def main():
    os.makedirs(OUT, exist_ok=True)
    m = MachO(BIN)
    summary = {
        "cputype": hex(m.cputype),
        "segments": [{"name": n, "vmaddr": hex(v), "vmsize": hex(vs), "fileoff": hex(fo), "filesize": hex(fs)}
                     for n, v, vs, fo, fs in m.segs],
        "sections": [{"segment": k[0], "section": k[1], "addr": hex(v[0]), "size": v[1], "offset": hex(v[2])}
                     for k, v in m.secs.items()],
    }
    classes = m.objc_classes()
    summary["objc_class_count"] = len(classes)
    summary["objc_method_count"] = sum(len(c["methods"]) for c in classes)
    json.dump(classes, open(os.path.join(OUT, "objc_classes.json"), "w", encoding="utf-8"),
              ensure_ascii=False, indent=1)

    syms = m.symbols()
    summary["symbol_count"] = len(syms)
    with open(os.path.join(OUT, "symbols.txt"), "w", encoding="utf-8") as f:
        for s in sorted(syms, key=lambda x: x["value"]):
            f.write("%08x %s\n" % (s["value"], s["name"]))

    cstrings = [x.decode("utf-8", "replace") for x in m.section_bytes("__TEXT", "__cstring").split(b"\0") if x]
    with open(os.path.join(OUT, "cstrings.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(cstrings))
    summary["cstring_count"] = len(cstrings)

    sels = [x.decode("utf-8", "replace") for x in m.section_bytes("__TEXT", "__objc_methname").split(b"\0") if x]
    with open(os.path.join(OUT, "selectors.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(sels))
    summary["selector_count"] = len(sels)

    cf = m.cfstrings()
    json.dump(cf, open(os.path.join(OUT, "cfstrings.json"), "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    summary["cfstring_count"] = len(cf)

    json.dump(summary, open(os.path.join(OUT, "macho_summary.json"), "w", encoding="utf-8"),
              ensure_ascii=False, indent=1)
    print(json.dumps({k: summary[k] for k in ("objc_class_count", "objc_method_count", "symbol_count",
                                               "cstring_count", "selector_count", "cfstring_count")},
                     ensure_ascii=False))


if __name__ == "__main__":
    main()
