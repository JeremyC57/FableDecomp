#!/usr/bin/env python3
"""text_site.py : the kit file TEXT_SITE.tsv (address, offset, head_text, new_symbol), for a row where HEAD names a text constant (??_C@) at one place at
which Fable.exe holds a named variable. First: 0x008D7C20 +0x4C, "" that is CCharString::NullChar. leafeq.py --text-site accepts exactly the listed places.
Owner, 2026-12-25: "Yes allow with proven", to the question whether the check may accept a text that becomes a proven named variable, under the eight
conditions of account C's review (naming/link_first/agents/C/state/TEXT_SITE_REVIEW). One text for another text stays refused.
offset is hex, from the start of the row's function. A line is accepted (accept) only when
  1. HEAD's object has one DIR32 there, to exactly head_text, a ??_C@ constant it defines itself, and the field holds no addend;
  2. the new object has one DIR32 there, to exactly new_symbol, and the field holds no addend;
  3. new_symbol is an undefined external of the new object, and no ??_C@, __real@, __xmm@ or $ name;
  4. it has one address in HEAD's reloc_bindings.tsv and the same one after the kit: a binding only the kit adds does not count;
  5. Fable.exe holds that address at the row's address plus offset;
  6. NAMES.tsv at HEAD (naming/status) has new_symbol as the name of the address, and one of the three PDB name sets in ghidra_out has it;
  7. the text stays at other places of the function, and Fable.exe has one other address at all of them (a text used once takes a row-wide map line);
  8. one line per place, every line used (used), the grade is RELOCATION_MATCH before and after (grade), never with leafeq --eh (options).
Everything else is compared by leafeq as always. The builder (naming_batch/respell_batch.py) and the gate (land_check step 7d) use the same functions. Commands:
  options KIT ROW FABLE_EXE HEAD_BINDINGS NEW_BINDINGS NAMES PDB_FOLDER [EH options]   the leafeq options of the row, nothing when the file does not name it
  grade HEAD_GRADE NEW_GRADE                                                           exit 0 only for RELOCATION_MATCH and RELOCATION_MATCH
  used KIT GATE_LOG_FOLDER                                                             every line of the file was used by a row whose comparison passed
No bytes printed."""
import os, re, struct, sys
sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
from objeq_rename import N
from leafeq_site import bindings, retail
from number_symbol import start
FILE, HEAD, DIR32 = 'TEXT_SITE.tsv', ['address', 'offset', 'head_text', 'new_symbol'], 6
def read(kit):
    """([(address, offset, head_text, new_symbol)], errors) of the kit's file; no file is no line"""
    p = os.path.join(kit, FILE)
    if not os.path.exists(p): return [], []
    L = open(p, encoding='utf-8').read().splitlines(); out, bad = [], []
    if not L or L[0].split('\t') != HEAD: bad.append('%s: the header is not %s' % (FILE, ', '.join(HEAD)))
    for l in L[1:]:
        q = l.split('\t')
        if len(q) != 4 or not re.fullmatch('[0-9a-f]{8}', q[0]) or not re.fullmatch('(0x)?[0-9a-f]+', q[1]) or not all(re.fullmatch(r'\S+', x) for x in q[2:]):
            bad.append('%s: not a line of address, offset, head_text, new_symbol: %s' % (FILE, l[:160])); continue
        x = (q[0], int(q[1], 16), N(q[2]), N(q[3]))
        if any(y[0] == x[0] and abs(y[1] - x[1]) < 4 for y in out): bad.append('%s: two lines for one place: %s +0x%x' % (FILE, x[0], x[1]))
        out.append(x)
    return out, bad
def options(kit, row, exe, headb, newb, names, pdb, eh=''):
    """(the leafeq options of the row, reason): [] when the file does not name it"""
    L, bad = read(kit)
    if bad: return [], bad[0]
    if not any(x[0] == row for x in L): return [], ''
    if eh: return [], '%s names %s, an EH funclet row: a funclet has no such line' % (FILE, row)
    return ['--text-site', kit, row, exe, headb, newb, names, pdb], ''
def in_pdb(folder, sym):
    """does one of the PDB name sets have the name? The carved Ego_d names count only where they demangle (third column 1)"""
    for f, col in (('egor_pdb_names.tsv', 1), ('fablewin_pdb_names.tsv', 1), ('egor_publics_noproc.tsv', 1), ('fablewin_publics_noproc.tsv', 1), ('egod_carved_names.tsv', 0)):
        p = os.path.join(folder, f)
        if not os.path.exists(p): continue
        for l in open(p, encoding='utf-8', errors='replace'):
            q = l.rstrip('\n').split('\t')
            if not l.startswith('#') and len(q) > col and N(q[col]) == sym and (col or q[2:3] == ['1']): return True
    return False
