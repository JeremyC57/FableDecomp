import csv, json, os, sys, collections
sys.path.insert(0, os.environ['FABLE_ROOT'] + '/tools/decomp_pipeline'); import naming_status as ns
LC = os.environ['LC']; CI = json.load(open(LC + '/census_index.json'))['tgt']; IDN = json.load(open(LC + '/identical.json'))
fail = {}
for l in open(LC + '/decisions/decisions_check.log'):
    if l.startswith('FAIL'): q = l.split('\t'); fail.setdefault(q[2], []).append(q[1])
st = {}
for o in ('P1', 'P2', 'P3', 'CODEX'):
    s = json.load(open('%s/runs/%s/STATE.json' % (LC, o)))
    for a, r in s['rows'].items():
        p = r['proof'] or {}; st[a] = '%s:%s' % (r['route'], 'proven' if p.get('ok') else (p.get('reason') or 'not_proven'))
outs = collections.defaultdict(list); c = collections.Counter()
for r in csv.DictReader(open(LC + '/decisions/PLAN.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
    a = r['address']; sp = [x for x in CI.get(a, []) if not ns.STANDIN.search(x)]; icf = len(set(sp)) > 1   # real spellings only: a caller's stand-in name is no second name
    caller = r['why'].endswith('_caller')
    msrc = r['evidence'].split(': ', 1)[1].split(';')[0].split(',') if r['evidence'].startswith('symbol map') else []
    refonly = bool(msrc) and all(x.strip().startswith('ref') for x in msrc)     # map tier from caller references alone: the same one inferred source
    if refonly: caller = True
    if a in fail: status = 'hold:decisions_check ' + ','.join(sorted(set(fail[a])))
    elif icf: status = 'hold:icf_or_shared_target (%d spellings reach it in the census)' % len(set(sp))
    elif caller and a in IDN: status = 'hold:identical_bytes (retail body equal to %s; a caller type model matches either)' % ','.join(x for x in IDN[a] if x != a)[:60]
    elif caller: status = 'best-guess'
    else: status = 'proven' + (' (flag: retail body byte-identical to %s)' % ','.join(x for x in IDN[a] if x != a)[:60] if a in IDN else '')
    basis = r['basis']
    if status == 'best-guess' and basis == 'pdb': basis = 'one-source:%s' % ('symbol map from caller references only' if refonly else 'caller spelling at the retail target (census reference)')
    c[(r['why'].split('_')[0] + ('_mapref' if refonly else '_caller' if caller else ''), status.split(' ')[0].split(':')[0] + ('+identflag' if 'flag:' in status else '') + (':' + status.split(':')[1].split(' ')[0] if status.startswith('hold') else ''))] += 1
    outs[r['owner']].append([a, r['new_symbol'], basis, r['evidence'], r['lane'], status, r['why'], r['shape'], r['unit'], st.get(a, 'not_in_run')])
for o, L in outs.items():
    with open('%s/handoff/%s.tsv' % (LC, o), 'w') as f:
        f.write('address\tnew_symbol\tbasis\tevidence\tlane\tstatus\tlink_class\tshape\tunit\tpipeline\n')
        for x in sorted(L, key=lambda x: (x[5], x[0])): f.write('\t'.join(x) + '\n')
for k, v in sorted(c.items()): print(v, k)
print({o: len(L) for o, L in outs.items()})
