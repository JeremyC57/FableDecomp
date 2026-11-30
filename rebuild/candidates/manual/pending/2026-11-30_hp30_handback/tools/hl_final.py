#!/usr/bin/env python3
"""hl_final.py <HLS_raw.tsv> <HLS_no.tsv> <out HEADER_LANE_SCREEN.tsv> <counts.txt>: merge the main screen with the recheck of its no /
nocompile lines (class visibility), classify each opt-in's macros as the header's own (`own`) or another header's (`base`, e.g. a base-class
prerequisite such as FABLE_RETAIL_DEF_CLASS_BASE), and add the known annotations. Text only."""
import sys, csv, re, collections
raw, no, out, cnt = sys.argv[1:5]
INC = '/home/user/FableDecomp/rebuild/include/engine/'
R = {(r['pair'], r['target']): r for r in csv.DictReader(open(raw), delimiter='\t')}
for r in csv.DictReader(open(no), delimiter='\t'): R[(r['pair'], r['target'])] = r
def own_macros(h):
    t = open(INC + h, encoding='utf-8', errors='replace').read(); ms = set()
    for l in t.split('\n'):
        if re.match(r'\s*#\s*(if|ifdef|ifndef|elif)\b', l): ms.update(re.findall(r'\b(FABLE_\w+)', l))
    return ms
ANN = {
 '0045951b': 'FALSE PAIR (evidence/i1/0045951B_SLOT_ORDER.md): 0x0045951B is the deleting dtor (slot 0); Transfer is slot 18 = 0x00454FC3; the witness 0x00454F7C row-local model puts Transfer at slot 0. Not for item 4 / the naming lane.',
 '0045853a': 'HP29 unit hp29_defsize_unit; declared at b9c6fda60f (HP29 landed: FABLE_RETAIL_COBJECTFAMILYDEF_HP29_DECLS)',
 '00677350': 'HP29 unit hp29_defsize_unit; declared at b9c6fda60f (HP29 landed: FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS under FABLE_RETAIL_CTHINGBASEDEF; the screen ran before the landing)',
 '00431e30': 'HP28 landed (FABLE_RETAIL_CFRONTENDDEF_HP28_DECLS)',
 '0046c294': 'HP28 landed (FABLE_RETAIL_COBJECTFAMILYDEF_HP28_DECLS)',
}
res = []; C = collections.Counter(); CO = collections.Counter()
for (p, t), r in sorted(R.items(), key=lambda x: (x[1]['header'], x[0][1])):
    v = r['declared']; ev = r['evidence']; kind = ''
    if v == 'opt-in':
        m = re.search(r'\(opt-in ([^)]*)\)', ev); xs = m.group(1).split('+') if m else []
        om = own_macros(r['header']); k = sorted(set('own' if x in om else 'base' for x in xs))
        kind = '+'.join(k); CO[kind] += 1
    ann = ANN.get(t, '')
    if 'CIntelligentPointer' in p: ann = 'HP29 unit hp29_ip_unit (gated at fe6059dcc9; landed at b9c6fda60f)'
    if t == '00677350' and v == 'no': v = 'no@screen'
    ev = re.sub(r'/tmp/claude-0/\S*/(h\d+\S*?\.cpp)', r'\1', ev)
    res.append([p, t, r['header'], v, kind, ev, r['bucket'], r['target_self'], ann]); C[v] += 1
with open(out, 'w') as f:
    f.write('pair\ttarget\theader\tdeclared\topt_in_macro_kind\tevidence\tbucket\ttarget_self\tannotation\n')
    for x in res: f.write('\t'.join(x) + '\n')
with open(cnt, 'w') as f:
    f.write('pairs %d\n' % len(res))
    for k, v in C.most_common(): f.write('%s\t%d\n' % (k, v))
    f.write('\nopt-in by macro kind (own = a macro this header tests; base = only macros other headers test)\n')
    for k, v in CO.most_common(): f.write('%s\t%d\n' % (k, v))
print(open(cnt).read())
