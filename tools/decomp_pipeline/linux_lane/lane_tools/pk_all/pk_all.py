#!/usr/bin/env python3
"""pk_all.py <row.obj> <row-address> [--leaf=SUBSTR] [--funclet] [--no-leaf-relocs] [--tsv] [--row-length=N] [--addrs=FILE] [--merge-anon] [--fold-eg] [--class-tables]

All-copies pick-any checker (agent NF340, 2026-11-24). Compares EVERY function the row object defines (other than the row's own
leaf) with Fable.exe at that function's retail address, relocation fields masked on both sides (pickany_vs_retail.py's masking).

Address sources, per copy symbol:
  a   the row's own leaf relocations: reloc_identity.check (the grader's own symbol -> retail-target mapping, the one
      verify_and_land / vland use) on the leaf graded against the retail row bytes. Only available when the leaf is exactly the
      retail length (MATCH / RELOCATION_MATCH); the grader's mapping is authoritative for this row.
  a2  transitively, the relocations of a copy already proven EQ (same formula as `a`, applied to that copy at its retail address).
  b   rebuild/oracles/reloc_bindings.tsv (every target listed for the symbol).
  c   rebuild/oracles/self_symbols.tsv (the graded symbol of each landed row; last line per address wins).
      (account B, 2026-12-23) A landed row without a line there (25,000 rows) counts with its source's own `// Leaf:` line when that is a full name and no
      other landed row has it: leaf_index(). Before, a copy of such a home read NOADDR and was compared with nothing.
  t   (2026-12-24, --class-tables) for a copy that no other source knows: the slot of a class table of this object. The table's address comes from
      b / c, the slot is read from Fable.exe, and a weak external (??_E) stands for its default (the ??_G copy). Not authoritative, like b and c.
      Without the switch the output is unchanged and such a copy reads NOADDR.
  o   --addrs=FILE (symbol<TAB>hex address lines): caller-given addresses, authoritative like a (controls whose leaf no longer
      grades, e.g. the same row recompiled without its /d2inl flag, with the addresses its flagged build mapped).
TU-local symbols (storage class 3, and anonymous-namespace `?A0x` names) are resolved by a / a2 only: their names are per TU.
When a / a2 give an address, b / c addresses that differ are reported as ADDR_CONFLICT (not compared as NEQ).

Output, one line per (copy, address): verdict  status  address  sources  kind  size  leafref  reach  symbol
  status  of this address: EQ / NEQ / NOADDR / NOREAD / ADDR_CONFLICT(EQ|NEQ) (a b / c address other than the a / a2 one)
  verdict of the copy: the a / a2 address decides (EQ only if every such address is EQ); with none, EQ if any b / c address is EQ
          (EQ_AMBIG when several table addresses disagree: a COMDAT has one retail address, the others are stand-in or
          mis-graded table bindings), else NEQ (one address) or NEQ_AMBIG (several); NOADDR; SELF (only the row's own address)
  catalog_len  the catalog (auto-re-candidates.tsv) length of the retail address, '-' when it is not a landed row
  kind    pickany (COMDAT select-any) / strong (COMDAT nodup or non-COMDAT extern) / comdat<N> / static (storage class 3)
  leafref y = the leaf relocates directly to the symbol; n = it does not; ? = leaf unknown (funclet / no leaf)
  reach   y = reachable from the leaf through relocations of other copies (direct included)
(N1_TOOLS3, N1_DIS-3) --nohome=FILE (symbol<TAB>shape[<TAB>source] lines, land_check step 5's no-home bookings): a copy with no address
(NOADDR) whose symbol is booked as a no-home copy is graded against its booked shape instead of passing silently:
  shape addr:<hex>   the booked (unproven) candidate address: the copy is compared with retail there, relocation fields masked, and each
                     relocation whose symbol the tables bind at exactly one address must reach that address -> NOHOME_EQ / NOHOME_NEQ
  any other shape    (`-` none booked, `emitter:<hex>` a landed reference emitter that land_check compares with comdat_cmp) -> NOHOME_BOOKED,
                     sources = the shape
An unbooked copy stays NOADDR. Without --nohome the output is unchanged.
(N1_TOOLS3) --reach-vtables: the reach column also follows the data the code relocates to (a stored ??_7 table's slots) and resolves
weak-external aliases (a slot's ??_E alias reaches the ??_G copy), so a virtual function or deleting-destructor copy that the leaf's stored
vftable names reads reach=y. Without it the reach column is unchanged.
(a11_db1f00, EXTRA_RULES 2026-12-18) --reach-stop=FILE (one symbol per line): reach still marks each listed copy, but does not walk on
from it, so a copy reached only through a listed copy (land_check: this row's PK_DEBT copies) reads reach=n.
(2026-12-22) EH unwind funclet rows: the row is a slice of the `$L` block of its parent's object, not the function the leaf names. When the
row's source (rebuild/src/compiled/01/2x/*_<row>.cpp) states a `funclet block offset`, source a and the leaf references come from the
relocations of that slice (verify_and_land.funclet_pairs, the slice the grader compares); before, the first block of the row's length was
read, which gave false addresses for every row with two funclets of one length. --funclet still turns the leaf off altogether.
Exit 0. With --tsv the same fields are tab-separated (no header).
Run with python3 -I -B (reads Fable.exe; imports verify_and_land / reloc_identity read-only)."""
import os, re, struct, sys, csv, collections, contextlib, io, glob

