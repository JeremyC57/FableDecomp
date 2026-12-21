#!/usr/bin/env python3
"""probe.py [N_PER_SHAPE]: GEN1 step 3, the identical-object probe. For a spread of candidate rows over every symbol shape, respell the
row with a dummy unique name in the worktree (identifier tokens of code only), compile HEAD text and new text at the row's own path with
the catalog flags and toolset (c32x/fx/cc.py), and require: objeq_rename PASS under the symbol-diff map (whole object), and separately
.text byte-identical with equal relocations. Restores every source. Writes $GEN/probe/PROBE.tsv."""
import os, sys, csv, re, random, collections, shutil, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_lib as G
from shapes import demangle_parts, shape_key
S = os.environ['S']; GEN = os.environ.get('GEN', S + '/gen1'); W = os.environ['FABLE_ROOT']
OUT = GEN + '/probe'; os.makedirs(OUT, exist_ok=True)
sys.path.insert(0, os.path.join(G.LT, 'naming_batch')); import census_pairs as CP
os.chdir(W); ent = CP.catalog(W)
R = list(csv.DictReader(open(GEN + '/CANDIDATES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE))
FORCE = ['?CLandscapeBackgroundPatch_vector_deleting_destructor@', '@VecDelDtor@12', '?VecDel@T@@', '??1T@@', '?Release@CIVCP@@', '?Reset@AutoTinyCountedHandle@@',
         '_Compare@8', '?CTCCarryable_OnKill@', '?VecDel@Slot@@', '?Get@T@@', '?Clear@List@@', '?CThingSwitch_CompositeScalarDeletingDestructor@', '?Dest_val@@']
random.seed(20261221)
pick = []; seen = collections.Counter(); per = int(sys.argv[1]) if len(sys.argv) > 1 else 2
for f in FORCE:
    l = [r for r in R if r['self'].startswith(f) and r['address'] not in {p['address'] for p in pick}]
    if l: pick.append(random.choice(l)); seen[shape_key(pick[-1]['self'])] += 1
by = collections.defaultdict(list)
for r in R: by[shape_key(r['self'])].append(r)
for k, l in sorted(by.items()):
    if k in ('other', 'none'): continue
    random.shuffle(l)
    for r in l:
        if seen[k] >= per: break
        if r['address'] in {p['address'] for p in pick}: continue
        pick.append(r); seen[k] += 1
def local_param_types(txt, sym):
    """row-local struct / class names that appear in the self's decorated parameter list (V/U<name>@@)"""
    k, ident, cls = demangle_parts(sym)
    i = sym.find('@@'); tail = sym[i + 2:] if i >= 0 else ''
    names = set(re.findall(r'[UV]([A-Za-z_]\w*)@@', tail))
    loc = set(re.findall(r'^\s*(?:struct|class)\s+(\w+)\s*(?::[^{;]*)?\{', txt, re.M))
    return sorted((names & loc) - {cls})
rows = []
for r in pick:
    a = r['address']; sym = r['self']; kv = ent[a]; src = os.path.join(W, 'rebuild/src/compiled', kv['Source'])
    k, ident, cls = demangle_parts(sym)
    if k in ('ctor', 'dtor', 'op'): variants = [('class', {cls: 'GenProbeCls_' + a})]
    elif cls: variants = [('member', {ident: 'GenProbe_' + a}), ('class', {cls: 'GenProbeCls_' + a})]
    else: variants = [('ident', {ident: 'GenProbe_' + a})]
    head = open(src, newline='').read()
    pt = local_param_types(head, sym) if k.startswith(('free', 'c_')) else []
    if pt: variants.append(('ident+paramtype', dict([(ident, 'GenProbe_' + a)] + [(t, 'GenProbeType%d_%s' % (j, a)) for j, t in enumerate(pt)])))
    ho = os.path.join(OUT, a + '.head.obj'); ok, log = G.cc(src, ho, kv)
    if not ok:
        rows.append((a, shape_key(sym), sym, '-', 'HEAD_COMPILE_FAIL', '', '', log.replace('\n', ' ')[:200])); continue
    for vn, mp in variants:
        new, n = G.rename_tokens(head, mp)
        newsym_pred = sym
        for o_, n_ in mp.items(): newsym_pred = G.mangled_sub(newsym_pred, o_, n_)
        new = G.set_leaf(new, newsym_pred) if '// Leaf:' in head else new
        no = os.path.join(OUT, '%s.%s.obj' % (a, vn))
        try:
            open(src, 'w', newline='').write(new); ok, log = G.cc(src, no, kv)
        finally:
            open(src, 'w', newline='').write(head)
        if not ok:
            rows.append((a, shape_key(sym), sym, vn, 'NEW_COMPILE_FAIL', str(n), '', log.replace('\n', ' ')[:200])); continue
        # pair by each renamed identifier in turn
        pairs = []; un_h = []; un_n = []
        hn, nn = G.name_set(ho), G.name_set(no); rh, rn = sorted(hn - nn), set(nn - hn)
        for x in rh:
            y = x
            for o_, n_ in mp.items(): y = G.mangled_sub(y, o_, n_)
            if y in rn: pairs.append((x, y)); rn.discard(y)
            else: un_h.append(x)
        un_n = sorted(rn)
        # findings: any map line other than the self, except the renamed class's own compiler-made symbols (vftable / RTTI) on a class rename
        def derived(x):
            return bool(cls) and vn == 'class' and x.startswith(('??_7', '??_R', '??_G', '??_E', '.?A')) and (cls + '@@') in x
        hdef = G.def_names(ho)
        extra = [('def:' if x in hdef else 'und:') + x for x, y in pairs if x != sym and not derived(x)]
        okq, lines = G.objeq(ho, no, pairs, os.path.join(OUT, '%s.%s.map' % (a, vn)))
        code_ok, ddiff = G.text_reloc_check(ho, no, pairs)
        selfmoved = any(x == sym for x, y in pairs)
        clean = not un_h and not un_n and selfmoved
        verdict = ('IDENTICAL' if okq else ('TEXT_IDENTICAL_DATA_DIFF' if code_ok else 'DIFFERS')) if clean else ('DIFFERS' if not code_ok else 'UNPAIRED')
        if extra: verdict += '+EXTRA_RENAMED'
        detail = 'extra=%s; map=%s; unpaired_head=%s; unpaired_new=%s; data_diff=%s; objeq=%s' % (extra[:3],
            '|'.join('%s>%s' % xy for xy in pairs)[:400], un_h[:3], un_n[:3], ddiff[:4], (lines[-1] if lines else ''))
        rows.append((a, shape_key(sym), sym, vn, verdict, str(n), str(len(pairs)), detail))
    for f in os.listdir(OUT):
        if f.startswith(a) and f.endswith('.obj'): os.remove(os.path.join(OUT, f))
with open(OUT + '/PROBE.tsv', 'w') as f:
    f.write('address\tshape\tself\tvariant\tverdict\ttokens_renamed\tmap_lines\tdetail\n')
    for x in rows: f.write('\t'.join(x) + '\n')
c = collections.Counter((x[1], x[3], x[4]) for x in rows)
for k_, v in sorted(c.items()): print(v, *k_, sep='\t')
print('rows probed', len(pick), 'variants', len(rows))
