#!/bin/bash
# rejoin.sh NAMES.tsv TAG : re-run the AUTO1 joins on a new tracker (after a census FINAL_OK): open set, binder index at wt_gen4 (no
# back-fill needed on a full cache), shape / both-PDB classes, tiers, ASSIGN; writes work/open_TAG.tsv, ASSIGN_TAG.tsv, and the counts.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; cd $S/auto1; N=$1; T=$2
python3 tools/openset.py $N work/open_$T.tsv > work/open_$T.counts
python3 tools/idx3.py $S/wt_gen4 work/idx_$T.pkl && python3 tools/idxmerge.py work/idx_$T.pkl work/idx70b.pkl work/idx_${T}b.pkl
cp work/open39.tsv work/open39.keep.tsv 2>/dev/null; cp work/idx70b.pkl work/idx70b.keep.pkl
cp work/open_$T.tsv work/open39.tsv; cp work/idx_${T}b.pkl work/idx70b.pkl
python3 tools/ushape.py work/open39.tsv work/idx70b.pkl work/ushape.tsv > /dev/null && python3 tools/icf.py work/ushape.tsv work/icf.tsv > /dev/null
[ "$T" = r40 ] && { cp work/landed_after_r39.txt work/landed_after_r39.keep; : > work/landed_after_r39.txt; }   # nothing landed after r40 (queue paused)
python3 tools/tier.py work/pid3c.jsonl work/pid3_tier.tsv && python3 tools/assign.py > work/assign_$T.counts && cp ASSIGN.tsv ASSIGN_$T.tsv
echo REJOIN_DONE $T
