#!/usr/bin/env python3
"""test_leafeq_eh.py: the proof of an EH funclet row whose parent function moves into a unit (kit/leafeq_eh.py, kit/funclet_row.py, respell_batch step 3).
  C  leafeq.py --eh on small COFF objects written here: a parent with its .text$x (two funclets and the handler) and .xdata$x (unwind table)
  M  the map: the funclet row's own lines together with its parent's in the kit's LEAFEQ.tsv; a name neither gives; two new names for one
  K  funclet_row.py: which funclet rows take --eh (a parent with its own LEAFEQ.tsv line, both columns of OPTION_S.tsv, the row's own line there, a whole
     unit, a wrong parent, a wrong leaf)
  H  HOME_CHANGE.tsv (kit/home_change.py): the stated selection change of a parent, in leafeq.py --eh and in land_check's own check
  S  LEAFEQ_SITE.tsv (kit/leafeq_site.py): one relocation in the funclets of the row's parent whose old name stands for two retail functions
  A  --data-addend: a parent whose data relocation changes name and addend together (R-B2-1), in the parent's own section only
  P  respell_batch.funclet_plan and the text of step 3; land_check.sh step 7d hands every row to funclet_row.py
No compiler. Run: python3 test_leafeq_eh.py [-v]"""
import atexit, contextlib, copy, io, os, shutil, struct, subprocess, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE); KT = os.path.join(LT, 'coordinator', 'kit')
sys.path[:0] = [HERE, KT, os.path.join(LT, 'coordinator')]; sys.dont_write_bytecode = True
import funclet_row as FR     # noqa: E402
import home_change as HC     # noqa: E402
import leafeq_site as LS     # noqa: E402
import leafeq_eh as EH       # noqa: E402
import respell_batch as RB   # noqa: E402
TMP = tempfile.mkdtemp(prefix='leafeq_eh_test_'); atexit.register(shutil.rmtree, TMP, True)
TEXT, RDATA = 0x60501020, 0x40301040
def coff(name, secs, syms):
    """secs: dicts name, ch, raw, rel [(offset, symbol, type)], sel, assoc (0-based); syms: (name, section 1-based or 0, value, class, type)"""
    strs = bytearray(4); tab = []; idx = {}; n = 0
    def nm(s):
        b = s.encode('latin1')
        if len(b) <= 8: return b.ljust(8, b'\0')
        o = len(strs); strs.extend(b + b'\0'); return b'\0\0\0\0' + struct.pack('<I', o)
    for i, s in enumerate(secs, 1):
        aux = struct.pack('<IHHIHBB', len(s['raw']), len(s['rel']), 0, 0, s.get('assoc', -1) + 1, s['sel'], 0).ljust(18, b'\0')
        tab.append(nm(s['name']) + struct.pack('<IhHBB', 0, i, 0, 3, 1) + aux); n += 2
    for x, sec, val, cls, typ in syms:
        idx.setdefault(x, n); tab.append(nm(x) + struct.pack('<IhHBB', val, sec, typ, cls, 0)); n += 1
    pos = 20 + 40 * len(secs); head = b''; data = b''
    for s in secs:
        raw = s['raw'] if s['name'] != '.sxdata' else b''.join(struct.pack('<I', idx[x]) for x in s['handlers'])
        rel = b''.join(struct.pack('<IIH', o, idx[x], t) for o, x, t in s['rel']); p = pos + len(data)
        head += s['name'].encode().ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, len(raw), p, p + len(raw), 0, len(s['rel']), 0, s['ch']); data += raw + rel
    struct.pack_into('<I', strs, 0, len(strs)); path = os.path.join(TMP, name)
    with open(path, 'wb') as f: f.write(struct.pack('<HHIIIHH', 0x14c, len(secs), 0, pos + len(data), n, 0, 0) + head + data + b''.join(tab) + bytes(strs))
    return path
def parent(leaf='??0A@@QAE@XZ', base='??1Base@@UAE@XZ', member='??1M@@UAE@XZ', n=100, extra=0):
    """(sections, symbols) of an object with the leaf; n: the first label number; extra: functions standing before it (a unit)"""
    t0, l0, l1 = '$T%d' % n, '$L%d' % (n + 1), '$L%d' % (n + 2); h = '__ehhandler$' + leaf; k = extra
    secs = [dict(name='.text', ch=TEXT, raw=b'\xc3', rel=[], sel=2) for _ in range(extra)]
    secs += [dict(name='.text', ch=TEXT, raw=b'\x6a\xff\x68\0\0\0\0\xe8\0\0\0\0\xc3', rel=[(3, h, 6), (8, base, 20)], sel=1),
             dict(name='.text$x', ch=TEXT, raw=b'\x8b\x4d\xf0\xe9\0\0\0\0' * 2 + b'\xb8\0\0\0\0\xe9\0\0\0\0', rel=[(4, base, 20), (12, member, 20), (17, t0, 6), (22, '___CxxFrameHandler', 20)], sel=5, assoc=k),
             dict(name='.xdata$x', ch=RDATA, raw=b'\xff\xff\xff\xff\0\0\0\0' + b'\0\0\0\0' * 2 + b'\x20\x05\x93\x19\x02\0\0\0\0\0\0\0', rel=[(4, l0, 6), (12, l1, 6), (24, t0, 6)], sel=5, assoc=k),
             dict(name='.debug$F', ch=0x42101040, raw=b'\0' * 16, rel=[(0, leaf, 7)], sel=5, assoc=k),
             dict(name='.sxdata', ch=0x00000200, raw=b'', rel=[], sel=0, handlers=[h])]
    secs[-1].pop('sel'); secs[-1]['sel'] = 0
    syms = [('?f%d@@YAXXZ' % i, i + 1, 0, 2, 0x20) for i in range(extra)]
    syms += [(leaf, k + 1, 0, 2, 0x20), (l0, k + 2, 0, 3, 0), (l1, k + 2, 8, 3, 0), (h, k + 2, 16, 3, 0x20), (t0, k + 3, 0, 3, 0)]
    syms += [(x, 0, 0, 2, 0x20) for x in (base, member, '___CxxFrameHandler', '??1Other@@UAE@XZ')]
    return secs, syms
OLD, NEW = ('??0A@@QAE@XZ', '??1Base@@UAE@XZ', '??1M@@UAE@XZ'), ('??0CReal@@QAE@XZ', '??1CRealBase@@UAE@XZ', '??1CRealMember@@UAE@XZ')
def mapfile(name, lines):
    p = os.path.join(TMP, name); open(p, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % l for l in lines)); return p
