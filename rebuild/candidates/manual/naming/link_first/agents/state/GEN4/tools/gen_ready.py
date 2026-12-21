#!/usr/bin/env python3
"""gen_ready.py TDIR AGENT_ROWS.tsv [STEMS] : GEN4 per-row readiness (generatable class, not an agent row, vendor span, stem line in STEMS or in
TDIR/FAMILY_STEMS2.new.tsv). Writes TDIR/READY.tsv: address self class sub vendor key stem_approved stem_draft state."""
import os, sys, csv, gzip, hashlib, collections
S = os.environ['S']; W = os.environ['W']; TD, AG = sys.argv[1], sys.argv[2]; STEMS = sys.argv[3] if len(sys.argv) > 3 else os.environ['STEMS']
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE']); CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
def tab(fn):
    d = {}
    for l in open(fn).read().splitlines():
        if l.startswith('#') or l.startswith('family\t') or not l.strip(): continue
        f = l.split('\t'); d[(f[0], f[1], int(f[2]))] = f[6]
    return d
appr, draft = tab(STEMS), tab(TD + '/FAMILY_STEMS2.new.tsv')
ag = {l.split('\t')[0]: l.split('\t')[2] for l in open(AG).read().splitlines()[1:] if l.strip()}
VEND = [(0x00BFE000, 0x00C08000, 'crt'), (0x00C08000, 0x00C88000, 'gamecoda'), (0x00C88000, 0x00CA4000, 'vorbis'), (0x00CA4000, 0x00CB2000, 'dshow')]
NOSTEM = ('AGENT', 'HELD', 'NEEDS_STEM', 'NEEDS_RULING', '')
out = []; c = collections.Counter()
for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
    a = r['address']; v = int(a, 16); vend = next((n for lo, hi, n in VEND if lo <= v < hi), '')
    n = CAT.get(a); h = hashlib.sha1(mb.mask(R, v, n)[0]).hexdigest()[:16] if n else '-'
    k = (r['self'], h, n or 0); sa, sd = appr.get(k, '-'), draft.get(k, '-')
    gen = r['class'] in ('i', 'GX') or (r['class'] in ('T', 'Q') and r['sub'] == 'iii')
    if a in ag: st = 'agent:' + ag[a]
    elif not gen: st = 'class %s/%s' % (r['class'], r['sub'])
    elif sa not in NOSTEM and not sa.startswith(('_', '(')) and sa != '-': st = 'ready' + ('_vendor_sdkcheck' if vend else '')
    else: st = 'needs_stem' + ('_vendor_sdkcheck' if vend else '')
    c[st.split(':')[0] if st.startswith('agent') else st] += 1
    out.append([a, r['self'], r['class'], r['sub'], vend, '%s|%s|%s' % k, sa, sd, st])
with open(TD + '/READY.tsv', 'w') as f:
    f.write('address\tself\tclass\tsub\tvendor\tkey\tstem_approved\tstem_draft\tstate\n')
    for x in out: f.write('\t'.join(map(str, x)) + '\n')
print(dict(c))
