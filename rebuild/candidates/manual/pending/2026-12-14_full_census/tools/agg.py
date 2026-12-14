# agg.py <worktree> <cache> <outdir> : turn the per-row census cache into the fix4 kit tables.
import sys, os, re, glob, hashlib, collections
WT, CACHE, OUT = sys.argv[1:4]; os.makedirs(OUT, exist_ok=True)
S = os.environ['S']; PEND = WT + '/rebuild/candidates/manual/pending'
AN = re.compile(r"\?A0x[0-9a-f]{8}")
def N(s): return AN.sub("?A0x", s)
ps = open(WT + "/rebuild/build_candidates.ps1", encoding="utf-8-sig").read()
ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if "Address" in kv: ent[kv["Address"].lower()] = kv
# ---- rows
rowst = {}; P = collections.defaultdict(list)   # key -> [(addr, sym, kind, hard)]
OK = ("MATCH", "RELOCATION_MATCH")
VT = set()   # rows whose function relocates a vftable
VIRT = re.compile(r'@@[EFMNUV]')
for a, kv in ent.items():
    try: h = hashlib.sha1(open(WT + "/rebuild/src/compiled/" + kv["Source"], 'rb').read()).hexdigest()
    except OSError: rowst[a] = ('unread', 'NO_SOURCE', 'N', ''); continue
    cp = f'{CACHE}/{a}.{h}.tsv'
    if not os.path.exists(cp): rowst[a] = ('unread', 'NOT_RUN', 'N', ''); continue
    L = open(cp).read().splitlines(); _, st, kind, note = (L[0].split('\t') + ['', '', '', ''])[:4]
    if st == 'LIBRARY': rowst[a] = ('read', st, kind, note); continue
    if st not in OK or 'RELOC_UNCHECKED' in note: rowst[a] = ('unread', st, kind, note); continue
    hard = 'RELOC_' in note
    rowst[a] = ('read', st, kind, note)
    for l in L[1:]:
        s, t = l.split('\t'); P[(N(s), t)].append((a, s, kind, hard))
        if s.startswith('??_7'): VT.add(a)
unread = sorted(a for a, v in rowst.items() if v[0] == 'unread')
# ---- table
TB = WT + '/rebuild/oracles/reloc_bindings.tsv'
tl = [l.split('\t') for l in open(TB).read().splitlines()[1:]]
tkey = collections.defaultdict(list)
for s, t, w in tl: tkey[(N(s), t)].append((s, w))
tsym_t = collections.defaultdict(set)
for s, t, w in tl: tsym_t[s].add(t)
# ---- lines deleted by the pass 33 naming groups / fix kits / follow-on groups
dele = collections.defaultdict(list)
for f in sorted(glob.glob(PEND + '/2026-12-14_codex_pass33_return/naming/*/TABLE_CHANGES*.tsv') + glob.glob(PEND + '/2026-12-14_codex_pass33_return/naming/*/notes/TABLE_CHANGES*.tsv')
                + glob.glob(PEND + '/2026-12-14_naming_followon/*/TABLE_CHANGES*.tsv') + glob.glob(PEND + '/2026-12-14_naming_followon/*/notes/TABLE_CHANGES*.tsv')):
    g = os.path.relpath(f, PEND).split('/'); g = (g[0].replace('2026-12-14_', '').replace('codex_pass33_return', 'p33') + '/' + '/'.join(g[1:-1])).replace('/notes', '').replace('p33/naming/', 'p33/')
    for l in open(f).read().splitlines()[1:]:
        x = l.split('\t')
        if len(x) > 2 and x[0] == 'delete': dele[(N(x[1]), x[2].lower().replace('0x', ''))].append(g)
hist = {}
for l in open(S + '/census/hist_removed.tsv', errors='replace').read().splitlines():
    x = l.split('\t')
    if len(x) >= 3: hist.setdefault((N(x[1]), x[2]), x[0])
def clean(bs): return [b for b in bs if b[2] != 'F' and not b[3]]
def best(bs):
    c = sorted(clean(bs)) or sorted(b for b in bs if b[2] != 'F'); return c[0] if c else None
