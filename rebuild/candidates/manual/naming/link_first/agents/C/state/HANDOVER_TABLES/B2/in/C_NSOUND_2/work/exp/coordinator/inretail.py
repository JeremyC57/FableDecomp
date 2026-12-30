#!/usr/bin/env python3
"""Does Fable.exe hold this form of a function? (owner decision of 2026-12-23 on used copies that differ, EXTRA_RULES.md)

  inretail.py OBJ SYMBOL_PART

Takes every function of the COFF object OBJ whose mangled name contains SYMBOL_PART, masks the relocated 4-byte fields and
searches the code in the executable sections of the retail exe. For each place it prints the targets of the relocated calls, in order.
A hit alone is no proof that retail holds the form as THIS function: another class can have the same shape. Compare the call
targets, and the landed name of the address, with the copy's own (list of the object's call names in the first line).
Control: run it on the home's object first; it has to find the home's address.
The exe holds one version per name. What the linker threw away when retail was built cannot be seen in it.

Exe: $FABLE_EXE, else $S/dl/game/Fable The Lost Chapters/Fable.exe. Exit 0: every function found somewhere, 1: at least one
not found, 2: no function with that name part, or bad arguments.
"""
import os
import re
import struct
import sys


def load_exe():
    path = os.environ.get("FABLE_EXE") or os.path.join(os.environ.get("S", ""), "dl/game/Fable The Lost Chapters/Fable.exe")
    with open(path, "rb") as f:
        exe = f.read()
    pe, = struct.unpack_from("<I", exe, 0x3C)
    count, = struct.unpack_from("<H", exe, pe + 6)
    opt, = struct.unpack_from("<H", exe, pe + 20)
    base, = struct.unpack_from("<I", exe, pe + 24 + 28)
    out = []
    for i in range(count):
        h = pe + 24 + opt + 40 * i
        _, va, rawsize, raw = struct.unpack_from("<IIII", exe, h + 8)
        if struct.unpack_from("<I", exe, h + 36)[0] & 0x20000000:      # IMAGE_SCN_MEM_EXECUTE
            out.append((base + va, exe[raw:raw + rawsize]))
    return out


def functions(path, part):
    """(name, code, [(offset, relocation type, target name)]) of each function whose name contains part."""
    with open(path, "rb") as f:
        d = f.read()
    symtab, nsyms = struct.unpack_from("<II", d, 8)
    strtab = symtab + 18 * nsyms

    def name(i):
        e = d[symtab + 18 * i:symtab + 18 * i + 8]
        if e[:4] == b"\0\0\0\0":
            o = strtab + struct.unpack_from("<I", e, 4)[0]
            return d[o:d.index(b"\0", o)].decode("latin1")
        return e.rstrip(b"\0").decode("latin1")

    funcs = {}                                                          # section -> [(value, name)]
    i = 0
    while i < nsyms:
        value, sect, typ = struct.unpack_from("<IhH", d, symtab + 18 * i + 8)
        if sect > 0 and typ == 0x20:
            funcs.setdefault(sect, []).append((value, name(i)))
        i += 1 + d[symtab + 18 * i + 17]
    for sect, members in sorted(funcs.items()):
        size, raw, relptr, _, nrel = struct.unpack_from("<IIIIH", d, 20 + 40 * (sect - 1) + 16)
        rel = [struct.unpack_from("<IIH", d, relptr + 10 * r) for r in range(nrel)]
        members.sort()
        for k, (start, nm) in enumerate(members):
            if part not in nm:
                continue
            end = members[k + 1][0] if k + 1 < len(members) else size
            code = d[raw + start:raw + end]
            while code and code[-1] in (0x90, 0xCC):                    # padding behind the last ret
                code = code[:-1]
            yield nm, code, [(va - start, t, name(si)) for va, si, t in rel if start <= va < start + len(code)]


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        return 2
    text = load_exe()
    seen = missing = 0
    for nm, code, rel in functions(sys.argv[1], sys.argv[2]):
        seen += 1
        masked = {x for off, _, _ in rel for x in range(off, off + 4)}
        pat = re.compile(b"(?s)" + b"".join(b"." if i in masked else re.escape(code[i:i + 1]) for i in range(len(code))))
        calls = [(off, t) for off, typ, t in rel if typ == 0x14]
        hits = [(va + m.start(), m.group()) for va, sec in text for m in pat.finditer(sec)]
        missing += not hits
        print(f"{'FOUND' if hits else 'NOT IN RETAIL'} {nm} {len(code)} bytes, {len(rel)} relocations, {len(hits)} places")
        if calls:
            print("   the copy calls: " + ", ".join(t for _, t in calls))
        for va, b in hits[:12]:
            to = [(va + off + 4 + struct.unpack_from("<i", b, off)[0]) & 0xFFFFFFFF for off, _ in calls]
            print(f"   {va:#010x}" + (" calls " + " ".join(f"{t:#010x}" for t in to) if to else ""))
        if len(hits) > 12:
            print(f"   and {len(hits) - 12} more")
    if not seen:
        print("no function with that name part in the object")
        return 2
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
