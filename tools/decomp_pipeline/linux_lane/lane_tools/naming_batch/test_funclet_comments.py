#!/usr/bin/env python3
"""test_funclet_comments.py: normalize_comments keeps an EH funclet row's `// EH ... funclet @` line first (tracker rule RP-1 matches the file's start);
any other row still gets its `// Leaf:` / `// Flags:` lines on top (2026-12-22, kit NE2_CLASS_3A: 30 funclet rows were no longer read as funclets)."""
import atexit, os, re, shutil, sys, tempfile
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import respell_batch as R

RP1 = re.compile(r"^// EH (?:unwind )?funclet @ 0x[0-9A-Fa-f]+\b[^\n]*(?:\n//[^\n]*)*?\(parent @ 0x([0-9A-Fa-f]+)\)")   # naming_status.py, RP-1
HEAD = '// EH unwind funclet @ 0x012167D0 of A::B\n// (parent @ 0x00C74360): one block after the function.\n// Grade: landed\n'
CODE = '#include "../src/compiled/00/c7/x_00c74360.cpp"\n'; ROW = '// Text of a normal row.\nvoid f() {}\n'
SELF, FL = '?f@@YAXXZ', '/O2 /EHsc'

def run(txt, lns=(), flags=FL):
    d = tempfile.mkdtemp(); atexit.register(shutil.rmtree, d, True); p = os.path.join(d, 'r.cpp')
    open(p, 'w', newline='').write(txt)
    why = R.normalize_comments('012167d0', p, {'CompilerFlags': flags}, list(lns), {'012167d0#self': SELF})
    assert not why, why
    return open(p, newline='').read()

ADD = '// Leaf: %s\n// Flags: %s\n' % (SELF, FL)
def check(name, got, want, funclet):
    assert got == want, (name, got); assert bool(RP1.match(got)) == funclet, (name, 'RP-1'); print('  ok', name)

check('funclet row without the lines: behind the comment block', run(HEAD + CODE), HEAD + ADD + CODE, True)
check('funclet row that needs only the Flags line', run(HEAD + '// Leaf: %s\n' % SELF + CODE), HEAD + ADD + CODE, True)
check('funclet row that has both lines: unchanged', run(HEAD + ADD + CODE), HEAD + ADD + CODE, True)
check('funclet row whose self is respelt: the Leaf changes in place',
      run(HEAD + ADD + CODE, [dict(self='y', X=SELF, P='?g@@YAXXZ')]), HEAD + ADD.replace('?f@@', '?g@@') + CODE, True)
check('funclet row with CRLF line ends, no flags in the catalog: only the Leaf line', run((HEAD + CODE).replace('\n', '\r\n'), flags='').replace('\r', ''),
      HEAD + '// Leaf: %s\n' % SELF + CODE, True)
check('normal row: on top as before', run(ROW), ADD + ROW, False)
check('normal row that has both lines: unchanged', run(ADD + ROW), ADD + ROW, False)
print('test_funclet_comments: OK')
