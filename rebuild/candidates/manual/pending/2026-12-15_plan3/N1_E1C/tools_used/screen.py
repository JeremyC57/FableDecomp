# screen.py ELIG.tsv OUTDIR WK NW : E1 thin-row screen (read-only on the tree; run from the worktree root with FABLE_ROOT = worktree).
# Per E1 row (e1, ??_G, emitter): compile the parent (emitter) and the HEAD row with catalog flags; compare the HEAD leaf COMDAT with the
# parent's ??_G (size, characteristics, bytes; relocation name pairs that differ); run pk_all on the parent object as the thin row would be
# graded (row address = e1, --leaf=??_G, --nohome=tree table, --reach-vtables) and classify its copies the way gate step 5 does; list other
# binders of the old self at e1 (census cache), test-text mentions of the old self, parent status / thin-row-ness, table lines of ??_G.
import json, os, re, subprocess, sys, collections
S = os.environ['S']; R = os.getcwd()
LT = 'tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, LT + '/coordinator'); sys.path.insert(0, LT + '/naming_batch')
from objeq_rename import coff
import census_pairs as CP
elig, OD, wk, nw = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4])
os.makedirs(OD + '/obj', exist_ok=True); os.makedirs(OD + '/pk', exist_ok=True)
ent = CP.catalog(R)
rec = json.load(open(S + '/census/out/census/_obj_rec.json'))
ss = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: ss[q[0].lower()] = q[1]
tab = collections.defaultdict(set)
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2: tab[q[0]].add(q[1])
P_, miss = CP.pairs(R, S + '/census/cache', ent=ent); B = CP.binders(P_)
def flags(kv): return [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
def cc(a, tag):
    o = f'{OD}/obj/{a}.{tag}.obj'
    if not os.path.exists(o):
        kv = ent[a]
        r = subprocess.run([sys.executable, '-I', LT + '/c32x/fx/cc.py', 'rebuild/src/compiled/' + kv['Source'], o] + flags(kv), capture_output=True, text=True)
        if r.returncode or not os.path.exists(o) or os.path.getsize(o) == 0:
            if os.path.exists(o): os.remove(o)
            return None
    return o
def sec_of(path, name):
    secs, syms = coff(path)
    d = [s for s in syms.values() if s['name'] == name and s['sec'] > 0]
    if len(d) != 1: return None, None
    s = secs[d[0]['sec'] - 1]
    return s, [(o, t, syms[i]['name']) for o, i, t in s['rel']]
rows = [l.rstrip('\n').split('\t') for l in open(elig)][wk::nw]
out = open(f'{OD}/screen_{wk}.tsv', 'a')
done = {json.loads(l)['e1'] for l in open(f'{OD}/screen_{wk}.tsv')} if os.path.getsize(f'{OD}/screen_{wk}.tsv') else set()
for p in rows:
    a, g, em = p[0], p[1], p[2]
    if a in done: continue
    res = dict(e1=a, dtor=g, parent=em)
    hl = ss.get(a, '') or rec.get(a, {}).get('self_leaf', ''); res['head_leaf'] = hl; res['head_ss'] = 'y' if a in ss else 'n'
    res['parent_status'] = rec.get(em, {}).get('status', '?')
    psrc = open('rebuild/src/compiled/' + ent[em]['Source'], encoding='utf-8', errors='replace').read()
    res['parent_thin'] = 'y' if re.search(r'^#include "\.\./src/compiled/', psrc, re.M) else 'n'
    res['g_table'] = ','.join(sorted(tab.get(g, ()))) or '-'
    res['head_n_spell'] = str(rec.get(a, {}).get('n_spellings', '?'))
    oth = sorted(B.get((hl, a), set()) - {a}); res['old_self_binders'] = ','.join(oth) or '-'
    tsrc = open('rebuild/tests/' + ent[a]['TestSource'], encoding='utf-8', errors='replace').read() if ent[a].get('TestSource') else ''
    res['test_mentions_old'] = 'y' if (hl and hl in tsrc) or 'scalar_deleting_destructor' in tsrc or 'ScalarDeletingDestructor' in tsrc else 'n'
    po = cc(em, 'parent'); ho = cc(a, 'head')
    if not po or not ho:
        res['leafeq'] = 'COMPILE_FAIL parent=%s head=%s' % (bool(po), bool(ho)); out.write(json.dumps(res) + '\n'); out.flush(); continue
    hs, hr = sec_of(ho, hl); ns, nr = sec_of(po, g)
    if hs is None or ns is None: res['leafeq'] = 'NOLEAF head=%s parent=%s' % (hs is not None, ns is not None)
    else:
        same = (hs['size'], hs['ch'], hs['raw']) == (ns['size'], ns['ch'], ns['raw'])
        mp = {hl: g}; pairs = []
        if len(hr) != len(nr) or [(o, t) for o, t, _ in hr] != [(o, t) for o, t, _ in nr]: pairs = ['RELOC_SHAPE']
        else:
            for (o, t, x), (_, _, y) in zip(hr, nr):
                if mp.get(x, x) != y and (x, y) not in pairs: pairs.append((x, y))
        res['leafeq'] = ('BYTES_EQ' if same else 'BYTES_DIFF %d v %d' % (hs['size'], ns['size']))
        res['map'] = pairs
    pk = f'{OD}/pk/{a}.tsv'
    r = subprocess.run([sys.executable, '-I', '-B', LT + '/pk_all/pk_all.py', po, a, '--leaf=' + g, '--tsv', '--nohome=rebuild/oracles/nohome_copies.tsv', '--reach-vtables'], capture_output=True, text=True)
    open(pk, 'w').write(r.stdout + r.stderr)
    neq = []; stop = []; listed = []; leafline = ''
    for l in r.stdout.splitlines():
        if l.startswith('# leaf '): leafline = l.split()[2] if len(l.split()) > 2 else ''
        f = l.split('\t')
        if len(f) < 9 or l.startswith('#'): continue
        v, kind, sym = f[0], f[4], f[-1]
        if v in ('NEQ', 'NEQ_AMBIG'): neq.append(sym)
        if (v == 'NOADDR' or v.startswith('NOHOME_')) and kind == 'pickany':
            rch = f[7] == 'y' or f[8] == 'y'
            if v == 'NOHOME_EQ': continue
            if v == 'NOHOME_NEQ' or rch or (v == 'NOHOME_BOOKED' and not f[3].startswith('emitter:')): stop.append(sym)
            else: listed.append(sym)
    res['pk_leaf'] = leafline; res['pk_neq'] = sorted(set(neq)); res['pk_nohome_stop'] = sorted(set(stop)); res['pk_nohome_listed'] = len(set(listed))
    gl = [l for l in r.stdout.splitlines() if l.split('\t')[-1] == g]
    res['pk_g_line'] = gl[0] if gl else 'NOT_LISTED'
    out.write(json.dumps(res) + '\n'); out.flush()
