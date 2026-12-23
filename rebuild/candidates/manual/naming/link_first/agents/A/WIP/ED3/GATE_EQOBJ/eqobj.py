#!/usr/bin/env python3
"""eqobj.py : gate step 4b for the landed includers of a replaced shared header that are not rows of the kit and whose text differs under the kit's headers (2026-12-23, ED3).

  eqobj.py gate EQROWS EQUIV KITROWS OLDINC NEWINC OUT   every row of EQROWS (the includers the gate found) is equal in text (no line in EQUIV), a kit row, or compiled
                                here twice, with OLDINC (HEAD's include tree) and with NEWINC (the kit's), the same source path, flags and toolset, and the two objects
                                are the same. Refused (exit 1): a difference, a failing compile, a timeout, a missing object, a row whose TEST text differs, a row
                                that compiles another row's file which the kit changes, a line in EQUIV that is no plain `src DIFF`.
                                OUT/EQOBJ.tsv has a line per compiled row, OUT/EQOBJ_rows.txt the rows that passed by their objects. Last line: the counts.
  eqobj.py cmp A.obj B.obj      the comparison alone

The same object means: the same sections in the same order (all but .debug*): name, characteristics, size, bytes (addends stand in them), COMDAT selection and the section it is
associated with, every relocation (offset, type, target); and the same symbols (name, storage class, type, section, value). A target is a symbol with all its
attributes, not a name alone. The time stamp, the `.file` record and debug sections are not read. A .sxdata section is read as the symbols it names.
Only the names of `$L<number>` labels (static, defined) may differ, through one map that is one-to-one over the whole object: a label is paired by its place, and the
relocations are compared under that map. Nothing else may be renumbered. ?A0x hashes are compared as they are, because both objects come from one path."""
import collections, os, re, struct, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
LAB = re.compile(r'\$L\d+'); SKIP = ('.debug',)
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.environ.get('FABLE_ROOT', os.getcwd())

def read(p):
    """(sections, symbols by index) of a COFF object; raises on a truncated file"""
    d = open(p, 'rb').read(); _, nsec, _, ps, ns, opt, _ = struct.unpack_from('<HHIIIHH', d, 0); st = ps + 18 * ns; secs = []; syms = {}
    def nm(b): return b.rstrip(b'\0').decode('latin1') if b[:4] != b'\0\0\0\0' else d[st + struct.unpack('<I', b[4:])[0]:d.index(b'\0', st + struct.unpack('<I', b[4:])[0])].decode('latin1')
    for i in range(nsec):
        o = 20 + opt + 40 * i; n = d[o:o + 8].rstrip(b'\0').decode('latin1'); _, _, sz, rp, pr, _, nr, _, ch = struct.unpack_from('<IIIIIIHHI', d, o + 8)
        if n[:1] == '/' and n[1:].isdigit(): e = st + int(n[1:]); n = d[e:d.index(b'\0', e)].decode('latin1')
        if ch & 0x01000000: raise ValueError('extended relocation count in section %d' % (i + 1))
        raw = d[rp:rp + sz] if rp else b''
        if rp and len(raw) != sz: raise ValueError('section %d is cut short' % (i + 1))
        secs.append(dict(name=n, ch=ch, size=sz, raw=raw, rel=[struct.unpack_from('<IIH', d, pr + 10 * k) for k in range(nr)], sel=0, assoc=0))
    i = 0
    while i < ns:
        o = ps + 18 * i; val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', d, o + 8); n = nm(d[o:o + 8])
        syms[i] = dict(name=n, value=val, sec=sec, typ=typ, cls=cls, aux=aux)
        if cls == 3 and aux >= 1 and sec > 0 and val == 0 and n == secs[sec - 1]['name']: secs[sec - 1]['assoc'], secs[sec - 1]['sel'] = struct.unpack_from('<HB', d, o + 18 + 12)
        i += 1 + aux
    return secs, syms

