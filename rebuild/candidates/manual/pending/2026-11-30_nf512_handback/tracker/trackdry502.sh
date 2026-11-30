#!/usr/bin/env bash
# trackdry502.sh <name> <batch...>: per-address tracker dry run on the CURRENT working tree: overlay work/ovl_<name> = each batch's new
# rows (rebuild/src/compiled/<Source>), self_symbols.tsv with each batch's SELF_SYMBOLS applied, reloc_bindings.tsv with each batch's
# TABLE_CHANGES applied (apply_table.py, FABLE_ROOT = the overlay); base run (no overlay) then the overlay run, back to back
# (tracker/run_trk.sh); trkcmp base -> new into tracker/compare/trkcmp_<name>.txt. Launch with nohup.
: ${S:?}; W=$S/w22/agentNF512; R=/home/user/FableDecomp; cd $W; export PYTHONDONTWRITEBYTECODE=1
n=$1; shift; O=$W/work/ovl_$n
python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py $W $O > /dev/null 2>&1
mkdir -p $O/rebuild/oracles; cp $R/rebuild/oracles/self_symbols.tsv $R/rebuild/oracles/reloc_bindings.tsv $O/rebuild/oracles/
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
        if f[0] in ch: f[1] = ch[f[0]][1]; f[2] = ch[f[0]][2]; L[i] = '\t'.join(f); k += 1
    open(tgt, 'w', encoding='utf-8').write('\n'.join(L)); print(B, 'SELF_SYMBOLS applied', k, 'of', len(ch))
PY
  [ -f batches/$b/TABLE_CHANGES.tsv ] && FABLE_ROOT=$O python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py batches/$b/TABLE_CHANGES.tsv
done > work/trackdry_$n.log 2>&1
bash tracker/run_trk.sh ${n}_base
bash tracker/run_trk.sh $n $O
mkdir -p tracker/compare; python3 tracker/trkcmp.py work/trk_${n}_base/rec.json work/trk_$n/rec.json > tracker/compare/trkcmp_$n.txt
echo done > work/trackdry_$n.done
