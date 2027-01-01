#!/usr/bin/env python3
"""lmap.py head.obj new.obj [MAP.tsv] : print `old new` lines mapping each compiler-local $L label of HEAD to the new object's $L label at the same
place (storage class 3), for labels whose names differ. Used to build RENAME.tsv lines for renumbered jump-table labels.
(tools02f, PLAN3 G06-1) The place is (section key, value). A section's key is the external its COMDAT defines at value 0 (its leaf),
an associative COMDAT (selection 5, EH / unwind data) takes the key of the section it follows, and only a section with neither is keyed
by its index. Keying by the index alone mapped nothing once a port adds sections before the leaf (an Option S unit merge, 0x0074B2B0).
(P3 tools patch, coordinator ruling 2026-12-18 "key $L maps by the full mangled symbol") A leaf key is the leaf's full mangled symbol. With
MAP.tsv (the kit's rename map: `old new` in the first two columns, an `old` header line, `$L` lines and lines naming no leaf ignored) each
HEAD leaf is read under its new spelling first, so a self respell (the leaf's own name changes) still pairs its jump-table labels with the
new object's; before this the HEAD key named the old leaf and no label of a renamed leaf was mapped (0x00548790).
(2026-12-22, NE2_STREAMER_1) --tables also maps the `$T` labels (EH tables in .xdata$x), which a changed header renumbers with the `$L` ones
(0x00C491E0: all by 218). A `$T` place is (section key, section name, value). land_check step 7c uses it; objeq_rename then proves each
label's place, the section bytes and every relocation, so a wrong pair stops there.
(B, 2026-12-23) A `goto` label of the source stands as `$<identifier>$<number>` and is renumbered the same way (0x00689DF0: `$notRedefined$4401`,
then 4410). It is mapped by its place like a `$L` label, and only to a label with the same identifier. Only a plain static symbol (storage class 3,
type 0) in a code section counts: an external, a static function or a datum with such a name is a real symbol and is never mapped. Two labels with
one identifier at one place are left out.
(A / ED7, 2027-01-01) Two more cases, both first met when a static of ImeUi.cpp went into the file of its caller (0x00CB2F80, 0x00CB4340). Nothing else is mapped differently.
 - A section that defines no external but one static function at value 0 is keyed by that function's name. Keyed by its index, the jump table labels of a static function
   were lost as soon as the unit got more sections. The external comes first where a section has one.
 - `$T` of a table in a data section other than .xdata$x (the __try table of a function: -1, filter, handler). Its place is the field of the code that holds its address. It is mapped only when both tables are the same: length, bytes, and every relocation (offset, type, and the place its target stands at)."""
import sys, os, re, struct
GOTO = re.compile(r'\$([A-Za-z_]\w*)\$\d+')   # `$name$123`; `$L123`, `$T123` and `$SG123` have one dollar sign
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))   # coordinator/objeq_rename.py (shared kit tools)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))   # a kit's own tools/ copy
from objeq_rename import coff
def assoc(p):
    # section number -> associated section number, from the section-definition aux records of selection 5
    d = open(p, 'rb').read(); _, nsec, _, psym, nsym, _, _ = struct.unpack_from('<HHIIIHH', d, 0); a = {}; i = 0
    while i < nsym:
        o = psym + 18 * i; sec, cls, naux = struct.unpack_from('<h', d, o + 12)[0], d[o + 16], d[o + 17]
        if cls == 3 and naux == 1 and sec > 0 and struct.unpack_from('<I', d, o + 8)[0] == 0:
            num, sel = struct.unpack_from('<HB', d, o + 18 + 12)
            if sel == 5: a[sec] = num
        i += 1 + naux
    return a
def rename_map(p):
    # old -> new of a rename map file; `$L` lines (compiler-local labels), `$name$123` lines (goto labels) and the header are not leaf renames
    m = {}
    for l in open(p, encoding='utf-8', errors='replace').read().splitlines():
        q = l.split('\t')
        if len(q) < 2 or not q[0] or not q[1] or q[0] == 'old' or q[0].startswith(('$L', '$T')) or GOTO.fullmatch(q[0]): continue
        m.setdefault(q[0], q[1])
    return m
