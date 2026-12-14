# mk_g04.py ROWS.tsv : give each row a `// Leaf:` line that is the full symbol its object defines (the last self_symbols.tsv line of the
# address, measured by the grader), and a `// Flags:` line where the catalog has extra flags and the source has none. Run from the tree root.
import re, glob, sys
ROWS = '0057cb7e 0048cb50 005022f0 005192b0 005b5be6 005c39f0 0064f885 007e5920 00891fa0 008e7040 009e9900 00bdc450'.split()
ss = {}
for l in open('rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2 and q[1]: ss[q[0]] = q[1]
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); out = []
for a in ROWS:
    f = glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp' % (a[:2], a[2:4], a))[0]; s = open(f, encoding='utf-8', errors='surrogateescape').read()
    sym = ss[a]; m = re.search(r'^//\s*Leaf:\s*(.*)$', s, re.M); old = m.group(1).strip() if m else ''
    if m: s = s[:m.start()] + '// Leaf: ' + sym + s[m.end():]
    else: s = '// Leaf: ' + sym + '\n' + s
    blk = re.search(r"Address = '%s'\r?\n(.*?)\n    \}" % a, bc, re.S).group(1); fl = re.search(r"CompilerFlags = '([^']*)'", blk)
    extra = [x for x in (fl.group(1).split() if fl else []) if x not in ('/O2', '/Oy', '/W3')]; added = ''
    if extra and not re.search(r'^//\s*Flags:', s, re.M):
        s = s.replace('// Leaf: ' + sym + '\n', '// Leaf: ' + sym + '\n// Flags: ' + ' '.join(extra) + '\n', 1); added = ' '.join(extra)
    open(f, 'w', encoding='utf-8', errors='surrogateescape').write(s); out.append((a, old or '(none)', sym, added or '-', f))
open(sys.argv[1], 'w').write('address\told_leaf_line\tnew_leaf\tflags_line_added\tsource\n' + ''.join('\t'.join(o) + '\n' for o in out)); print(len(out))
