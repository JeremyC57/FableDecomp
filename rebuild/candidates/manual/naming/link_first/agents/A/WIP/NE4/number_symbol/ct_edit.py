LT='tools/decomp_pipeline/linux_lane/lane_tools/'
def ed(p,prs):
    t=open(p,encoding='utf-8',newline='').read()
    for a,b in prs:
        assert t.count(a)==1,(p,t.count(a),a[:90]); t=t.replace(a,b)
    open(p,'w',encoding='utf-8',newline='').write(t)
ed(LT+'coordinator/kit/number_symbol.py',[
('''An accepted place is taken''','''  5b. or a class table (??_7) the object defines itself, only with leafeq --class-table VERDICT, the output of coordinator/vtgate2.py for the row's new object
     (land_check step 6). The verdict ends with GATE2 OK, so every table of the object was found and proven; one line of it names the table, at the number,
     with our count of slots, OK and no open note. The row has no line in the kit's VT_ACCEPT.tsv. The section is initialised, read-only and no code, and
     every word of the table is a DIR32 slot without an addend, so no byte stands outside the slots. That each slot goes to retail's function and
     that the table ends where retail's ends is vtgate2's own check. Without --class-table such a symbol is refused; the builder does not give it yet.
An accepted place is taken'''),
('''def constant(secs, syms, y, exe, va):
''','''def class_table(secs, syms, y, exe, va, vt, kit, row):
    """(what to print, reason) for a class table y that the new object defines itself; vt: the file with vtgate2's output for that object"""
    s = secs[y['sec'] - 1]; a = y['value']; name = N(y['name'])
    if not vt or not os.path.exists(vt): return '', 'the new object defines this class table, and there is no verdict of vtgate2 (--class-table)'
    if s['ch'] & 0xa0000020 or not s['ch'] & 0x40: return '', 'the class table does not stand in a read-only section of initialised data'
    e = min([z['value'] for z in syms.values() if z['sec'] == y['sec'] and z['value'] > a] + [s['size']]); n = (e - a) // 4
    if n < 1 or (e - a) % 4 or sorted((o, t) for o, _, t in s['rel'] if a - 4 < o < e) != [(a + 4 * i, DIR32) for i in range(n)]: return '', 'the class table has bytes that are no slot'
    if s['raw'][a:e] != bytes(e - a): return '', 'a slot of the class table holds an addend'
    if writable(exe, va): return '', 'Fable.exe has the class table in a section that can be written'
    p = os.path.join(kit, 'VT_ACCEPT.tsv')
    if os.path.exists(p) and any(l.split('\\t')[0].strip().lower() == row for l in open(p, encoding='utf-8')): return '', 'the row has a line in VT_ACCEPT.tsv: its class tables are not proven slot by slot'
    t = [l.split() for l in open(vt, encoding='utf-8', errors='replace') if l.strip()]
    if not t or t[-1] != ['GATE2', 'OK']: return '', 'vtgate2 does not end with GATE2 OK for this object'
    w = [q[2:] for q in t if len(q) > 2 and N(q[1]) == name and q[2] == 'retail']
    if w != [['retail', '%08x' % va, 'slots', str(n), 'OK', 'notes', '0']]: return '', 'vtgate2 does not prove this class table at 0x%08x with %d slots and no note: %s' % (va, n, '; '.join(' '.join(q)[:120] for q in w) or 'no line')
    return ', a class table of the object: %d slots, vtgate2 OK' % n, ''
def constant(secs, syms, y, exe, va):
'''),
('''def accept(kit, row, exe, table, h, n, hl, nl):''','''def accept(kit, row, exe, table, h, n, hl, nl, vt=''):'''),
('''note, why = constant(*n, y, exe, v)''','''note, why = class_table(*n, y, exe, v, vt, kit, row) if sym.startswith('??_7') else constant(*n, y, exe, v)'''),
('''l.startswith(p + ', a constant of the object: ') for l in t)''','''l.startswith((p + ', a constant of the object: ', p + ', a class table of the object: ')) for l in t)'''),
])
ed(LT+'coordinator/kit/leafeq.py',[
('''prints LEAFEQ_NUMBER_SYMBOL lines.''','''prints LEAFEQ_NUMBER_SYMBOL lines.
`--class-table FILE` with it: vtgate2's output for the new object; only then may a line name a class table the object defines (number_symbol.py, 5b).'''),
('''nsym = None
''','''nsym = None; vtab = ''
'''),
(''''--data-addend', '--number-symbol'):''',''''--data-addend', '--number-symbol', '--class-table'):'''),
('''nsym = sys.argv[2:6]; del sys.argv[1:6]
''','''nsym = sys.argv[2:6]; del sys.argv[1:6]
    elif sys.argv[1] == '--class-table': vtab = sys.argv[2]; del sys.argv[1:3]
'''),
('''coff(h), coff(n), hl, nl); bad''','''coff(h), coff(n), hl, nl, vtab); bad'''),
])
ed(LT+'coordinator/kit/land_check.sh',[('''stop "leafeq $a: $NS"; LEQ="$LEQ $NS"; fi''','''stop "leafeq $a: $NS"; [ -z "$NS" ] || [ ! -f $L/vt_$a.txt ] || NS="$NS --class-table $L/vt_$a.txt"; LEQ="$LEQ $NS"; fi   # step 6 wrote vt_<addr>.txt for the row's object''')])
ed(LT+'naming_batch/test_number_symbol.py',[
('''  G  the commands''','''  T  a class table the new object defines itself, with vtgate2's verdict
  G  the commands'''),
('''class Gate(unittest.TestCase):
''','''VT, VNUM, SLOTS = '??_7CItem@@6B@', '00402080', ('?a@CItem@@UAEXXZ', '?b@CItem@@UAEXXZ')
class ClassTable(Case):
    OK = 'n.obj %s retail %s slots 2 OK notes 0' % (VT, VNUM)
    REL = [(0, '??_R4CItem@@6B@', 6), (4, SLOTS[0], 6), (8, SLOTS[1], 6)]   # the locator, then the slots, as the compiler lays them out
    def obj(self, ch=0x40301040, raw=bytes(12), rel=REL):
        s, y = new(sym=VT); s.append(dict(name='.rdata', ch=ch, raw=raw, rel=list(rel), sel=2)); return s, y + [(VT, 2, 4, 2, 0)] + [(q, 0, 0, 2, 0) for q in SLOTS + ('??_R4CItem@@6B@',)]
    def verdict(self, *l): p = os.path.join(TMP, 'vt.txt'); open(p, 'w').write('\\n'.join(l) + '\\n'); return p
    def c(self, vt=None, accept=None, x=None, b=((VT, VNUM),), **k):
        d = kit((ROW, '1', VNUM, VT)); v = self.verdict(self.OK, 'GATE2 OK') if vt is None else vt
        if accept: open(d + '/VT_ACCEPT.tsv', 'w').write('address\\tverdict\\n' + accept)
        return self.go(d, h=head(VNUM), n=self.obj(**k), x=x or exe(VNUM, name='t.exe'), b=b, opts=['--class-table', v] if v else ())
    def test_accepted(self):
        w = 'LEAFEQ_NUMBER_SYMBOL %s +0x1: 0x%s -> %s, a class table of the object: 2 slots, vtgate2 OK' % (ROW, VNUM, VT); self.passes(self.c(), w); self.passes(self.c(accept='00401020\\tx\\n'), w)
        self.passes(self.c(vt=self.verdict(self.OK, 'n.obj ??_7Other@@6B@ retail 00402100 slots 3 OK notes 1', '  2 OK 00401000 ?x@@YAXXZ NOTE unbound slot', 'GATE2 OK')), w)
    def test_no_verdict(self):
        for v in ('', os.path.join(TMP, 'none')): self.refused(self.c(vt=v), 'there is no verdict of vtgate2')
    def test_the_whole_object(self):
        for l in ((self.OK,), (self.OK, 'GATE2 BAD'), ('GATE2 OK', self.OK), ('%s retail vftable not found' % VT, 'GATE2 BAD'), (self.OK, '??_7CBase@@6B@ retail vftable not found', 'GATE2 BAD')): self.refused(self.c(vt=self.verdict(*l)), 'does not end with GATE2 OK')
        p = os.path.join(TMP, 'vt0.txt'); open(p, 'w').close(); self.refused(self.c(vt=p), 'does not end with GATE2 OK')
    def test_the_line_of_the_table(self):
        for a, b in ((' OK ', ' BAD '), (VNUM, '00402084'), ('slots 2', 'slots 3'), ('notes 0', 'notes 1'), (VT, '??_7CItemX@@6B@'), ('notes 0', 'notes 0 x')): self.refused(self.c(vt=self.verdict(self.OK.replace(a, b), 'GATE2 OK')), 'vtgate2 does not prove this class table at 0x%s with 2 slots' % VNUM)
        self.refused(self.c(vt=self.verdict(self.OK, self.OK, 'GATE2 OK')), 'does not prove this class table'); self.refused(self.c(vt=self.verdict('GATE2 OK')), 'no note: no line')
    def test_vt_accept(self): self.refused(self.c(accept=ROW + '\\tx\\n'), 'a line in VT_ACCEPT.tsv')
    def test_the_binding(self): self.refused(self.c(b=()), 'stands for no address after the kit'); self.refused(self.c(b=((VT, VNUM), (VT, OTHER))), 'stands for %s %s after the kit' % (VNUM, OTHER))
    def test_the_section(self):
        for ch in (0xc0301040, 0x60301040, 0x40301060, 0x40301080): self.refused(self.c(ch=ch), 'read-only section of initialised data')
        self.refused(self.c(x=exe(VNUM, rdata=0xc0000040, name='u.exe')), 'in a section that can be written')
    def test_only_slots(self):
        R = self.REL
        for k in (dict(rel=R[:2]), dict(rel=R[:2] + [(8, SLOTS[1], 20)]), dict(rel=R[:2] + [(7, SLOTS[1], 6)]), dict(rel=R + [(2, SLOTS[1], 6)]), dict(raw=bytes(14)), dict(raw=bytes(16)), dict(raw=bytes(4), rel=R[:1])): self.refused(self.c(**k), 'bytes that are no slot')
        self.refused(self.c(raw=bytes(8) + b'\\x04\\0\\0\\0'), 'holds an addend')
    def test_only_a_class_table(self):   # the verdict helps no other symbol
        n = new(); n[0].append(dict(name='.rdata', ch=0x40301040, raw=bytes(12), rel=self.REL, sel=0)); n[1][2] = (SYM, 2, 4, 3, 0); n[1].extend((q, 0, 0, 2, 0) for q in SLOTS + ('??_R4CItem@@6B@',))
        self.refused(self.go(n=n, opts=['--class-table', self.verdict(self.OK, 'GATE2 OK')]), 'with a relocation inside')
    def test_used_and_gate(self):
        d = kit((ROW, '1', VNUM, VT)); l = tempfile.mkdtemp(dir=TMP); open(l + '/LEAFEQ_%s.txt' % ROW, 'w').write('LEAFEQ_NUMBER_SYMBOL %s +0x1: 0x%s -> %s, a class table of the object: 2 slots, vtgate2 OK\\nLEAFEQ PASS (x)\\n' % (ROW, VNUM, VT))
        with contextlib.redirect_stdout(io.StringIO()): self.assertEqual(NS.main(['used', d, l]), 0)
        t = open(os.path.join(KT, 'land_check.sh'), encoding='utf-8').read(); self.assertLess(t.index('python3 $LC/vtgate2.py $o > $L/vt_$a.txt'), t.index('NS="$NS --class-table $L/vt_$a.txt"')); self.assertLess(t.index('NS="$NS --class-table $L/vt_$a.txt"'), t.index('LEQ="$LEQ $NS"'))
class Gate(unittest.TestCase):
'''),
])