def compare(a, b):
    """the reasons why the two objects are not the same; [] when they are"""
    (sa, ya), (sb, yb) = read(a), read(b); bad = []
    def places(secs):
        out, k = {0: 'undefined', -1: 'absolute', -2: 'debug'}, 0
        for i, s in enumerate(secs, 1):
            if s['name'].startswith(SKIP): out[i] = 'debug'
            else: out[i] = k; k += 1
        return out
    pa, pb = places(sa), places(sb)
    def use(y): return not (y['cls'] == 103 or y['name'] in ('.file', '@comp.id'))
    def lab(y, p): return y['cls'] == 3 and isinstance(p.get(y['sec']), int) and LAB.fullmatch(y['name'])
    def by_place(ys, p):
        d = collections.defaultdict(list)
        for y in ys.values():
            if lab(y, p): d[(p[y['sec']], y['value'], y['typ'])].append(y['name'])
        return d
    la, lb = by_place(ya, pa), by_place(yb, pb); m = {}; num = lambda n: int(n[2:])
    for k in set(la) | set(lb):
        x, y = sorted(la.get(k, []), key=num), sorted(lb.get(k, []), key=num)
        if len(x) != len(y): bad.append('labels at section %d +0x%x: %d and %d' % (k[0], k[1], len(x), len(y))); continue
        for s, t in zip(x, y):
            if m.setdefault(s, t) != t: bad.append('label map: %s stands for %s and %s' % (s, m[s], t))
    inv = collections.defaultdict(set)
    for s, t in m.items(): inv[t].add(s)
    bad += ['label map: %s is the target of %s' % (t, ' '.join(sorted(s))) for t, s in inv.items() if len(s) > 1]
    def key(y, p, first):
        n = y['name']; n = m.get(n, n) if first and lab(y, p) else n
        return (n, y['cls'], y['typ'], p.get(y['sec'], y['sec']), y['value'] if y['sec'] != 0 or y['cls'] != 105 else 0)
    ta, tb = (collections.Counter(key(y, p, f) for y in ys.values() if use(y) and p.get(y['sec']) != 'debug') for ys, p, f in ((ya, pa, 1), (yb, pb, 0)))
    bad += ['symbol only in the first: %s' % (k,) for k in list((ta - tb))[:5]] + ['symbol only in the second: %s' % (k,) for k in list((tb - ta))[:5]]
    ca, cb = ([s for s in x if not s['name'].startswith(SKIP)] for x in (sa, sb))
    if len(ca) != len(cb): return bad + ['%d and %d sections' % (len(ca), len(cb))]
    def rels(s, ys, p, f): return [(o, t, key(ys[i], p, f) if i in ys else ('no symbol', i)) for o, i, t in s['rel']]
    def raw(s, ys, p, f):
        if s['name'] == '.sxdata' and s['size'] % 4 == 0 and not s['rel']: return [key(ys[i], p, f) if i in ys else ('no symbol', i) for (i,) in struct.iter_unpack('<I', s['raw'])]
        return s['raw']
    for i, (x, y) in enumerate(zip(ca, cb)):
        at = 'section %d %s' % (i, x['name'])
        for f in ('name', 'ch', 'size', 'sel'):
            if x[f] != y[f]: bad.append('%s: %s %s and %s' % (at, {'ch': 'characteristics', 'sel': 'selection'}.get(f, f), x[f], y[f]))
        if x['sel'] == 5 and pa.get(x['assoc'], x['assoc']) != pb.get(y['assoc'], y['assoc']): bad.append(at + ': associated with another section')
        if raw(x, ya, pa, 1) != raw(y, yb, pb, 0): bad.append(at + ': other bytes')
        r, q = rels(x, ya, pa, 1), rels(y, yb, pb, 0)
        if r != q: bad.append('%s: relocations: %s' % (at, next(('%s and %s' % z for z in zip(r, q) if z[0] != z[1]), '%d and %d' % (len(r), len(q)))))
    return bad

def verdict(rows, equiv, kit, thin, compiled):
    """({row: reason} refused, [rows to compile], counts). equiv: the lines of EQUIV.tsv; thin: rows that compile a file the kit changes; compiled: row -> reasons, or None before"""
    diff = collections.defaultdict(set); no = {}
    for q in equiv: diff[q[0]].add((q[1], q[2], q[3] if len(q) > 3 else ''))
    for a in sorted(set(diff) - set(rows)): no[a] = 'in EQUIV.tsv, not among the includers'
    todo = []
    for a in rows:
        if a in kit or a not in diff: continue
        if a in thin: no[a] = 'compiles a file the kit changes, and is no row of the kit'
        elif any(k == 'test' for k, _, _ in diff[a]): no[a] = 'its test reads the changed header, and it is no row of the kit'
        elif diff[a] != {('src', 'DIFF', '')}: no[a] = 'not a plain difference of the source: %s' % sorted(diff[a])
        else: todo.append(a)
    if compiled is None: return no, todo, None
    for a in todo:
        if a not in compiled: no[a] = 'not compared'
        elif compiled[a]: no[a] = '; '.join(compiled[a][:3])
    kitn = sum(a in kit for a in rows); same = sum(a not in kit and a not in diff for a in rows); obj = sum(a not in no for a in todo)
    return no, todo, (same, obj, kitn, len(rows))

