#!/usr/bin/env python3
"""number_symbol.py : the kit file NUMBER_SYMBOL.tsv (address, offset, number, symbol), for a row whose code holds a retail address typed in as a number.
The row's new source names the variable instead, so its own function changes in one place: four bytes become zero and gain a relocation. leafeq.py
--number-symbol accepts exactly that. One line per place: offset is hex, from the start of the row's function; number is the address, 8 hex digits.
A line is accepted (accept) only when
  1. HEAD's object holds the number at that place, and no relocation of HEAD touches the four bytes;
  2. Fable.exe holds the number at the row's address plus offset;
  3. the new object has one relocation there, DIR32, to exactly the symbol; no other one touches the four bytes, and the field holds no addend;
  4. the symbol has one address in reloc_bindings.tsv after the kit, and it is the number;
  5. the symbol is an undefined external of the new object, or a constant the object defines itself: then its section is initialised, read-only and no
     code, nothing in the constant is relocated, Fable.exe keeps it in a read-only section, and all its bytes are equal there (first 0x00C1C220).
  5b. or a class table (??_7) the object defines itself, only with leafeq --class-table VERDICT, the output of coordinator/vtgate2.py for the row's new object
     (land_check step 6). The verdict ends with GATE2 OK, so every table of the object was found and proven; one line of it names the table, at the number,
     with our count of slots, OK and no open note. The row has no line in the kit's VT_ACCEPT.tsv. The section is initialised, read-only and no code, and
     every word of the table is a DIR32 slot without an addend, so no byte stands outside the slots. That each slot goes to retail's function and
     that the table ends where retail's ends is vtgate2's own check. Without --class-table such a symbol is refused.
     Owner, 2026-12-23: "Allow class table if you are pretty sure retail did it that way". So the line needs the fifth column, evidence: the address of the
     deleting destructor in Fable.exe that calls the row (deleting_destructor: every instruction is compared). The new source writes the row as a destructor
     (??1), and the number is the operand of a store into the object (store). No other proof is known to this tool; every other form is refused.
An accepted place is taken out of the comparison (HEAD's field is read as zero with that relocation); everything else is compared by leafeq as always.
Never with leafeq --eh: an EH funclet row takes no line. Anonymous-namespace hashes are not compared (objeq_rename.N).
The builder (naming_batch/respell_batch.py) and the gate (land_check step 7d) use the same functions. Commands:
  options KIT ROW FABLE_EXE BINDINGS [EH options]   the leafeq options of the row, nothing when the file does not name it; exit 1 with the reason
  grade HEAD_GRADE NEW_GRADE LEAFEQ_LOG             a row with an accepted place goes from MATCH or RELOCATION_MATCH to RELOCATION_MATCH, nothing else
  used KIT GATE_LOG_FOLDER                          every line of the file was used by a row of the kit whose comparison passed
No bytes printed."""
import os, re, struct, sys
sys.path[:0] = [os.path.dirname(os.path.abspath(__file__)), os.path.dirname(os.path.dirname(os.path.abspath(__file__)))]
from objeq_rename import N
from leafeq_site import bindings, retail
EVIDENCE = 'evidence'   # the optional fifth column: only for a class table, and then required
FILE, HEAD, DIR32 = 'NUMBER_SYMBOL.tsv', ['address', 'offset', 'number', 'symbol'], 6
class Line(tuple): evidence = ''   # (address, offset, number, symbol)
def read(kit):
    """([(address, offset, number, symbol)], errors) of the kit's file; no file is no line"""
    p = os.path.join(kit, FILE)
    if not os.path.exists(p): return [], []
    L = open(p, encoding='utf-8').read().splitlines(); out, bad = [], []
    if not L or L[0].split('\t') not in (HEAD, HEAD + [EVIDENCE]): bad.append('%s: the header is not %s' % (FILE, ', '.join(HEAD)))
    for l in L[1:]:
        q = [x.strip() for x in l.split('\t')]; e = q.pop() if len(q) == 5 and L[0].split('\t')[4:] == [EVIDENCE] else ''
        if len(q) != 4 or not re.fullmatch('[0-9a-f]{8}', q[0]) or not re.fullmatch('(0x)?[0-9a-f]+', q[1]) or not re.fullmatch('[0-9a-f]{8}', q[2]) or not q[3] or ' ' in q[3]:
            bad.append('%s: not a line of address, offset, number, symbol: %s' % (FILE, l[:160])); continue
        x = (q[0], int(q[1], 16), q[2], N(q[3]))
        if any(y[0] == x[0] and abs(y[1] - x[1]) < 4 for y in out): bad.append('%s: two lines for one place: %s +0x%x' % (FILE, x[0], x[1]))
        if x[3].startswith('??_7') and not re.fullmatch('[0-9a-f]{8}', e): bad.append('%s: %s +0x%x: a class table needs the evidence column: the deleting destructor in Fable.exe that calls the row' % (FILE, x[0], x[1]))
        if e and not x[3].startswith('??_7'): bad.append('%s: %s +0x%x: the evidence column is for a class table only' % (FILE, x[0], x[1]))
        x = Line(x); x.evidence = e; out.append(x)
    return out, bad
