#!/usr/bin/env python3
"""step2.py TDIR : GEN2 step 2. Each ?CTCCarryable_OnKill candidate body is compared (masked, catalog size) with the three tree clears
landed in CX1_RTREECLEAR_1 (0x0079F070, 0x00566BA0, 0x00720130: std::_Rb_tree<..>::clear()). A matching row is a tree clear: (ii) when its
E8 callee (the _M_erase of the same tree) has a named tracker status (agree_pdb / agree_std / agree_descriptive with a template spelling),
with that name; otherwise (iii). Writes TDIR/STEP2.tsv."""
import os, sys, csv, json, gzip, collections
S = os.environ['S']; W = os.environ['W']; TD = sys.argv[1]
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE']); trk = json.load(open(S + '/census/out/trk/real.json'))
CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
REF = ['0079f070', '00566ba0', '00720130']
refm = {a: mb.mask(R, int(a, 16), CAT[a]) for a in REF}
cands = [r for r in csv.DictReader(open(os.environ.get('CAND', S + '/gen1/CANDIDATES.tsv')), delimiter='\t') if r['self'].startswith('?CTCCarryable_OnKill@@')]
out = []; c = collections.Counter()
for r in cands:
    a = r['address']; n = CAT.get(a); m, refs, off = mb.mask(R, int(a, 16), n)
    match = [x for x in REF if refm[x][0] == m and CAT[x] == n]
    # the E8 callees of the candidate, in order
    calls = []
    for ins in mb.MD.disasm(R.code(int(a, 16), n), int(a, 16)):
        if ins.bytes[0] == 0xE8 and ins.size == 5: calls.append('%08x' % (ins.operands[0].imm & 0xffffffff))
    named = []
    for t in calls:
        v = trk.get(t, {}); st = v.get('status', ''); nm = v.get('self_leaf', '')
        if st in ('agree_pdb', 'agree_std') or (st == 'agree_descriptive' and '?$' in nm): named.append('%s %s %s' % (t, st, nm))
    erase = [x for x in named if '_M_erase@?$_Rb_tree' in x]
    cls = ('ii' if erase else 'iii') if match else 'nomatch'
    c[cls] += 1
    out.append((a, str(n), ','.join(match) or '-', cls, ' ; '.join(erase or named)[:400], ' '.join(calls), ' '.join('%s:%s' % (t, trk.get(t, {}).get('status', '')) for t in calls)))
with open(TD + '/STEP2.tsv', 'w') as f:
    f.write('address\tsize\tmatches\tclass\tnamed_callee\tcallees\tcallee_status\n')
    for x in out: f.write('\t'.join(x) + '\n')
print(dict(c))
