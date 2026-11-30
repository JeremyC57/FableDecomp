#!/usr/bin/env python3
"""refsx507.py <batch> <cen tag> <rows.txt> (NF507): the R506-3 class-scoped census in ref_scan's REFS.tsv form for censusv505, the unit's
rows left out: every old / new spelling of the batch (renames.tsv columns 2-3), status REFS / NONE over the cen507 cache (NOT_COMPILED if
any census row has no cached object). The ref_scan REFS.tsv is kept as REFS_refscan.tsv; the class-scoped one is written in its place
and to batches/<b>/evidence/REFS_classscoped.tsv with the DEF / UND split."""
import os, sys, subprocess, shutil
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); b, tag, lst = sys.argv[1:4]; B = f"{W}/batches/{b}"
rows = set(open(f"{B}/rows.txt").read().split())
ss = sorted({x for l in open(f"{B}/renames.tsv").read().splitlines() if l.strip() for x in l.split("\t")[1:3]})
pat = f"{W}/work/cen_{tag}_x_pat.txt"; open(pat, "w").write("\n".join(ss) + "\n")
subprocess.run(["python3", f"{W}/tools/cen507.py", tag, lst, "--read", pat], capture_output=True, text=True)
hits = [l.split("\t") for l in open(f"{W}/work/cen_{tag}/HITS.tsv").read().splitlines()[1:]]
miss = open(f"{W}/work/cen_{tag}/NOT_COMPILED.txt").read().split()
rs = f"{W}/work/rs_{b}/REFS.tsv"
if os.path.exists(rs) and not os.path.exists(f"{W}/work/rs_{b}/REFS_refscan.tsv"): shutil.copy(rs, f"{W}/work/rs_{b}/REFS_refscan.tsv")
os.makedirs(f"{W}/work/rs_{b}", exist_ok=True)
with open(rs, "w") as o, open(f"{B}/evidence/REFS_classscoped.tsv", "w") as e:
    o.write("symbol\tstatus\taddresses\tlocked_not_compiled\n"); e.write("symbol\tstatus\tDEF_outside\tUND_outside\tunit_hits\tcensus_rows\tnot_compiled\n")
    for s in ss:
        h = [x for x in hits if x[2] == s]; out = sorted({x[0] for x in h if x[0] not in rows})
        st = "NOT_COMPILED" if miss else ("REFS" if out else "NONE")
        o.write(f"{s}\t{st}\t{','.join(out)}\t\n")
        e.write(f"{s}\t{st}\t{','.join(sorted({x[0] for x in h if x[1] == 'DEF' and x[0] not in rows}))}\t{','.join(sorted({x[0] for x in h if x[1] == 'UND' and x[0] not in rows}))}\t"
                f"{','.join(sorted({x[0] + ':' + x[1] for x in h if x[0] in rows}))}\t{len(open(lst).read().split())}\t{len(miss)}\n")
print(open(f"{B}/evidence/REFS_classscoped.tsv").read())
