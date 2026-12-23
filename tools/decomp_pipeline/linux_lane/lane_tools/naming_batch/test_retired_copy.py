#!/usr/bin/env python3
"""test_retired_copy.py: unit tests of the skipped copies of respell_batch.py step 5 (account B, 2026-12-23; first case ~list<CThingMarker *> in
0x005FBD90: the row calls ~_List_base now and keeps an unused `jmp ~_List_base` copy of ~list, a name the kit takes from 0x006153C0):
  R1  every condition holds: the copy is skipped, and the rows that have to prove are returned
  R2  one other row, a table witness or the target's own self still gives the name that address: refused
  R3  code, data, a label in the copy, an alias, a second name or a linker directive leads to the copy: refused; so is a copy that is not pick-any
  R4  the row keeps the name, respells it at another address, or has a map-only line for it: refused
  R5  retired_open: a giver that did not prove, or a table line without a delete, stops the build
  R6  the wiring in build() and assemble() (static checks)
  R7  a row without any line for the name (first case ~map<CDefString, long> in 0x004E0A1F): skipped when the givers respell it; refused when a giver
      is outside the kit, has no line, or is the row itself, when nobody gives the name that address, or when the row's code or data uses the copy
Synthetic COFF objects; no compiler. Run: python3 test_retired_copy.py [-v]"""
import atexit, collections, os, shutil, struct, sys, tempfile, unittest
HERE = os.path.dirname(os.path.abspath(__file__)); LT = os.path.dirname(HERE)
sys.path.insert(0, HERE); sys.dont_write_bytecode = True
os.chdir(os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(LT)))))   # the repo root: respell_batch keys its tool paths on cwd
import respell_batch as RB   # noqa: E402
TMP = tempfile.mkdtemp(prefix='retired_copy_test_'); atexit.register(shutil.rmtree, TMP, True)
OLD = '??1?$list@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@QAE@XZ'
NEW = '??1?$_List_base@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@QAE@XZ'
LEAF = '?TeleportHeroToGuild@CTCInventoryMap@@QBEXXZ'; ROW, HOME, OTHER = '005fbd90', '006153c0', '005fd1d0'

def obj(name, secs, extra=(), weak=()):
    """i386 COFF. secs: dict(name, raw, sel, assoc, rel=[symbol name or ('sec', number)], defs=[(name, value, class)]); extra: undefined externals; weak: (name, default)"""
    strtab = bytearray(b'\0\0\0\0'); recs = []; idx = {}
    def nm(s):
        b = s.encode('latin1')
        if len(b) <= 8: return b.ljust(8, b'\0')
        o = len(strtab); strtab.extend(b + b'\0'); return b'\0\0\0\0' + struct.pack('<I', o)
    def put(key, rec, aux=b''): idx[key] = len(recs); recs.append(rec); recs.extend([aux] if aux else [])
    for i, s in enumerate(secs, 1):
        aux = struct.pack('<IHHIHBB', len(s['raw']), len(s.get('rel', [])), 0, 0, s.get('assoc') or 0, s.get('sel', 5 if s.get('assoc') else 2), 0).ljust(18, b'\0')
        put(('sec', i), nm(s['name']) + struct.pack('<IhHBB', 0, i, 0, 3, 1), aux)
        for n, v, c in s.get('defs', []): put(n, nm(n) + struct.pack('<IhHBB', v, i, 0x20 if c == 2 else 0, c, 0))
    for n in list(extra) + sorted({r for s in secs for r in s.get('rel', []) if isinstance(r, str)}):
        if n not in idx: put(n, nm(n) + struct.pack('<IhHBB', 0, 0, 0x20, 2, 0))
    for n, dflt in weak: put(n, nm(n) + struct.pack('<IhHBB', 0, 0, 0x20, 105, 1), struct.pack('<II', idx[dflt], 3).ljust(18, b'\0'))
    off = 20 + 40 * len(secs); raws = b''.join(s['raw'] for s in secs); ro = off + len(raws); rp = off; heads = b''; rels = b''
    for s in secs:
        rl = b''.join(struct.pack('<IIH', 4 * k, idx[r], 20) for k, r in enumerate(s.get('rel', [])))
        heads += s['name'].encode().ljust(8, b'\0') + struct.pack('<IIIIIIHHI', 0, 0, len(s['raw']), rp if s['raw'] else 0, ro + len(rels) if rl else 0, 0, len(s.get('rel', [])), 0, 0x60501020)
        rp += len(s['raw']); rels += rl
    strtab[0:4] = struct.pack('<I', len(strtab)); p = os.path.join(TMP, name)
    open(p, 'wb').write(struct.pack('<HHIIIHH', 0x14c, len(secs), 0, ro + len(rels), len(recs), 0, 0) + heads + raws + rels + b''.join(recs) + bytes(strtab)); return p

