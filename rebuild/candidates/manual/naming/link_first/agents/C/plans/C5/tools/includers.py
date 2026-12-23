#!/usr/bin/env python3
"""includers.py: every unit under rebuild/src that reaches a header of blocks/ (transitively, also through #include of another row), preprocessed twice (gcc -E with cl's macros,
VC7.1's include dir): repository headers, then blocks/ in front. All new switches are off, so the two texts must be equal token by token.
The assert typedef names (fable_static_assert_<line>) are part of the text. Writes tmp/INCLUDERS.tsv: unit, headers reached, verdict. --fault: one overlay header gets an extra declaration."""
import glob, os, re, subprocess, sys, collections
W = os.environ['FABLE_ROOT']; R = os.environ['S'] + '/research/C5'; OV = R + '/blocks'; INC = W + '/rebuild/include'
ch = {os.path.relpath(f, OV) for f in glob.glob(OV + '/**/*.h', recursive=True)}
FH = next((a for a in sys.argv[1:] if a.endswith('.h')), 'engine/CEngineSkyRenderer.h')
if '--fault' in sys.argv: OV = R + '/tmp/flt2'; os.system('rm -rf %s; cp -r %s/blocks %s' % (OV, R, OV)); fh = FH; f = OV + '/' + fh; t = open(f).read(); open(f, 'w').write(t.rstrip() + '\nclass CDeliberateFault;\n'); print('fault in', fh); ch = {fh}
IX = re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]', re.M); memo = {}
def incs(p):
    if p not in memo:
        try: memo[p] = IX.findall(open(p, encoding='utf-8', errors='replace').read())
        except OSError: memo[p] = []
    return memo[p]
def reach(p, seen):
    for i in incs(p):
        for q in (os.path.normpath(os.path.join(os.path.dirname(p), i)), INC + '/' + i, W + '/' + i):
            if q not in seen and os.path.exists(q): seen.add(q); reach(q, seen); break
    return seen
U = []
for f in glob.glob(W + '/rebuild/src/**/*.cpp', recursive=True):
    s = {os.path.relpath(x, INC) for x in reach(f, set()) if x.startswith(INC)} & ch
    if s: U.append((f, s))
def pp(f, ov):
    r = subprocess.run(['gcc', '-E', '-P', '-w', '-x', 'c++', '-undef', '-nostdinc', '-D_MSC_VER=1310', '-D_WIN32', '-D_M_IX86=600', '-D_CPPRTTI', '-D_CPPUNWIND', '-D__cplusplus=199711L', '-D_MSC_EXTENSIONS'] + (['-I' + OV] if ov else []) + ['-I' + INC, '-I' + os.environ['FABLE_VC71'] + '/include', f], capture_output=True, text=True, errors='replace')
    return re.sub(r'\s+', ' ', r.stdout), [l for l in r.stderr.splitlines() if 'rror' in l][:2]
if __name__ == '__main__':
    U.sort(); print('units', len(U), flush=True); c = collections.Counter(); out = open(R + '/tmp/INCLUDERS%s.tsv' % ('_FAULT' if '--fault' in sys.argv else ''), 'w')
    for f, s in U:
        a, ea = pp(f, 0); b, eb = pp(f, 1); v = 'equal' if a == b and len(a) > 20 else 'DIFFERENT'; v += ' (preprocessor error, same in both)' if ea and v == 'equal' else ''; c[v] += 1
        out.write('\t'.join((os.path.relpath(f, W), ' '.join(sorted(s)), v, ea[0][-120:] if ea else '')) + '\n')
    print(c)
