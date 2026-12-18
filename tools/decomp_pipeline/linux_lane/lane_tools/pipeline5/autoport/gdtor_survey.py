#!/usr/bin/env python3
"""gdtor_survey.py OUT.jsonl ADDR=SYMBOL... : survey of ??_G rows (reserved ones skipped; pipeline.py calls survey() itself).
For each row: every landed row source that names the class is compiled at HEAD with its catalog flags; the ones whose object defines
??_G<Class>@@UAEPAXI@Z are emitters. For each emitter the row's HEAD leaf is compared with the emitter's ??_G COMDAT (kit/leafeq.py,
--retail-addr), with the callee map read off the two relocation lists (at most two pairs, the respell_batch limit).
Class A = an emitter passes; B = emitters exist, none passes; C = no landed emitter. Nothing is edited."""
import os, sys, json, re, subprocess, hashlib
A = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, A)
import autoport as AP, reserved
W = AP.W; cat = AP.CP.catalog(W); OBJ = AP.WORK + '/gd_obj'; os.makedirs(OBJ, exist_ok=True)
def flags_of(a): return [f for f in cat[a].get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3', 'none')]
def src_of(a): return 'rebuild/src/compiled/' + cat[a]['Source'].replace('\\', '/')
def obj_of(a):
    p = W + '/' + src_of(a); h = hashlib.sha1((AP.HEADREV + a).encode()).hexdigest()[:12]; o = '%s/%s_%s.obj' % (OBJ, a, h)
    if os.path.exists(o): return o
    if os.path.exists(o + '.fail'): return None
    ok, out = AP.cc(p, o, flags_of(a))
    if not ok: open(o + '.fail', 'w').write(out[-2000:]); return None
    return o
def leaf(obj, name):
    secs, syms = AP.coff(obj); d = [s for s in syms.values() if AP.N(s['name']) == AP.N(name) and s['sec'] > 0]
    if len(d) != 1: return None
    s = secs[d[0]['sec'] - 1]; return s, [(o, t, syms[i]['name']) for o, i, t in s['rel']]
byfile = {}
for a, kv in cat.items():
    if kv.get('Source'): byfile[src_of(a)] = a
def survey(addr, sym):
    cls = AP.parse_sym(sym)['cls']; simple = cls.split('::')[-1]; r = dict(addr=addr, sym=sym, cls=cls)
    hsym = AP.self_of(addr); r['head_sym'] = hsym
    files = subprocess.run(['git', '-C', W, 'grep', '-l', '-w', simple, '--', 'rebuild/src/compiled'], capture_output=True, text=True).stdout.split()
    files = [f for f in files if not f.endswith('_test.cpp') and f in byfile and byfile[f] != addr]
    key = simple.replace('_', '')
    files.sort(key=lambda f: (0 if key in os.path.basename(f) else 1, f)); r['candidates'] = len(files); files = files[:40]
    ho = obj_of(addr)
    if not ho: r.update(cls_='X', why='head row does not compile'); return r
    hl = leaf(ho, hsym)
    if not hl: r.update(cls_='X', why='head leaf not found'); return r
    r['len'] = len(hl[0]['raw']); r['head_callees'] = [x[2] for x in hl[1]]
    em = []
    for f in files:
        a = byfile[f]; o = obj_of(a)
        if not o: continue
        nl = leaf(o, sym)
        if not nl: continue
        e = dict(row=a, file=os.path.basename(f), len=len(nl[0]['raw']), callees=[x[2] for x in nl[1]], reserved=reserved.why(a))
        mp = {}
        if len(nl[1]) == len(hl[1]):
            for (o1, t1, n1), (o2, t2, n2) in zip(hl[1], nl[1]):
                if AP.N(n1) != AP.N(n2): mp[n1] = n2
        mf = '%s/%s_%s.map' % (OBJ, addr, a); open(mf, 'w').write('old\tnew\n' + ''.join('%s\t%s\n' % kv for kv in mp.items()))
        q = subprocess.run([sys.executable, AP.LT + '/coordinator/kit/leafeq.py', '--retail-addr', addr, ho, o, hsym, sym, mf], capture_output=True, text=True)
        v = (q.stdout.strip().splitlines() or ['?'])[-1]; e['leafeq'] = 'PASS' if 'PASS' in v and 'FAIL' not in v else 'FAIL'; e['pairs'] = mp
        if e['leafeq'] == 'FAIL': e['detail'] = (q.stdout + q.stderr).strip().replace('\n', ' | ')[-200:]
        em.append(e)
    r['emitters'] = em
    good = [e for e in em if e['leafeq'] == 'PASS' and len(e['pairs']) <= 2]
    r['cls_'] = 'A' if good else 'B' if em else 'C'
    return r
if __name__ == '__main__':
    out = sys.argv[1]
    with open(out, 'a') as fh:
        for x in sys.argv[2:]:
            a, sym = x.split('=', 1); a = a.lower(); rw = reserved.why(a)
            r = dict(addr=a, sym=sym, cls_='R', why=rw) if rw else survey(a, sym)
            fh.write(json.dumps(r) + '\n'); fh.flush()
            print(r['addr'], r['cls_'], r.get('candidates'), [(e['row'], e['len'], e['leafeq'], len(e['pairs'])) for e in r.get('emitters', [])], r.get('why', ''), flush=True)
    print('SURVEY_DONE')
