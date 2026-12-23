#!/usr/bin/env python3
"""handown.py KDIR OUT : (CX1k; coordinator ruling "DATA_ADDEND rows in the build step", EXTRA_RULES 2026-12-20) stage rows whose
data relocations change spelling AND addend together as `replace` owners with hand self / table lines, so gate step 7d
(leafeq --data-addend) proves them. respell_batch has no DATA_ADDEND support and reverts such rows (objeq_rename / leafeq fail);
this adds what its assemble() writes for a proven leafeq row. Run from the worktree root after respell_batch build.
KDIR/HANDOWN.in (tab): address  old_self  new_self  [callee_old  callee_new  callee_target]   (one line per callee pair; the
data pairs are NOT map lines: they come from KDIR/DATA_ADDEND.tsv, which is copied to OUT, and go to RENAME.tsv as notes only).
Writes per address: stage copy + FILES `replace` line (HEAD sha1), rows.txt, OWNERS, SELF_SYMBOLS (HEAD grade), RENAMED,
LEAFEQ (head_leaf new_leaf callee_old callee_new), RENAME (self, callees, data notes); drops the address's LEFT lines.
HDR_AS_HEAD.txt gets the address when the new text keeps a shared-header warning and HEAD's text has every one of them (as respell_batch
does for its own owners); a gained warning is printed and never listed, gate step 1e stops it.
Table lines (deletes / adds) stay in KDIR/TABLE_ADD.tsv, residual answers in RESIDUAL_OK.add (mk_cx1 appends both)."""
import sys, os, subprocess, hashlib, shutil, collections, json
kd, out = sys.argv[1:3]
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'coordinator', 'kit'))
import hdr_gate as HG   # noqa: E402
cat = HG.catalog()
sha = lambda b: hashlib.sha1(b).hexdigest()
L = [l.rstrip('\n').split('\t') for l in open(os.path.join(kd, 'HANDOWN.in')) if l.strip() and not l.startswith('#')]
by = collections.OrderedDict()
for q in L: by.setdefault(q[0].lower(), []).append(q)
hg = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2: hg[q[0]] = (q[1], q[2])
da = []
if os.path.exists(os.path.join(kd, 'DATA_ADDEND.tsv')):
    shutil.copy(os.path.join(kd, 'DATA_ADDEND.tsv'), os.path.join(out, 'DATA_ADDEND.tsv'))
    da = [l.split('\t')[:2] for l in open(os.path.join(kd, 'DATA_ADDEND.tsv')).read().splitlines()[1:] if l.strip()]
def app(fn, lines, hdr=None):
    p = os.path.join(out, fn); new = not os.path.exists(p) or os.path.getsize(p) == 0
    with open(p, 'a') as f:
        if new and hdr: f.write(hdr)
        for x in lines: f.write('\t'.join(x) + '\n')
