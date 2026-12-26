#!/usr/bin/env python3
"""orphan_check.py and ppcache.py when another run changes the tree while it is read (account C, 2026-12-26: 0x0096AF60 got the names of its old text under the
key of the new one). A stand-in compiler rewrites the row's source, or a header it includes, in the middle of the run; no VC7.1 needed, gcc cpp is.
Run: python3 test_orphan_changed.py [KIT_DIR]   (KIT_DIR: another version of the kit tools, e.g. the unpatched one, which must fail)"""
import os, shutil, subprocess, sys, tempfile, time
KIT = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
CO = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'); SYM = '?Clear@CCharString@@QAEXXZ'
SRC = 'rebuild/src/compiled/00/4b/U_004b5500.cpp'; HDR = 'rebuild/include/fable_string.h'
# defines SYM when the source it reads calls Clear and the header has it; CC_EDIT names a file that is changed before the read, as a gate that cleans the tree would
CC = '''import os, struct, sys
src, obj = sys.argv[1:3]; e = os.environ.get('CC_EDIT')
if e: t = open(e).read(); open(e, 'w').write(t.replace('Clear', 'Empty'))
n = (b'?Clear@CCharString@@QAEXXZ' if 'Clear' in open(src).read() and 'Clear' in open('rebuild/include/fable_string.h').read() else b'?Other@@YAXXZ') + b'\\0'
open(obj, 'wb').write(struct.pack('<HHIIIHH', 0x14c, 1, 0, 60, 1, 0, 0) + struct.pack('<8sIIIIIIHHI', b'.text', 0, 0, 0, 0, 0, 0, 0, 0, 0x60500020) + struct.pack('<IIIhHBB', 0, 4, 0, 1, 0x20, 2, 0) + struct.pack('<I', 4 + len(n)) + n)
'''
def tree(t, stale=False):   # the small tree in t; returns the function that runs the check there
    co = os.path.join(t, 'lt', 'coordinator'); shutil.copytree(KIT, os.path.join(co, 'kit'), ignore=shutil.ignore_patterns('tests', '__pycache__')); shutil.copy(os.path.join(CO, 'objeq_rename.py'), co)
    def put(p, s): p = os.path.join(t, p); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w').write(s)
    put('tree/' + SRC, '#include "fable_string.h"\nvoid g(CCharString* a) { a->Clear(); }\n'); put('tree/' + HDR, 'class CCharString { public: void Clear() { } };\n')
    put('tree/rebuild/build_candidates.ps1', "    [pscustomobject]@{\n        Address = '004b5500'\n        Source = '00/4b/U_004b5500.cpp'\n    }\n"); put('syms.txt', SYM + '\n'); put('lt/c32x/fx/cc.py', CC)
    if stale: put('out/ORPHANS.tsv', 'symbol\trow\tuse\tverdict\n')
    time.sleep(0.1)   # the tree is older than the run
    def go(edit):
        env = dict(os.environ, S=t, ORPHAN_CACHE=os.path.join(t, 'cache'), PP_CACHE=os.path.join(t, 'pp')); env.pop('CC_EDIT', None)
        if edit: env['CC_EDIT'] = edit
        return subprocess.run([sys.executable, '-B', os.path.join(co, 'kit', 'orphan_check.py'), '--symbols', os.path.join(t, 'syms.txt'), '-', os.path.join(t, 'out'), '-', '-'], cwd=os.path.join(t, 'tree'), env=env, capture_output=True, text=True)
    return go
def run(edit, stale=False):
    with tempfile.TemporaryDirectory() as t:
        go = tree(t, stale); r = go(edit); es = [x for x in os.listdir(os.path.join(t, 'cache')) if x.endswith('.tsv')]; rep = os.path.exists(os.path.join(t, 'out', 'ORPHANS.tsv')); say = 'CHANGED while it was read (004b5500)' in r.stderr
        if not edit: return r.returncode == 0 and len(es) == 1 and rep and 'defines' in open(os.path.join(t, 'out', 'ORPHANS.tsv')).read() and len([x for x in os.listdir(os.path.join(t, 'pp')) if x.endswith('.json')]) == 1
        ok = r.returncode != 0 and say and not es and not rep
        for p in (SRC, HDR): f = os.path.join(t, 'tree', p); s = open(f).read().replace('Empty', 'Clear'); open(f, 'w').write(s)   # the tree is whole again: the next run must find the definer
        time.sleep(0.1); r = go(None); return ok and r.returncode == 0 and 'defines' in open(os.path.join(t, 'out', 'ORPHANS.tsv')).read()
def stale():   # a record with a wrong key for files that did not change (what the gap in ppcache.py could leave): named as such, with the file to remove; right after that
    import json
    with tempfile.TemporaryDirectory() as t:
        go = tree(t); assert go(None).returncode == 0
        j = os.path.join(t, 'pp', '004b5500.json'); l = json.load(open(j)); l[0]['key'] = '0' * 40; json.dump(l, open(j, 'w')); [os.remove(os.path.join(t, 'cache', x)) for x in os.listdir(os.path.join(t, 'cache'))]
        r = go(None); ok = r.returncode != 0 and 'STALE preprocessor record for 004b5500' in r.stderr and j in r.stderr and not os.listdir(os.path.join(t, 'cache'))
        os.remove(j); r = go(None); return ok and r.returncode == 0 and 'defines' in open(os.path.join(t, 'out', 'ORPHANS.tsv')).read()
def pp():   # a record whose file was written after the run began is not kept, also when the writer keeps the old mtime; one of an older file is
    sys.dont_write_bytecode = True; sys.path.insert(0, KIT); import ppcache
    with tempfile.TemporaryDirectory() as t:
        for d in ('rebuild/include', 'rebuild/src/compiled'): os.makedirs(os.path.join(t, d))
        for n in ('a.h', 'b.h'): open(os.path.join(t, 'rebuild/include', n), 'w').write('1')
        time.sleep(0.1); c = ppcache.Cache(t, os.path.join(t, 'pp')); b = os.path.join(t, 'rebuild/include/b.h'); m = os.stat(b).st_mtime; open(b, 'w').write('2'); os.utime(b, (m, m))
        for a, n in (('00000001', 'a.h'), ('00000002', 'b.h')): c.save(a, dict(ident=['x'], names=c.fp, deps=[['rebuild/include/' + n, c.filesha('rebuild/include/' + n)]], key='k', rx={}))
        return len(c.load('00000001')) == 1 and c.load('00000002') == []
bad = 0
for n, f in (('nothing changes: the definer is found, both caches are filled', lambda: run(None)), ('the source changes during the compile: stop, no entry; the next run is right', lambda: run(SRC)),
             ('an included header changes: the same', lambda: run(HDR)), ('the report of an earlier run does not stay after such a stop', lambda: run(SRC, True)), ('a wrong preprocessor record is named as stale, not as a changed tree', stale), ('ppcache: no record of a file written since the run began', pp)):
    ok = f(); bad += not ok; print('ok  ' if ok else 'FAIL', n)
print(f'6 cases, {bad} failed'); sys.exit(1 if bad else 0)
