# gen.py ADDR SPELLING BINDER [s|t] [EXTRA_DEFINE...] : write p/ADDR.cpp, a shared-header explicit instantiation of SPELLING
# includes: the binder row's #define / #include / #pragma pack lines (proot HEAD text); s = add #pragma optimize("s", on)
import sys, re, subprocess, glob, os
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
a, sp, binder = sys.argv[1:4]
opt = sys.argv[4] if len(sys.argv) > 4 else 't'
extra = sys.argv[5:]
d = subprocess.run(['llvm-undname'], input=sp + '\n', capture_output=True, text=True).stdout.split('\n')[1].strip()
d = re.sub(r'^(public|private|protected): ', '', d)
d = re.sub(r'\b(class|struct|enum|union) ', '', d)
d = d.replace('__thiscall ', '').replace('__cdecl ', '').replace(' __ptr64', '')
# dtor/ctor: ~_Rb_tree<args>() -> ~_Rb_tree()
if sp.startswith(('??0', '??1')):
    d = re.sub(r'::(~?)(\w+)<[^()]*>\(', lambda m: '::%s%s(' % (m.group(1), m.group(2)), d)
while '>>' in d: d = d.replace('>>', '> >')
d = d.replace('*const', '* const').replace(' &', '&').replace(' *', '*')
inst = 'template %s;' % d
def rowf(x):
    g = glob.glob(S + '/wt_p3/rebuild/src/compiled/*/*/*_%s.cpp' % x); return g[0] if g else None
blk = []
f = binder[1:] if binder.startswith('@') else rowf(binder)
if f:
    for l in open(f, encoding='latin-1'):
        l = l.rstrip('\n')
        if (re.match(r'#\s*(define|include|undef)\b', l) and 'FLAGS_SKIP' not in l) or re.match(r'#pragma pack', l): blk.append(l)
dl = ['#define ' + e for e in extra if ':' not in e]
il = ['#include "%s"' % e[2:] for e in extra if e.startswith('I:')]
fl = [e[2:] for e in extra if e.startswith('F:')]
blk = dl + blk
if not os.environ.get('NOMAP') and not any('fable_map.h' in l for l in blk): blk.append('#include "stlport/fable_map.h"')
blk += il + fl
hdr = ['// Leaf: ' + sp] + (['// Flags: ' + os.environ['FLAGS']] if os.environ.get('FLAGS') else [])
if opt == 's': blk.append('#pragma optimize("s", on)')
os.makedirs('p', exist_ok=True)
open('p/%s.cpp' % a, 'w').write('\n'.join(hdr + blk) + '\n\n' + inst + '\n')
print(a, os.path.basename(f) if f else 'nobinder', inst[:160])
