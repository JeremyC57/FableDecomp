#!/usr/bin/env python3
"""test_flags_none.py: respell_batch reads `// Flags: (none)` (72 landed rows) as no flags, like `none` (P3, 2026-12-18)."""
import atexit, os, shutil, sys, tempfile
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import respell_batch as R

def check(line, cf, want_ok):
    d = tempfile.mkdtemp(); atexit.register(shutil.rmtree, d, True); p = os.path.join(d, 'r.cpp')
    open(p, 'w').write('// Leaf: ?f@@YAXXZ\n' + line + '\nvoid f() {}\n')
    why = R.normalize_comments('00404c70', p, {'CompilerFlags': cf}, [], {})
    assert (not why) == want_ok, (line, cf, why)

check('// Flags: (none)', '', True)
check('// Flags: none', '', True)
check('// Flags: (none)', '/O2 /Oy', True)
check('// Flags: /Ob1', '', False)
check('// Flags: (none)', '/Ob1', False)
print('test_flags_none: OK')
