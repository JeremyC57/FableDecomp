# mk_batch.py <worktree> <cache> <NEVER_RECORDED.tsv> <table> <outdir> <batch: A|B>
# Batch A: never-recorded lines whose symbol is at no other target (table or list) and carries no ?A0x hash.
# Every add is proven from the census cache: the witness row's cache file for its CURRENT source sha1 grades MATCH /
# RELOCATION_MATCH, is not a funclet row, carries no HARD reloc note, and contains the (symbol, target) pair.
import sys, os, re, hashlib, collections
WT, CACHE, NEV, TB, OUT, BATCH = sys.argv[1:7]; os.makedirs(OUT, exist_ok=True)
ps = open(WT + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
def cache(a):
    src = "rebuild/src/compiled/" + ent[a]["Source"]; h = hashlib.sha1(open(WT + "/" + src, 'rb').read()).hexdigest()
    p = f"{CACHE}/{a}.{h}.tsv"
    if not os.path.exists(p): return src, h, None, None, set()
    L = open(p).read().splitlines(); _, st, kind, note = (L[0].split('\t') + ['', '', '', ''])[:4]
    return src, h, st, (kind, note), {tuple(l.split('\t')[:2]) for l in L[1:]}
nev = [l.split('\t') for l in open(NEV).read().splitlines()[1:]]
tb = collections.defaultdict(set)
for l in open(TB).read().splitlines()[1:]:
    s, t, w = l.split('\t'); tb[s].add(t)
ns = collections.defaultdict(set)
for x in nev: ns[x[1]].add(x[2])
tc = ['action\tsymbol\ttarget\twitness\tnote']; wp = {}; held = ['class\tsymbol\ttarget\twitness\treason']
c = collections.Counter()
for cls, sym, tgt, wit, binders, rem in nev:
    other = (tb.get(sym, set()) | ns[sym]) - {tgt}
    if other: c['held_two_target'] += 1; continue
    if '?A0x' in sym: c['anon_to_t02'] += 1; continue
    src, h, st, kn, pairs = cache(wit)
    why = None
    if st is None: why = 'no census cache file for the witness source sha1'
    elif st not in ('MATCH', 'RELOCATION_MATCH'): why = 'witness grade ' + st
    elif kn[0] == 'F': why = 'witness is a funclet row'
    elif 'RELOC_' in kn[1]: why = 'witness carries a HARD reloc note: ' + kn[1][:80]
    elif (sym, tgt) not in pairs: why = 'pair not in the witness cache file'
    if why:
        # try another binder that is clean
        alt = None
        for b in sorted(binders.split(',')):
            if b == wit or b not in ent: continue
            s2, h2, st2, kn2, p2 = cache(b)
            if st2 in ('MATCH', 'RELOCATION_MATCH') and kn2[0] != 'F' and 'RELOC_' not in kn2[1] and (sym, tgt) in p2: alt = (b, s2, h2, st2); break
        if not alt: held.append(f'{cls}\t{sym}\t{tgt}\t{wit}\t{why}'); c['held_witness'] += 1; continue
        wit, src, h, st = alt; c['rewitnessed'] += 1
    nb = len(binders.split(','))
    note = 'never' if cls == 'never_in_table' else f'removed {rem}'
    tc.append(f'add\t{sym}\t{tgt}\t{wit}\tt01 {note}; {nb} binders')
    wp[wit] = f'{wit}\t{h}\t{st}'; c['add_' + cls] += 1
open(OUT + '/TABLE_CHANGES.tsv', 'w').write('\n'.join(tc) + '\n')
open(OUT + '/WITNESS_PROOF.tsv', 'w').write('\n'.join(['witness\tsource_sha1\tgrade'] + [wp[k] for k in sorted(wp)]) + '\n')
open(OUT + '/HELD.tsv', 'w').write('\n'.join(held) + '\n')
print(dict(c))
