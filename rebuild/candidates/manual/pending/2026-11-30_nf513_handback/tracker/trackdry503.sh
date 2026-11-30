#!/usr/bin/env bash
# trackdry503.sh <name> <batch...>: per-address tracker dry run on the CURRENT working tree, four runs back to back on one tree:
#   A  base  = tracker/ns503.py (the working tree's naming_status.py, git stubbed), no overlay (the working tree tracker now carries the anchor + chain rules)
#   B  new   = ns503.py, overlay work/ovl_<name>: the batches' rows, SELF_SYMBOLS, TABLE_CHANGES (apply_table, FABLE_ROOT = overlay),
#              DATUM_WITNESSES appended to rebuild/oracles/datum_witnesses.tsv
#   Bn = B without the batches' einit_thunks lines (the repo's landed 2 only); Bp = B with the first batch line's hash planted wrong (control)
# trkcmp A->B into tracker/compare/trkcmp_<name>.txt, A->Bn into trkcmp_<name>_noeinit.txt, A->Bp into trkcmp_<name>_plant.txt. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF513; R=/home/user/FableDecomp; cd $W; export PYTHONDONTWRITEBYTECODE=1
n=$1; shift; O=$W/work/ovl_$n; O0=$W/work/ovl_${n}_c0; OC=$W/work/ovl_${n}_c
for x in $O $O0 $OC; do python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py $W $x > /dev/null 2>&1; done
mkdir -p $O/rebuild/oracles; cp $R/rebuild/oracles/self_symbols.tsv $R/rebuild/oracles/reloc_bindings.tsv $R/rebuild/oracles/datum_witnesses.tsv $O/rebuild/oracles/
for b in "$@"; do
  python3 - $W/batches/$b $O <<'PY'
import sys, re, os, shutil
B, O = sys.argv[1:3]; R = "/home/user/FableDecomp"
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower()
    if a and kv.get("Source"): ent[a] = kv
for a in open(f"{B}/rows.txt").read().split():
    d = f"{O}/rebuild/src/compiled/{ent[a]['Source']}"; os.makedirs(os.path.dirname(d), exist_ok=True); shutil.copy(f"{B}/rows/{a}.cpp", d)
ss = f"{B}/SELF_SYMBOLS.tsv"
if os.path.exists(ss):
    ch = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(ss).read().splitlines()[1:] if l.strip()}
    tgt = f"{O}/rebuild/oracles/self_symbols.tsv"; L = open(tgt, encoding='utf-8').read().split('\n'); k = 0
    for i, l in enumerate(L):
        f = l.split('\t')
        if f[0] in ch: f[1] = ch[f[0]][1]; f[2] = ch[f[0]][2]; f[3] = ch[f[0]][3]; L[i] = '\t'.join(f); k += 1
    open(tgt, 'w', encoding='utf-8').write('\n'.join(L)); print(B, 'SELF_SYMBOLS applied', k, 'of', len(ch))
dw = f"{B}/DATUM_WITNESSES.tsv"
if os.path.exists(dw):
    t = open(f"{O}/rebuild/oracles/datum_witnesses.tsv", encoding="utf-8").read()
    if not t.endswith("\n"): t += "\n"
    t += "".join(l + "\n" for l in open(dw).read().splitlines()[1:] if l.strip())
    open(f"{O}/rebuild/oracles/datum_witnesses.tsv", "w", encoding="utf-8").write(t); print(B, "DATUM_WITNESSES appended")
PY
  [ -f batches/$b/TABLE_CHANGES.tsv ] && FABLE_ROOT=$O python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py batches/$b/TABLE_CHANGES.tsv
done > work/trackdry_$n.log 2>&1
# (2026-11-29 coordinator note: the anchor + chain rules and a 2-line einit_thunks.tsv are landed in the working tree's tracker)
cp $R/rebuild/oracles/einit_thunks.tsv $O/rebuild/oracles/einit_thunks.tsv
cp -r $O $O0; cp -r $O $OC
python3 - $O/rebuild/oracles/einit_thunks.tsv $OC/rebuild/oracles/einit_thunks.tsv $(for b in "$@"; do echo batches/$b/EINIT_THUNKS.tsv; done) <<'PY' >> work/trackdry_$n.log 2>&1
import sys, os
out, plant, adds = sys.argv[1], sys.argv[2], sys.argv[3:]
L = open(out).read().splitlines(); hdr, rows = L[0], {l.split("\t")[0]: l for l in L[1:] if l.strip()}
new = []
for p in adds:
    for l in open(p).read().splitlines()[1:]:
        if l.strip(): rows[l.split("\t")[0]] = l; new.append(l.split("\t")[0])
open(out, "w").write(hdr + "\n" + "".join(v + "\n" for v in rows.values()))
f = rows[new[0]].split("\t"); f[2] = "0" * 40; rows[new[0]] = "\t".join(f)   # planted control: the first batch line's hash wrong
open(plant, "w").write(hdr + "\n" + "".join(v + "\n" for v in rows.values())); print("einit_thunks lines", len(rows), "batch lines", len(new), "planted", new[0])
PY
bash tracker/run_trk.sh ${n}_A "" tracker/ns503.py
bash tracker/run_trk.sh ${n}_B $O tracker/ns503.py
bash tracker/run_trk.sh ${n}_Bn $O0 tracker/ns503.py
bash tracker/run_trk.sh ${n}_Bp $OC tracker/ns503.py
mkdir -p tracker/compare
python3 tracker/trkcmp.py work/trk_${n}_A/rec.json work/trk_${n}_B/rec.json > tracker/compare/trkcmp_$n.txt
python3 tracker/trkcmp.py work/trk_${n}_A/rec.json work/trk_${n}_Bn/rec.json > tracker/compare/trkcmp_${n}_noeinit.txt
python3 tracker/trkcmp.py work/trk_${n}_A/rec.json work/trk_${n}_Bp/rec.json > tracker/compare/trkcmp_${n}_plant.txt
echo done > work/trackdry_$n.done
