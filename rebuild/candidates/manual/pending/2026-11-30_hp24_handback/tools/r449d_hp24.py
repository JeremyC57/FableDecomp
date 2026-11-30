#!/usr/bin/env python3
"""r449d_hp24.py <old_inc> <new_inc> <out.tsv> <word>...: HP24. For every landed row whose source text names one of the words: the grader's
own shared_header_redefinitions warning set for the HEAD text against <old_inc> and against <new_inc>. One line per row (address, flagged
old, flagged new, changed), plus counts on stdout. Static, text only. Repo root, python3 -I -B."""
import sys, re
from pathlib import Path
sys.path.insert(0, 'tools/decomp_pipeline'); argv = sys.argv[1:]; sys.argv = ['x']
import verify_and_land as V
import naming_status as ns
old, new, out = Path(argv[0]), Path(argv[1]), argv[2]; words = argv[3:]; ent = ns.landed_rows()
o = open(out, 'w'); o.write('address\told_warnings\tnew_warnings\tchanged\n'); n = fo = fn = ch = 0
for a in sorted(ent):
    try: src = open('rebuild/src/compiled/' + ent[a]['Source'], encoding='utf-8', errors='replace').read()
    except Exception: continue
    if not any(re.search(r'\b' + w + r'\b', src) for w in words): continue
    wo = sorted(f'{sn} ({rel})' for sn, rel in V.shared_header_redefinitions(src, [old]))
    wn = sorted(f'{sn} ({rel})' for sn, rel in V.shared_header_redefinitions(src, [new]))
    n += 1; fo += bool(wo); fn += bool(wn); ch += wo != wn
    o.write(f"{a}\t{'; '.join(wo) or '-'}\t{'; '.join(wn) or '-'}\t{'CHANGED' if wo != wn else '-'}\n")
print(f'namers {n} flagged_old {fo} flagged_new {fn} changed {ch}')
