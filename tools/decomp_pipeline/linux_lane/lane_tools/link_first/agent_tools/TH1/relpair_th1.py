# relpair_th1.py KITIN_DIR [ADDR...] : (AUTO1 relpair_h.py, targets from the build's own census pairs) for each thin home of KITIN_DIR/HTHIN.tsv
# pair the leaf's relocation symbols in _work/obj/ADDR.head.obj v ADDR.new.obj by offset; print HAND lines (owner old new target) for pairs
# whose spelling differs. target = the address the home's census pairs (_work/head_pairs.json) bind the old spelling at, else '-'.
# '#AGREE owner target' = the pair would respell a callee whose tracker status is agreed under another self (the owner is dropped).
import sys, os, json, glob
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0, S + '/wt_mc1/tools/decomp_pipeline/linux_lane/lane_tools/pk_all')
import pk_all
K = sys.argv[1]; W = K + '/_work/obj'
base = json.load(open(K + '/_work/base.json')); P = json.load(open(K + '/_work/head_pairs.json'))['pairs']
kit = {l.split('\t')[0]: l.rstrip('\n').split('\t')[5] for l in open(K + '/HTHIN.tsv').readlines()[1:]}
addrs = sys.argv[2:] or sorted(kit)
def leafrel(obj, leaf):
    syms, secs, raw, relocs = pk_all.coff(obj); fs = pk_all.functions(syms, secs)
    if leaf not in fs: return None
    sec, st, en, _ = fs[leaf]
    return [(o - st, n) for o, n, ty in relocs(sec) if st <= o < en]
for a in addrs:
    hp = W + '/%s.head.obj' % a; np_ = W + '/%s.new.obj' % a
    if not (os.path.exists(np_) and os.path.exists(hp)): print('#\t%s\tno objects' % a); continue
    old = P.get(a + '#self') or base.get(a, {}).get('self_leaf'); new = kit.get(a)
    h = leafrel(hp, old); n = leafrel(np_, new)
    if h is None or n is None: print('#\t%s\tleaf missing head=%s new=%s' % (a, h is None, n is None)); continue
    if len(h) != len(n): print('#\t%s\treloc count differs %d %d' % (a, len(h), len(n))); continue
    seen = set()
    for (ho, hs), (no, ns) in zip(h, n):
        if hs == ns or hs == old or (hs, ns) in seen: continue
        seen.add((hs, ns))
        ts = sorted({t for s, t in P.get(a, []) if s == hs}); tg = ts[0] if len(ts) == 1 else '-'
        tr = base.get(tg) or {}
        if tr.get('status', '').startswith('agree') and tr.get('self_leaf') != ns and ns not in (tr.get('names') or []) and tg not in kit:
            print('#AGREE\t%s\t%s' % (a, tg)); continue
        print('%s\t%s\t%s\t%s' % (a, hs, ns, tg))
