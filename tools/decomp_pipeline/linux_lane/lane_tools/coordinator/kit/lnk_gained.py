#!/usr/bin/env python3
"""lnk_gained.py NEW_LOG HEAD_LOG [OPTION_S.tsv [EXCUSED_SYMBOLS.txt]] [--new-objs=FILE --head-objs=FILE] : (tools02f, S2_SUBDEF-4; kit/land_check.sh steps 7 and 7b) what a link gained over its
baseline in LNK2005 terms. Prints one line per LNK2005 symbol of NEW_LOG that HEAD_LOG lacks (the symbol), and, for a symbol both logs
list, one line per definer object NEW_LOG names for it that HEAD_LOG does not (`symbol<TAB>+object`). A link that adds a copy to a clash the
baseline already had is a gain too: comparing symbols alone read "0 gained" there (S2_SUBDEF on GetSubDef<CMazeBattleDef> and
GetSubDef<CTavernGameCoinBaseDef>). An LNK2005 line names two objects, the one reporting and the one `already defined in`; both are
definers. Objects are compared by basename, lowercase, and an Option S thin row's object counts as its parent's (OPTION_S.tsv thin parent),
so link sets that hold one object per unit compare with baselines that held each row's own object.
EXCUSED_SYMBOLS.txt (step 6b's NEXTFIX_SYMBOLS.txt): symbols whose gained definers are identical copies of a NODUPLICATES home whose
selection fix is the kit's next (EXTRA_RULES, S2_SUBDEF-4); their lines go to stderr as `excused` and are not counted.
(N1_TOOLS3, N1_TCP-3) --new-objs / --head-objs (files listing each side's object paths, whitespace-separated): the `already defined in`
object is the first definition the linker read, so a kit that only changes link order (an Option S unit standing in for its parent) moves
it without adding a definer. A definer seen only on the `already defined in` side of the new log (never reporting) is not counted when its
copy of the symbol is pick-any (COMDAT selection 2) and the same unit's object on the HEAD side defines the symbol too; it goes to stderr
as `moved`. A strong first definer, or a pick-any one whose unit did not define the symbol at HEAD, still counts. Without the object lists
the log-only reading above is unchanged."""
import os, re, struct, sys
# (N4_TOOLS1, N3 S1_01) a library member is a definer too, and a C symbol has no parenthesised decorated name: the line
#   `LIBC.lib(onexit.obj) : error LNK2005: _atexit already defined in 004012bc.obj` matched neither part, so a row-v-library clash read as 0 gained
OBJ = r'(?:.*[\\/])?([^\\/ ()]+?\.lib\([^()]+?\)|[^\\/ ]+?)(?:\.obj)?'
R = re.compile(r'^' + OBJ + r' : error LNK2005: (?:.*\(([^()\s]+)\)|"?([^\s"()]+)"?) already defined in ' + OBJ + r'\s*$')
opt = {a.split('=', 1)[0]: a.split('=', 1)[1] for a in sys.argv[1:] if a.startswith('--') and '=' in a}
argv = [a for a in sys.argv[1:] if not a.startswith('--')]
par = {}
if len(argv) > 2 and os.path.exists(argv[2]):
    for l in open(argv[2]).read().splitlines()[1:]:
        q = l.split('\t')
        if len(q) > 1 and q[0]: par[q[0].lower()] = q[1].lower()
def key(x):   # through every step (account B, 2026-12-23): a funclet row includes its parent's file, and the parent can be a thin row itself
    x = x.lower(); seen = {x}
    while x in par and par[x] not in seen: x = par[x]; seen.add(x)
    return x
def read(p):
    d = {}; rep = {}
    for l in open(p, errors='replace'):
        m = R.match(l.strip())
        if m:
            s = m.group(2) or m.group(3)
            d.setdefault(s, set()).update(key(x) for x in (m.group(1), m.group(4)))
            rep.setdefault(s, set()).add(key(m.group(1)))
    return d, rep
def objs(f):   # unit key -> object paths of one link side
    o = {}
    for p in (open(f).read().split() if f and os.path.exists(f) else []):
        o.setdefault(key(os.path.basename(p)[:-4] if p.lower().endswith('.obj') else os.path.basename(p)), []).append(p)
    return o
_def = {}
def defines(path, want):
    """None if the object does not define `want` (external, in a section); else its COMDAT selection (0 for a plain section)."""
    if (path, want) in _def: return _def[(path, want)]
    d = open(path, 'rb').read(); _, nsec, _, symp, nsym, optl, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18
    flags = [struct.unpack_from('<I', d, 20 + optl + k * 40 + 36)[0] for k in range(nsec)]
    def nm(o):
        r = d[o:o + 8]
        if r[:4] == b'\0\0\0\0':
            off = struct.unpack_from('<I', r, 4)[0]; e = d.index(b'\0', strt + off); return d[strt + off:e].decode('latin1')
        return r.rstrip(b'\0').decode('latin1')
    sel = {}; hit = None; i = 0
    while i < nsym:
        o = symp + i * 18; name = nm(o); val, sec, typ, cls, naux = struct.unpack_from('<IhHBB', d, o + 8)
        if cls == 3 and naux and val == 0 and sec > 0 and name.startswith('.'): sel.setdefault(sec, d[o + 18 + 14])
        if name == want and sec > 0 and cls == 2: hit = sec
        i += 1 + naux
    r = None if hit is None else (sel.get(hit, 0) if flags[hit - 1] & 0x1000 else 0)
    _def[(path, want)] = r; return r
ex = set(open(argv[3]).read().split()) if len(argv) > 3 and os.path.exists(argv[3]) else set()
(n, nrep), (h, hrep) = read(argv[0]), read(argv[1])
no, ho = objs(opt.get('--new-objs')), objs(opt.get('--head-objs'))
def moved(s, x):
    """x is a first definer only (never reports s in the new log), its copy is pick-any, and its unit defined s at HEAD."""
    if not no or x in nrep.get(s, ()): return False
    sels = [defines(p, s) for p in no.get(x, [])]
    if not sels or any(v != 2 for v in sels if v is not None) or all(v is None for v in sels): return False
    return any(defines(p, s) is not None for p in ho.get(x, []))
for s in sorted(n):
    if s not in h: out = [s]
    else:
        out = []
        for x in sorted(n[s] - h[s]):
            if moved(s, x): print('moved (first pick-any copy; its unit defined the symbol at HEAD) %s\t+%s' % (s, x), file=sys.stderr)
            else: out.append('%s\t+%s' % (s, x))
    for l in out: print(('excused (HOME_FIX_NEXT) ' + l) if s in ex else l, file=sys.stderr if s in ex else sys.stdout)
