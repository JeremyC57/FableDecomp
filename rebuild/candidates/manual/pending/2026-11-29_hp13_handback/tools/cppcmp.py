#!/usr/bin/env python3
"""cppcmp.py <old tree> <new tree> <file...>: equiv_check's preprocessing (gcc cpp, same flags, tree path normalised) of arbitrary
files (unlanded new row texts) against two include trees; prints SAME / DIFF per file. Repo root, python3 -I -B."""
import sys, subprocess, os
old, new = sys.argv[1:3]; S = os.environ['S']; stub = S + '/stubinc_equiv'
def pp(tree, f):
    a = ['cpp', '-P', '-nostdinc', '-undef', '-D_MSC_VER=1310', '-D_M_IX86=600', '-D_WIN32', '-x', 'c++', '-I', tree, '-I', stub, '-idirafter', os.path.abspath('rebuild/include'), f]
    r = subprocess.run(a, capture_output=True, text=True, errors='replace'); return (r.stdout + r.stderr).replace(tree, 'TREE')
for f in sys.argv[3:]: print('SAME' if pp(old, f) == pp(new, f) else 'DIFF', f)
