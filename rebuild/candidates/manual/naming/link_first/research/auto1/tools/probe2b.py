#!/usr/bin/env python3
"""probe2b.py OUT.jsonl ADDR... : the pick-any debt screen (AUTO1 run 2, after P4's first build lost 9 of 24 screened rows to it).
respell_batch (and gate step 5) grade every pick-any COMDAT a row object emits against retail at the address the tables bind its symbol
to. A copy that differs (NEQ) and that the HEAD row object did not already have under that name stops the row ("HEAD debt renamed: it
needs its own fix first"). For each generator row: the generated source and the HEAD row compiled; every pick-any function COMDAT
other than X whose symbol the tables bind to exactly one address is compared with retail there (relocations masked) ->
  neq_new   NEQ copies of the new object that the HEAD object does not have under the same name (the stop)
  neq_head  NEQ copies both have (HEAD's standing debt: no stop)"""
import sys, os, json, csv, collections
sys.dont_write_bytecode = True
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0, S + '/auto1/tools')
import probe2 as P2
T3 = P2.T3; coff = P2.coff; exe = T3.exe
R = '/home/user/FableDecomp/rebuild/oracles/'
addr = collections.defaultdict(set)
for l in open(R + 'self_symbols.tsv', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1 and len(q[0]) == 8: addr[q[1]].add(q[0].lower())
for l in open(R + 'reloc_bindings.tsv', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1 and len(q[1]) == 8: addr[q[0]].add(q[1].lower())
def neq(o, skip):
    out = set()
    for s, (sec, val, typ) in o.defs.items():
        if s in skip or (typ >> 4) != 2 or '?A0x' in s: continue
        f = o.func(s)
        if not f or f[0] != 2: continue
        ad = addr.get(s)
        if not ad or len(ad) != 1: continue
        a = next(iter(ad)); raw, rels = f[1], f[2]; ret = exe.read(int(a, 16), len(raw))
        if coff.mask(raw, rels) != coff.mask(ret, rels): out.add((a, s))
    return out
tiers = {r['address']: r for r in csv.DictReader(open(S + '/auto1/work/pid3_tier.tsv'), delimiter='\t')}
work = {}
for l in open(S + '/auto1/work/pid3c.jsonl'):
    r = json.loads(l); work[r['T']] = r.get('work', S + '/auto1/work/tinst3')
done = set(json.loads(l)['T'] for l in open(sys.argv[1])) if os.path.exists(sys.argv[1]) else set()
w = open(sys.argv[1], 'a')
for a in sys.argv[2:]:
    if a in done or a not in tiers: continue
    t = tiers[a]; out = dict(T=a); f = '%s/%s.%s.cpp' % (work.get(a, ''), a, t['form'])
    try:
        ob = P2.cc(open(f, errors='replace').read(), a, a + '.' + t['form']); ho = P2.head_obj(a)
        if not ob or not ho: out['err'] = 'compile'
        else:
            n = neq(coff.Obj(ob), {t['X']}); h = neq(coff.Obj(ho), {T3.rec.get(a, {}).get('self', '')})
            out['neq_new'] = sorted('%s %s' % x for x in n - h)[:6]; out['neq_head'] = len(n & h)
        for x in (ob, ho):
            try:
                if x: os.unlink(x)
            except OSError: pass
    except Exception as ex: out['err'] = 'EXC ' + repr(ex)[:150]
    w.write(json.dumps(out) + '\n'); w.flush(); print(a, out.get('err', ''), len(out.get('neq_new', [])), out.get('neq_head'), flush=True)
