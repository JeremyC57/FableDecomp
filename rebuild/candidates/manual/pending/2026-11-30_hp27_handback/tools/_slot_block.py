
# ---------- HP26: vftable slots (the `??_7` an object defines) ----------
# An object's `??_7` slots are .rdata DIR32 relocations. `llvm-objdump -r` names a relocation block by section NAME only and skips sections
# without relocations, so its blocks cannot be mapped to the section a `??_7` lives in when an object has several .rdata COMDATs (GOTCHAS
# nf432). The reader takes the relocations from `llvm-readobj -r` (the same LLVM COFF reader, which labels each block `Section (N)`), the
# symbols from `llvm-objdump -t` ((sec N), value, storage class) and the section sizes from `llvm-objdump -h`. A table runs from its
# symbol's value to the next symbol defined in that section (or the section end); slot = (offset - value) / 4.
SYM_T = re.compile(r"^\[\s*(\d+)\]\(sec\s+(-?\d+)\)\(fl 0x[0-9a-fA-F]+\)\(ty\s+([0-9a-fA-F]+)\)\(scl\s+(\d+)\) \(nx \d+\) 0x([0-9a-fA-F]+) (.*)$")
def obj_vftables(obj):
    """[[vftable symbol, [[slot, slot symbol], ...]], ...] for every external `??_7` the object defines (section > 0); None when unreadable."""
    obj = str(obj)
    if not os.path.exists(obj): return None
    t = subprocess.run([LLVM_OBJDUMP, "-t", obj], capture_output=True, text=True, errors="replace")
    h = subprocess.run([LLVM_OBJDUMP, "-h", obj], capture_output=True, text=True, errors="replace")
    r = subprocess.run([LLVM_READOBJ, "-r", obj], capture_output=True, text=True, errors="replace")
    if t.returncode or h.returncode or r.returncode: return None
    size = {}
    for l in h.stdout.splitlines():
        m = re.match(r"^\s*(\d+) \S+\s+([0-9a-fA-F]{8}) ", l)
        if m: size[int(m.group(1)) + 1] = int(m.group(2), 16)
    syms = []
    for l in t.stdout.splitlines():
        m = SYM_T.match(l)
        if m and int(m.group(2)) > 0: syms.append((int(m.group(2)), int(m.group(5), 16), int(m.group(4)), m.group(6)))
    rel = collections.defaultdict(list); cur = None
    for l in r.stdout.splitlines():
        m = re.match(r"^\s*Section \((\d+)\) \S+ \{$", l)
        if m: cur = int(m.group(1)); continue
        if l.strip() == "}": cur = None; continue
        m = re.match(r"^\s*0x([0-9A-Fa-f]+) (IMAGE_REL_I386_\w+) (.*?)(?: \(\d+\))?$", l)
        if m and cur is not None: rel[cur].append((int(m.group(1), 16), m.group(2), m.group(3)))
    out = []
    for sec, val, scl, name in sorted(syms, key=lambda x: x[3]):
        if scl != 2 or not name.startswith("??_7"): continue
        later = [v for s2, v, _, _ in syms if s2 == sec and v > val]
        end = min(later) if later else size.get(sec, 1 << 30)
        sl = [[(off - val) // 4, sym] for off, ty, sym in sorted(rel.get(sec, ()))
              if ty == "IMAGE_REL_I386_DIR32" and val <= off < end and (off - val) % 4 == 0]
        out.append([name, sl])
    return out
def slot_fields(vt):
    return {"vftables": vt} if vt is not None else {"vftables_unread": True}

_RTTI = None
def rtti():
    """{(vtable_va, slot): func_va} from rebuild/manifest/rtti-vtables-full.tsv (every vftable x slot; R498-1)."""
    global _RTTI
    if _RTTI is None:
        _RTTI = {}
        ls = (R / "rebuild/manifest/rtti-vtables-full.tsv").read_text(encoding="utf-8", errors="replace").splitlines()
        hd = ls[0].split("\t"); iv, isl, ifn = hd.index("vtable_va"), hd.index("slot"), hd.index("func_va")
        for l in ls[1:]:
            q = l.split("\t"); _RTTI[(q[iv].lower(), int(q[isl]))] = q[ifn].lower()
    return _RTTI

def vt_resolve(tb, name, a):
    """The vftable's retail address through its reloc_bindings `??_7` line: the line this row witnesses, else the symbol's single target
    (HP25 slot_derive's rule; the ?A0x hash merged). -> (va or None, source)."""
    nn = ANON.sub("?A0x@", name)
    tg = {t: ws for (s, t), ws in tb.items() if s.startswith("??_7") and ANON.sub("?A0x@", s) == nn}
    own = sorted(t for t, ws in tg.items() if a in ws)
    if own: return own[0], ("row_line" if len(own) == 1 else "row_line_multi")
    if len(tg) == 1: return next(iter(tg)), "single_line"
    return None, ("no_line" if not tg else "multi_line")

def slot_pairs(tb, a, j):
    """[(vftable, slot, slot symbol, retail target or '', vftable source)] for row a's xr record j (empty when no slots were read)."""
    out = []
    vt7 = collections.defaultdict(dict)
    for (s, t), ws in tb.items():
        if s.startswith("??_7"): vt7[ANON.sub("?A0x@", s)][t] = ws
    for name, sl in j.get("vftables") or []:
        tg = vt7.get(ANON.sub("?A0x@", name), {})
        own = sorted(t for t, ws in tg.items() if a in ws)
        if own: va, src = own[0], "row_line"
        elif len(tg) == 1: va, src = next(iter(tg)), "single_line"
        else: va, src = None, ("no_line" if not tg else "multi_line")
        if va is None: out.append((name, -1, "", "", src)); continue
        for k, sym in sl:
            out.append((name, k, sym, rtti().get((va, k), ""), src))
    return out