ROOT = os.environ.get('FABLE_ROOT', '/home/user/FableDecomp')
sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline'))
sys.dont_write_bytecode = True
import verify_and_land as V          # noqa: E402  (obj_text: the grader's leaf choice)
import reloc_identity as R           # noqa: E402  (check: the grader's relocation -> retail target mapping)

IMAGE_SCN_CNT_CODE = 0x20
IMAGE_SCN_LNK_COMDAT = 0x1000
REL_DIR32, REL_REL32 = 0x06, 0x14

# ---------------------------------------------------------------- retail image
_EXE = None
def exe():
    global _EXE
    if _EXE is None:
        p = os.environ.get('FABLE_EXE'); d = open(p, 'rb').read()
        pe = struct.unpack_from('<I', d, 0x3c)[0]; ns = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
        base = struct.unpack_from('<I', d, pe + 24 + 28)[0]; xs = []
        for k in range(ns):
            vs, va, rs, rp = struct.unpack_from('<IIII', d, pe + 24 + opt + 40 * k + 8); xs.append((va, max(vs, rs), rp, rs))
        _EXE = (d, base, xs)
    return _EXE

def rd(va, n):
    d, base, xs = exe(); rva = va - base
    for s, sz, rp, rs in xs:
        if s <= rva and rva + n <= s + sz:
            o = rva - s
            b = d[rp + o:rp + min(o + n, rs)] if o < rs else b''
            return b + b'\0' * (n - len(b))
    return None

def is_code(va):
    """Does the address stand in an executable section of the exe?"""
    d, base, _ = exe(); pe = struct.unpack_from('<I', d, 0x3c)[0]; h = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    for k in range(struct.unpack_from('<H', d, pe + 6)[0]):
        vs, a, rs = struct.unpack_from('<III', d, h + 40 * k + 8)
        if a <= va - base < a + max(vs, rs): return bool(struct.unpack_from('<I', d, h + 40 * k + 36)[0] & 0x20000000)
    return False

