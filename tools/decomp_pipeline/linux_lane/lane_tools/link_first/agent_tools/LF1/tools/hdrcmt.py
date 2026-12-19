#!/usr/bin/env python3
# hdrcmt.py DIR "name evidence" ["fidelity"] : prepend the LF1 comment block to every DIR/*.cpp that has no Retail: line
import sys, glob, os, re, csv
S = os.environ['S']; d, ev = sys.argv[1], sys.argv[2]; fid = sys.argv[3] if len(sys.argv) > 3 else ''
selfs = dict(l.rstrip('\n').split('\t')[:2] for l in open(os.environ['LP'] + '/self.tsv') if '\t' in l)
exe = open(os.environ['FABLE_EXE'], 'rb').read()
def plainname(s):
    p = re.match(r'\?([A-Za-z_0-9]+)@([A-Za-z_0-9]*)@', s)
    if not p: return s.strip('?')
    return (p.group(1) + '` (made-up ' + p.group(2) + ' view') if p.group(2) else p.group(1)
for f in sorted(glob.glob(d + '/*.cpp')):
    t = open(f).read()
    if '// Retail:' in t: continue
    a = os.path.basename(f)[:8]; leaf = re.search(r'(?m)^// Leaf: (\S+)', t).group(1)
    t = re.sub(r'(?m)^// probe\n', '', t); t = re.sub(r'(?m)^// Leaf: .*\n', '', t, 1)
    va = int(a, 16); off = va - 0x400000
    # length: up to the first ret (c3/c2 xx xx) for these leaves
    b = exe[off:off + 64]; n = next((i + 1 for i in range(len(b)) if b[i] == 0xc3), None)
    m = re.search(r'(\w+::)?(\w+)::(\w+)\(', t)
    lines = ['// %s -- %s' % (m.group(0)[:-1] if m else leaf, 'LF1 link-first respell (group 1)'),
             '// Leaf: ' + leaf,
             '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%08X' % va,
             '// Name (LF1 link-first, 2026-12-19): ' + ev,
             '//   Was the stand-in `%s`.' % plainname(selfs.get(a, '?'))]
    if fid: lines.append('// Fidelity: ' + fid)
    open(f, 'w').write('\n'.join(lines) + '\n' + t)
    print(f, leaf)
