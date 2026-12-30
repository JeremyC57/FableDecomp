#!/usr/bin/env python3
"""shared_gates.py: the gate exceptions of RULINGS Q4 / Q1 as shared, machine-checked gates (advisor tools01, 2026-12-15), for
lane_tools/coordinator/land_check.py (patch land_check.patch) and kit land_check.sh scripts alike. Run from the repo root.

  shared_gates.py comdat_cmp <symbol> <obj_a> <obj_b>
        IDENTICAL (exit 0) when both objects define the COMDAT <symbol> with the same selection, size, raw bytes and relocations
        (offset, type, target symbol name; ?A0x hashes normalised), else DIFFERENT (exit 1) with the first difference.
  shared_gates.py pkdebt <PK_DEBT.tsv> <row> <symbol> <row_obj> <emitter_obj_dir> [T3_PORT_QUEUE.tsv]
        A1.3: a gained NEQ pick-any copy of <symbol> in <row>'s object is booked debt (exit 0, `PK_DEBT_OK`) only when all hold:
          1. PK_DEBT.tsv has the line `row symbol emitter`;
          2. comdat_cmp IDENTICAL against <emitter_obj_dir>/<emitter>.obj (the emitter's HEAD object, compiled by the caller);
          3. T3_PORT_QUEUE.tsv has a `pick-any debt (copy)` line whose text names <symbol> (its booking) and lists <row> as an
             emitter, or a line added by the kit (T3_ADD.tsv) that does.
        Else exit 1 with the condition that failed.
  shared_gates.py linkorder <T3_PORT_QUEUE.tsv> [ORDER.txt|-] [--baseline LINKORDER_BASELINE.tsv] [--write-baseline FILE]
        A1.5: for every `pick-any debt (copy)` line, the home row (column `address`) must come before every emitter row it lists in
        the final link order (ORDER.txt: one row address per line, link order; default: the catalog's entry order in
        rebuild/build_candidates.ps1, which is the order the build links the row objects). Exit 1 on any violation; a home row
        that is not a landed row (no catalog entry) is listed as a note. With --baseline, only (home, emitter) pairs not in the
        baseline fail (the pairs found at 2026-12-15 HEAD are booked there and queued); --write-baseline writes today's pairs.
"""
import sys, os, re, struct

AN = re.compile(r"\?A0x[0-9a-f]{8}")
def N(s): return AN.sub("?A0x", s)

def coff(path):
    d = open(path, 'rb').read()
    mach, nsec, _, psym, nsym, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); strtab = psym + 18 * nsym
    def name8(b):
        if b[:4] == b'\0\0\0\0':
            o = struct.unpack_from('<I', b, 4)[0]; e = d.index(b'\0', strtab + o); return d[strtab + o:e].decode('latin1')
        return b.rstrip(b'\0').decode('latin1')
    secs = []
    for i in range(nsec):
        o = 20 + opt + 40 * i; vsz, va, rsz, rptr, preloc, plin, nrel, nlin, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        secs.append(dict(name=d[o:o + 8].rstrip(b'\0').decode('latin1'), ch=ch, raw=d[rptr:rptr + rsz] if rptr else b'', size=rsz,
                         rel=[struct.unpack_from('<IIH', d, preloc + 10 * k) for k in range(nrel)], sel=None))
    syms = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        nm = name8(d[o:o + 8]); syms[i] = dict(name=nm, value=val, sec=sec, cls=cls, typ=typ)
        if cls == 3 and naux and val == 0 and 0 < sec <= nsec and nm.startswith('.'):   # section definition aux: COMDAT selection
            a = psym + 18 * (i + 1); secs[sec - 1]['sel'] = d[a + 14]
        i += 1 + naux
    return secs, syms

def comdat(path, sym):
    secs, syms = coff(path)
    hits = [s for s in syms.values() if N(s['name']) == N(sym) and s['sec'] > 0]
    if len(hits) != 1: return None, f'{len(hits)} definitions of the symbol in {os.path.basename(path)}'
    s = secs[hits[0]['sec'] - 1]
    if not s['ch'] & 0x1000: return None, f'{os.path.basename(path)} defines it outside a COMDAT section'
    rel = tuple((off, ty, N(syms[si]['name']) if si in syms else f'#{si}') for off, si, ty in s['rel'])
    return dict(sel=s['sel'], size=s['size'], raw=s['raw'], rel=rel, ch=s['ch']), ''

