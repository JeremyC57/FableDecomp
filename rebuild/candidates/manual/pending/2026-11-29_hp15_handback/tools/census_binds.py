#!/usr/bin/env python3
"""census_binds.py <paydir> <gdir> <targets> <out.tsv> <addr...>: RHP6-2 compiled old-spelling census. For each census row's land-grade
object (<gdir>/<a>/wd/.../<a>.obj, leaf from <paydir>/<a>/payload.json), every relocation pair (symbol, retail target) of its leaf as
the grader maps it (reloc_identity, as gates_madeup / mkspec do) and every defined symbol of the object; a row BINDS a target when a
pair's target is one of <targets> (comma list of hex addresses). Writes one line per row: address, grade, n_pairs, binds (symbol@target
or -), and whether it defines the old spelling (TU-local stand-in of its own). Lane env, repo root, python3 -I -B. No bytes."""
import sys, os, glob, json, contextlib, io
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import pk_all as K
V, R = K.V, K.R
pay, gd, tg, out = sys.argv[1:5]; addrs = sys.argv[5:]; T = set(tg.split(','))
o = open(out, 'w'); o.write('address\tgrade\tn_pairs\tbinds_target\tleaf\n')
for a in addrs:
    g = glob.glob(f'{gd}/{a}/wd/*/*/{a}/{a}.obj')
    st = next((l.split()[3] for l in open(f'{gd}/done.txt') if l.split() and l.split()[0] == a and len(l.split()) > 3), '?')
    if not g: o.write(f'{a}\t{st}\t-\tNO_OBJ\t-\n'); continue
    e = json.load(open(f'{pay}/{a}/payload.json'))['result']['authored'][0]
    n = int(open(f'{pay}/{a}/oracle.tsv').read().splitlines()[1].split('\t')[2])
    try:
        with contextlib.redirect_stderr(io.StringIO()):
            built, sec, gsym = V.obj_text(g[0], e['leaf'])
            hard, warn, pr = R.check(K.ROOT, V.OBJDUMP, g[0], gsym, a, K.rd(int(a, 16), n), built=built)
        prs = {(s, '%08x' % t) for _, _, s, t in pr}
    except Exception as ex:
        o.write(f'{a}\t{st}\tERR\t{type(ex).__name__}\t-\n'); continue
    b = sorted(f'{s}@{t}' for s, t in prs if t in T)
    o.write(f"{a}\t{st}\t{len(prs)}\t{','.join(b) or '-'}\t{gsym}\n")
