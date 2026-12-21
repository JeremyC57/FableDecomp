# relpair_h.py (relpair.py for thin-home kits: new selves from HTHIN.tsv) KITDIR [ADDR...] : for each row, pair the leaf's relocation symbols in _work/obj/ADDR.head.obj vs ADDR.new.obj by offset;
# print HAND lines (owner old new target) for pairs whose spelling differs; target = census binding address of the HEAD spelling
# from the latest base.json 'spellings' field (looked up by spelling), else '?'
import sys, os, json, glob, re
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
sys.path.insert(0, S + '/wt_gen4/tools/decomp_pipeline/linux_lane/lane_tools/pk_all')
import pk_all
K = sys.argv[1]; W = K + '/_work/obj'
addrs = sys.argv[2:] or sorted(set(os.path.basename(f).split('.')[0] for f in glob.glob(W + '/*.new.obj')))
base = json.load(open(K + '/_work/base.json'))
byspell = {}
for t, r in base.items():
    for part in (r.get('spellings') or '').split(' || '):
        m = re.match(r'(\S+) \((.*)\)$', part)
        if m:
            for o in m.group(2).split(','):
                byspell.setdefault(m.group(1), set()).add(t)
kit = {l.split("\t")[0]: l.rstrip("\n").split("\t")[5] for l in open(K + "/HTHIN.tsv").readlines()[1:]}   # AUTO1 run 2: thin-home kits name the new self in HTHIN.tsv (new_leaf)
def leafrel(obj, leaf):
    syms, secs, raw, relocs = pk_all.coff(obj)
    fs = pk_all.functions(syms, secs)
    if leaf not in fs: return None
    sec, st, en, _ = fs[leaf]
    return [(o - st, n) for o, n, ty in relocs(sec) if st <= o < en]
for a in addrs:
    hp = W + '/%s.head.obj' % a; np_ = W + '/%s.new.obj' % a
    if not os.path.exists(np_): continue
    old = base.get(a, {}).get('self_leaf'); new = kit.get(a)
    h = leafrel(hp, old); n = leafrel(np_, new)
    if h is None or n is None: print('#', a, 'leaf missing', h is None, n is None); continue
    if len(h) != len(n): print('#', a, 'reloc count differs', len(h), len(n))
    for (ho, hs), (no, ns) in zip(h, n):
        if hs != ns and hs != old:
            ts = sorted(byspell.get(hs, [])); tg = ts[0] if len(ts) == 1 else '?' + ','.join(ts)
            tr = base.get(tg) or {}
            if tr.get('status', '').startswith('agree') and tr.get('self_leaf') != ns and tg not in kit:
                print('#AGREE\t%s\t%s' % (a, tg)); continue   # the respell would split an agreed callee: the owner is dropped
            print('%s\t%s\t%s\t%s' % (a, hs, ns, tg))
