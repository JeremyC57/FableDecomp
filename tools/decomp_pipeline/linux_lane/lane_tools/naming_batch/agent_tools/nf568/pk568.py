#!/usr/bin/env python3
"""pk568.py <batch> <selfmap.tsv (addr, new self)>: pk_all --leaf=<self> --tsv --merge-anon --fold-eg on the HEAD (wd_<b>h) and new
(wd_<b>n) object of every row, as land_check's pk stage runs it; writes batches/<b>/evidence/pk/{H,N}_<a>.tsv and a summary:
`# leaf` names the self; NEQ lines (leafref / reach); gained copies (symbol not in HEAD's copies) and their verdicts."""
import sys, os, glob, subprocess, re
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = '/home/user/FableDecomp'
LT = R + '/tools/decomp_pipeline/linux_lane/lane_tools'
b, sm = sys.argv[1:3]; B = W + '/batches/' + b; E = B + '/evidence/pk'; os.makedirs(E, exist_ok=True)
selfs = dict(l.rstrip('\n').split('\t')[:2] for l in open(sm) if l.strip())
anon = lambda x: re.sub(r"\?A0x[0-9a-f]{8}@", "?A0x@", x)
out = []; bad = 0
for a in open(B + '/rows.txt').read().split():
    res = {}
    for k in 'hn':
        o = glob.glob('%s/work/wd_%s%s/*/*/%s/%s.obj' % (W, b, k, a, a))[0]
        lf = selfs[a]
        t = subprocess.run(['python3', '-I', '-B', LT + '/pk_all/pk_all.py', o, a, '--leaf=' + lf, '--tsv', '--merge-anon', '--fold-eg'], capture_output=True, text=True, cwd=R)
        open('%s/%s_%s.tsv' % (E, k.upper(), a), 'w').write(t.stdout + (('# stderr ' + t.stderr[-300:].replace('\n', ' ') + '\n') if t.stderr.strip() else ''))
        rows = [l.split('\t') for l in t.stdout.splitlines() if not l.startswith('#') and l.count('\t') >= 9]
        leafok = any(anon(l).startswith('# leaf ' + anon(lf)) for l in t.stdout.splitlines())
        res[k] = (rows, leafok, bool(t.stderr.strip()))
    hs = {r[9] for r in res['h'][0]}
    neq = ['%s@%s leafref=%s reach=%s' % (r[9][:70], r[2], r[7], r[8]) for r in res['n'][0] if r[0].startswith('NEQ')]
    hneq = {r[9] for r in res['h'][0] if r[0].startswith('NEQ')}
    gained = ['%s %s %s leafref=%s reach=%s' % (r[0], r[1], r[9][:70], r[7], r[8]) for r in res['n'][0] if r[9] not in hs]
    flag = []
    if not res['n'][1]: flag.append('LEAF_LINE')
    if res['n'][2] or res['h'][2]: flag.append('STDERR')
    newneq = [r for r in res['n'][0] if r[0].startswith('NEQ') and r[9] not in hneq]
    if newneq: flag.append('NEW_NEQ')
    if any(r[9] not in hs and r[0] != 'EQ' and (r[7] == 'y' or r[8] == 'y' or r[2] not in ('-', '')) for r in res['n'][0]): flag.append('GAINED_BAD')
    if any(r[0].startswith('NEQ') and r[7] == 'y' for r in res['n'][0]): flag.append('LEAFREF_NEQ')
    bad += bool(flag)
    out.append('%s\tcopies H=%d N=%d\tNEQ N=%d (HEAD %d)\tgained=%d\t%s\t%s' % (a, len(res['h'][0]), len(res['n'][0]), len(neq), len(hneq), len(gained), ' '.join(flag) or 'OK', ' | '.join(neq + gained)[:600]))
open(B + '/evidence/pk_summary.tsv', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out)); print('FLAGGED', bad)
