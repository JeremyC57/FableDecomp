#!/usr/bin/env python3
"""namegate505.py (NF506: namegate489 + the HEAD row graded against its old self from selfren.tsv when self_symbols.tsv has no line). namegate489.py (NF489: namegate438 run from the sandbox + namegate484's R484-6 fix: the NEW row is graded against its NEW self
(batches/<b>/selfren.tsv: address, old, new), `row does not match` / TIMEOUT count as FAIL; the new run uses batches/<b>/tests/<a>_test.cpp
when the batch carries a renamed test).
namegate438.py <batch>: name_gate.py on the HEAD row (orig/rows) and the new row (rows/), each with its test, from the repo root;
outputs in batches/<b>/evidence/ng/<a>_{h,n}.txt and a summary evidence/namegate_summary.tsv: address, HEAD FAIL count, new FAIL count,
FAIL kinds gone, FAIL kinds new, verdict (NO_WORSE when new <= HEAD)."""
import sys, os, re, subprocess, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); R = '/home/user/FableDecomp'; b = sys.argv[1]; B = W + '/batches/' + b
NG = R + '/tools/decomp_pipeline/linux_lane/lane_tools/name_gate.py'
CAT = os.environ.get('NG_ROOT')   # NF489: a sandbox root with the CATALOG_CHANGES applied (labels): run name_gate489.py there
if CAT: NG = W + '/tools/name_gate489.py'
SUF = '_cat' if CAT else ''
os.makedirs(B + '/evidence/ng489' + SUF, exist_ok=True)
SS = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: SS[q[0]] = q[1]
out = ['address\thead_fail\tnew_fail\tgone\tadded\tverdict']
def fails(t): return [l.strip() for l in t.splitlines() if re.match(r'^\s*FAIL\b', l) or 'row does not match' in l or l.strip() == 'TIMEOUT']
sren = {l.split('\t')[0]: l.rstrip('\n').split('\t')[2] for l in open(B + '/selfren.tsv') if l.strip()} if os.path.exists(B + '/selfren.tsv') else {}
sold = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1] for l in open(B + '/selfren.tsv') if l.strip()} if os.path.exists(B + '/selfren.tsv') else {}   # NF506: the HEAD row is graded against its OLD self (namegate489 fell back to the NEW row's Leaf when self_symbols.tsv has no line)
def key(l): return re.sub(r'0x[0-9A-Fa-f]+|\b[0-9a-f]{8}\b', 'X', l)[:160]
for a in open(B + '/rows.txt').read().split():
    m = re.search(r'^// Leaf:\s*(\S+)', open(B + '/rows/%s.cpp' % a, encoding='utf-8', errors='replace').read(), re.M); leaf = SS.get(a) or (m.group(1) if m else '')
    res = {}
    for k, src, tst in (('h', B + '/orig/rows/%s.cpp' % a, B + '/orig/tests/%s_test.cpp' % a), ('n', B + '/rows/%s.cpp' % a, (B + '/tests/%s_test.cpp' % a) if os.path.exists(B + '/tests/%s_test.cpp' % a) else (B + '/orig/tests/%s_test.cpp' % a))):
        f = B + '/evidence/ng489' + SUF + '/%s_%s.txt' % (a, k)
        if not os.path.exists(f) or 'NAME_GATE' not in open(f).read():
            cmd = ['python3', NG, a, src, (sren.get(a, leaf) if k == 'n' else (SS.get(a) or sold.get(a) or leaf))] + (['--test', tst] if os.path.exists(tst) else [])
            # NF481: run from the sandbox root with S / FABLE_ROOT / LANDVERIFY_WORK inside the agent folder (name_gate writes $S/wine/ng)
            env = dict(os.environ, S=W + '/work/fakeS', FABLE_ROOT=(CAT or W + '/work/rsroot'), LANDVERIFY_WORK=W + '/work/lv', PYTHONDONTWRITEBYTECODE='1')
            try: t = subprocess.run(cmd, capture_output=True, text=True, cwd=(CAT or W + '/work/rsroot'), timeout=900, env=env); txt = t.stdout + t.stderr
            except subprocess.TimeoutExpired: txt = 'TIMEOUT'
            open(f, 'w').write(txt)
        res[k] = fails(open(f).read())
    gh, gn = collections.Counter(map(key, res['h'])), collections.Counter(map(key, res['n']))
    out.append('%s\t%d\t%d\t%s\t%s\t%s' % (a, len(res['h']), len(res['n']), ' | '.join((gh - gn).elements())[:400], ' | '.join((gn - gh).elements())[:400], 'NO_WORSE' if len(res['n']) <= len(res['h']) else 'WORSE'))
open(B + '/evidence/namegate' + SUF + '_summary.tsv', 'w').write('\n'.join(out) + '\n')
print(b, collections.Counter(l.split('\t')[-1] for l in out[1:]))