def fmt(bs): return ','.join(sorted(set(b[0] for b in bs))) or '-'
tc = ['action\tsymbol\ttarget\twitness\tnote']
det = ['category\tsymbol\ttarget\ttable_witness\tkit_witness\tbinders\tfunclet_binders\tdeleted_by\tnote']
nev = ['class\tsymbol\ttarget\twitness\tbinders\tremoved_in']
cnt = collections.Counter(); adds = []
# adds
for k, bs in sorted(P.items()):
    if k in tkey: continue
    nf = [b for b in bs if b[2] != 'F']; fb = [b for b in bs if b[2] == 'F']
    if not nf:
        det.append(f'funclet_only_absent\t{fb[0][1]}\t{k[1]}\t-\t-\t-\t{fmt(fb)}\t{",".join(dele.get(k, [])) or "-"}\tbound only by EH funclet slices (the grader reads no pairs there); not added'); cnt['funclet_only_absent'] += 1; continue
    w = best(nf); sym = w[1]
    if k in dele: adds.append((sym, k[1], w, nf, fb, k))
    else:
        cls = 'removed_earlier' if k in hist else 'never_in_table'
        nev.append(f'{cls}\t{sym}\t{k[1]}\t{w[0]}\t{fmt(nf)}\t{hist.get(k, "-")}'); cnt[cls] += 1
# multi-target hold for naming-deleted adds
asym = collections.defaultdict(set)
for sym, t, *_ in adds: asym[sym].add(t)
for sym, t, w, nf, fb, k in adds:
    other = (tsym_t.get(sym, set()) | asym[sym]) - {t}
    anon = ' (anonymous-namespace hash is the census build path)' if AN.search(sym) else ''
    if other:
        det.append(f'held_multi_target\t{sym}\t{t}\t-\t{w[0]}\t{fmt(nf)}\t{fmt(fb)}\t{",".join(dele[k])}\tsymbol also at {",".join(sorted(other))}: not added (would raise the multi-target count){anon}'); cnt['held_multi_target'] += 1; continue
    tc.append(f'add\t{sym}\t{t}\t{w[0]}\tnaming fix4: {",".join(sorted(set(dele[k])))} deleted this line; {fmt(nf)} still bind it{anon}')
    det.append(f'add\t{sym}\t{t}\t-\t{w[0]}\t{fmt(nf)}\t{fmt(fb)}\t{",".join(sorted(set(dele[k])))}\t{"witness has a HARD reloc note" if w[3] else ""}{anon}'); cnt['add'] += 1
# table lines
for s, t, wit in tl:
    k = (N(s), t); bs = P.get(k, []); nf = [b for b in bs if b[2] != 'F']; fb = [b for b in bs if b[2] == 'F']
    wst = rowst.get(wit)
    wb = any(b[0] == wit for b in bs)
    if wb: cnt['table_ok'] += 1; continue
    if wst is not None and wst[0] == 'unread':
        det.append(f'witness_unread\t{s}\t{t}\t{wit}\t-\t{fmt(nf)}\t{fmt(fb)}\t-\twitness left no readable object ({wst[1]}); not judged'); cnt['witness_unread'] += 1; continue
    why = 'witness not a landed row' if wst is None else 'witness no longer binds it'
    if nf:
        w = best(nf)
        tc.append(f'rewitness\t{s}\t{t}\t{w[0]}\tnaming fix4: {why} ({wit}); {fmt(nf)} bind it')
        det.append(f'rewitness\t{s}\t{t}\t{wit}\t{w[0]}\t{fmt(nf)}\t{fmt(fb)}\t-\t{why}'); cnt['rewitness'] += 1
    elif fb:
        det.append(f'funclet_only_bound\t{s}\t{t}\t{wit}\t-\t-\t{fmt(fb)}\t-\t{why}; only EH funclet slices bind it; kept'); cnt['funclet_only_bound'] += 1
    elif (VIRT.search(s) or s.startswith(('??_E', '??_G'))) and wit in VT:
        det.append(f'unbound_vtable_slot\t{s}\t{t}\t{wit}\t-\t-\t-\t-\tno function relocation binds it; a virtual member whose witness relocates a vftable (a slot identity the reloc census does not read); kept'); cnt['unbound_vtable_slot'] += 1
    else:
        det.append(f'unbound\t{s}\t{t}\t{wit}\t-\t-\t-\t-\t{why}; no read row binds it; kept for the coordinator'); cnt['unbound'] += 1
open(OUT + '/TABLE_CHANGES.tsv', 'w').write('\n'.join(tc) + '\n')
open(OUT + '/DETAILS.tsv', 'w').write('\n'.join(det) + '\n')
open(OUT + '/NEVER_RECORDED.tsv', 'w').write('\n'.join(nev) + '\n')
nr = ['address\tstatus\tkind\tnote'] + [f'{a}\t{rowst[a][1]}\t{rowst[a][2]}\t{rowst[a][3]}' for a in unread]
open(OUT + '/UNREAD_ROWS.tsv', 'w').write('\n'.join(nr) + '\n')
rs = collections.Counter(v[1].split('(')[0].split(':')[0] for v in rowst.values())
print('rows', len(ent), dict(rs)); print('unread', len(unread)); print(dict(cnt))
