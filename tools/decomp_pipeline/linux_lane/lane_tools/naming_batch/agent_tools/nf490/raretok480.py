#!/usr/bin/env python3
"""raretok480.py <batch>: for the batch's TOO_MANY census symbols, a sound narrower candidate set: every identifier component of the
mangled name (class / member / template-argument names split on '@', '?', '$') must occur in a TU that references the symbol, so the
landed sources naming the RAREST component (as a whole word) are a superset of the referencing rows, provided no file under
rebuild/include names that component (a header could bring it in). Writes work/<b>_refsyms2.tsv (symbol, excluded rows, candidates) for
ref_scan480.py, and work/<b>_raretok.tsv (symbol, token, candidates or the reason it cannot narrow). Run from the repo root."""
import sys, os, re, glob, subprocess
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import naming_status as ns
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b = argv[0]
ent = ns.landed_rows(); text = {}
for a, e in ent.items():
    try: text[a] = open('rebuild/src/compiled/' + e['Source'], encoding='utf-8', errors='replace').read()
    except OSError: pass
hdr = ''.join(open(f, encoding='utf-8', errors='replace').read() for f in glob.glob('rebuild/include/**/*', recursive=True) if os.path.isfile(f))
rows = set(open(A + '/batches/%s/rows.txt' % b).read().split())
ex = {}
for l in open(A + '/work/%s_refsyms.tsv' % b):
    q = l.rstrip('\n').split('\t'); ex[q[0]] = q[1] if len(q) > 1 else ''
too = [l.split('\t')[0] for l in open(A + '/work/%s_refscan_heldout.tsv' % b) if '\tTOO_MANY\t' in l]
out, rep = [], []
for s in too:
    dm = subprocess.run(['llvm-undname'], input=s + '\n', capture_output=True, text=True).stdout.strip().split('\n')[-1]
    KW = {'public', 'private', 'protected', 'virtual', 'static', 'class', 'struct', 'union', 'enum', 'const', 'void', 'bool', 'char', 'short', 'int',
          'long', 'unsigned', 'signed', 'float', 'double', '__thiscall', '__cdecl', '__stdcall', '__fastcall', '__int64', 'std', 'volatile'}
    toks = {t for t in re.findall(r'[A-Za-z_]\w*', dm) if t not in KW and len(t) > 3}
    best = None
    for t in sorted(toks):
        if re.search(r'(?<!\w)%s(?!\w)' % re.escape(t), hdr): continue
        w = re.compile(r'(?<!\w)%s(?!\w)' % re.escape(t)); c = [a for a, x in text.items() if w.search(x)]
        if best is None or len(c) < len(best[1]): best = (t, c)
    if best and len(best[1]) <= 80:
        out.append('%s\t%s\t%s' % (s, ex.get(s, ''), ','.join(sorted(best[1])))); rep.append('%s\t%s\t%s' % (s, best[0], ','.join(sorted(best[1]))))
    else: rep.append('%s\t%s\t%s' % (s, best[0] if best else '-', 'cannot narrow (every component is in a shared header or too common)'))
open(A + '/work/%s_refsyms2.tsv' % b, 'w').write('\n'.join(out) + ('\n' if out else ''))
open(A + '/work/%s_raretok.tsv' % b, 'w').write('\n'.join(rep) + '\n'); print('\n'.join(r[:200] for r in rep))
