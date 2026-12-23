"""ct_edit2.py: on top of ct_edit.py (run in the same tree): the evidence column, and the builder's own vtgate2 verdict"""
LT='tools/decomp_pipeline/linux_lane/lane_tools/'
def ed(p,prs):
    t=open(p,encoding='utf-8',newline='').read()
    for a,b in prs:
        assert t.count(a)==1,(p,t.count(a),a[:90]); t=t.replace(a,b)
    open(p,'w',encoding='utf-8',newline='').write(t)
ed(LT+'coordinator/kit/number_symbol.py',[
('''ends is vtgate2's own check. Without --class-table such a symbol is refused; the builder does not give it yet.
''','''ends is vtgate2's own check. Without --class-table such a symbol is refused.
     Owner, 2026-12-23: "Allow class table if you are pretty sure retail did it that way". So the line needs the fifth column, evidence: the address of the
     deleting destructor in Fable.exe that calls the row (deleting_destructor: every instruction is compared). The new source writes the row as a destructor
     (??1), and the number is the operand of a store into the object (store). No other proof is known to this tool; every other form is refused.
'''),
('''FILE, HEAD, DIR32 = ''','''EVIDENCE = 'evidence'   # the optional fifth column: only for a class table, and then required
FILE, HEAD, DIR32 = '''),
('''    if not L or L[0].split('\\t') != HEAD: bad''','''    if not L or L[0].split('\\t') not in (HEAD, HEAD + [EVIDENCE]): bad'''),
('''        q = [x.strip() for x in l.split('\\t')]
''','''        q = [x.strip() for x in l.split('\\t')]; e = q.pop() if len(q) == 5 and L[0].split('\\t')[4:] == [EVIDENCE] else ''
'''),
('''        out.append(x)
    return out, bad
''','''        if x[3].startswith('??_7') and not re.fullmatch('[0-9a-f]{8}', e): bad.append('%s: %s +0x%x: a class table needs the evidence column: the deleting destructor in Fable.exe that calls the row' % (FILE, x[0], x[1]))
        if e and not x[3].startswith('??_7'): bad.append('%s: %s +0x%x: the evidence column is for a class table only' % (FILE, x[0], x[1]))
        x = Line(x); x.evidence = e; out.append(x)
    return out, bad
'''),
('''def read(kit):
''','''class Line(tuple): evidence = ''   # (address, offset, number, symbol)
def read(kit):
'''),
('''def class_table(secs, syms, y, exe, va, vt, kit, row):
''','''def deleting_destructor(exe, ev, row, table):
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
'''),
('''    if not vt or not os.path.exists(vt): return''','''    if not re.fullmatch(r'\\?\\?1[^@?].*', nl): return '', 'the new source does not write the row as a destructor: %s' % nl[:120]
    if not store(exe, at): return '', 'Fable.exe does not store the number into an object there'
    if not re.fullmatch('[0-9a-f]{8}', ev) or not deleting_destructor(exe, int(ev, 16), row, table): return '', 'Fable.exe has no deleting destructor at 0x%s that calls the row' % (ev or '?')
    if not vt or not os.path.exists(vt): return'''),
('''    return ', a class table of the object: %d slots, vtgate2 OK' % n, \'\'''','''    return ', a class table of the object: %d slots, vtgate2 OK, deleting destructor 0x%s' % (n, ev), \'\''''),
('''    for _, off, num, sym in L:
        w = []''','''    for x in L:
        _, off, num, sym = x; ev = x.evidence
        w = []'''),
('''class_table(*n, y, exe, v, vt, kit, row) if''','''class_table(*n, y, exe, v, vt, kit, row, int(row, 16) + off, ev, nl, table) if'''),
])
ed(LT+'naming_batch/respell_batch.py',[
('''def number_adds(num, ok, tabset, tch):
''','''def class_table_option(d, row, obj, lines, after, selfs, head):
    """leafeq's --class-table option for a row that names a class table in NUMBER_SYMBOL.tsv: vtgate2 on the new object against the tables as the kit leaves them.
    vtgate2 reads the tables under $W, so it gets a folder d/w of links to this tree in which only reloc_bindings.tsv is the kit's (after); selfs: (address, name)"""
    if not any(x[3].startswith('??_7') for x in lines): return []
    w = os.path.join(d, 'w'); shutil.rmtree(w, ignore_errors=True); os.makedirs(w + '/rebuild/oracles'); r = os.path.realpath
    for p in [x for x in os.listdir(ROOT) if x not in ('rebuild', '.git')] + ['rebuild/' + x for x in os.listdir(ROOT + '/rebuild') if x != 'oracles'] + ['rebuild/oracles/' + x for x in os.listdir(ROOT + '/rebuild/oracles') if x != 'reloc_bindings.tsv']: os.symlink(r(os.path.join(ROOT, p)), os.path.join(w, p))
    shutil.copy(after, w + '/rebuild/oracles/reloc_bindings.tsv'); x = os.path.join(d, 'selfs.tsv'); open(x, 'w').write(''.join('%s\\t%s\\n' % s for s in selfs))
    p = os.path.join(d, 'vt_%s.txt' % row); e = dict(os.environ, W=w, VTG_EXTRA=x, VTG_HEAD_BINDINGS=r(head)); q = subprocess.run(['python3', os.path.join(CO, 'vtgate2.py'), obj], env=e, capture_output=True, text=True); open(p, 'w').write(q.stdout + q.stderr); return ['--class-table', p]
def number_adds(num, ok, tabset, tch):
'''),
('''[(x[3], x[2]) for x in nlines])[1]
            nopt, why = NUM.options(nd, o, ''','''[(x[3], x[2]) for x in nlines])
            nh, nt = nt; ns = [(t, p) for _, p, _, t, _ in renames if t]
            nopt, why = NUM.options(nd, o, '''),
('''is HEAD\\'s: the number is still there' % NUM.FILE); continue
''','''is HEAD\\'s: the number is still there' % NUM.FILE); continue
            nopt = nopt + class_table_option(O + '/num', o, no, num[o], nt, ns, nh)
'''),
])
ed(LT+'naming_batch/test_number_symbol.py',[
('''    OK = 'n.obj %s retail %s slots 2 OK notes 0' % (VT, VNUM)
''','''    OK = 'n.obj %s retail %s slots 2 OK notes 0' % (VT, VNUM); DTOR, EV = '??1CItem@@QAE@XZ', '00401040'
    STORE = b'\\xc7\\x01' + V(VNUM) + b'\\xc3'; DEL, ODEL = '??3@YAXPAX@Z', '00401080'
    def ddtor(self, row=ROW, dele=ODEL): e = int(self.EV, 16); r = lambda k, t: struct.pack('<i', int(t, 16) - e - k - 4); return bytes.fromhex('568bf1e8') + r(4, row) + bytes.fromhex('f644240801740956e8') + r(17, dele) + bytes.fromhex('83c4048bc65ec20400')
    def image(self, code=None, dd=None, **k):
        p = exe(VNUM, name='t.exe', code=self.STORE if code is None else code, **k); d = bytearray(open(p, 'rb').read()); o = 0x400 + int(self.EV, 16) - 0x401000; b = self.ddtor() if dd is None else dd; d[o:o + len(b)] = b; open(p, 'wb').write(d); return p
    def fn(self, field, rel, leaf=LEAF): return [dict(name='.text', ch=TEXT, raw=b'\\xc7\\x01' + field + b'\\xc3', rel=rel, sel=1)], [(leaf, 1, 0, 2, 0x20)]
'''),
('''        s, y = new(sym=VT); s.append(dict(name='.rdata', ch=ch, raw=raw''','''        s, y = self.fn(bytes(4), [(2, VT, 6)], self.leaf); s.append(dict(name='.rdata', ch=ch, raw=raw'''),
('''    def c(self, vt=None, accept=None, x=None, b=((VT, VNUM),), **k):
        d = kit((ROW, '1', VNUM, VT)); v =''','''    def c(self, vt=None, accept=None, x=None, b=((VT, VNUM),), ev=EV, leaf=DTOR, **k):
        self.leaf = leaf; b = tuple(b) + ((self.DEL, self.ODEL),); d = kit((ROW, '2', VNUM, VT, ev), h='\\t'.join(NS.HEAD + ['evidence'])); v ='''),
('''        return self.go(d, h=head(VNUM), n=self.obj(**k), x=x or exe(VNUM, name='t.exe'), b=b, opts=['--class-table', v] if v else ())
''','''        return self.go(d, h=self.fn(V(VNUM), []), n=self.obj(**k), x=x or self.image(), b=b, opts=['--class-table', v] if v else (), leaf=leaf)
'''),
('''        w = 'LEAFEQ_NUMBER_SYMBOL %s +0x1: 0x%s -> %s, a class table of the object: 2 slots, vtgate2 OK' % (ROW, VNUM, VT); self.passes''','''        w = 'LEAFEQ_NUMBER_SYMBOL %s +0x2: 0x%s -> %s, a class table of the object: 2 slots, vtgate2 OK, deleting destructor 0x%s' % (ROW, VNUM, VT, self.EV); self.passes'''),
('''        self.refused(self.c(x=exe(VNUM, rdata=0xc0000040, name='u.exe')), 'in a section that can be written')
    def test_only_slots''','''        self.refused(self.c(x=self.image(rdata=0xc0000040)), 'in a section that can be written')
    def test_evidence_is_needed(self):
        for e in ('', '40104', 'x', '0x401040'): r = self.c(ev=e); self.assertEqual(r[0], 1, r[1]); self.assertIn('a class table needs the evidence column', r[1])
        d = kit((ROW, '2', VNUM, VT)); self.assertIn('a class table needs the evidence column', NS.read(d)[1][0]); self.assertIn('a class table needs', NS.options(d, ROW, 'x', 'b')[1])
        h = '\\t'.join(NS.HEAD + ['evidence']); self.assertIn('for a class table only', NS.read(kit(LINE + (self.EV,), h=h))[1][0]); self.assertEqual(NS.read(kit(LINE + ('',), h=h))[1], []); self.assertTrue(NS.read(kit(LINE + ('',)))[1])
    def test_the_deleting_destructor(self):
        w = 'no deleting destructor at 0x%s that calls the row' % self.EV; g = self.ddtor()
        self.refused(self.c(x=self.image(dd=self.ddtor(row='00401014'))), w); self.refused(self.c(x=self.image(dd=self.ddtor(dele='00401084'))), w); self.refused(self.c(ev='00401041'), 'at 0x00401041'); self.refused(self.c(ev=OTHER), 'at 0x' + OTHER); self.refused(self.c(ev='00500000'), 'at 0x00500000')
        for i in [k for k in range(30) if not 4 <= k < 8 and not 17 <= k < 21]: self.assertFalse(NS.deleting_destructor(self.image(dd=g[:i] + bytes([g[i] ^ 1]) + g[i + 1:]), int(self.EV, 16), ROW, table(((self.DEL, self.ODEL),))), i)
        f = lambda *b: NS.deleting_destructor(self.image(), int(self.EV, 16), ROW, table(b)); self.assertTrue(f((self.DEL, self.ODEL))); self.assertFalse(f((self.DEL, OTHER))); self.assertFalse(f())
    def test_a_destructor(self):
        for l in ('??0CItem@@QAE@XZ', '?Get@CThing@@QAEXXZ', '??_GCItem@@UAEPAXI@Z'): self.refused(self.c(leaf=l), 'does not write the row as a destructor')
        self.assertIn('LEAFEQ PASS (', self.c(leaf='??1COther@@UAE@XZ')[1])   # a base's table in the destructor of a derived class
    def test_a_store(self):
        p = lambda c: NS.store(self.image(code=c), int(ROW, 16) + len(c) - 4); n = V(VNUM)
        for c in (b'\\xc7\\x01', b'\\xc7\\x06', b'\\xc7\\x41\\x08', b'\\xc7\\x86\\0\\1\\0\\0'): self.assertTrue(p(c + n), c)
        for c in (b'\\xb8', b'\\x68', b'\\x90\\xb8', b'\\x81\\x01', b'\\xc7\\x05\\0\\0\\0\\0', b'\\xc7\\x05', b'\\xc7\\x04\\x24', b'\\xc7\\x04', b'\\xc7\\x44\\x24\\x08', b'\\xc7\\x44\\x24', b'\\xc7\\xc1', b'\\xc7\\x09', b'\\xc7\\x49\\x08', b'\\xc6\\x01'): self.assertFalse(p(c + n), c)
        self.refused(self.c(x=self.image(code=b'\\x90\\xb8' + n + b'\\xc3')), 'does not store the number into an object')
    def test_only_slots'''),
('''        d = kit((ROW, '1', VNUM, VT)); l = tempfile''','''        d = kit((ROW, '2', VNUM, VT, self.EV), h='\\t'.join(NS.HEAD + ['evidence'])); l = tempfile'''),
('''write('LEAFEQ_NUMBER_SYMBOL %s +0x1: 0x%s -> %s, a class table''','''write('LEAFEQ_NUMBER_SYMBOL %s +0x2: 0x%s -> %s, a class table'''),
('''class Builder(unittest.TestCase):
''','''class Builder(unittest.TestCase):
    def test_class_table_option(self):
        r = tempfile.mkdtemp(dir=TMP); d = tempfile.mkdtemp(dir=TMP); [os.makedirs(r + x) for x in ('/rebuild/oracles', '/tools', '/co')]; w = lambda p, t: open(r + p, 'w').write(t); w('/rebuild/oracles/self_symbols.tsv', 's\\n'); w('/rebuild/oracles/reloc_bindings.tsv', 'head\\n'); w('/after', 'after\\n')
        w('/co/vtgate2.py', 'import os, sys\\nE = os.environ; o = E["W"] + "/rebuild/oracles/"\\nprint(*[open(p).read().strip() for p in (o + "reloc_bindings.tsv", o + "self_symbols.tsv", E["VTG_EXTRA"], E["VTG_HEAD_BINDINGS"])], sys.argv[1])\\nprint("GATE2 OK")\\n')
        old = RB.ROOT, RB.CO; RB.ROOT, RB.CO = r, r + '/co'
        try:
            self.assertEqual(RB.class_table_option(d, ROW, 'o.obj', [(ROW, 1, NUM, NAME)], r + '/after', [], ''), [])
            for _ in (0, 1): o = RB.class_table_option(d, ROW, 'o.obj', [(ROW, 1, NUM, NAME), (ROW, 8, VNUM, VT)], r + '/after', [(ROW, 'x')], r + '/rebuild/oracles/reloc_bindings.tsv'); self.assertEqual(o[0], '--class-table'); self.assertEqual(open(o[1]).read(), 'after s %s\\tx head o.obj\\nGATE2 OK\\n' % ROW)
        finally: RB.ROOT, RB.CO = old
        self.assertEqual(open(r + '/rebuild/oracles/reloc_bindings.tsv').read(), 'head\\n')   # the tree itself is not changed
'''),
])