def tu(name, leaf_rel=(NEW,), copy_defs=((OLD, 0, 2),), sel=2, more=(), weak=()):
    return obj(name, [dict(name='.text', raw=b'\x90' * 16, rel=list(leaf_rel), defs=[(LEAF, 0, 2)]),
                      dict(name='.text', raw=b'\xe9\0\0\0\0\0\0\0', sel=sel, rel=[NEW], defs=list(copy_defs)),
                      dict(name='.debug$F', raw=b'\0' * 16, assoc=2, rel=[OLD])] + list(more), weak=weak)

def ask(mp=None, B=None, wit=None, P_=None, rows=(ROW, HOME), L=(), hand=None, o=None):
    line = lambda **k: dict(dict(owner=ROW, target=HOME, X=OLD, P=NEW, self='n'), **k)
    mp = [(OLD, NEW, line())] if mp is None else mp
    return RB.retired_copy(ROW, OLD, HOME, mp, o or tu('good.obj'), collections.defaultdict(set, B or {(OLD, HOME): {ROW}}), wit or {(OLD, HOME): ROW}, P_ or {},
                           list(rows), list(L), hand or {ROW: [(OLD, NEW, HOME)]})

class RetiredCopy(unittest.TestCase):
    def test_R1_all_hold(self):
        self.assertEqual(ask(), ({ROW}, ''))
        kit = [dict(owner=ROW, X=OLD, P=NEW, target=HOME), dict(owner=OTHER, X=OLD, P=NEW, target=HOME)]   # KIT.tsv lines, two givers, both in the kit
        self.assertEqual(ask(B={(OLD, HOME): {ROW, OTHER}}, rows=(ROW, HOME, OTHER), L=kit, hand={}), ({ROW, OTHER}, ''))
        self.assertEqual(ask(P_={HOME + '#self': OLD}, hand={ROW: [(OLD, NEW, HOME)], HOME: [(OLD, NEW, HOME)]}), ({ROW, HOME}, ''))
    def test_R2_other_giver(self):
        why = 'a row that this kit does not respell'
        self.assertIn(why, ask(B={(OLD, HOME): {ROW, OTHER}})[1])                              # a binder outside the kit
        self.assertIn(why, ask(B={(OLD, HOME): {ROW, OTHER}}, rows=(ROW, HOME, OTHER))[1])      # in the kit, but without a line for the name
        self.assertIn(why, ask(wit={(OLD, HOME): OTHER})[1])                                   # the table's witness only
        self.assertIn(why, ask(P_={HOME + '#self': OLD})[1])                                   # the function there keeps the name as its own
    def test_R3_referenced(self):
        self.assertIn('section 1', ask(o=tu('code.obj', leaf_rel=(NEW, OLD)))[1])
        self.assertIn('.rdata', ask(o=tu('data.obj', more=[dict(name='.rdata', raw=b'\0' * 8, rel=[OLD])]))[1])
        self.assertIn('section 1', ask(o=tu('secsym.obj', leaf_rel=(NEW, ('sec', 2))))[1])
        self.assertIn('section 1', ask(o=tu('label.obj', leaf_rel=(NEW, '$L77'), copy_defs=((OLD, 0, 2), ('$L77', 4, 3))))[1])
        self.assertIn('weak external', ask(o=tu('weak.obj', weak=[('?alias@@YAXXZ', OLD)]))[1])
        self.assertIn('second name', ask(o=tu('two.obj', copy_defs=((OLD, 0, 2), ('?twin@@YAXXZ', 0, 2))))[1])
        self.assertIn('linker directive', ask(o=tu('drectve.obj', more=[dict(name='.drectve', raw=b'-include:' + OLD.encode(), sel=0)]))[1])
        self.assertIn('not a pick-any', ask(o=tu('strong.obj', sel=1))[1])
        self.assertIn('does not define', ask(o=tu('none.obj', copy_defs=()))[1])
    def test_R4_not_respelled(self):
        why = 'this row does not respell'; ln = dict(owner=ROW, target=HOME, X=OLD, P=NEW, self='n')
        self.assertIn(why, ask(mp=[])[1])
        self.assertIn(why, ask(mp=[('?other@@YAXXZ', NEW, dict(ln, X='?other@@YAXXZ'))])[1])
        self.assertIn(why, ask(mp=[(OLD, OLD, dict(ln, P=OLD))])[1])
        self.assertIn(why, ask(mp=[(OLD, NEW, dict(ln, target='004cc220'))])[1])
        self.assertIn(why, ask(mp=[(OLD, NEW, dict(ln, target='', maponly='y'))])[1])
    def test_R7_row_without_a_line(self):
        gone = 'a row that this kit does not respell'; both = (ROW, HOME, OTHER); B = {(OLD, HOME): {OTHER}}; w = {(OLD, HOME): OTHER}; h = {OTHER: [(OLD, NEW, HOME)]}
        free = lambda **k: ask(**dict(dict(mp=[], B=B, wit=w, rows=both, hand=h), **k))
        self.assertEqual(free(), ({OTHER}, ''))                                                # the other row gave the name and respells it
        other = [('?callee@@YAXXZ', '?Callee@@YAXXZ', dict(owner=ROW, target=OTHER, X='?callee@@YAXXZ', P='?Callee@@YAXXZ', self='n'))]
        self.assertEqual(free(mp=other), ({OTHER}, ''))                                        # a line for another name of the row changes nothing
        self.assertIn(gone, free(hand={ROW: []})[1])                                           # (a) the giver is in the kit without a line
        self.assertIn(gone, free(hand={OTHER: [(OLD, NEW, '004cc220')]})[1])                   # (a) the giver respells the name at another address
        self.assertIn(gone, free(hand={OTHER: [(OLD, OLD, HOME)]})[1])                         # (a) an identity line keeps the name
        self.assertIn(gone, free(B={(OLD, HOME): {ROW, OTHER}})[1])                            # (a) the row gives the name itself, without a line
        self.assertIn('this row does not respell', free(B={(OLD, HOME): {ROW, OTHER}}, hand=dict(h, **{ROW: [(OLD, NEW, HOME)]}))[1])   # (a) its line was not applied
        self.assertIn('section 1', free(o=tu('w_code.obj', leaf_rel=(NEW, OLD)))[1])           # (b) the row's code calls the copy
        self.assertIn('.rdata', free(o=tu('w_data.obj', more=[dict(name='.rdata', raw=b'\0' * 8, rel=[OLD])]))[1])   # (b) a table points to it
        self.assertIn(gone, free(rows=(ROW, HOME))[1])                                         # (c) the giver is a landed row outside the kit
        self.assertIn(gone, free(B={(OLD, HOME): {OTHER, '006ff000'}})[1])                     # (c) a second one is
        self.assertIn(gone, free(B={(OLD, HOME): set()}, wit={(OLD, HOME): '006ff000'})[1])    # (c) only the table names it
        self.assertIn(gone, free(P_={HOME + '#self': OLD})[1])                                 # (c) the function there keeps the name as its own
        self.assertIn(gone, free(B={(OLD, HOME): set()}, wit={(OLD, HOME): ''})[1])            # nobody gives it: nothing is taken away
    def test_R5_open(self):
        c = [(ROW, OLD, HOME, {ROW, OTHER})]; tab = {(OLD, HOME)}; dele = [('delete', OLD, HOME, ROW, '')]
        self.assertEqual(RB.retired_open(c, [ROW, OTHER]), []); self.assertIn(OTHER, RB.retired_open(c, [ROW])[0])
        self.assertEqual(RB.retired_open(c, [OTHER]), [])                                      # the copy's own row went back: nothing was skipped
        self.assertEqual(RB.retired_open(c, [ROW, OTHER], tab, dele), []); self.assertIn('table line', RB.retired_open(c, [ROW, OTHER], tab, [])[0])
        self.assertIn('table line', RB.retired_open(c, [ROW, OTHER], tab, [('rewitness', OLD, HOME, OTHER, '')])[0])
        self.assertIn('table line', RB.retired_open(c, [ROW, OTHER], tab, [('delete', OLD, '004cc220', ROW, '')])[0])
    def test_R6_wiring(self):
        t = open(os.path.join(HERE, 'respell_batch.py'), encoding='utf-8').read()
        self.assertEqual(t.count('retired_copy(o, g[1], g[0], mp, no, B, wit, P_, rows, L, hand)'), 1)
        self.assertEqual(t.count('lost = retired_open('), 2); self.assertLess(t.index('need, why = retired_copy('), t.index('if gained and PKD:'))
        self.assertIn("print('skipped copy: ' + retired_text(d))", t); self.assertIn("'\\n**Copies.**\\n'", t)
        self.assertIn(OLD, RB.retired_text((ROW, OLD, HOME, {ROW})))

if __name__ == '__main__':
    unittest.main()