def options(kit, row, exe, table, eh=''):
    """(the leafeq options of the row, reason): [] when the file does not name it"""
    L, bad = read(kit)
    if bad: return [], bad[0]
    if not any(x[0] == row for x in L): return [], ''
    if eh: return [], '%s names %s, an EH funclet row: a funclet has no such line' % (FILE, row)
    return ['--number-symbol', kit, row, exe, table], ''
def writable(exe, va):
    """True when the image section that holds va can be written"""
    d = open(exe, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; k, op = struct.unpack_from('<H', d, pe + 6)[0], struct.unpack_from('<H', d, pe + 20)[0]; r = va - struct.unpack_from('<I', d, pe + 52)[0]
    for i in range(k):
        vs, v, rs, _ = struct.unpack_from('<IIII', d, pe + 24 + op + 40 * i + 8)
        if v <= r < v + max(vs, rs): return bool(struct.unpack_from('<I', d, pe + 24 + op + 40 * i + 36)[0] & 0x80000000)
    return True
def deleting_destructor(exe, ev, row, table):
    """True when the 30 bytes at ev are VC7.1's scalar deleting destructor whose first call goes to the row and whose second goes to operator delete"""
    c = retail(exe, ev, 30); b = bindings(table).get('??3@YAXPAX@Z', ())
    if not c or len(c) != 30 or c[:4] + c[8:17] + c[21:] != bytes.fromhex('568bf1e8' 'f644240801740956e8' '83c4048bc65ec20400'): return False
    f = lambda k: '%08x' % ((ev + k + 4 + struct.unpack_from('<i', c, k)[0]) & 0xffffffff)
    return f(4) == row and f(17) in b
def store(exe, at):
    """True when the four bytes at `at` are the operand of `mov dword ptr [reg + d], imm32` (C7 /0; no scaled index, no plain address)"""
    for k, md in ((2, 0), (3, 1), (6, 2)):
        c = retail(exe, at - k, 2)
        if c and len(c) == 2 and c[0] == 0xc7 and c[1] >> 3 == md << 3 and c[1] & 7 not in ((4, 5) if md == 0 else (4,)): return True
    return False
def class_table(secs, syms, y, exe, va, vt, kit, row, at, ev, nl, table):
    """(what to print, reason) for a class table y that the new object defines itself; vt: the file with vtgate2's output for that object"""
    s = secs[y['sec'] - 1]; a = y['value']; name = N(y['name'])
    if not re.fullmatch(r'\?\?1[^@?].*', nl): return '', 'the new source does not write the row as a destructor: %s' % nl[:120]
    if not store(exe, at): return '', 'Fable.exe does not store the number into an object there'
    if not re.fullmatch('[0-9a-f]{8}', ev) or not deleting_destructor(exe, int(ev, 16), row, table): return '', 'Fable.exe has no deleting destructor at 0x%s that calls the row' % (ev or '?')
    if not vt or not os.path.exists(vt): return '', 'the new object defines this class table, and there is no verdict of vtgate2 (--class-table)'
    if s['ch'] & 0xa0000020 or not s['ch'] & 0x40: return '', 'the class table does not stand in a read-only section of initialised data'
    e = min([z['value'] for z in syms.values() if z['sec'] == y['sec'] and z['value'] > a] + [s['size']]); n = (e - a) // 4
    if n < 1 or (e - a) % 4 or sorted((o, t) for o, _, t in s['rel'] if a - 4 < o < e) != [(a + 4 * i, DIR32) for i in range(n)]: return '', 'the class table has bytes that are no slot'
    if s['raw'][a:e] != bytes(e - a): return '', 'a slot of the class table holds an addend'
    if writable(exe, va): return '', 'Fable.exe has the class table in a section that can be written'
    p = os.path.join(kit, 'VT_ACCEPT.tsv')
    if os.path.exists(p) and any(l.split('\t')[0].strip().lower() == row for l in open(p, encoding='utf-8')): return '', 'the row has a line in VT_ACCEPT.tsv: its class tables are not proven slot by slot'
    t = [l.split() for l in open(vt, encoding='utf-8', errors='replace') if l.strip()]
    if not t or t[-1] != ['GATE2', 'OK']: return '', 'vtgate2 does not end with GATE2 OK for this object'
    w = [q[2:] for q in t if len(q) > 2 and N(q[1]) == name and q[2] == 'retail']
    if w != [['retail', '%08x' % va, 'slots', str(n), 'OK', 'notes', '0']]: return '', 'vtgate2 does not prove this class table at 0x%08x with %d slots and no note: %s' % (va, n, '; '.join(' '.join(q)[:120] for q in w) or 'no line')
    return ', a class table of the object: %d slots, vtgate2 OK, deleting destructor 0x%s' % (n, ev), ''
def constant(secs, syms, y, exe, va):
    """(what to print, reason) for a symbol y that the new object defines itself: only a constant with Fable.exe's bytes"""
    s = secs[y['sec'] - 1]; a = y['value']
    if s['ch'] & 0x80000000: return '', 'the new object defines it in a section that can be written: a variable of its own, not retail\'s'
    if s['ch'] & 0x20000020 or not s['ch'] & 0x40: return '', 'the new object defines it, and not as initialised data'
    e = min([z['value'] for z in syms.values() if z['sec'] == y['sec'] and z['value'] > a] + [s['size']])
    if any(a - 4 < o < e for o, _, _ in s['rel']): return '', 'the new object defines it with a relocation inside: no plain constant'
    x = retail(exe, va, e - a) if e > a else None
    if not x or len(s['raw']) < e: return '', 'the new object defines it with %d bytes, which cannot be read in Fable.exe' % (e - a)
    if writable(exe, va): return '', 'the new object defines it as a constant; Fable.exe has it in a section that can be written'
    k = next((i for i in range(e - a) if s['raw'][a + i] != x[i]), None)
    if k is not None: return '', 'the constant the new object defines differs from Fable.exe at byte %d of %d' % (k, e - a)
    return ', a constant of the object: %d bytes, equal in Fable.exe' % (e - a), ''
def start(secs, syms, leaf):
    """(section number, place) of the leaf"""
    d = [y for y in syms.values() if N(y['name']) == leaf and y['sec'] > 0]; assert len(d) == 1, (leaf, len(d)); return d[0]['sec'], d[0]['value']
def accept(kit, row, exe, table, h, n, hl, nl, vt=''):
    """({(HEAD offset, new offset): symbol}, lines to print, errors) for the row. h, n: objeq_rename.coff of HEAD's and the new object; hl, nl: the leaves"""
    L, bad = read(kit); L = [x for x in L if x[0] == row]; ok, out = {}, []
    if not L: return ok, out, bad
    b = bindings(table); hk, ha = start(*h, hl); nk, na = start(*n, nl)
    def end(o, k, a): return min([y['value'] for y in o[1].values() if y['sec'] == k and y['value'] > a and y['cls'] in (2, 3) and y['name'][:1] not in '.$'] + [o[0][k - 1]['size']])
    def near(o, k, p): return [(q, t, o[1][i]) for q, i, t in o[0][k - 1]['rel'] if abs(q - p) < 4]
    he, ne = end(h, hk, ha), end(n, nk, na)
    for x in L:
        _, off, num, sym = x; ev = x.evidence
        w = []; v = int(num, 16); hp, np = ha + off, na + off
        if hp + 4 > he or np + 4 > ne: bad.append('%s: %s +0x%x: outside the row\'s function' % (FILE, row, off)); continue
        if h[0][hk - 1]['raw'][hp:hp + 4] != struct.pack('<I', v): w.append('HEAD\'s object does not hold 0x%s there' % num)
        if near(h, hk, hp): w.append('HEAD has a relocation on the four bytes')
        x = retail(exe, int(row, 16) + off, 4)
        if x is None: w.append('Fable.exe holds no bytes at 0x%08x' % (int(row, 16) + off))
        elif x != struct.pack('<I', v): w.append('Fable.exe does not hold 0x%s there' % num)
        r = near(n, nk, np); note = ''
        if len(r) != 1 or r[0][0] != np: w.append('the new object has not one relocation there: %s' % (', '.join('+0x%x' % (q - na) for q, _, _ in r) or 'none'))
        elif r[0][1] != DIR32: w.append('the relocation of the new object is of type %d, not DIR32' % r[0][1])
        elif N(r[0][2]['name']) != sym: w.append('the new object names %s there, not %s' % (N(r[0][2]['name']), sym))
        else:
            y = r[0][2]
            if y['sec'] > 0: note, why = class_table(*n, y, exe, v, vt, kit, row, int(row, 16) + off, ev, nl, table) if sym.startswith('??_7') else constant(*n, y, exe, v)
            else: why = '' if (y['sec'], y['value'], y['cls']) == (0, 0, 2) else 'the symbol is no undefined external of the new object (an absolute, common or weak one)'
            if why: w.append('%s: %s' % (sym, why))
        if n[0][nk - 1]['raw'][np:np + 4] != bytes(4): w.append('the field of the new object holds an addend')
        t = sorted(b.get(sym, ()))
        if t != [num]: w.append('%s stands for %s after the kit, not for 0x%s alone' % (sym, ' '.join(t) or 'no address', num))
        if w: bad += ['%s: %s +0x%x: %s' % (FILE, row, off, z) for z in w]
        else: ok[hp, np] = sym; out.append('LEAFEQ_NUMBER_SYMBOL %s +0x%x: 0x%s -> %s%s' % (row, off, num, sym, note))
    out.append('LEAFEQ_NUMBER_SYMBOL lines used: %d of %d' % (len(ok), len(L))); return ok, out, bad
def apply(ok, raw, rels):
    """HEAD's section with the accepted places as the new object has them: (bytes, relocation lists)"""
    raw = bytearray(raw); rels = [list(r) for r in rels]
    for (p, _), sym in sorted(ok.items()):
        raw[p:p + 4] = bytes(4)
        for r in rels: r.insert(next((i for i, x in enumerate(r) if x[0] > p), len(r)), (p, DIR32, sym))
    return bytes(raw), rels
def grade_ok(head, new, accepted):
    """a typed-in number that becomes a symbol is the one reason for a row to go from MATCH to RELOCATION_MATCH"""
    if not accepted: return head == new
    return head in ('MATCH', 'RELOCATION_MATCH') and new == 'RELOCATION_MATCH'
def accepted(text): return any(re.match(r'LEAFEQ_NUMBER_SYMBOL [0-9a-f]{8} \+0x', l) for l in text.splitlines())
def used(kit, logs):
    L, bad = read(kit); k = 0; rd = lambda *p: open(os.path.join(*p), encoding='utf-8', errors='replace').read() if os.path.exists(os.path.join(*p)) else ''; rows = set(rd(kit, 'rows.txt').split())
    for row, off, num, sym in L:
        t = rd(logs, 'LEAFEQ_%s.txt' % row).splitlines(); p = 'LEAFEQ_NUMBER_SYMBOL %s +0x%x: 0x%s -> %s' % (row, off, num, sym)
        if row not in rows: bad.append('%s: %s is no row of the kit (rows.txt)' % (FILE, row))
        elif sum(l == p or l.startswith((p + ', a constant of the object: ', p + ', a class table of the object: ')) for l in t) != 1 or not t[-1].startswith('LEAFEQ PASS ('): bad.append('%s: %s +0x%x: the line was not used' % (FILE, row, off))
        else: k += 1
    for x in bad: print(x)
    print('%s: %d of %d lines used' % (FILE, k, len(L))); return 1 if bad else 0
def main(a):
    if a[:1] == ['options'] and len(a) in (5, 6):
        o, why = options(*a[1:]); print(why or ' '.join(o)); return 1 if why else 0
    if a[:1] == ['grade'] and len(a) == 4: return 0 if grade_ok(a[1], a[2], accepted(open(a[3], encoding='utf-8', errors='replace').read())) else 1
    if a[:1] == ['used'] and len(a) == 3: return used(a[1], a[2])
    print(__doc__, file=sys.stderr); return 2
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
