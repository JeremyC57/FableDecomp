#!/usr/bin/env python3
"""comdat_vs_includer.py <out.tsv>: for each HP1-ported object (work/g/new, work/g/unitnew), every pick-any code COMDAT it defines that the
HEAD object (work/g/head0) does not define as pick-any, compared with the same-named COMDAT in the Codex row objects (work/g/codex,
work/g/unitnew/008d5aa0): EQ (masked bytes and relocation symbol list equal) / NEQ / ABSENT. No bytes are written. Repo root, -I -B."""
import sys, os, glob, collections
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF513'
sys.path.insert(0, W + '/tools'); import pk_all as K
V = K.V
def funcs(p):
    syms, secs, raw, relocs = K.coff(p); fns = K.functions(syms, secs); out = {}
    for f, (sc, a0, a1, cls) in fns.items():
        kind = K.kind_of(secs, sc, 2)
        rl = [(o - a0, n) for o, n, _ in relocs(sc) if a0 <= o < a1]
        out[f] = (kind, V.mask(raw(sc)[a0:a1], [o for o, _ in rl]), tuple(n for _, n in rl))
    return out
inc = {}
for p in glob.glob(W + '/work/g/codex/*/wd/*/*/*/*.obj') + glob.glob(W + '/work/g/unitnew/008d5aa0/wd/*/*/*/*.obj'):
    a = os.path.basename(p)[:8]
    if len(os.path.basename(p)) == 12: inc[a] = funcs(p)
rows = ['ported\tsymbol\tverdict\tincluders_eq\tincluders_neq']
cnt = collections.Counter()
for kind in ('new', 'unitnew'):
    for p in sorted(glob.glob(f'{W}/work/g/{kind}/[0-9a-f]*/wd/*/*/*/*.obj')):
        if len(p.split('/work/g/')[1].split('/')[1]) != 8: continue
        a = os.path.basename(p)[:8]
        if len(os.path.basename(p)) != 12 or a == '008d5aa0': continue
        hp = glob.glob(f'{W}/work/g/head0/{a}/wd/*/*/{a}/{a}.obj')
        h = funcs(hp[0]) if hp else {}
        n = funcs(p)
        for s, (k, b, r) in sorted(n.items()):
            if k != 'pickany' or (s in h and h[s][0] == 'pickany') or '?A0x' in s: continue
            eq = [c for c, f in inc.items() if s in f and f[s][1] == b and f[s][2] == r]
            ne = [c for c, f in inc.items() if s in f and not (f[s][1] == b and f[s][2] == r)]
            v = 'EQ' if eq and not ne else ('NEQ' if ne and not eq else ('MIXED' if eq else 'ABSENT'))
            cnt[v] += 1; rows.append(f'{a}\t{s}\t{v}\t{",".join(sorted(eq)) or "-"}\t{",".join(sorted(ne)) or "-"}')
open(sys.argv[1], 'w').write('\n'.join(rows) + '\n'); print(dict(cnt))