def gate(eqrows, equiv, kitrows, oldinc, newinc, out, jobs=2):
    t0 = time.time(); sys.path.insert(0, os.path.join(ROOT, 'tools', 'decomp_pipeline')); import naming_status as NS, verify_and_land as V
    T = int(os.environ.get('C32X_CC_TIMEOUT', '150'))
    def run_tool(exe, args, e, _t=T):
        c = ([V.WINE] if V.WINE else []) + [str(exe)] + V.tool_args(args)
        try: return subprocess.run(c, capture_output=True, text=True, errors='replace', env=e, timeout=_t)
        except subprocess.TimeoutExpired: return subprocess.CompletedProcess(c, 124, '', 'TIMEOUT after %d s' % _t)
    V.run_tool = run_tool; ent = NS.landed_rows(); rows = sorted(set(open(eqrows).read().split())); kit = set(open(kitrows).read().lower().split())
    eq = [l.split('\t') for l in open(equiv).read().splitlines() if l.strip()]
    st = subprocess.run(['git', 'status', '--porcelain', '--', 'rebuild/src/compiled', 'rebuild/tests'], capture_output=True, text=True, cwd=ROOT, check=True).stdout.splitlines()
    ch = {l[3:].split(' -> ')[-1].strip('"') for l in st}; thin = set()
    for p in ch:
        if p.startswith('rebuild/src/compiled/'): thin |= {x.lower() for x in NS.includers_of(p[len('rebuild/src/compiled/'):], ent)}
    thin |= {a for a, kv in ent.items() if 'rebuild/src/compiled/' + kv['Source'] in ch}   # its own file changed: a kit row, or refused
    _, todo, _ = verdict(rows, eq, kit, thin, None); D = os.path.join(out, 'eqobj'); os.makedirs(D, exist_ok=True)
    old, new = os.path.abspath(oldinc), os.path.abspath(newinc); here = os.path.join(ROOT, 'rebuild', 'include')
    for x in ('src', 'tests'):   # `#include "../src/compiled/..."` is read from the include tree; the files are the same ones for both (thin, above)
        q = os.path.join(os.path.dirname(old), x)
        if not os.path.exists(q): os.symlink(os.path.join(ROOT, 'rebuild', x), q)
    def flags(kv): return V.BASE_FLAGS + [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
    env = {}
    for ts in sorted({ent[a].get('Compiler', '') for a in todo}):   # the toolset is a module state: one environment and one cl per toolset, made before the threads start
        V.use_toolset(ts); e = V.toolset_env(V.env()); w = V.wpath(here); assert w in e['INCLUDE'].split(';'), 'rebuild/include is not in INCLUDE'
        env[ts] = (V.CL_EXE, [{**e, 'INCLUDE': ';'.join(V.wpath(t) if x == w else x for x in e['INCLUDE'].split(';'))} for t in (old, new)])
    def one(a):
        kv = ent[a]; exe, es = env[kv.get('Compiler', '')]; src = os.path.join(ROOT, 'rebuild', 'src', 'compiled', kv['Source']); objs = []
        for tag, e in zip(('head', 'kit'), es):
            o = os.path.join(D, a + '.' + tag + '.obj'); objs.append(o)
            if os.path.exists(o): os.remove(o)
            fl = flags(kv); r = V.run_tool(exe, ['/nologo', '/c'] + fl + V.row_defines(fl) + ['/Fo' + o, src], e)
            if r.returncode or not os.path.exists(o): return a, ['no object with the %s headers: rc %d %s' % (tag, r.returncode, (re.findall(r'[^\n]*(?:error|TIMEOUT)[^\n]*', r.stdout + r.stderr) or [''])[0][:200])]
        try: why = compare(*objs)
        except Exception as x: why = ['not read: %s %s' % (type(x).__name__, x)]
        if not why: [os.remove(o) for o in objs]
        return a, why
    with ThreadPoolExecutor(jobs) as ex: done = dict(ex.map(one, todo))
    no, _, (same, obj, kitn, n) = verdict(rows, eq, kit, thin, done)
    open(os.path.join(out, 'EQOBJ.tsv'), 'w').write('address\tresult\treason\n' + ''.join('%s\t%s\t%s\n' % (a, 'refused' if a in no else 'same object', no.get(a, '')) for a in sorted(set(todo) | set(no))))
    open(os.path.join(out, 'EQOBJ_rows.txt'), 'w').write(''.join(a + '\n' for a in todo if a not in no))
    for a in sorted(no)[:40]: print('REFUSED', a, no[a][:300])
    print('eqobj: equal in text %d + equal objects %d + kit rows %d = %d of %d includers, %d refused, %d s' % (same, obj, kitn, same + obj + kitn, n, len(no), time.time() - t0))
    return 0 if not no and same + obj + kitn == n else 1

if __name__ == '__main__':
    if len(sys.argv) == 8 and sys.argv[1] == 'gate': sys.exit(gate(*sys.argv[2:]))
    if len(sys.argv) == 4 and sys.argv[1] == 'cmp':
        w = compare(*sys.argv[2:]); print('\n'.join(w[:20] + ['EQOBJ ' + ('DIFFERENT' if w else 'SAME')])); sys.exit(bool(w))
    sys.exit(__doc__)
