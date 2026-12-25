#!/usr/bin/env python3
"""text_site.py (PROTOTYPE, not in the repository): TEXT_SITE.tsv (address, offset, head_text, new_symbol) for leafeq.py --text-site KIT ROW EXE HEAD_BINDINGS NEW_BINDINGS NAMES.
One place where HEAD names a text constant (??_C@) and Fable.exe holds a named variable. Accepted only when all of 1-7 hold; everything else is compared as always."""
import os, re, struct
from objeq_rename import N
from leafeq_site import bindings, retail
HEAD = ['address', 'offset', 'head_text', 'new_symbol']
def read(kit):
    p = os.path.join(kit, 'TEXT_SITE.tsv'); L = open(p, encoding='utf-8').read().splitlines(); out, bad = [], []
    if not L or L[0].split('\t') != HEAD: bad.append('TEXT_SITE.tsv: the header is not ' + ', '.join(HEAD))
    for l in L[1:]:
        q = l.split('\t')
        if len(q) != 4 or not re.fullmatch('[0-9a-f]{8}', q[0]) or not re.fullmatch('(0x)?[0-9a-f]+', q[1]) or not q[2] or not q[3]: bad.append('TEXT_SITE.tsv: not a line of four columns: ' + l[:120]); continue
        x = (q[0], int(q[1], 16), N(q[2]), N(q[3]))
        if any(y[:2] == x[:2] for y in out): bad.append('TEXT_SITE.tsv: two lines for %s +0x%x' % x[:2])
        out.append(x)
    return out, bad
def sec_of(o, leaf):
    secs, syms = o; d = [s for s in syms.values() if N(s['name']) == leaf and s['sec'] > 0]
    return secs[d[0]['sec'] - 1]
def accept(kit, row, exe, headb, newb, names, h, n, hl, nl):
    """({offset: (old, new)}, printed lines, errors)"""
    L, bad = read(kit); L = [x for x in L if x[0] == row]
    if bad or not L: return {}, [], bad
    hs, ns = sec_of(h, hl), sec_of(n, nl); hb, nb = bindings(headb), bindings(newb); va = int(row, 16); ok, out = {}, []
    nm = {q[0].lower(): N(q[1]) for q in (l.split('\t') for l in open(names, encoding='utf-8', errors='replace')) if len(q) > 1}
    word = lambda o: '%08x' % struct.unpack('<I', retail(exe, va + o, 4))[0]
    at = lambda s, y, o: [(N(y[i]['name']), t, y[i]) for p, i, t in s['rel'] if p == o]
    listed = {x[1] for x in L}
    for _, o, old, new in L:
        def no(why): bad.append('%s +0x%x %s -> %s: %s' % (row, o, old, new, why))
        a, b = at(hs, h[1], o), at(ns, n[1], o)
        if len(a) != 1 or a[0][0] != old or a[0][1] != 6 or not old.startswith('??_C@') or a[0][2]['sec'] <= 0: no('1: HEAD has no DIR32 to that text constant there'); continue
        if len(b) != 1 or b[0][0] != new or b[0][1] != 6: no('2: the new object has no DIR32 to that name there'); continue
        if hs['raw'][o:o + 4] != bytes(4) or ns['raw'][o:o + 4] != bytes(4): no('2: the field holds an addend'); continue
        if re.match(r'\?\?_C@|__real@|__xmm@|\$', new) or b[0][2]['sec'] != 0 or b[0][2]['cls'] != 2 or b[0][2]['value']: no('3: the new name is no undefined external (a constant of the object itself has no address to check)'); continue
        if len(hb.get(new, ())) != 1 or nb.get(new) != hb[new]: no('4: not exactly one landed address, the same at HEAD and after the kit: %s / %s' % (sorted(hb.get(new, ())), sorted(nb.get(new, ())))); continue
        t = min(hb[new])
        if word(o) != t: no('5: Fable.exe has %s there, the name stands for %s' % (word(o), t)); continue
        if nm.get(t) != new: no('6: NAMES.tsv names %s %s' % (t, nm.get(t))); continue
        rest = {word(p) for p, i, ty in hs['rel'] if N(h[1][i]['name']) == old and p not in listed}
        if len(rest) != 1 or t in rest: no('7: the other places of the text constant in this function have to stand for one other address, they have %s (use a row-wide map line, or list every place)' % sorted(rest)); continue
        ok[o] = (old, new); out.append('LEAFEQ_TEXT_SITE %s +0x%x %s -> %s: Fable.exe %s; the text stays at %s' % (row, o, old, new, t, min(rest)))
    return ok, out, bad
