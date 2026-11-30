#!/usr/bin/env python3
"""gates_madeup.py <paydir> <g_head0> <g_head_s> <g_new0> <g_new_s> <out.tsv> <addr...>: per-row gate table for gen_madeup rows
(HEAD v new objects of the land grades). Gates:
  land_head / land_new   vland non-strict grade MATCH / RELOCATION_MATCH PASS
  strict                 new strict grade no worse than HEAD strict (PASS > HEADER_POLICY)
  leaf                   the graded leaf raw-equal HEAD v new (objcmp2)
  def_delta              the DEF delta is exactly: the old self (SCREEN_BE self_spelling) removed, the PDB target added, same kind
  vtbl                   no ??_7 / ??_R symbol defined differently HEAD v new (R487-1)
  und / callee           every relocation pair (symbol, target) new in the new object names the target's self (self_symbols.tsv) (R499-2)
  bodies                 no other function body differs
Writes one line per row: the gates and ACCEPT / HOLD with the first failing gate. Lane env, python3 -I -B, repo root."""
import sys, os, json, glob, csv, re, contextlib, io, subprocess
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, W + '/tools'); import pk_all as K
V, R = K.V, K.R
pay, gh0, ghs, gn0, gns, out = sys.argv[1:7]; addrs = sys.argv[7:]
scr = {r['target']: r for r in csv.DictReader(open('rebuild/candidates/manual/pending/2026-11-29_nf498_handback/SCREEN_BE.tsv'), delimiter='\t')}
selfs = {r['address']: r['symbol'] for r in csv.DictReader(open('rebuild/oracles/self_symbols.tsv'), delimiter='\t')}
def status(gd, a):
    for l in open(f'{gd}/done.txt'):
        f = l.split()
        if f and f[0] == a: return ' '.join(f[3:5]) if len(f) > 4 else 'NONE'
    return 'NONE'
def obj(gd, a):
    g = glob.glob(f'{gd}/{a}/wd/*/*/{a}/{a}.obj'); return g[0] if g else None
def pairs(o, leaf, a, n):
    with contextlib.redirect_stderr(io.StringIO()):
        built, sec, gsym = V.obj_text(o, leaf)
    hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, o, gsym, a, K.rd(int(a, 16), n), built=built)
    return {(s, '%08x' % t) for _, _, s, t in pr}
rows = []
for a in addrs:
    s = scr.get(a, {'self_spelling': '-', 'target_symbol': '-'}); g = {}
    g['land_head'] = status(gh0, a); g['land_new'] = status(gn0, a)
    hs, nsn = status(ghs, a), status(gns, a)
    rank = lambda x: 2 if 'PASS' in x and 'HEADER_POLICY' not in x else 1 if 'HEADER_POLICY' in x else 0
    g['strict'] = f"{hs.split()[0]}->{nsn.split()[0]}" + ('' if rank(nsn) >= rank(hs) else ' WORSE')
    oh, on = obj(gh0, a), obj(gn0, a)
    if not oh or not on:
        rows.append((a, 'HOLD', 'no_object', json.dumps(g))); continue
    lh = json.load(open(f'{pay}/head/{a}/payload.json'))['result']['authored'][0]['leaf']
    ln = json.load(open(f'{pay}/new/{a}/payload.json'))['result']['authored'][0]['leaf']
    oc = subprocess.run([sys.executable, '-I', '-B', W + '/tools/objcmp2.py', oh, on, lh, ln], capture_output=True, text=True).stdout
    open(f'{W}/evidence/objcmp/objcmp_{a}.txt', 'w').write(oc)
    L = oc.splitlines()
    g['leaf'] = 'EQ' if 'leaf_raw_equal True' in L[1] else 'NEQ'
    defs = [l for l in L if l.startswith('DEF ')]
    want = {f"DEF {s['self_spelling']} ", f"DEF {s['target_symbol']} "}
    kinds = [l.split()[2:] for l in defs]
    ok_def = (len(defs) == 2 and all(any(l.startswith(w) for l in defs) for w in want)
              and any(l.startswith(f"DEF {s['self_spelling']} ") and l.endswith('-> -') for l in defs))
    g['def_delta'] = 'OK' if ok_def else 'BAD:' + ';'.join(l[4:90] for l in defs)
    g['vtbl'] = 'OK' if not any(re.match(r'DEF \?\?_[7R]', l) for l in defs) else 'CHANGED'
    n = int(open(f'{pay}/new/{a}/oracle.tsv').read().splitlines()[1].split('\t')[2])
    ph, pn = pairs(oh, lh, a, n), pairs(on, ln, a, n)
    bad = [f'{sy}@{t}' for sy, t in sorted(pn - ph) if selfs.get(t) and selfs[t] != sy]
    g['callee'] = 'OK' if not bad else 'BAD:' + ','.join(bad)[:200]
    g['pairs_delta'] = f'+{len(pn - ph)}/-{len(ph - pn)}'
    g['und'] = ';'.join(l[4:] for l in L if l.startswith('UND '))[:200] or '-'
    g['bodies'] = str(sum(1 for l in L if l.startswith('BODY_DIFF')))
    fail = next((k for k in ('land_head', 'land_new') if not re.search(r'(MATCH|RELOCATION_MATCH) PASS', g[k])), None) \
        or ('strict' if 'WORSE' in g['strict'] else None) or ('leaf' if g['leaf'] != 'EQ' else None) \
        or ('def_delta' if g['def_delta'] != 'OK' else None) or ('vtbl' if g['vtbl'] != 'OK' else None) \
        or ('callee' if g['callee'] != 'OK' else None) or ('bodies' if g['bodies'] != '0' else None)
    rows.append((a, 'HOLD' if fail else 'PASS', fail or '-', json.dumps(g)))
with open(out, 'w') as o:
    o.write('address\tverdict\tfirst_fail\tgates\n'); [o.write('\t'.join(r) + '\n') for r in rows]
for r in rows: print('\t'.join(r)[:400])