# ---------------------------------------------------------------- COFF object
def coff(path):
    d = open(path, 'rb').read()
    _, nsec, _, symp, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0)
    strt = symp + nsym * 18
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    secs = [None]
    for k in range(nsec):
        s = struct.unpack_from('<8sIIIIIIHHI', d, 20 + opt + k * 40)
        secs.append(dict(name=s[0].rstrip(b'\0').decode('latin1'), size=s[3], ptr=s[4], rel=s[5], nrel=s[7], flags=s[9], sel=None))
    syms = {}; i = 0
    while i < nsym:
        o = symp + i * 18; val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', d, o + 8); name = nm(o)
        syms[i] = dict(name=name, val=val, sec=sec, typ=typ, cls=cls)
        if cls == 105 and aux: syms[i]['tag'] = struct.unpack_from('<I', d, symp + (i + 1) * 18)[0]   # weak external (??_E alias): its default
        if cls == 3 and aux and val == 0 and 0 < sec < len(secs) and name == secs[sec]['name'] and secs[sec]['sel'] is None:
            a = symp + (i + 1) * 18
            secs[sec]['sel'] = d[a + 14]          # section-definition aux: COMDAT selection
        i += 1 + aux
    def raw(secno):
        s = secs[secno]
        return bytes(d[s['ptr']:s['ptr'] + s['size']]) if s['ptr'] else b'\0' * s['size']
    def relocs(secno):
        s = secs[secno]; out = []
        for k in range(s['nrel']):
            off, si, ty = struct.unpack_from('<IIH', d, s['rel'] + k * 10)
            out.append((off, syms.get(si, {}).get('name', '?'), ty))
        return out
    return syms, secs, raw, relocs

def functions(syms, secs):
    """Function symbols defined in code sections: name -> (sec, start, end, cls)."""
    fs = [s for s in syms.values() if s['sec'] > 0 and s['typ'] == 0x20 and s['cls'] in (2, 3)
          and secs[s['sec']]['flags'] & IMAGE_SCN_CNT_CODE]
    bysec = collections.defaultdict(list)
    for s in fs: bysec[s['sec']].append(s['val'])
    out = {}
    for s in fs:
        later = [v for v in bysec[s['sec']] if v > s['val']]
        out[s['name']] = (s['sec'], s['val'], min(later) if later else secs[s['sec']]['size'], s['cls'])
    return out

def kind_of(secs, sec, cls):
    if cls == 3: return 'static'
    f = secs[sec]['flags']
    if not f & IMAGE_SCN_LNK_COMDAT: return 'strong'
    sel = secs[sec]['sel']
    return {2: 'pickany', 1: 'strong'}.get(sel, f'comdat{sel}')

def tu_local(name, cls):
    return cls == 3 or '?A0x' in name

# ---------------------------------------------------------------- tables
def unwind_parents(last):
    """(NE3_ITEM_LISTS_1, 2026-12-23) {row: parent row} of the EH unwind funclets among the self_symbols lines `last` ({address: name}). Such a row is
    graded inside its parent's object and its line carries the parent's name; the name's address is the parent's, not the funclet's. First case
    ??0CItemList: its only self line is that of 0x01210D80 (8 bytes), and every pick-any copy of the 79-byte constructor read NEQ there.
    A parent whose own line has another name: the funclet's line is out of date and keeps its own address, so a stale name gets no real function."""
    files = {}; out = {}
    for d in glob.glob(os.path.join(ROOT, 'rebuild', 'src', 'compiled', '01', '*')):   # the linker placed all unwind blocks at 0x0121xxxx to 0x0122xxxx
        for f in os.listdir(d):
            if f.endswith('.cpp'): files[f[-12:-4]] = os.path.join(d, f)
    for a, name in last.items():
        if not name or a not in files: continue
        s = open(files[a], encoding='utf-8', errors='replace').read()
        m = re.search(r'^[ \t]*#[ \t]*include[ \t]*"\.\./src/compiled/[^"]*_([0-9a-f]{8})\.cpp"', s, re.M)
        if m and 'funclet block offset' in s and last.get(m.group(1), name) in ('', name): out[a] = m.group(1)
    return out