MAP = mapfile('m', list(zip(OLD, NEW))[1:])
def run(new, off='0x0', head=None, old=OLD[0], leaf=NEW[0], mp=MAP, tool='leafeq.py', opts=None):
    h = coff('h.obj', *(head or parent(*OLD))); n = coff('n.obj', *new)
    r = subprocess.run([sys.executable, os.path.join(KT, tool)] + (['--eh', '--funclet', off] if opts is None else opts) + [h, n, old, leaf, mp], capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr
def unit(): return parent(*NEW, n=7000, extra=3)
class Compare(unittest.TestCase):
    def passes(self, r): self.assertEqual(r[0], 0, r[1]); self.assertIn('LEAFEQ PASS (--eh: ', r[1].splitlines()[-1])
    def fails(self, r, why): self.assertEqual(r[0], 1, r[1]); self.assertIn('LEAFEQ FAIL (--eh: ', r[1].splitlines()[-1]); self.assertIn(why, r[1])
    def test_unit_passes(self):
        r = run(unit(), '0x8'); self.passes(r)
        self.assertIn('LEAFEQ_EH funclet: label $L102 in HEAD, $L7002 in new, at section 1 (.text$x) +0x8', r[1]); self.assertIn('0 in HEAD, 3 in new', r[1])
        for a, b in zip(OLD, NEW): self.assertIn('LEAFEQ_EH map line used: %s -> %s' % (a, b), r[1])
        self.assertIn('__ehhandler$' + NEW[0], r[1])
    def test_one_byte_in_a_funclet(self): s, y = unit(); s[4]['raw'] = b'\x8b\x4d\xec' + s[4]['raw'][3:]; self.fails(run((s, y)), 'section 1 (.text$x): bytes differ')
    def test_funclet_calls_another_destructor(self): s, y = unit(); s[4]['rel'][1] = (12, '??1Other@@UAE@XZ', 20); self.fails(run((s, y)), 'section 1 (.text$x): relocations differ')
    def test_a_name_the_map_does_not_give(self): self.fails(run(unit(), mp=mapfile('m1', [(OLD[1], NEW[1])])), 'relocations differ')
    def test_another_unwind_state(self): s, y = unit(); s[5]['raw'] = b'\0' + s[5]['raw'][1:]; self.fails(run((s, y)), 'section 2 (.xdata$x): bytes differ')
    def test_another_handler_in_the_table(self): s, y = unit(); s[5]['rel'][0] = (4, '$L7002', 6); self.fails(run((s, y)), 'section 2 (.xdata$x): relocations differ')
    def test_one_funclet_missing(self):
        s, y = unit(); s[4]['raw'] = s[4]['raw'][8:]; s[4]['rel'] = [(o - 8, x, t) for o, x, t in s[4]['rel'][1:]]; self.fails(run((s, y)), 'section 1 (.text$x): size differ')
    def test_two_funclets_in_another_order(self): s, y = unit(); s[4]['rel'][:2] = [(4, NEW[2], 20), (12, NEW[1], 20)]; self.fails(run((s, y)), 'section 1 (.text$x): relocations differ')
    def test_two_labels_changed_places(self):
        s, y = unit(); y = [(a, b, {'$L7001': 8, '$L7002': 0}.get(a, v), c, d) for a, b, v, c, d in y]; self.fails(run((s, y)), 'section 2 (.xdata$x): relocations differ')
    def test_two_tied_sections_swapped(self):
        s, y = unit(); s[4], s[5] = s[5], s[4]; y = [(a, {5: 6, 6: 5}.get(b, b), v, c, d) for a, b, v, c, d in y]; self.fails(run((s, y)), 'name differ')
    def test_text_x_tied_to_another_function(self): s, y = unit(); s[4]['assoc'] = 0; self.fails(run((s, y)), 'new: no .text$x tied to the leaf')
    def test_no_text_x_at_head(self): s, y = parent(*OLD); s[1]['name'] = '.text'; self.fails(run(unit(), head=(s, y)), 'HEAD: no .text$x tied to the leaf')
    def test_a_tied_section_missing(self): s, y = unit(); s[5]['assoc'] = 0; self.fails(run((s, y)), 'tied sections: 2 v 1')
    def test_pick_any_against_strong(self):
        s, y = unit(); s[3]['sel'] = 2; self.fails(run((s, y)), 'COMDAT selection of the leaf: NODUPLICATES v ANY (no --parent)')
        h = parent(*OLD); h[0][0]['sel'] = 2; self.fails(run(unit(), head=h), 'COMDAT selection of the leaf: ANY v NODUPLICATES (no --parent)')
    def test_alignment(self):
        for k in (3, 4): s, y = unit(); s[k]['ch'] = 0x60101020; self.fails(run((s, y)), 'characteristics differ')
    def test_plain_function(self):
        s, y = unit(); h = parent(*OLD); h[0][1:3] = []; h[0][0]['rel'] = h[0][0]['rel'][1:]; h[1][:] = [q for q in h[1] if q[0][0] != '$' and '__ehhandler' not in q[0]]; h[0][-1]['handlers'] = []
        self.fails(run((s, y), head=h), 'HEAD: no .text$x tied to the leaf')
    def test_no_funclet_at_the_offset(self): self.fails(run(unit(), '0x4'), 'funclet at +0x4')
    def test_label_outside_the_group(self):
        def add(o, extra, raw):
            s, y = o; s.append(dict(name='.rdata', ch=RDATA, raw=raw, rel=[], sel=0)); y.append(('$T9%d' % extra, len(s), 0, 3, 0)); s[extra + 2]['rel'][2] = (24, '$T9%d' % extra, 6); return s, y
        self.passes(run(add(unit(), 3, b'abcd'), head=add(parent(*OLD), 0, b'abcd')))
        self.fails(run(add(unit(), 3, b'abce'), head=add(parent(*OLD), 0, b'abcd')), 'section 3 (.rdata): bytes differ')
        self.fails(run(unit(), head=add(parent(*OLD), 0, b'abcd')), 'sections a label names outside the group: 1 v 0')
    def test_handler(self):
        s, y = unit(); s[-1]['handlers'] = ['?f0@@YAXXZ']; self.fails(run((s, y)), '.sxdata entries of the compared sections differ')
        s, y = unit(); y = [(a, b, 11 if a.startswith('__ehhandler') else v, c, d) for a, b, v, c, d in y]; self.fails(run((s, y)), 'symbols of the compared sections differ')
    def test_leaf_missing(self): self.fails(run(unit(), leaf='??0Nobody@@QAE@XZ'), 'new: 0 definitions of the leaf')
    def test_no_other_option(self):
        for o in (['--eh'], ['--retail-addr', '00c5c130', '--eh', '--funclet', '0x0'], ['--eh', '--funclet', '0x0', '--retail-addr', '00c5c130']): self.assertEqual(run(unit(), opts=o)[0], 2)
    def test_plain_leafeq_does_not_read_the_funclet(self):   # why --eh is needed, and that the plain form still answers as before
        s, y = unit(); s[4]['raw'] = b'\x8b\x4d\xec' + s[4]['raw'][3:]; r = run((s, y), opts=[], mp=mapfile('m2', list(zip(OLD, NEW))[1:] + [('__ehhandler$' + OLD[0], '__ehhandler$' + NEW[0])]))
        self.assertEqual(r, (0, 'LEAFEQ PASS (13 bytes, 2 relocations, map 4 lines)\n'))
class Lines(unittest.TestCase):
    """the kit's LEAFEQ.tsv: address, head leaf, new leaf, map old, map new"""
    def eh(self, own, *lines, new=None, row='00c698d0'):
        d = tempfile.mkdtemp(dir=TMP); open(d + '/LEAFEQ.tsv', 'w').write('address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n' + ''.join('\t'.join(l) + '\n' for l in lines))
        return run(new or unit(), mp=mapfile('own', own), opts=['--eh', '--funclet', '0x8', '--parent', d, row])
    B, M = (OLD[1], NEW[1]), (OLD[2], NEW[2])
    def pl(self, *pair, row='00c698d0', leaf=NEW[0]): return (row, OLD[0], leaf) + pair
    def test_own_lines_and_the_parents(self):
        for own, lines in (([self.B, self.M], []), ([self.B], [self.pl(*self.M)]), ([], [self.pl(*self.B), self.pl(*self.M)]), ([self.B], [self.pl(*self.B), self.pl(*self.M)])):
            r = self.eh(own, *lines); self.assertEqual(r[0], 0, r[1]); self.assertIn('LEAFEQ_EH map line used: %s -> %s' % self.M, r[1])
    def test_a_name_neither_gives_is_named(self):
        for r in (self.eh([self.B]), self.eh([self.B], self.pl(*self.B)), self.eh([self.B], self.pl(*self.M, row='00c6a280'))):   # none, the parent's without it, another row's
            self.assertEqual(r[0], 1, r[1]); self.assertIn('no map line gives %s, which is %s in the new object (section 1, .text$x +0xc)' % self.M, r[1]); self.assertNotIn('no map line gives ' + OLD[1], r[1])
    def test_two_new_names_for_one(self):
        r = self.eh([self.B, self.M], self.pl(OLD[1], '??1Other@@UAE@XZ')); self.assertEqual(r[0], 1); self.assertIn('two new names for ' + OLD[1], r[1])
        r = self.eh([self.B, self.M], self.pl(leaf='??0Else@@QAE@XZ')); self.assertEqual(r[0], 1); self.assertIn('two new names for ' + OLD[0], r[1])
    def test_a_real_constant_line_is_no_rename(self): r = self.eh([self.B, self.M], self.pl('__real@3f800000', '__real@40000000', '1c'), self.pl('__real@3f800000', '__real@40400000', '20')); self.assertEqual(r[0], 0, r[1])
    def test_a_mapped_name_that_still_differs(self):
        n = unit(); n[0][4]['rel'][1] = (12, '??1Other@@UAE@XZ', 20); r = self.eh([self.B, self.M], new=n); self.assertEqual(r[0], 1); self.assertNotIn('no map line', r[1]); self.assertIn('relocations differ', r[1])
class DataAddend(unittest.TestCase):
    X, Y = '?g_pfnReport@@3P6GXJ@ZA', '?CODA@@3VCCodaContext@@A'
    def obj(self, o, name, add, sec=0, at=8):
        s, y = o; k = sec + (3 if len(s) > 5 else 0); s[k]['raw'] = s[k]['raw'][:at] + struct.pack('<I', add) + s[k]['raw'][at + 4:]
        s[k]['rel'] = [(q, name, 6) if q == at else (q, x, t) for q, x, t in s[k]['rel']]; y.append((name, 0, 0, 2, 0)); return s, y
    def eh(self, new=None, head=None, pair=None, bind=None, lines=1, opt=1):
        d = tempfile.mkdtemp(dir=TMP); open(d + '/LEAFEQ.tsv', 'w').write('address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n' + ('00c3dcd0\t%s\t%s\t%s\t%s\n' % (OLD[0], NEW[0], OLD[1], NEW[1]) if lines else ''))
        p = mapfile('pairs', [pair or (self.X, self.Y)]); b = os.path.join(TMP, 'bind'); open(b, 'w').write('symbol\ttarget\twitness\n' + ''.join('%s\t%s\tw\n' % q for q in bind or [(self.X, '0143bbd4'), (self.Y, '0143bb58'), (self.Y, '0143bb58')]))
        return run(new or self.obj(unit(), self.Y, 0x7c), head=head or self.obj(parent(*OLD), self.X, 0), opts=['--eh', '--funclet', '0x8', '--parent', d, '00c3dcd0'] + (['--data-addend', p, b] if opt else []))
    def test_accepted(self):
        r = self.eh(); self.assertEqual(r[0], 0, r[1]); self.assertIn('LEAFEQ_DATA_ADDEND +0x8 %s 0x0143BBD4+0 == %s 0x0143BB58+124 = 0x0143BBD4' % (self.X, self.Y), r[1])
    def test_not_used_when_nothing_changes(self): r = self.eh(new=unit(), head=parent(*OLD)); self.assertEqual(r[0], 0, r[1]); self.assertNotIn('LEAFEQ_DATA_ADDEND', r[1])
    def test_refused(self):
        w = {'without the option': dict(opt=0), 'the parent has no line': dict(lines=0), 'another byte': dict(new=self.obj(unit(), self.Y, 0x78)), 'the pair is not listed': dict(pair=(self.X, '?Other@@3HA')),
             'two addresses': dict(bind=[(self.X, '0143bbd4'), (self.X, '0143bbd8'), (self.Y, '0143bb58')]), 'no address': dict(bind=[(self.Y, '0143bb58')])}
        for k, a in w.items():
            r = self.eh(**a); self.assertEqual(r[0], 1, k + r[1]); self.assertNotIn('LEAFEQ_DATA_ADDEND', r[1]); self.assertIn('section 0 (.text)', r[1])
    def test_another_byte_of_the_parent(self): n = self.obj(unit(), self.Y, 0x7c); n[0][3]['raw'] = b'\x6b' + n[0][3]['raw'][1:]; r = self.eh(new=n); self.assertEqual(r[0], 1, r[1]); self.assertIn('section 0 (.text): bytes differ', r[1])
    def test_never_in_a_funclet(self): r = self.eh(new=self.obj(unit(), self.Y, 0x7c, 1, 4), head=self.obj(parent(*OLD), self.X, 0, 1, 4)); self.assertEqual(r[0], 1, r[1]); self.assertIn('section 1 (.text$x)', r[1]); self.assertNotIn('LEAFEQ_DATA_ADDEND', r[1])
R1, R2, RULE = '00c698d0', '00c6a280', 'EXTRA_RULES 2026-12-22, five reverb rows'
class HomeChange(unittest.TestCase):
    def kit(self, *lines, rows=(R1, R2), head='address\tfrom\tto\trule'):
        d = tempfile.mkdtemp(dir=TMP); open(d + '/rows.txt', 'w').write('\n'.join(rows) + '\n'); open(d + '/HOME_CHANGE.tsv', 'w').write('\n'.join([head] + ['\t'.join(l) for l in lines]) + '\n'); return d
    def eh(self, d, new=2, head=1, row=R1, edit=None):
        h = parent(*OLD); h[0][0]['sel'] = head; n = unit(); n[0][3]['sel'] = new
        if edit: edit(n)
        return run(n, head=h, opts=['--eh', '--funclet', '0x8', '--parent', d, row])
    def refused(self, r, why): self.assertEqual(r[0], 1, r[1]); self.assertIn(why, r[1]); self.assertNotIn('LEAFEQ_EH HOME_CHANGE', r[1]); self.assertIn('LEAFEQ FAIL', r[1])
    GOOD = (R1, 'NODUPLICATES', 'ANY', RULE)
    def test_accepted(self):
        r = self.eh(self.kit(self.GOOD)); self.assertEqual(r[0], 0, r[1]); self.assertIn('LEAFEQ_EH HOME_CHANGE %s NODUPLICATES -> ANY (%s)\n' % (R1, RULE), r[1]); self.assertIn('LEAFEQ PASS', r[1])
    def test_the_harness_home(self):
        r = '00c09b70'; self.assertEqual(self.eh(self.kit((r,) + self.GOOD[1:], rows=(r,)), row=r)[0], 0)
    def test_the_four_item_destructors(self):
        for r in ('00c1f540', '00c1fea0', '00c1fef0', '00c202f0'): self.assertEqual(self.eh(self.kit((r,) + self.GOOD[1:], rows=(r,)), row=r)[0], 0, r)
        for r in ('00c1ed80', '00c1edb0', '00c1feb0'): self.refused(self.eh(self.kit((r,) + self.GOOD[1:], rows=(r,)), row=r), 'none of the rows the file may hold')
    def test_a_parent_without_a_line(self): self.refused(self.eh(self.kit()), 'no line for ' + R1); self.refused(self.eh(tempfile.mkdtemp(dir=TMP)), 'no line for ' + R1)
    def test_a_line_for_another_row(self): self.refused(self.eh(self.kit((R2,) + self.GOOD[1:])), 'no line for ' + R1)
    def test_a_line_in_the_wrong_direction(self):
        d = self.kit((R1, 'ANY', 'NODUPLICATES', RULE)); self.refused(self.eh(d), 'only NODUPLICATES to ANY'); self.refused(self.eh(d, new=1, head=2), 'only NODUPLICATES to ANY'); self.refused(self.eh(self.kit(self.GOOD), new=1, head=2), 'states NODUPLICATES -> ANY')
    def test_another_selection(self): self.refused(self.eh(self.kit(self.GOOD), new=6), 'NODUPLICATES v LARGEST')
    def test_a_parent_that_is_no_kit_row(self): self.refused(self.eh(self.kit(self.GOOD, rows=(R2,))), 'no row of the kit')
    def test_a_row_the_file_may_not_hold(self): self.refused(self.eh(self.kit(('00b38780',) + self.GOOD[1:], rows=('00b38780',)), row='00b38780'), 'none of the rows the file may hold')
    def test_everything_else_has_to_be_equal(self):
        def f(n): n[0][4]['raw'] = b'\x8b\x4d\xec' + n[0][4]['raw'][3:]
        r = self.eh(self.kit(self.GOOD), edit=f); self.assertEqual(r[0], 1); self.assertIn('section 1 (.text$x): bytes differ', r[1])
    def gate(self, d, sel=(1, 2), clash='', strong=True, objs=True):
        h, n = parent(*OLD), unit(); h[0][0]['sel'], n[0][3]['sel'] = sel; m, s = d + '/m', d + '/s'
        open(m, 'w').write('\t'.join([R1, coff('gh.obj', *h) if objs else d + '/none', coff('gn.obj', *n), OLD[0], NEW[0]]) + '\n')
        if strong: open(s, 'w').write('HEAD\t%s (pickany) v 0x00C6A9F0 (strong): x\n' % R1 + clash)
        r = subprocess.run([sys.executable, os.path.join(KT, 'home_change.py'), d, m, s], capture_output=True, text=True); return r.returncode, r.stdout + r.stderr
    def stops(self, r, why): self.assertEqual(r[0], 1, r[1]); self.assertIn(why, r[1])
    def test_gate_measures_every_line(self):
        self.assertEqual(self.gate(self.kit(self.GOOD)), (0, 'HOME_CHANGE.tsv'[:-4] + ' %s NODUPLICATES -> ANY, as measured (%s)\n' % (R1, RULE)))
        self.stops(self.gate(self.kit(self.GOOD), (1, 1)), 'measured NODUPLICATES -> NODUPLICATES'); self.stops(self.gate(self.kit(self.GOOD), (2, 2)), 'measured ANY -> ANY'); self.stops(self.gate(self.kit(self.GOOD), (2, 1)), 'measured ANY -> NODUPLICATES')
        self.stops(self.gate(self.kit(self.GOOD), objs=False), 'not found in the HEAD object'); self.stops(self.gate(self.kit(self.GOOD, (R2,) + self.GOOD[1:])), R2 + ': no objects to measure')
    def test_gate_needs_a_clean_strongdef(self):
        self.stops(self.gate(self.kit(self.GOOD), clash='CLASH\t%s (pickany) v 0x00C69930 (strong): y\n' % R1), 'not clean'); self.stops(self.gate(self.kit(self.GOOD), clash='CLASH\t00c69930 (strong) v 0x%s (pickany): y\n' % R1.upper()), 'not clean')
        self.assertEqual(self.gate(self.kit(self.GOOD), clash='CLASH\t00c69930 (strong) v 0x00C69940 (pickany): y\n')[0], 0); self.stops(self.gate(self.kit(self.GOOD), strong=False), 'no result of the strong-definition check')
    def said(self, d, sel, objs=True, more='', code=0):
        self.gate(d, sel, objs=objs); m = d + '/m'; open(m, 'a').write(more)
        r = subprocess.run([sys.executable, os.path.join(KT, 'home_change.py'), '--report', d, m], capture_output=True, text=True); self.assertEqual(r.returncode, code, r.stdout + r.stderr); return r.stdout
    def test_report_names_every_change(self):
        self.assertIn('%s NODUPLICATES -> ANY stated in HOME_CHANGE.tsv' % R1, self.said(self.kit(self.GOOD), (1, 2)))
        self.assertIn('%s NODUPLICATES -> ANY NOT STATED' % R1, self.said(self.kit(), (1, 2), code=1)); self.assertIn('%s NODUPLICATES -> ANY NOT STATED' % R1, self.said(tempfile.mkdtemp(dir=TMP), (1, 2), code=1))
        self.assertIn('%s ANY -> NODUPLICATES NOT STATED' % R1, self.said(self.kit(), (2, 1), code=1))
        self.assertEqual(self.said(self.kit(), (1, 1)), 'SELECTION_CHANGE summary: 1 rows measured, 1 unchanged, 0 changed, 0 not measured\n')
    def strong(self, *lines, head='address\treason', kit=None):
        d = kit or self.kit(); open(d + '/TO_STRONG.tsv', 'w').write('\n'.join([head] + ['\t'.join(l) for l in lines]) + '\n'); return d
    def test_report_stops_an_unstated_strong_home(self):
        o = self.said(self.kit(), (2, 1), code=1); self.assertIn('TO_STRONG.tsv: %s goes from pick-any to strong and has no line' % R1, o)
        self.assertIn('no line', self.said(tempfile.mkdtemp(dir=TMP), (2, 1), code=1))
        self.assertIn('%s ANY -> NODUPLICATES stated in TO_STRONG.tsv (why)' % R1, self.said(self.strong((R1, 'why')), (2, 1)))
        self.assertIn('no line', self.said(self.kit(self.GOOD), (2, 1), code=1))      # a line of HOME_CHANGE.tsv says nothing about this direction
    def test_report_refuses_a_wrong_strong_line(self):
        for sel in ((1, 1), (1, 2), (2, 2)): self.assertIn('no change from pick-any to strong was measured', self.said(self.strong((R1, 'why')), sel, code=1))
        for d, why in ((self.strong((R1, '')), 'two filled columns'), (self.strong((R1, 'why'), (R1, 'why')), 'two lines'), (self.strong(('00b38780', 'why')), 'no row of the kit'),
                       (self.strong((R1, 'why'), head='address'), 'the header'), (self.strong((R1.upper(), 'why')), 'two filled columns')): self.assertIn(why, self.said(d, (2, 1), code=1))
    def test_report_says_what_it_could_not_measure(self):
        o = self.said(self.kit(), (1, 2), objs=False); self.assertIn('not measured: its function is not found in the HEAD object', o); self.assertIn('0 rows measured, 0 unchanged, 0 changed, 1 not measured', o)
        x = os.path.join(TMP, 'junk.obj'); open(x, 'wb').write(b'no object'); o = self.said(self.kit(self.GOOD), (1, 2), more='\t'.join([R2, x, x, 'a', 'b']) + '\nshort line\n')
        self.assertIn(R2 + ' not measured: ', o); self.assertIn('unreadable line: short line', o); self.assertIn('1 rows measured, 0 unchanged, 1 changed, 2 not measured', o)
    def test_kind(self):
        for leaf, k in (('??_GCItemList@@UAEPAXI@Z', 'deleting destructor'), ('??_ECItemList@@UAEPAXI@Z', 'deleting destructor'), ('??$__find@PAH@std@@YAPAHPAH0@Z', 'template'),
                        ('??1?$PKCTRList@UCItem@@@@UAE@XZ', 'template'), ('?Find@?$PKCTRList@UCItem@@@@UAEPAUCItem@@PBU2@@Z', 'template'), ('??1CItemList@@UAE@XZ', ''), ('??0CItemList@@QAE@J@Z', ''),
                        ('?Set@CThing@@QAEXABV?$vector@H@std@@@Z', ''), ('?Run@CThing@@QAEXXZ', ''), ('??_7CItemList@@6B@', '')): self.assertEqual(HC.kind(leaf), k, leaf)
    def test_malformed(self):
        for d in (self.kit(self.GOOD, head='address\tfrom\tto'), self.kit(self.GOOD[:3]), self.kit(self.GOOD[:3] + ('',)), self.kit(self.GOOD, self.GOOD), self.kit((R1.upper(),) + self.GOOD[1:])): self.assertEqual(self.gate(d)[0], 1); self.assertEqual(self.eh(d)[0], 1)
    def test_options(self):
        self.assertEqual(FR.options(R1, 8, 'k'), ['--eh', '--funclet', '0x8', '--parent', 'k', R1])
ROW, TWO, A1, A2 = '01216c00', '??1Two@@QAE@XZ', '00cb1890', '00ca7a10'   # HEAD's name TWO stands for A1 in the parent and for A2 in the row's funclet
def exe(target=A2, op=0xe9, va=0x01216c03):
    """a PE file of one section around the row: the byte op at va, then the REL32 field to target"""
    d = bytearray(0x400); d[0x3c:0x40] = struct.pack('<I', 0x80); struct.pack_into('<4sHHIIIHH', d, 0x80, b'PE\0\0', 0x14c, 1, 0, 0, 0, 0xe0, 0); struct.pack_into('<I', d, 0x80 + 52, 0x400000)
    struct.pack_into('<8sIIII', d, 0x80 + 24 + 0xe0, b'.text', 0x200, 0xe16b00, 0x200, 0x200); o = 0x200 + va - 0x01216b00; d[o:o + 5] = bytes([op]) + struct.pack('<i', int(target, 16) - va - 5)
    p = os.path.join(TMP, 'x.exe'); open(p, 'wb').write(d); return p
class Site(unittest.TestCase):
    LINE = (ROW, '1', 'c', TWO, NEW[2]); H = ((TWO, A1),); W = ((NEW[1], A1), (NEW[2], A2)); LOG = 'LEAFEQ_SITE %s section 1 +0xc: %s -> %s, retail 0x%s; elsewhere %s, at HEAD 0x%s' % (ROW, TWO, NEW[2], A2, NEW[1], A1)
    def kit(self, *lines, head='\t'.join(LS.HEAD)):
        d = tempfile.mkdtemp(dir=TMP); open(d + '/LEAFEQ_SITE.tsv', 'w').write('\n'.join([head] + ['\t'.join(l) for l in lines]) + '\n'); return d
    def go(self, d=None, off='0x8', edit=None, eh=None, m=((TWO, NEW[1]),), hb=H, nb=W, x=None, site=True):
        h, n = parent(OLD[0], TWO, TWO), unit()
        if eh: eh(h)
        if edit: edit(n)
        for f, b in (('hb', hb), ('nb', nb)): open(os.path.join(TMP, f), 'w').write('symbol\ttarget\taddress\n' + ''.join('%s\t%s\t-\n' % y for y in b))
        s = ['--site', ROW, x or exe(), os.path.join(TMP, 'hb'), os.path.join(TMP, 'nb')] if site else []
        return run(n, head=h, mp=mapfile('sm', m), opts=['--eh', '--funclet', off, '--parent', d or self.kit(self.LINE), P] + s)
    def refused(self, r, why): self.assertEqual(r[0], 1, r[1]); self.assertIn(why, r[1]); self.assertIn('LEAFEQ FAIL', r[1]); self.assertIn('LEAFEQ_SITE lines used: 0 of 1', r[1]); self.assertIn('relocations differ', r[1])
    def test_accepted(self):
        r = self.go(); self.assertEqual(r[0], 0, r[1]); self.assertIn(self.LOG + '\nLEAFEQ_SITE lines used: 1 of 1\n', r[1]); self.assertIn('LEAFEQ PASS', r[1])
    def test_a_call_too(self):   # E8, in HEAD, new and the exe
        def f(o): s = o[0][-4]; s['raw'] = s['raw'][:11] + b'\xe8' + s['raw'][12:]
        self.assertEqual(self.go(edit=f, eh=f, x=exe(op=0xe8))[0], 0)
    def test_needed(self):   # without the file, or without --site, the two objects differ
        for r in (self.go(tempfile.mkdtemp(dir=TMP)), self.go(site=False)): self.assertEqual(r[0], 1); self.assertIn('section 1 (.text$x): relocations differ', r[1]); self.assertNotIn('LEAFEQ_SITE', r[1])
    def test_another_funclet_of_the_parent(self):   # the row's funclet is +0x0 to +0x8, the line names +0xc in the parent's other funclet: read in the exe at the same distance
        r = self.go(off='0x0', x=exe(va=0x01216c0b)); self.assertEqual(r[0], 0, r[1]); self.assertIn(self.LOG, r[1])
        self.refused(self.go(off='0x0'), 'the byte before the field is not one E8 or E9'); self.refused(self.go(off='0x0', x=exe(A1, va=0x01216c0b)), 'Fable.exe goes to 0x%s there' % A1)
    def test_the_first_funclet_of_the_block(self):   # the row is the second one, the line names +0x4 of the first
        def swap(o, a, b): r = o[0][-4]['rel']; r[0], r[1] = (4, a, 20), (12, b, 20)
        r = self.go(self.kit(self.LINE[:2] + ('4',) + self.LINE[3:]), edit=lambda n: swap(n, NEW[2], NEW[1]), x=exe(va=0x01216bfb), eh=None); self.assertEqual(r[0], 0, r[1]); self.assertIn('section 1 +0x4: ', r[1])
    def test_the_handler_is_no_funclet(self): self.refused(self.go(self.kit(self.LINE[:2] + ('16',) + self.LINE[3:])), 'in no funclet of the parent'); self.refused(self.go(self.kit(self.LINE[:2] + ('11',) + self.LINE[3:])), 'in no funclet of the parent')
    def test_another_place(self):
        self.refused(self.go(self.kit(self.LINE[:2] + ('a',) + self.LINE[3:])), 'no REL32 relocation at +0xa')
        for k in '0', '2', '3', '9': self.refused(self.go(self.kit(self.LINE[:1] + (k,) + self.LINE[2:])), 'section %s is no .text$x tied to the parent' % k)
    def test_not_rel32(self):
        def f(n): n[0][4]['rel'][1] = (12, NEW[2], 6)
        self.refused(self.go(edit=f), 'new: no REL32'); self.refused(self.go(eh=lambda h: h[0][1]['rel'].__setitem__(1, (12, TWO, 6))), 'HEAD: no REL32')
    def test_other_names(self):
        self.refused(self.go(self.kit(self.LINE[:3] + (OLD[2], NEW[2]))), 'HEAD names %s there, not %s' % (TWO, OLD[2])); self.refused(self.go(self.kit(self.LINE[:4] + ('??1Other@@UAE@XZ',))), 'new names %s there, not ??1Other@@UAE@XZ' % NEW[2])
    def test_retail_goes_elsewhere(self): self.refused(self.go(x=exe(A1)), 'Fable.exe goes to 0x%s there; %s stands for %s after the kit' % (A1, NEW[2], A2))
    def test_no_exe(self): self.refused(self.go(x=os.path.join(TMP, 'none.exe')), 'Fable.exe holds no bytes')
    def test_the_new_name_needs_one_address(self):
        self.refused(self.go(nb=self.W[:1]), 'stands for no address after the kit'); self.refused(self.go(nb=self.W + ((NEW[2], '00401000'),)), 'stands for 00401000 %s after the kit' % A2)
    def test_the_old_name_at_head(self):
        r = self.go(hb=()); self.assertEqual(r[0], 0, r[1]); self.assertIn('at HEAD without address', r[1])
        self.refused(self.go(hb=((TWO, A2),)), 'stands for %s at HEAD' % A2); self.refused(self.go(hb=((TWO, A1), (TWO, '00401000'))), 'at HEAD, not for one other address')
    def test_the_byte_before_the_field(self):
        def f(o): s = o[0][-4]; s['raw'] = s['raw'][:11] + b'\xe8' + s['raw'][12:]
        def g(o): s = o[0][-4]; s['raw'] = s['raw'][:11] + b'\x90' + s['raw'][12:]
        w = 'not one E8 or E9'; self.refused(self.go(x=exe(op=0xe8)), w); self.refused(self.go(edit=f), w); self.refused(self.go(eh=f), w); self.refused(self.go(edit=f, eh=f), w); self.refused(self.go(edit=g, eh=g, x=exe(op=0x90)), w)
    def test_an_addend(self):
        def f(o): s = o[0][-4]; s['raw'] = s['raw'][:12] + b'\x01' + s['raw'][13:]
        self.refused(self.go(edit=f, eh=f), 'holds an addend')
    def test_the_map_has_to_give_another_name(self): self.refused(self.go(m=((TWO, NEW[2]),)), 'the map gives %s for %s, so the line is not needed' % (NEW[2], TWO)); self.refused(self.go(m=()), 'the map gives no new name for ' + TWO)
    def test_everything_else_has_to_be_equal(self):
        def by(k): return lambda n: n[0][4].__setitem__('raw', n[0][4]['raw'][:k] + b'\x77' + n[0][4]['raw'][k + 1:])
        for k in (0, 8, 10, 16): r = self.go(edit=by(k)); self.assertEqual(r[0], 1, r[1]); self.assertIn('section 1 (.text$x): bytes differ', r[1])
        r = self.go(edit=lambda n: n[0][4]['rel'].__setitem__(0, (4, NEW[2], 20))); self.assertEqual(r[0], 1); self.assertIn('LEAFEQ_SITE lines used: 1 of 1', r[1]); self.assertIn('relocations differ', r[1])
        r = self.go(edit=lambda n: n[0][3]['rel'].__setitem__(1, (8, NEW[2], 20))); self.assertEqual(r[0], 1); self.assertIn('section 0 (.text): relocations differ', r[1])
    def test_malformed(self):
        for d in (self.kit(self.LINE, head='address\tsection'), self.kit(self.LINE, self.LINE), self.kit(self.LINE, self.LINE[:4]), self.kit(self.LINE, (ROW.upper(),) + self.LINE[1:]), self.kit(self.LINE, self.LINE[:2] + ('x',) + self.LINE[3:])): self.assertEqual(self.go(d)[0], 1); self.assertEqual(subprocess.run([sys.executable, os.path.join(KT, 'leafeq_site.py'), d, d], capture_output=True).returncode, 1)
    def test_only_with_eh(self):
        r = run(unit(), opts=['--site', ROW, 'a', 'b', 'c']); self.assertNotEqual(r[0], 0); r = run(unit(), opts=['--eh', '--funclet', '0x8', '--site', ROW, 'a', 'b', 'c']); self.assertEqual(r[0], 2)
    README = 'x\n\nThe funclet row 0x01216C00: the parent calls 0x00CB1890,\nthe funclet jumps to 0x00CA7A10.\n\ny\n'
    def gate(self, d, readme=README, log=None, last='LEAFEQ PASS (--eh: leaf)'):
        l = tempfile.mkdtemp(dir=TMP); open(d + '/README.md', 'w').write(readme)
        if log != '': open(l + '/LEAFEQ_%s.txt' % ROW, 'w').write((log or self.LOG) + '\n' + last + '\n')
        r = subprocess.run([sys.executable, os.path.join(KT, 'leafeq_site.py'), d, l], capture_output=True, text=True); return r.returncode, r.stdout + r.stderr
    def test_gate_every_line_used(self):
        self.assertEqual(self.gate(self.kit(self.LINE)), (0, 'LEAFEQ_SITE.tsv: 1 of 1 lines used\n'))
        for r in (self.gate(self.kit(self.LINE), log=''), self.gate(self.kit(self.LINE), last='LEAFEQ FAIL (--eh: leaf)'), self.gate(self.kit(self.LINE), log='x')): self.assertEqual(r[0], 1); self.assertIn('the line was not used', r[1]); self.assertIn('0 of 1 lines used', r[1])
        r = self.gate(self.kit(self.LINE, ('01216c10',) + self.LINE[1:])); self.assertEqual(r[0], 1); self.assertIn('01216c10 section 1 +0xc: the line was not used', r[1]); self.assertIn('1 of 2 lines used', r[1])
    def test_gate_the_readme(self):
        for x in (ROW, A1, A2):
            r = self.gate(self.kit(self.LINE), readme=self.README.replace('0x' + x.upper(), '-')); self.assertEqual(r[0], 1, x); self.assertIn('no paragraph of README.md names', r[1])
        self.assertEqual(self.gate(self.kit(self.LINE), readme=self.README.replace(',\n', ',\n\n'))[0], 1)
F, P, U, T2 = '01216500', '00c69930', '00c6a650', '00c69960'
SRC = {P: '00/c6/A_x_%s.cpp' % P, U: '00/c6/U_x_%s.cpp' % U, T2: '00/c6/B_x_%s.cpp' % T2}
THIN = '// a thin row\n#include "../src/compiled/%s"\n'
FUN = '// EH unwind funclet @ 0x01216500 of A::A (parent @ 0x00C69930): one block\n// after the function.\n// Grade: the parent\'s object, funclet block\n//        offset 0x8.\n#include "../src/compiled/%s"\n' % SRC[P]
class Key(unittest.TestCase):
    def units(self, pairs, new=None, head=None):
        new = {F: FUN, P: THIN % SRC[U], T2: THIN % SRC[U], U: '// Leaf: ?u@@YAXXZ\nint u;\n', **(new or {})}; head = {F: FUN, P: '// Leaf: ??1A@@QAE@XZ\nint p;\n', T2: 'int t;\n', U: 'int u;\n', **(head or {})}
        return FR.unit_rows(pairs, new.get, head.get)
    def refused(self, r, why): self.assertEqual(r[:2], ('', None)); self.assertIn(why, r[2])
    def test_parent_in_the_thin_column(self): self.assertEqual(FR.key(FUN, FUN, self.units([(P, U), (F, P)])), (P, 8, ''))
    def test_parent_in_the_unit_column(self): self.assertEqual(FR.key(FUN, FUN, self.units([(T2, P), (F, P)], {T2: THIN % SRC[P], P: 'int p;\n'})), (P, 8, ''))
    def test_parent_in_neither(self): self.refused(FR.key(FUN, FUN, self.units([(T2, U)])), 'no thin row and no unit')
    def test_the_rows_own_line_does_not_count(self): self.refused(FR.key(FUN, FUN, self.units([(F, P)])), 'no thin row and no unit')
    def test_a_unit_that_was_whole_at_head(self):
        self.refused(FR.key(FUN, FUN, self.units([(P, U), (F, P)], head={P: THIN % SRC[U]})), 'moves no function into the unit')
        self.assertEqual(FR.key(FUN, FUN, self.units([(P, U), (T2, U), (F, P)], head={P: THIN % SRC[U]})), (P, 8, ''))   # another function joins it
    def kit(self, rows, lines, pairs=()):
        d = tempfile.mkdtemp(dir=TMP); w = lambda n, t: open(os.path.join(d, n), 'w').write(t); w('rows.txt', ''.join(x + '\n' for x in rows)); w('OPTION_S.tsv', 'thin\tparent\n' + ''.join('%s\t%s\n' % x for x in pairs))
        w('LEAFEQ.tsv', 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n' + ''.join('%s\t??1A@@QAE@XZ\t??1A@@QAE@XZ\n' % x for x in lines)); return d
    def test_a_parent_with_its_own_line(self):
        self.assertEqual(FR.key(FUN, FUN, {}, FR.leafeq_rows(self.kit([F, P], [F, P]))), (P, 8, ''))
        self.assertEqual(FR.key(FUN, FUN, self.units([(P, U)], head={P: THIN % SRC[U]}), FR.leafeq_rows(self.kit([F, P], [P]))), (P, 8, ''))   # in a unit that was whole at HEAD too
    def test_a_parent_that_is_a_row_without_a_line(self): self.refused(FR.key(FUN, FUN, {}, FR.leafeq_rows(self.kit([F, P], [F]))), 'has no LEAFEQ.tsv line')
    def test_a_parent_that_is_not_in_the_kit(self):
        for k in (self.kit([F], [F]), self.kit([F], [F, P]), tempfile.mkdtemp(dir=TMP)): self.refused(FR.key(FUN, FUN, {}, FR.leafeq_rows(k)), 'has no LEAFEQ.tsv line as a row of the kit')
    def test_not_only_an_include(self):
        for t in (FUN + 'int x;\n', '#define X\n' + FUN, FUN.replace('#include', '// #include')): self.refused(FR.key(t, FUN, {P: True}), 'not only the include'); self.refused(FR.key(FUN, t, {P: True}), 'not only the include')
    def test_the_parent_differs(self): self.refused(FR.key(FUN, FUN.replace(SRC[P], SRC[T2]), {P: True, T2: True}), 'parent differs'); self.refused(FR.key(FUN.replace('0x00C69930', '0x00C69960'), FUN, {P: True}), 'parent differs')
    def test_no_offset(self): self.refused(FR.key(FUN.replace('offset 0x8', ''), FUN, {P: True}), 'funclet block offset')
    def test_which_rows_are_funclet_rows(self):
        for t in (FUN, FUN.replace('unwind ', ''), '// Flags: /EHsc\n' + FUN, FUN.replace('\n', '\r\n')): self.assertTrue(FR.is_funclet(t))
        for t in (THIN % SRC[U], 'int a;\n' + FUN, '// see EH unwind funclet @ 0x01216500\nint a;\n', ''): self.assertFalse(FR.is_funclet(t))
    def test_the_parents_name(self):
        self.assertEqual(FR.leaf_of(F, P, {F: '?other@@YAXXZ', P: '??1A@@QAE@XZ'}, '// Leaf: ??1B@@QAE@XZ\n'), '??1A@@QAE@XZ'); self.assertEqual(FR.leaf_of(F, P, {F: '?other@@YAXXZ'}, '// Leaf: ??1B@@QAE@XZ\n'), '??1B@@QAE@XZ')
        self.assertEqual(FR.leaf_of(F, P, {F: '??1A@@QAE@XZ'}, '// Leaf: ~A\n'), '??1A@@QAE@XZ'); self.assertEqual(FR.leaf_of(F, P, {}, ''), '')
    def test_command(self):
        """main() as land_check calls it: silent for an ordinary row, the options for a funclet row, a reason otherwise"""
        d = self.kit([F, P], [F], [(F, P), (P, U)]); w = lambda n, t: open(os.path.join(d, n), 'w').write(t) and os.path.join(d, n)
        h, s = w('h', FUN), w('s', '%s\t??1A@@QAE@XZ\tMATCH\n%s\t?x@@YAXXZ\n' % (P, F)); keep = FR.unit_rows; ph = lambda q: ''
        us = self.units([(F, P), (P, U)]); FR.unit_rows = lambda pairs: us if pairs == [(F, P), (P, U)] else keep(pairs)
        try:
            def go(*a):
                b = io.StringIO()
                with contextlib.redirect_stdout(b): return FR.main(*a), b.getvalue()
            A = '??1A@@QAE@XZ'; self.assertEqual(go(F, h, h, d, s, A, ph), (None, '--eh --funclet 0x8 --parent %s %s\n' % (d, P))); self.assertIn('is not its parent', go(F, h, h, d, s, '?x@@YAXXZ', ph)[0])
            k = self.kit([F, P], [F, P]); self.assertEqual(go(F, h, h, k, s, A, ph), (None, '--eh --funclet 0x8 --parent %s %s\n' % (k, P)))
            self.assertIn('no thin row', go(F, h, h, os.path.join(d, 'none'), s, A, ph)[0]); p = w('p', THIN % SRC[U]); self.assertEqual(go(P, p, p, d, s, A, ph), (None, ''))
        finally: FR.unit_rows = keep
class Plan(unittest.TestCase):
    HSY = {0: dict(name='??1A@@QAE@XZ', sec=1), 1: dict(name='??1Base@@UAE@XZ', sec=0)}
    MP = [('??1A@@QAE@XZ', '??1CReal@@UAE@XZ', {}), ('??1Base@@UAE@XZ', '??1CRealBase@@UAE@XZ', {})]
    def test_plan(self):
        self.assertEqual(RB.funclet_plan(F, FUN, FUN, {P: True}, set(), {P: '??1A@@QAE@XZ'}, self.HSY, self.MP, ''), (('??1A@@QAE@XZ', '??1CReal@@UAE@XZ'), [('??1Base@@UAE@XZ', '??1CRealBase@@UAE@XZ')], 8, ''))
        self.assertEqual(RB.funclet_plan(F, FUN, FUN, {P: True}, set(), {P: '??1A@@QAE@XZ'}, self.HSY, [], ''), (('??1A@@QAE@XZ', '??1A@@QAE@XZ'), [], 8, ''))
    def test_the_parents_new_name(self):   # from the parent's LEAFEQ.tsv line when the funclet row has none
        self.assertEqual(RB.funclet_plan(F, FUN, FUN, {}, {P}, {P: '??1A@@QAE@XZ'}, self.HSY, self.MP[1:], '', [(P, '??1A@@QAE@XZ', '??1CReal@@UAE@XZ'), (U, '??1A@@QAE@XZ', '??1No@@UAE@XZ')])[0], ('??1A@@QAE@XZ', '??1CReal@@UAE@XZ'))
    def test_reason_names_every_missing_line(self):
        ls = ['LEAFEQ_EH funclet: x', 'no map line gives a, which is b', 'no map line gives c, which is d', 'section 1 (.text$x): relocations differ', 'LEAFEQ FAIL (--eh: ...)']
        self.assertEqual(RB.funclet_reason(ls), 'no map line gives a, which is b; no map line gives c, which is d'); self.assertEqual(RB.funclet_reason(ls[3:]), ls[3]); self.assertEqual(RB.funclet_reason([]), '?')
    def test_kit_directory_of_a_build(self):
        d = tempfile.mkdtemp(dir=TMP); os.makedirs(d + '/out'); a = type('A', (), dict(kit=d + '/KIT.tsv', out=d + '/out')); keep = FR.row_text; FR.row_text = {F: FUN, P: THIN % SRC[U], U: 'int u;\n'}.get
        try:
            open(d + '/HOME_CHANGE.tsv', 'w').write('x\n'); k = RB.funclet_kit(d + '/k', a, [P, U, F], [(P, 'l', 'm', 'x', 'y'), (P, 'l', 'm')]); self.assertEqual(FR.leafeq_rows(k), {P}); self.assertEqual(FR.option_s(k + '/OPTION_S.tsv'), [(P, U), (F, P)])
            self.assertTrue(os.path.exists(k + '/HOME_CHANGE.tsv')); os.remove(d + '/HOME_CHANGE.tsv'); RB.funclet_kit(d + '/k', a, [P], []); self.assertFalse(os.path.exists(k + '/HOME_CHANGE.tsv')); self.assertEqual(FR.leafeq_rows(k), set())
        finally: FR.row_text = keep
    def test_site_options(self):   # HEAD's table, and the same with the names of this build
        d = tempfile.mkdtemp(dir=TMP); keep = RB.head_bytes; RB.head_bytes = lambda p: b'symbol\ttarget\taddress\na\t00401000\t-\n'
        try:
            self.assertEqual(RB.site_options(d, ROW, [('b', '00402000')]), []); open(d + '/LEAFEQ_SITE.tsv', 'w').write('\t'.join(LS.HEAD) + '\n' + '\t'.join(Site.LINE) + '\n'); self.assertEqual(RB.site_options(d, F, []), [])
            o = RB.site_options(d, ROW, [('b', '00402000')]); self.assertEqual(o[:2], ['--site', ROW]); self.assertEqual(LS.bindings(o[3]), {'a': {'00401000'}}); self.assertEqual(LS.bindings(o[4]), {'a': {'00401000'}, 'b': {'00402000'}})
            o = RB.site_options(d, ROW, [('b', '00402000'), ('b', ''), ('c', '')]); self.assertEqual(LS.bindings(o[4]), {'a': {'00401000'}, 'b': {'00402000'}})   # a pair without an address is no table line
            o = RB.site_options(d, ROW, [('b', '00402000'), ('b', '00403000')]); self.assertEqual(LS.bindings(o[4])['b'], {'00402000', '00403000'})   # two addresses stay two
        finally: RB.head_bytes = keep
    def test_refusals(self):
        self.assertIn('no thin row', RB.funclet_plan(F, FUN, FUN, {}, set(), {P: '??1A@@QAE@XZ'}, self.HSY, self.MP, '')[3])
        for s in ({P: '??1Base@@UAE@XZ'}, {}): self.assertIn('does not define the parent', RB.funclet_plan(F, FUN, FUN, {P: True}, set(), s, self.HSY, self.MP, '')[3])
    def test_one_rule_in_builder_and_gate(self):
        t = open(RB.__file__, encoding='utf-8').read(); i = t.index("if r.returncode != 0 and FR.is_funclet(head_):"); self.assertLess(i, t.index("            selfm, calls = leafeq_plan(mp, P_.get(o + '#self') or '')"))
        g = open(os.path.join(KT, 'land_check.sh'), encoding='utf-8').read(); g = g[g.index('\nstep 7d\n'):g.index('\nstep 7b\n')]
        self.assertLess(g.index('$KT/home_change.py $NR '), g.index('$KT/funclet_row.py')); self.assertIn('stop "HOME_CHANGE.tsv"', g)
        self.assertEqual(g.count('$KT/leafeq.py'), 1); self.assertLess(g.index('$KT/funclet_row.py'), g.index('$KT/leafeq.py $LEQ ')); self.assertLess(g.index('LEQ="$EH --site $a '), g.index('$KT/leafeq.py $LEQ ')); self.assertIn('stop "LEAFEQ_SITE.tsv"', g[g.index('done < $L/own_leq/plan.tsv'):]); self.assertIn('|| stop "leafeq $a: $EH"', g)
if __name__ == '__main__': unittest.main(warnings='ignore')
