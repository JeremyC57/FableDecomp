#!/usr/bin/env python3
"""test_leafless.py: build() asks for each owner's OWNERS.tsv leaf before the first compile (leafless), with the function that assemble() uses at the end (owner_leaf)
(2026-12-22, kit GEN_CTR_1: 0x012117A5 and 0x012117AD, reached by a header, stopped the build after 78 minutes of proofs)."""
import atexit, os, re, shutil, sys, tempfile
sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import respell_batch as R

d = tempfile.mkdtemp(); atexit.register(shutil.rmtree, d, True); back = os.getcwd(); os.chdir(d); atexit.register(os.chdir, back)
SRC = 'rebuild/src/compiled/'; os.makedirs(SRC); os.makedirs('kit/stage/' + SRC); os.makedirs('rebuild/oracles')
def put(p, t): open(p, 'w', newline='').write(t)
ent = {a: dict(Source=a + '.cpp') for a in ('00000001', '00000002', '00000003', '00000004', '00000005', '00000006')}
put('rebuild/oracles/self_symbols.tsv', 'address\tsymbol\tgrade\tnote\n00000002\t?b@@YAXXZ\tMATCH\t-\n')
put(SRC + '00000001.cpp', 'void a() {}\n'); put(SRC + '00000002.cpp', 'void b() {}\n')
put(SRC + '00000003.cpp', '// EH unwind funclet @ 0x00000003 of f (parent @ 0x00000001)\r\n// Leaf: ?c@@YAXXZ\r\n#include "../src/compiled/00000001.cpp"\r\n')
put(SRC + '00000004.cpp', '// EH unwind funclet @ 0x00000004 of f (parent @ 0x00000001)\n#include "../src/compiled/00000001.cpp"\n')
put(SRC + '00000005.cpp', '// Leaf:\n// Flags: /O2\nvoid e() {}\n')   # an empty Leaf line names nothing, and the next line is not read
put('kit/stage/' + SRC + '00000004.cpp', '// Leaf: ?d@@YAXXZ\n'); P = {'00000001#self': '?a@@YAXXZ'}
SS = R.self_lines(); n = [0]
def check(name, got, want): assert got == want, (name, got, want); n[0] += 1; print('  ok', name)

check('census self', R.owner_leaf('00000001', P, SS, ent), '?a@@YAXXZ')
check('self_symbols line', R.owner_leaf('00000002', P, SS, ent), '?b@@YAXXZ')
check('Leaf line of the source', R.owner_leaf('00000003', P, SS, ent), '?c@@YAXXZ')
check('the staged source comes first (assemble)', R.owner_leaf('00000004', P, SS, ent, 'kit'), '?d@@YAXXZ')
check('none of the three; empty Leaf line; no source file; not in the catalog: all listed, sorted',
      R.leafless(['00000006', '00000005', '00000004', '00000003', '00000002', '00000001', '00000007'], P, SS, ent), ['00000004', '00000005', '00000006', '00000007'])
check('every row has a leaf: empty list', R.leafless(['00000001', '00000002', '00000003'], P, SS, ent), [])
t = open(os.path.join(HERE, 'respell_batch.py'), encoding='utf-8').read(); b = t[t.index('\ndef build(a):'):]
check('build() asks before its row loop, so before any compile', b.index('leafless(rows') < b.index('\n    for o in rows:') and 'cc(' not in b[b.index('leafless(rows') - 400:b.index('\n    for o in rows:')], True)
check('assemble() stops with the same text', t.count('sys.exit(NO_LEAF % (len(nol)'), 2)
print('PASS (%d checks)' % n[0])