_TAB = None
def leaf_index(last):
    """{full name: address} of the landed rows without a self_symbols line, from their `// Leaf:` lines; a name of two rows is left out (it names no
    one home), and so are anonymous-namespace names. The 25,000 files are read once: PK_LEAF_INDEX=FILE keeps the result for the next call
    (land_check.sh makes a new file per gate)."""
    keep = os.environ.get('PK_LEAF_INDEX')
    if keep and os.path.exists(keep): return dict(l.rstrip('\n').split('\t') for l in open(keep, encoding='utf-8'))
    d = collections.defaultdict(set)
    for f in glob.glob(os.path.join(ROOT, 'rebuild', 'src', 'compiled', '*', '*', '*.cpp')):
        m = re.search(r'_([0-9a-f]{8})\.cpp$', f)
        if not m or m[1] in last: continue
        with open(f, encoding='utf-8', errors='replace') as h: t = h.read(8000)
        n = re.search(r'^// Leaf:[ \t]*([?@_]\S+)', t, re.M)
        if n and '?A0x' not in n[1] and 'funclet block offset' not in t: d[n[1]].add(m[1])
    out = {n: min(v) for n, v in d.items() if len(v) == 1}
    if keep:
        t = '%s.%d' % (keep, os.getpid())
        with open(t, 'w', encoding='utf-8') as h: h.writelines('%s\t%s\n' % x for x in sorted(out.items()))
        os.replace(t, keep)
    return out

def tables():
    global _TAB
    if _TAB is None:
        b = collections.defaultdict(set)
        for r in csv.DictReader(open(os.path.join(ROOT, 'rebuild/oracles/reloc_bindings.tsv'), encoding='utf-8', errors='replace'), delimiter='\t'):
            if r.get('symbol') and r.get('target'):
                try: b[r['symbol']].add(int(r['target'], 16))
                except ValueError: pass
        last = {}
        for l in open(os.path.join(ROOT, 'rebuild/oracles/self_symbols.tsv'), encoding='utf-8', errors='replace').read().splitlines()[1:]:
            f = l.split('\t')
            if len(f) >= 2: last[f[0].lower()] = f[1]
        c = collections.defaultdict(set); up = unwind_parents(last)
        for a, s in last.items():
            if s:
                try: c[s].add(int(up.get(a, a), 16))
                except ValueError: pass
        for n, at in leaf_index(last).items():
            if n not in c and n not in b: c[n].add(int(at, 16))
        cat = {}
        for l in open(os.path.join(ROOT, 'rebuild/oracles/auto-re-candidates.tsv'), encoding='utf-8', errors='replace').read().splitlines()[1:]:
            f = l.split('\t')
            if len(f) >= 3:
                try: cat[f[0].lower()] = int(f[2])
                except ValueError: pass
        _TAB = (b, c, cat)
    return _TAB

def class_table_homes(syms, secs, relocs, btab, ctab):
    """{function: {address}} through the class tables (??_7) that the object defines and whose address the tables know: slot k of our table names
    the function, slot k of Fable.exe's table holds its address. A weak external (??_E) stands for its default, the ??_G copy."""
    alias = {s['name']: syms[s['tag']]['name'] for s in syms.values() if 'tag' in s and s['tag'] in syms}
    out = collections.defaultdict(set)
    for y in syms.values():
        if y['sec'] <= 0 or not y['name'].startswith('??_7'): continue
        at = btab.get(y['name'], set()) | ctab.get(y['name'], set())
        later = [s['val'] for s in syms.values() if s['sec'] == y['sec'] and s['val'] > y['val']]
        for off, n, ty in relocs(y['sec']) if at else ():
            if ty != REL_DIR32 or off < y['val'] or later and off >= min(later): continue
            for t in at:
                w = rd(t + off - y['val'], 4); w = struct.unpack('<I', w)[0] if w else 0
                if is_code(w): out[alias.get(n, n)].add(w)
    return out

# ---------------------------------------------------------------- core
def target_of(kind_reloc, at, off, retail, built):
    """Retail target of a relocation at `off` of a function placed at `at` (reloc_identity.check's formula)."""
    if off + 4 > len(retail) or off + 4 > len(built): return None
    if kind_reloc == REL_REL32:
        return (at + off + 4 + struct.unpack_from('<i', retail, off)[0] - struct.unpack_from('<i', built, off)[0]) & 0xFFFFFFFF
    if kind_reloc == REL_DIR32:
        return (struct.unpack_from('<I', retail, off)[0] - struct.unpack_from('<I', built, off)[0]) & 0xFFFFFFFF
    return None