rows = set(open(os.path.join(out, 'rows.txt')).read().split()) if os.path.exists(os.path.join(out, 'rows.txt')) else set()
for a, qs in by.items():
    sp = subprocess.run(['git', 'ls-files', 'rebuild/src/compiled/*_%s.cpp' % a], capture_output=True, text=True).stdout.split()
    src = os.path.join(kd, 'src', a + '.cpp')
    if len(sp) != 1 or not os.path.exists(src): sys.exit('handown %s: landed file %s / src %s' % (a, sp, os.path.exists(src)))
    sp = sp[0]; old, new = qs[0][1], qs[0][2]
    hp = os.path.join(kd, '_work', 'head_pairs.json')   # the census self at HEAD (respell_batch prep); self_symbols.tsv lacks some rows
    cs = json.load(open(hp))['pairs'].get(a + '#self') if os.path.exists(hp) else None
    if (cs or hg.get(a, ('',))[0]) != old: sys.exit('handown %s: HEAD self %s / %s is not %s' % (a, cs, hg.get(a), old))
    if a not in hg: hg[a] = (old, 'RELOCATION_MATCH')
    hb = subprocess.run(['git', 'show', 'HEAD:' + sp], capture_output=True).stdout; d = open(src, 'rb').read()
    if d == hb: sys.exit('handown %s: src equals HEAD' % a)
    dst = os.path.join(out, 'stage', sp); os.makedirs(os.path.dirname(dst), exist_ok=True); open(dst, 'wb').write(d)
    app('FILES.tsv', [(sp, sha(d), str(d.count(b'\n') + (0 if d.endswith(b'\n') else 1)), 'stage/' + sp, 'replace', sha(hb))])
    if a not in rows: open(os.path.join(out, 'rows.txt'), 'a').write(a + '\n'); rows.add(a)
    app('OWNERS.tsv', [(a, new)], 'address\tleaf\n')
    keep, gained = HG.as_head(hb.decode('utf-8', 'replace'), d.decode('utf-8', 'replace'), sp, HG.module_of(sp, cat))
    hp_ = os.path.join(out, 'HDR_AS_HEAD.txt')
    if keep and a not in (open(hp_).read().split() if os.path.exists(hp_) else []): app('HDR_AS_HEAD.txt', [(a,)]); print('handown %s: header warnings as at HEAD, listed in HDR_AS_HEAD.txt' % a)
    if gained: print('handown %s: GAINS %s (not listed; gate step 1e stops it)' % (a, '; '.join(gained)))
    if old != new: app('SELF_SYMBOLS.tsv', [(a, new, hg[a][1] if hg[a][1] in ('MATCH', 'RELOCATION_MATCH') else 'RELOCATION_MATCH', new)])
    if old != new: app('RENAMED.tsv', [(old, a)], 'old_symbol\ttarget\n')   # a binder-only row (self unchanged) renames nothing
    calls = [q[3:6] for q in qs if len(q) >= 6 and q[3]]
    app('LEAFEQ.tsv', [(a, old, new) + tuple(c[:2]) for c in calls] or [(a, old, new)], 'address\thead_leaf\tnew_leaf\tmap_old\tmap_new\n')
    ren = [(c[0], c[1], a, 'the call / reference to 0x%s (hand, CX1 HANDOWN)' % c[2].upper()) for c in calls]
    ren += [(x, p, a, 'a data reference whose spelling and addend change together (DATA_ADDEND.tsv; proven by gate step 7d, not a map line) (hand, CX1 HANDOWN)')
            for x, p in da if x.lstrip('?').split('@@')[0].encode() in hb]   # only the pairs this row's HEAD text names
    if old != new: ren.append((old, new, a, 'the self (hand, CX1 HANDOWN: staged replace owner, proven by gate step 7d leafeq --data-addend)'))
    app('RENAME.tsv', ren, 'old\tnew\taddress\tnote\n')
    lp = os.path.join(out, 'LEFT.tsv')
    if os.path.exists(lp):
        LL = open(lp).read().splitlines(); K = [LL[0]] + [l for l in LL[1:] if l.split('\t')[0] != a]
        if len(K) != len(LL): open(lp, 'w').write('\n'.join(K) + '\n'); print('handown %s: %d LEFT lines dropped' % (a, len(LL) - len(K)))
    print('handown %s: staged %s (%s -> %s), %d callee pair(s)' % (a, sp, old, new, len(calls)))
tdp = os.path.join(kd, 'TABLE_DROP.in')
if os.path.exists(tdp):   # respell_batch table lines a hand line replaces (symbol, target)
    drop = {tuple(l.split('\t')[:2]) for l in open(tdp).read().splitlines() if l.strip()}
    tp = os.path.join(out, 'TABLE_CHANGES.tsv'); T = open(tp).read().splitlines()
    K = [T[0]] + [l for l in T[1:] if tuple(l.split('\t')[1:3]) not in drop]
    open(tp, 'w').write('\n'.join(K) + '\n'); print('handown: %d table lines dropped (TABLE_DROP.in)' % (len(T) - len(K)))