def labs(p, ren=None, tables=False):
    secs, syms = coff(p); a = assoc(p); leaf = {}; static = {}; ren = ren or {}
    for s in syms.values():
        if s['sec'] > 0 and s['cls'] == 2 and s['value'] == 0 and not s['name'].startswith(('$', '.')): leaf.setdefault(s['sec'], s['name'])
    for s in syms.values():                         # a static function stands for its section where no external does
        if s['sec'] > 0 and s['cls'] == 3 and s['typ'] == 0x20 and s['value'] == 0 and s['sec'] not in leaf and s['sec'] not in a and not s['name'].startswith(('$', '.')): static.setdefault(s['sec'], set()).add(s['name'])
    for k, v in static.items():
        if len(v) == 1: leaf[k] = min(v)
    def key(k):
        seen = set()
        while k in a and k not in leaf and k not in seen: seen.add(k); k = a[k]
        return ('leaf', ren.get(leaf[k], leaf[k])) if k in leaf else ('index', k)
    d, twice = {}, set()
    for s in syms.values():
        g = GOTO.fullmatch(s['name'])
        if g:
            if s['cls'] == 3 and s['typ'] == 0 and s['sec'] > 0 and secs[s['sec'] - 1]['ch'] & 0x20:   # IMAGE_SCN_CNT_CODE
                k = (key(s['sec']), 'goto ' + g[1], s['value'])
                if k in d: twice.add(k)
                d[k] = s['name']
        elif s['name'].startswith('$L') and s['cls'] == 3: d[(key(s['sec']), s['value'])] = s['name']
        elif tables and s['name'].startswith('$T') and s['cls'] == 3 and s['sec'] > 0: d[(key(s['sec']), secs[s['sec'] - 1]['name'], s['value'])] = s['name']
    for k in twice: del d[k]
    # the `$T` tables in data sections, by the code field that holds their address; the value is (name, what the table holds)
    t = {}; ends = {}
    for s in syms.values():
        if s['sec'] > 0 and not s['name'].startswith('.'): ends.setdefault(s['sec'], set()).add(s['value'])
    for i, sec in enumerate(secs, 1):
        if not sec['ch'] & 0x20 or i not in leaf: continue
        for o, x, ty in sec['rel']:
            s = syms[x]; k = s['sec']
            if not s['name'].startswith('$T') or s['cls'] != 3 or k <= 0 or k in leaf or secs[k - 1]['ch'] & 0x20 or secs[k - 1]['name'].startswith('.xdata'): continue   # .xdata$x is --tables' part
            v, e = s['value'], min([y for y in ends[k] if y > s['value']] + [len(secs[k - 1]['raw'])])
            rel = [(ro - v, rt, key(syms[rx]['sec']) if syms[rx]['sec'] > 0 else syms[rx]['name'], syms[rx]['value']) for ro, rx, rt in secs[k - 1]['rel'] if v <= ro < e]
            t[('table', key(i), o, ty)] = (s['name'], (bytes(secs[k - 1]['raw'][v:e]), rel))
    return d, t
def lmap(head, new, mapfile=None, tables=False):
    """[(head label, new label)] for labels at the same (leaf key, value) whose names differ; HEAD leaf keys read through mapfile"""
    (h, ht), (n, nt) = labs(head, rename_map(mapfile) if mapfile else None, tables), labs(new, None, tables)
    L = [(v, n[k]) for k, v in sorted(h.items(), key=lambda kv: (str(kv[0]), kv[1])) if k in n and n[k] != v]
    P = {}
    for k, (v, w) in ht.items():
        if k in nt: P.setdefault(v, set()).add(nt[k][0] if nt[k][1] == w else None)
        else: P.setdefault(v, set()).add(None)
    done = {v for v, _ in L}                         # one new label at every place, and the same table: else no pair
    return L + [(v, min(w)) for v, w in sorted(P.items()) if v not in done and len(w) == 1 and None not in w and min(w) != v]
if __name__ == '__main__':
    tables = '--tables' in sys.argv; sys.argv = [x for x in sys.argv if x != '--tables']
    if len(sys.argv) not in (3, 4): sys.exit(__doc__)
    for v, w in lmap(sys.argv[1], sys.argv[2], sys.argv[3] if len(sys.argv) == 4 else None, tables): print(f'{v}\t{w}')