ANON_TOKEN = re.compile(r'\?A0x[0-9a-f]{8}@')

def nohome_shape(nohome, s):
    """the booked shape of s. (B, CShaderStats, 2026-12-22) an anonymous-namespace name is found with its ?A0x hash masked, because the hash
    follows the build path; the copy must still grade EQ at the booked address. Two bookings of one masked name with different shapes: none."""
    if s in nohome or '?A0x' not in s: return nohome.get(s)
    m = {v for k, v in nohome.items() if '?A0x' in k and ANON_TOKEN.sub('?A0x@', k) == ANON_TOKEN.sub('?A0x@', s)}
    return m.pop() if len(m) == 1 else None

def funclet_offset(row):
    """The `funclet block offset` the row's source states, or None (not an EH funclet row)."""
    a = f'{row:08x}'
    for f in glob.glob(os.path.join(ROOT, 'rebuild', 'src', 'compiled', a[:2], a[2:4], f'*_{a}.cpp')):
        m = re.search(r'funclet block offset (0x[0-9a-fA-F]+|\d+)', open(f, encoding='utf-8', errors='replace').read())
        if m: return int(m.group(1), 0)
    return None

def check(obj, row, leaf=None, funclet=False, use_leaf_relocs=True, row_length=None, overrides=None, merge_anon=False, fold_eg=False, nohome=None,
          reach_vtables=False, reach_stop=None, class_tables=False):
    """Return dict(leaf=symbol|None, leaf_note=str, lines=[dict(...)])."""
    row = int(str(row), 16) if isinstance(row, str) else row
    syms, secs, raw, relocs = coff(obj)
    fns = functions(syms, secs)
    btab, ctab, cat = tables()
    note = []
    # 0. --merge-anon (FINDINGS_LOG 2026-12-01 A): the ?A0x token follows the compile path, so a landed self's token can differ from
    #    this object's. Resolve the --leaf string to the one function symbol that matches it with the token merged (witness501s normsym).
    if merge_anon and leaf and ANON_TOKEN.search(leaf):
        want = ANON_TOKEN.sub('?A0x@', leaf)
        hits = [n for n in fns if want in ANON_TOKEN.sub('?A0x@', n)]
        if len(hits) == 1 and hits[0] != leaf: note.append('leaf token merged'); leaf = hits[0]
        elif len(hits) > 1: note.append(f'leaf token merge ambiguous ({len(hits)} symbols): not merged')
    # 1. the grader's leaf
    leafsym = None; leafbuilt = None
    if not funclet:
        try:
            with contextlib.redirect_stderr(io.StringIO()):
                leafbuilt, _, leafsym = V.obj_text(obj, leaf)
        except Exception as ex:
            note.append(f'no leaf ({type(ex).__name__})')
    else:
        note.append('funclet row: leaf is a $L slice, source a unavailable')
    leafsec = fns[leafsym][0] if leafsym in fns else None
    if leafsym and leafsym not in fns: note.append('leaf symbol not a function symbol'); leafsym = None
    # 2. source a: the grader's mapping of the leaf's relocations
    addr = collections.defaultdict(dict)         # symbol -> {address: set(sources)}
    def add(sym, t, src): addr[sym].setdefault(t, set()).add(src)
    leaf_ok = False
    foff = funclet_offset(row) if leafsym and not row_length else None; fsyms = set()   # an EH funclet row: read its own slice
    if foff is not None and use_leaf_relocs:
        n = tables()[2].get(f'{row:08x}'); retail = rd(row, n) if n else None
        try:
            if retail is None: raise RuntimeError('row length or bytes unknown')
            for off, k, s, t in V.funclet_pairs(obj, f'{row:08x}', retail, foff, None, leafsym):
                fsyms.add(s)
                if s in fns: add(s, t, 'a')
            leaf_ok = True; note.append('EH funclet slice')
        except Exception as ex: note.append(f'funclet slice not found ({type(ex).__name__}: {ex}): read as before')
    if not leaf_ok and leafsym and use_leaf_relocs:
        n = row_length or tables()[2].get(f'{row:08x}')
        if not n: note.append('row length unknown: source a unavailable')
        else:
            retail = rd(row, n)
            if retail is None: note.append('row bytes unreadable')
            else:
                hard, warn, pairs = R.check(ROOT, V.OBJDUMP, obj, leafsym, f'{row:08x}', retail, built=leafbuilt)
                if any(w.startswith('RELOC_UNCHECKED') for w in warn):
                    note.append(f'source a unavailable: reloc_identity RELOC_UNCHECKED (leaf {len(leafbuilt)} bytes v retail {n}; no single object block of the retail length)')
                else:
                    leaf_ok = True
                    for off, k, s, t in pairs:
                        if s in fns: add(s, t, 'a')
                    if hard: note.append('leaf RELOC hard: ' + '; '.join(hard)[:300])
    # 2b. source o: caller-given addresses (symbol -> address), authoritative like a (used for controls whose leaf no longer grades)
    for s, t in (overrides or {}).items():
        if s in fns: add(s, t, 'o')
    # 3. sources b, c (never for TU-local names)
    for s, (sec, a0, a1, cls) in fns.items():
        if s == leafsym or sec == leafsec: continue
        if tu_local(s, cls): continue
        for t in btab.get(s, ()): add(s, t, 'b')
        for t in ctab.get(s, ()): add(s, t, 'c')
        # --fold-eg (FINDINGS_LOG 2026-12-01 B): a scalar / vector deleting destructor is one name to the tables (witness501s normsym),
        # so a ??_G copy also takes the ??_E spelling's addresses and the other way round (sources bf / cf)
        if fold_eg and s[:4] in ('??_G', '??_E'):
            o = ('??_E' if s[:4] == '??_G' else '??_G') + s[4:]
            for t in btab.get(o, ()): add(s, t, 'bf')
            for t in ctab.get(o, ()): add(s, t, 'cf')
    # 3b. source t (--class-tables): a copy that nothing above knows, through the class tables of this object
    if class_tables:
        for s, at in class_table_homes(syms, secs, relocs, btab, ctab).items():
            if s in fns and s != leafsym and fns[s][0] != leafsec and not addr.get(s) and not tu_local(s, fns[s][3]):
                for t in at: add(s, t, 't')
    # 4. leaf reference sets
    leafrefs = set()
    if leafsec is not None:
        lsec, l0, l1, _ = fns[leafsym]
        leafrefs = {n for o, n, _ in relocs(lsec) if l0 <= o < l1} | fsyms
    graph = {}
    for s, (sec, a0, a1, cls) in fns.items():
        graph[s] = {n for o, n, _ in relocs(sec) if a0 <= o < a1 and n in fns}
    stop = set(reach_stop or ())
    if reach_vtables:   # (N1_TOOLS3) reach also walks the data the code relocates to (a ??_7 table's slots) and resolves weak-external
        alias = {s['name']: syms[s['tag']]['name'] for s in syms.values() if 'tag' in s and s['tag'] in syms}   # aliases (??_E -> ??_G)
        res = lambda n: alias.get(n, n) if alias.get(n, n) in fns else n
        dat = {}
        for s in syms.values():
            if s['sec'] > 0 and s['cls'] in (2, 3) and s['name'] not in fns and not s['name'].startswith(('.', '$')) and not secs[s['sec']]['flags'] & IMAGE_SCN_CNT_CODE:
                later = [y['val'] for y in syms.values() if y['sec'] == s['sec'] and y['val'] > s['val']]
                dat[s['name']] = (s['sec'], s['val'], min(later) if later else secs[s['sec']]['size'])
        def nxt(x):
            if x in fns: sec, a0, a1, _ = fns[x]
            elif x in dat: sec, a0, a1 = dat[x]
            else: return set()
            return {res(n) for o, n, _ in relocs(sec) if a0 <= o < a1}
        reach = set(); seen = set(); stack = [res(n) for n in leafrefs]
        while stack:
            x = stack.pop()
            if x in seen or x == leafsym: continue
            seen.add(x)
            if x in fns: reach.add(x)
            if x not in stop: stack.extend(nxt(x))
    else:
        reach = set(); stack = [n for n in leafrefs if n in fns]
        while stack:
            x = stack.pop()
            if x in reach or x == leafsym: continue
            reach.add(x)
            if x not in stop: stack.extend(graph.get(x, ()))
    # 5. compare (iterate: EQ copies feed source a2)
    def compare(s, t):
        sec, a0, a1, cls = fns[s]; body = raw(sec)[a0:a1]
        r = rd(t, len(body))
        if r is None: return 'NOREAD', body
        rels = [o - a0 for o, _, _ in relocs(sec) if a0 <= o < a1]
        return ('EQ' if V.mask(r, rels) == V.mask(body, rels) else 'NEQ'), body
    results = {}
    changed = True
    while changed:
        changed = False
        for s in list(addr):
            if s == leafsym or fns[s][0] == leafsec: continue
            for t in list(addr[s]):
                if t == row or (s, t) in results: continue
                st, body = compare(s, t); results[(s, t)] = st
                if st == 'EQ':
                    sec, a0, a1, cls = fns[s]; r = rd(t, len(body))
                    for o, n, ty in relocs(sec):
                        if not (a0 <= o < a1) or n not in fns or n == leafsym or fns[n][0] == leafsec: continue
                        tt = target_of(ty, t, o - a0, r, body)
                        if tt is not None and tt not in addr[n]:
                            add(n, tt, 'a2'); changed = True
                        elif tt is not None: addr[n][tt].add('a2')
    # 6. lines
    lines = []
    for s, (sec, a0, a1, cls) in sorted(fns.items(), key=lambda kv: (kv[1][0], kv[1][1])):
        if s == leafsym or sec == leafsec: continue
        k = kind_of(secs, sec, cls)
        lr = '?' if leafsec is None else ('y' if s in leafrefs else 'n')
        rc = '?' if leafsec is None else ('y' if s in reach else 'n')
        ts = {t: srcs for t, srcs in addr.get(s, {}).items() if t != row}
        if not ts:
            own = row in addr.get(s, {})
            shp = nohome_shape(nohome, s) if not own and nohome else None
            if shp is not None:   # (N1_TOOLS3) a booked no-home copy: graded against its booked shape
                if shp.startswith('addr:'):
                    t = int(shp[5:], 16); st, body = compare(s, t)
                    if st == 'EQ':   # the masked fields: each relocation bound at exactly one address must reach it
                        r = rd(t, len(body))
                        for o, n, ty in relocs(sec):
                            if not (a0 <= o < a1): continue   # TU-local names are in no table, so they are never checked
                            want = btab.get(n, set()) | ctab.get(n, set())
                            if s not in nohome and '?A0x' in n and not want: want = {x for m in (btab, ctab) for k_, v_ in m.items() if '?A0x' in k_ and ANON_TOKEN.sub('?A0x@', k_) == ANON_TOKEN.sub('?A0x@', n) for x in v_}
                            if len(want) == 1 and target_of(ty, t, o - a0, r, body) not in want: st = 'NEQ'
                    v = 'NOHOME_' + st
                    lines.append(dict(status=v, address=f'{t:08x}', sources='nohome', kind=k, size=a1 - a0, leafref=lr, reach=rc, symbol=s,
                                      verdict=v, catalog_len=str(cat.get(f'{t:08x}', '-'))))
                else:
                    lines.append(dict(status='NOHOME_BOOKED', address='-', sources=shp or '-', kind=k, size=a1 - a0, leafref=lr, reach=rc,
                                      symbol=s, verdict='NOHOME_BOOKED', catalog_len='-'))
                continue
            lines.append(dict(status='SELF' if own else 'NOADDR', address='-', sources='-', kind=k, size=a1 - a0, leafref=lr, reach=rc, symbol=s,
                              verdict='SELF' if own else 'NOADDR', catalog_len='-'))
            continue
        auth = {t for t, srcs in ts.items() if srcs & {'a', 'a2', 'o'}}
        sts = {t: (results.get((s, t)) or compare(s, t)[0]) for t in ts}
        # one verdict per copy: the grader-mapped address(es) decide; otherwise any EQ table address wins (a COMDAT has one retail
        # address, so the other table addresses are stand-in / mis-graded bindings); otherwise NEQ, or NEQ_AMBIG over several
        pool = auth or set(ts)
        vs = {sts[t] for t in pool}
        if 'EQ' in vs and auth and vs == {'EQ'}: verdict = 'EQ'
        elif 'EQ' in vs and not auth: verdict = 'EQ' if len(pool) == 1 else 'EQ_AMBIG'
        elif auth: verdict = 'NEQ' if 'NEQ' in vs else sorted(vs)[0]
        elif vs == {'NOREAD'}: verdict = 'NOREAD'
        else: verdict = 'NEQ' if len(pool) == 1 else 'NEQ_AMBIG'
        for t in sorted(ts):
            st = sts[t]
            if auth and t not in auth: st = f'ADDR_CONFLICT({st})'
            lines.append(dict(status=st, address=f'{t:08x}', sources=','.join(sorted(ts[t])), kind=k, size=a1 - a0, leafref=lr, reach=rc,
                              symbol=s, verdict=verdict, catalog_len=str(cat.get(f'{t:08x}', '-'))))
    return dict(leaf=leafsym, leaf_ok=leaf_ok, leaf_note='; '.join(note), lines=lines)

