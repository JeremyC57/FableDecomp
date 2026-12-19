#!/bin/bash
# gen_map.sh OUT [HOLDOUT_PERCENT]: the whole retail symbol map, re-runnable after each census. Inputs: env.sh (source it first, or
# set the same variables). About 8 minutes cold (exact-bytes pass 5.5 min, features 1.5 min), about 1 minute with the cache warm
# and OUT/bytes_pairs.tsv.gz already present. With HOLDOUT_PERCENT (e.g. 15) the same pipeline runs with that share of the tracker's
# agree_pdb seeds withheld and writes the precision tables (PRECISION / FW_PRECISION / CF_PRECISION / HOLDOUT_TIERS) instead of a map
# to use. Output is PDB-derived: scratch only, never commit. Every output file is split to stay under 400 KB.
set -e
HERE="$(cd "$(dirname "$0")" && pwd)"; OUT="$1"; export HOLDOUT="${2:-0}"; mkdir -p "$OUT" "$CACHE"
P="python3 -I"
[ -f "$OUT/bytes_pairs.tsv.gz" ] || $P "$HERE/match_bytes.py" "$OUT"      # exact masked bytes (tracker-independent; reuse between runs)
[ -f "$OUT/fuzzy_pairs.tsv.gz" ] || $P "$HERE/match_fuzzy.py" "$OUT"      # unique instruction shape
rm -f "$OUT"/cf_pairs_*.tsv.gz "$OUT"/fw_pairs_*.tsv.gz "$OUT"/prop_pairs_*.tsv.gz
$P "$HERE/match_vt.py" "$OUT" | tail -3                                   # retail RTTI + vftable slots in both donors
for round in 1 2 3; do                                                    # fixpoint: each round's confirmed names seed the next
  $P "$HERE/match_prop.py" "$OUT" | tail -1                               # Ego_r anchored reference propagation
  $P "$HERE/match_fw.py" "$OUT" | grep -E "^round 0" || true              # FableWin call-order gap votes
  $P "$HERE/confirm.py" "$OUT" | head -1 | cut -c1-200                    # candidate's own references checked in both donors
done
$P "$HERE/combine.py" "$OUT"                                              # one row per address, tiers, conflicts, coverage tables
