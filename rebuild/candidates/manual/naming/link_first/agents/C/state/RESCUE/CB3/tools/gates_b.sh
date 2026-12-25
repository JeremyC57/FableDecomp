# gates.sh KIT...: in wt_cb3 (third gate place, only while the build line is idle), one after the other: tree to origin/FullDecomp-C, freshness, README gate commit, pre-check, then full gate; run folder removed after a pass. Output lines -> $L/gates.log
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh; cd $W
for k in "$@"; do while [ -e $(git rev-parse --git-dir)/index.lock ]; do sleep 1; done; git checkout -q -- .; git clean -fdq rebuild tools ghidra_out; git checkout -q --detach origin/FullDecomp-C; H=$(git rev-parse --short=10 HEAD)
  s=$(bash $L/tools/fresh.sh $k); echo "$s" | grep -q STALE && { echo "$k NOT GATED: $s"; continue; }
  o=$(bash $L/tools/ovl.sh $k); echo "$o"; echo "$o" | grep -q OVERLAP_OK || { echo "$k NOT GATED: overlap"; continue; }
  sed -i -E "s/([Gg])ated at (GATEDSHA|[0-9a-f]{10})/\1ated at $H/" $KITS/$k/README.md
  bash $L/tools/pre.sh $L/cb.sh $k | tail -1 | grep -q PRECHECK_PASS || { echo "$k STOP before the slot: $(grep -q PRECHECK_PASS $L/$k.precheck.log && echo "pre-check passed, step 4/4c/4d stopped: $(grep -m2 STOP4 $L/$k.step4.txt | tr "\n" " ")" || tail -1 $L/$k.precheck.log)"; continue; }
  bash $L/tools/pre.sh $L/cb.sh $k full | tail -1 | sed "s/^/$H /"; tail -1 $L/$k.land_check.log | grep -q GATES_PASS && { mkdir -p $L/keep_$k; cp $L/run_$k/OUTSIDE_COPIES.txt $L/keep_$k/ 2>/dev/null; rm -rf $L/run_$k; }; done; echo ALLDONE