FIELDS = ('verdict', 'status', 'address', 'sources', 'kind', 'size', 'catalog_len', 'leafref', 'reach', 'symbol')

def main():
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    opt = {x.split('=', 1)[0]: (x.split('=', 1)[1] if '=' in x else True) for x in sys.argv[1:] if x.startswith('--')}
    if len(a) != 2: sys.exit(__doc__)
    res = check(a[0], a[1], leaf=opt.get('--leaf'), funclet=bool(opt.get('--funclet')), use_leaf_relocs=not opt.get('--no-leaf-relocs'),
                row_length=int(opt['--row-length']) if opt.get('--row-length') else None,
                overrides={l.split('\t')[0]: int(l.split('\t')[1], 16) for l in open(opt['--addrs']).read().splitlines() if '\t' in l}
                if opt.get('--addrs') else None, merge_anon=bool(opt.get('--merge-anon')), fold_eg=bool(opt.get('--fold-eg')),
                nohome={q[0]: (q[1] if len(q) > 1 else '-') for q in (l.split('\t') for l in open(opt['--nohome']).read().splitlines()) if q[0] and q[0] != 'symbol'}
                if opt.get('--nohome') else None, reach_vtables=bool(opt.get('--reach-vtables')),
                reach_stop=[l for l in open(opt['--reach-stop']).read().splitlines() if l] if opt.get('--reach-stop') else None, class_tables=bool(opt.get('--class-tables')))
    print(f'# leaf {res["leaf"]}  source_a={"yes" if res["leaf_ok"] else "no"}  {res["leaf_note"]}')
    for l in res['lines']:
        if opt.get('--tsv'): print('\t'.join(str(l[f]) for f in FIELDS))
        else: print(f'{l["verdict"]:<9} {l["status"]:<18} {l["address"]:>8} {l["sources"]:<8} {l["kind"]:<8} {l["size"]:>5} leaf={l["leafref"]} reach={l["reach"]} {l["symbol"]}')

if __name__ == '__main__':
    main()
