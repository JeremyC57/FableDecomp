# member.py GRADES.tsv OUT.tsv : for each E1 row (e1_address, deleting_dtor, emitter_row, vptr, verdict) find, in Ego_r and FableWin's module
# streams (ghidra_out/*_obj_functions.tsv), the object(s) holding the class's deleting destructor proc and the object(s) holding the emitter's
# self; also flag rows whose E1 address or emitter is in an unlanded pending kit. Read-only. Env S, W (worktree).
import json, os, re, sys, collections
S = os.environ['S']; W = os.environ['W']
rec = json.load(open(S + '/census/out/census/_obj_rec.json'))
pend = collections.defaultdict(set)
for l in open(S + '/p4a/e1t/pending_rows_real.tsv'):
    k, a = l.split(); pend[a].add(k)
def cls_of(mangled):  # ??_GCFoo@NBar@@UAEPAXI@Z -> NBar::CFoo (no templates)
    body = mangled[4:].split('@@')[0]
    if '?$' in body: return None
    return '::'.join(reversed(body.split('@')))
def method_tok(dec):
    if dec.startswith('??_G') or dec.startswith('??_E'): return 'deleting destructor'
    if dec.startswith('??0') or dec.startswith('??1'): return dec[3:].split('@')[0]
    if dec.startswith('?') and not dec.startswith('??'): return dec[1:].split('@')[0]
    return None
idx = {}
for lab, fn in (('Ego_r', 'egor_obj_functions.tsv'), ('FableWin', 'fablewin_obj_functions.tsv')):
    byproc = collections.defaultdict(set); bydec = collections.defaultdict(set)
    for l in open(W + '/ghidra_out/' + fn, encoding='utf-8', errors='replace'):
        if l.startswith('#'): continue
        q = l.rstrip('\n').split('\t')
        if len(q) < 7: continue
        obj = q[0].replace('\\', '/').split('/')[-1].lower(); pn = q[5]; dec = q[6]
        byproc[pn].add(obj)
        t = method_tok(dec)
        if dec and t and t in pn: bydec[dec].add(obj)
    idx[lab] = (byproc, bydec)
pub = collections.defaultdict(set)
for lab, fn in (('Ego_r', 'egor_pdb_names.tsv'), ('FableWin', 'fablewin_pdb_names.tsv')):
    for l in open(W + '/ghidra_out/' + fn, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1 and q[1][:4] in ('??_G', '??_E'): pub[q[1]].add(lab)
for l in open(W + '/ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if q and q[0][:4] in ('??_G', '??_E'): pub[q[0]].add('Ego_d')
out = open(sys.argv[2], 'w')
out.write('e1\tdtor\temitter\temitter_self\tverdict\tpend\tdtor_objs_egor\tdtor_objs_fw\temit_objs_egor\temit_objs_fw\tmember\tspell_G\tspell_E\n')
for l in open(sys.argv[1]):
    p = l.rstrip('\n').split('\t')
    if p[0] == 'e1_address': continue
    a, g, em, vp, v = p[:5]
    es = rec.get(em, {}).get('self_leaf', '')
    c = cls_of(g); e_ = g.replace('??_G', '??_E', 1)
    res = []
    for lab in ('Ego_r', 'FableWin'):
        byproc, bydec = idx[lab]
        d = set()
        if c:
            for k in ("%s::`scalar deleting destructor'" % c, "%s::`vector deleting destructor'" % c): d |= byproc.get(k, set())
        res.append(d)
    for lab in ('Ego_r', 'FableWin'):
        res.append(idx[lab][1].get(es, set()))
    de, df, ee, ef = res
    m = []
    for lab, d, e in (('Ego_r', de, ee), ('FableWin', df, ef)):
        if not d: m.append(lab + ':no_dtor')
        elif not e: m.append(lab + ':no_emitter')
        elif len(d) == 1 and d & e: m.append(lab + ':SAME')
        elif d & e: m.append(lab + ':MULTI')
        else: m.append(lab + ':DIFF')
    pk = ','.join(sorted(pend.get(a, set()) | {x + '(parent)' for x in pend.get(em, set())}))
    out.write('\t'.join([a, g, em, es, v, pk or '-', ','.join(sorted(de)) or '-', ','.join(sorted(df)) or '-', ','.join(sorted(ee)) or '-', ','.join(sorted(ef)) or '-', ' '.join(m), ','.join(sorted(pub.get(g, ()))) or '-', ','.join(sorted(pub.get(e_, ()))) or '-']) + '\n')