def comdat_cmp(sym, a, b, quiet=False):
    x, wa = comdat(a, sym); y, wb = comdat(b, sym)
    if x is None or y is None: why = wa or wb
    elif x['sel'] != y['sel']: why = f'COMDAT selection {x["sel"]} v {y["sel"]}'
    elif x['size'] != y['size']: why = f'size {x["size"]} v {y["size"]}'
    elif x['raw'] != y['raw']: why = 'raw bytes differ'
    elif x['rel'] != y['rel']: why = 'relocations differ: ' + '; '.join(f'+{p[0]:x} {p[2][:50]} v {q[2][:50]}' for p, q in zip(x['rel'], y['rel']) if p != q)[:300]
    else: why = ''
    if not quiet: print(('IDENTICAL' if not why else 'DIFFERENT ' + why) + f' {sym[:90]}')
    return not why, why

def pkdebt(pkd, row, sym, row_obj, emit_dir, t3=None):
    lines = [l.split('\t') for l in open(pkd).read().splitlines()[1:] if l.strip()] if os.path.exists(pkd) else []
    em = [q[2] for q in lines if len(q) > 2 and q[0].lower() == row.lower() and N(q[1]) == N(sym)]
    if not em: print(f'PK_DEBT_FAIL {row} {sym[:80]}: no PK_DEBT.tsv line'); return 1
    o = os.path.join(emit_dir, em[0] + '.obj')
    if not os.path.exists(o): print(f'PK_DEBT_FAIL {row}: the emitter {em[0]} HEAD object {o} is missing'); return 1
    ok, why = comdat_cmp(sym, row_obj, o, quiet=True)
    if not ok: print(f'PK_DEBT_FAIL {row} {sym[:80]}: not object-identical to landed {em[0]}\'s copy ({why})'); return 1
    if t3:
        texts = []
        for f in [t3] + ([os.path.join(os.path.dirname(pkd), 'T3_ADD.tsv')] if os.path.exists(os.path.join(os.path.dirname(pkd), 'T3_ADD.tsv')) else []):
            texts += [l for l in open(f, encoding='utf-8', errors='replace').read().splitlines() if 'pick-any debt' in l]
        if not any(sym in l and row.lower() in l.lower() for l in texts):
            print(f'PK_DEBT_FAIL {row} {sym[:80]}: no T3 `pick-any debt (copy)` line books {row} as an emitter of it'); return 1
    print(f'PK_DEBT_OK {row} {sym[:80]}: IDENTICAL to landed {em[0]}\'s copy' + (', booked in T3' if t3 else '')); return 0

def catalog_order():
    ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
    return [a.lower() for a in re.findall(r"\[pscustomobject\]@\{\r?\n\s*Address = '([0-9a-fA-F]{8})'", ps)]

def linkorder(t3, order=None, base=None, write=None):
    seq = [l.strip().lower() for l in open(order).read().split()] if order and order != '-' else catalog_order()
    known = {tuple(l.split('\t')[:2]) for l in open(base).read().splitlines()[1:]} if base else set(); pairs = []
    pos = {a: i for i, a in enumerate(seq)}; bad = []; notes = []; n = 0
    for l in open(t3, encoding='utf-8', errors='replace').read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) < 4 or q[2] != 'pick-any debt (copy)': continue
        home = q[1].lower().replace('0x', '').zfill(8); n += 1
        m = re.search(r'emitted by \d+ row\(s\): ([0-9a-f ]+)', q[3])
        ems = m.group(1).split() if m else []
        if home not in pos: notes.append(f'{home}: home is no landed row (no catalog entry)'); continue
        late = [e for e in ems if e in pos and pos[e] < pos[home]]; pairs += [(home, e) for e in late]
        new = [e for e in late if (home, e) not in known]
        if new: bad.append(f'{home}: emitters before the home row in link order: {" ".join(new)}')
    if write: open(write, 'w').write('home\temitter\n' + ''.join(f'{h}\t{e}\n' for h, e in sorted(set(pairs))))
    print(f'linkorder: {n} pick-any debt lines; {len(set(pairs))} (home, emitter) pairs with the emitter linked first, {len(set(pairs) & known)} '
          f'in the baseline; {len(bad)} home rows with a new one; {len(notes)} homes not landed')
    for b in bad[:30]: print('  BAD', b)
    for b in notes[:10]: print('  NOTE', b)
    return 1 if bad else 0

if __name__ == '__main__':
    c, v = sys.argv[1], sys.argv[2:]
    if c == 'comdat_cmp': sys.exit(0 if comdat_cmp(*v[:3])[0] else 1)
    if c == 'pkdebt': sys.exit(pkdebt(*v[:5], v[5] if len(v) > 5 else None))
    if c == 'linkorder':
        kw = {k: v[v.index(f) + 1] for k, f in (('base', '--baseline'), ('write', '--write-baseline')) if f in v}
        pos_ = [x for i, x in enumerate(v) if not x.startswith('--') and (i == 0 or not v[i - 1].startswith('--'))]
        sys.exit(linkorder(pos_[0], pos_[1] if len(pos_) > 1 else None, **kw))
    sys.exit(__doc__)