def accept(kit, row, exe, headb, newb, names, pdb, h, n, hl, nl):
    """({HEAD's place in the section: new symbol}, lines to print when the comparison passes, errors). h, n: objeq_rename.coff of HEAD's and the new object"""
    L, bad = read(kit); L = [x for x in L if x[0] == row]; ok, out = {}, []
    if bad or not L: return ok, out, bad
    hb, nb = bindings(headb), bindings(newb); hk, ha = start(*h, hl); nk, na = start(*n, nl); va = int(row, 16)
    def end(o, k, a): return min([y['value'] for y in o[1].values() if y['sec'] == k and y['value'] > a and y['cls'] in (2, 3) and y['name'][:1] not in '.$'] + [o[0][k - 1]['size']])
    def near(o, k, p): return [(q, t, o[1][i]) for q, i, t in o[0][k - 1]['rel'] if abs(q - p) < 4]
    def word(o): x = retail(exe, va + o, 4); return '%08x' % struct.unpack('<I', x)[0] if x else 'nothing'
    he, ne = end(h, hk, ha), end(n, nk, na); listed = {x[1] for x in L}; nm = {}
    for l in open(names, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1: nm.setdefault(q[0].lower(), set()).add(N(q[1]))
    for _, off, old, new in L:
        w = []; hp, np = ha + off, na + off; a, b = near(h, hk, hp), near(n, nk, np)
        if hp + 4 > he or np + 4 > ne: bad.append('%s: %s +0x%x: outside the row\'s function' % (FILE, row, off)); continue
        if not old.startswith('??_C@'): w.append('1: %s is no text constant' % old)
        if len(a) != 1 or a[0][0] != hp or a[0][1] != DIR32 or N(a[0][2]['name']) != old: w.append('1: HEAD has not one DIR32 to %s there' % old)
        elif a[0][2]['sec'] <= 0: w.append('1: HEAD\'s object does not define %s' % old)
        if h[0][hk - 1]['raw'][hp:hp + 4] != bytes(4): w.append('1: the field of HEAD holds an addend')
        if len(b) != 1 or b[0][0] != np or b[0][1] != DIR32 or N(b[0][2]['name']) != new: w.append('2: the new object has not one DIR32 to %s there' % new)
        elif (b[0][2]['sec'], b[0][2]['value'], b[0][2]['cls']) != (0, 0, 2): w.append('3: %s is no undefined external of the new object' % new)
        if n[0][nk - 1]['raw'][np:np + 4] != bytes(4): w.append('2: the field of the new object holds an addend')
        if re.match(r'\?\?_C@|__real@|__xmm@|\$', new): w.append('3: %s is a constant, not a variable' % new)
        t = sorted(hb.get(new, ()))
        if len(t) != 1: w.append('4: %s stands for %s at HEAD, not for one address' % (new, ' '.join(t) or 'no address'))
        elif sorted(nb.get(new, ())) != t: w.append('4: %s stands for %s after the kit, for %s at HEAD' % (new, ' '.join(sorted(nb.get(new, ()))) or 'no address', t[0]))
        else:
            if word(off) != t[0]: w.append('5: Fable.exe holds %s there, %s stands for %s' % (word(off), new, t[0]))
            if nm.get(t[0]) != {new}: w.append('6: NAMES.tsv has %s for %s, not %s' % (' '.join(sorted(nm.get(t[0], ()))) or 'no name', t[0], new))
            rest = {word(p - ha) for p, i, ty in h[0][hk - 1]['rel'] if ha <= p < he and N(h[1][i]['name']) == old and p - ha not in listed}
            if len(rest) != 1 or t[0] in rest or 'nothing' in rest: w.append('7: the other places of the text have to stand for one other address in Fable.exe: %s' % (' '.join(sorted(rest)) or 'there is none'))
        if not in_pdb(pdb, new): w.append('6: no PDB name set has %s' % new)
        if w: bad += ['%s: %s +0x%x: %s' % (FILE, row, off, z) for z in w]
        else: ok[hp] = new; out.append('LEAFEQ_TEXT_SITE %s +0x%x: %s -> %s, Fable.exe %s' % (row, off, old, new, t[0]))
    return ok, out, bad
def used(kit, logs):
    L, bad = read(kit); k = 0; rd = lambda *p: open(os.path.join(*p), encoding='utf-8', errors='replace').read() if os.path.exists(os.path.join(*p)) else ''; rows = set(rd(kit, 'rows.txt').split())
    for row, off, old, new in L:
        t = rd(logs, 'LEAFEQ_%s.txt' % row).splitlines(); p = 'LEAFEQ_TEXT_SITE %s +0x%x: %s -> %s, Fable.exe ' % (row, off, old, new)
        if row not in rows: bad.append('%s: %s is no row of the kit (rows.txt)' % (FILE, row))
        elif sum(bool(re.fullmatch(re.escape(p) + '[0-9a-f]{8}', l)) for l in t) != 1 or not t[-1].startswith('LEAFEQ PASS ('): bad.append('%s: %s +0x%x: the line was not used' % (FILE, row, off))
        else: k += 1
    for x in bad: print(x)
    print('%s: %d of %d lines used' % (FILE, k, len(L))); return 1 if bad else 0
def main(a):
    if a[:1] == ['options'] and len(a) in (8, 9):
        o, why = options(*a[1:]); print(why or ' '.join(o)); return 1 if why else 0
    if a[:1] == ['grade'] and len(a) == 3: return 0 if a[1:] == ['RELOCATION_MATCH'] * 2 else 1
    if a[:1] == ['used'] and len(a) == 3: return used(a[1], a[2])
    print(__doc__, file=sys.stderr); return 2
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
