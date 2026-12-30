#!/usr/bin/env python3
"""Test of step 3b of land_check.sh (residual-binder census): the text of the step is taken out of the script and run in a small tree with planted names.
usage: test_census_scan.py [OTHER_LAND_CHECK.sh]   with a second script its output on the same trees must be the same, letter by letter"""
import os, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
def step(path):
    s = open(path).read(); i = s.index("\nstep 3b\n"); i = s.index("<<'PY'", i); i = s.index('\n', i) + 1
    return s[i:s.index('\nPY\n', i) + 1]
SRC = {'rebuild/src/compiled/00/a_00401000.cpp': 'void f() { CFoo::Bar(1); }\n',                 # a caller by the old name
       'rebuild/src/compiled/00/b_00402000.cpp': 'void f() { CFoo::BarBaz(1); XCFoo::Bar(2); }\n',   # longer names only
       'rebuild/src/compiled/00/c_00403000.cpp': 'extern int kPi; // _kPi\n',
       'rebuild/src/compiled/00/d_00404000.cpp': '// Leaf: ?Old@@YIHPAX@Z\n',
       'rebuild/src/compiled/00/e_00405000.cpp': 'CMine::Gone();\n',                               # the kit's own file
       'rebuild/tests/a_00401000_test.cpp': 'CFoo::Bar(1); COk::Same();\n',
       'rebuild/tests/f_00406000_test.cpp': '\xff\xfe CDead::~CDead() \x00 CBin::Get\n'}
NAMES = [('?Bar@CFoo@@QAEXH@Z', 1), ('?BarBa@CFoo@@QAEXH@Z', 0), ('?Bar@FOO@@QAEXH@Z', 0), ('_kPi', 1), ('_kPiX', 0), ('?Old@@YIHPAX@Z', 1), ('?Gone@CMine@@QAEXXZ', 0),
         ('?Same@COk@@QAEXXZ', 0), ('??1CDead@@QAE@XZ', 1), ('?Get@CBin@@QAEHXZ', 1), ('?Left@CTab@@QAEXXZ', 1), ('?g_x@?A0x11111111@@3HA', 1), ('?Nowhere@CNo@@QAEXXZ', 0)]
def run(text, names, failing=''):
    with tempfile.TemporaryDirectory() as t:
        for f, b in SRC.items():
            os.makedirs(os.path.join(t, os.path.dirname(f)), exist_ok=True); open(os.path.join(t, f), 'w', encoding='latin1').write(b)
        os.makedirs(t + '/rebuild/oracles'); w = lambda n, b: open(os.path.join(t, n), 'w').write(b)
        w('rebuild/oracles/reloc_bindings.tsv', 'symbol\ttarget\trow\n?Left@CTab@@QAEXXZ\t00407000\t00408000\n?g_x@?A0x22222222@@3HA\t00407000\t00408000\n')
        w('T.tsv', 'action\tsymbol\ttarget\twitness\tnote\n' + ''.join('%s\t%s\t00407000\t-\t-\n' % ('replace' if i % 2 else 'delete', n) for i, (n, _) in enumerate(names[:6])))
        w('R.tsv', 'old_symbol\ttarget\n' + ''.join('%s\t00407000\n' % n for n, _ in names[6:]))
        w('F.tsv', 'staged_path\nrebuild/src/compiled/00/e_00405000.cpp\n'); w('O.tsv', 'symbol\treason\n?Same@COk@@QAEXXZ\tanother function\n'); w('step.py', text)
        env = dict(os.environ, PYTHONDONTWRITEBYTECODE='1')
        if failing:   # a grep that reports an error for the one search of all texts
            os.mkdir(t + '/bin'); w('bin/grep', '#!/bin/sh\n[ "$1" = -rlF ] && { %s; }\nexec %s "$@"\n' % (failing, subprocess.run(['which', 'grep'], capture_output=True, text=True).stdout.strip()))
            os.chmod(t + '/bin/grep', 0o755); env['PATH'] = t + '/bin:' + env['PATH']
        r = subprocess.run([sys.executable, 'step.py', 'T.tsv', 'F.tsv', 'O.tsv', 'R.tsv'], cwd=t, env=env, capture_output=True, text=True)
        assert not r.stderr, r.stderr
        return r.returncode, r.stdout
def main():
    new = step(HERE + '/land_check.sh'); bad = 0
    def check(what, ok):
        nonlocal bad; bad += not ok; print('ok  ' if ok else 'FAIL', what)
    rc, out = run(new, NAMES); got = {l.split('\t')[0]: l.split('\t')[-1] for l in out.splitlines()[1:-1]}
    check('every planted name is found, no other', got == {n: 'RESIDUAL' if b else 'ok' for n, b in NAMES}); check('the step stops', rc == 1)
    clean = [q for q in NAMES if not q[1]]
    check('without a planted name it passes', run(new, clean)[0] == 0); check('no name at all passes', run(new, [])[0] == 0)
    for n in NAMES:
        if n[1]: check('one planted name alone stops: ' + n[0], run(new, clean + [n])[0] == 1)
    for how in ('exit 2', 'echo rebuild/src/compiled/00/a_00401000.cpp; kill -9 $$'): check('when the one search fails (%s) the whole tree is searched: same output' % how, run(new, NAMES, how) == (rc, out))
    if len(sys.argv) > 1: check('same output as ' + os.path.basename(sys.argv[1]), run(step(sys.argv[1]), NAMES) == (rc, out))
    print('test_census_scan:', 'OK' if not bad else '%d FAILED' % bad); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
