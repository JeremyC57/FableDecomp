#!/bin/bash
# run_all.sh: inputs -> hdr/, ready/, the order and its proof. Can be run again at any time; about one minute; no compiles. Paths of the inputs: top of conf.py.
cd "$(dirname "$(readlink -f "$0")")" || exit 1
[ -e run.lock ] && kill -0 "$(cat run.lock)" 2>/dev/null && { echo "already running"; exit 1; }
echo $$ > run.lock; trap 'rm -f run.lock' EXIT
export PYTHONHASHSEED=0          # same inputs, same order
set -o pipefail; mkdir -p log
for s in nhdr merge_hdr apply plan2 split; do
  nice -n 10 python3 $s.py > log/$s.txt 2>&1 || { echo "FAILED in $s.py:"; tail -15 log/$s.txt; exit 1; }
done
nice -n 10 python3 prove2.py > PROOF.txt 2>&1; P=$?
{ echo "== $(date -u '+%F %T') UTC"; grep -h "unreadable line" log/*.txt | sort -u
  echo "-- headers"; grep -v "^  " log/nhdr.txt; grep "by hand" log/nhdr.txt | cut -c1-160; tail -1 log/merge_hdr.txt; grep -c "" HDR_CONFLICTS.tsv | sed 's/$/ lines in HDR_CONFLICTS.tsv (with head)/'; grep -v "only a hint" HDR_CONFLICTS.tsv | tail -n +2 | cut -f1-3 | cut -c1-200
  echo "-- texts"; tail -1 log/apply.txt; awk -F'\t' '$11=="conflict"{print "  conflict: "$1}' APPLY.tsv
  echo "-- order"; grep "^lane\|^[0-9]* kits\|^largest" log/plan2.txt; tail -1 log/split.txt
  awk -F'\t' '$1=="W"{split($4,q,":");n[q[1]]++}$1!="W"&&NR>1{m++}END{for(k in n)print "  LATER W, "substr(k,1,60)": "n[k];print "  LATER N: "m}' LATER.tsv | sort | awk 'length<200' | head -14
  echo "-- proof"; grep "FAIL\|^WAITS" PROOF.txt; tail -1 PROOF.txt; } | tee SUMMARY.txt
exit $P
