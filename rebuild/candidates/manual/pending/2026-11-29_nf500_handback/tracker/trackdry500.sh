#!/usr/bin/env bash
# trackdry500.sh <batch...>: per-address tracker dry run on the CURRENT working tree (git-free tracker/ns500.py, NS_ROOT = repo, read only).
# 1. baseline: the working tree as it is now -> work/trk_pre/rec.json
# 2. overlay work/ovl_<batches>: each batch's rows/<addr>.cpp at its catalog Source path, self_symbols.tsv with SELF_SYMBOLS.tsv applied,
#    reloc_bindings.tsv with TABLE_CHANGES / HAND_TABLE_CHANGES applied (apply_table.py, FABLE_ROOT = the overlay) -> work/trk_dry/rec.json
# 3. tracker/trkcmp.py pre v dry.  Launch with nohup; check with kill -0.
: ${S:?}; W=$S/w22/agentNF500; R=/home/user/FableDecomp; export PYTHONDONTWRITEBYTECODE=1
tag=$(echo "$@" | tr ' ' '_'); O=$W/work/ovl_$tag
python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/clean.py $W $O >/dev/null 2>&1
mkdir -p $O/rebuild/oracles
cp $R/rebuild/oracles/self_symbols.tsv $R/rebuild/oracles/reloc_bindings.tsv $O/rebuild/oracles/
python3 - "$O" "$@" <<'PY'
import sys, re, os
O, bs = sys.argv[1], sys.argv[2:]; W = os.environ["S"] + "/w22/agentNF500"; R = "/home/user/FableDecomp"
ps = open(f"{R}/rebuild/build_candidates.ps1", encoding="utf-8-sig", errors="replace").read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk)); a = kv.get("Address", "").lower().replace("0x", "")
    if a and kv.get("Source"): ent[a] = kv
tgt = f"{O}/rebuild/oracles/self_symbols.tsv"; L = open(tgt, encoding="utf-8").read().split("\n")
for b in bs:
    B = f"{W}/batches/{b}"
    for a in open(f"{B}/rows.txt").read().split():
        p = f"{O}/rebuild/src/compiled/{ent[a]['Source']}"; os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, "w", encoding="utf-8").write(open(f"{B}/rows/{a}.cpp", encoding="utf-8").read())
    ch = {l.split("\t")[0]: l.split("\t") for l in open(f"{B}/SELF_SYMBOLS.tsv").read().splitlines()[1:] if l.strip()}
    seen = set()
    for i, l in enumerate(L):
        f = l.split("\t")
        if f[0] in ch: f[1], f[2] = ch[f[0]][1], ch[f[0]][2]; L[i] = "\t".join(f); seen.add(f[0])
    for a in set(ch) - seen: L.insert(len(L) - 1 if L[-1] == "" else len(L), f"{a}\t{ch[a][1]}\t{ch[a][2]}\t{ch[a][3]}")
    print(b, "self_symbols applied", len(ch), "new lines", len(set(ch) - seen))
open(tgt, "w", encoding="utf-8").write("\n".join(L))
PY
for b in "$@"; do for f in TABLE_CHANGES HAND_TABLE_CHANGES; do
  [ -f $W/batches/$b/$f.tsv ] && [ $(wc -l < $W/batches/$b/$f.tsv) -gt 1 ] && FABLE_ROOT=$O python3 $R/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/apply_table.py $W/batches/$b/$f.tsv | sed "s/^/$b $f: /"
done; done
bash $W/tracker/run_trk.sh pre $W/tracker/ns500.py
bash $W/tracker/run_trk.sh dry $W/tracker/ns500.py $O
python3 $W/tracker/trkcmp.py $W/work/trk_pre/rec.json $W/work/trk_dry/rec.json > $W/work/trkcmp_$tag.txt
echo done > $W/work/trackdry_$tag.done
