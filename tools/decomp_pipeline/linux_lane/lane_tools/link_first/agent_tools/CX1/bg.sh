#!/bin/bash
# bg.sh KIT... (CX1d): build_only, then gate + post_gate only when LEFT.tsv has no line outside the kit's LEFT_ADD.tsv (ruled lines)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/p9_cx1/env.sh; export FABLE_TOOLS_REPO=$T; cd $S/p9_cx1; export FABLE_PENDING=rebuild/candidates/manual/pending/2026-12-19_cx1
for KIT in "$@"; do KD=kits/$KIT; O=$FABLE_KITS_OUT/$KIT
  bash tools/build_only.sh $KIT | grep -v ALL_DONE
  { [ -f $O/RENAME.tsv ] && grep -q "^build:" $KD/build.log; } || { echo "BUILD_FAILED $KIT"; grep -E "^--headers|fails|refused" $KD/build.log | head -5; continue; }
  extra=$(tail -n +2 $O/LEFT.tsv | cut -f1-2 | grep -vxF -f <(cut -f1-2 $KD/LEFT_ADD.tsv 2>/dev/null; echo NONE) | wc -l)
  [ "$extra" -eq 0 ] || { echo "NOT_GATED $KIT: $extra unruled LEFT lines"; continue; }
  echo "=== gate $KIT $(date +%T)"; nice -n 10 bash $FABLE_GATE_SLOT $P/autoport/gd_gate.sh $KIT 2>&1 | tail -3
  tools/post_gate.sh $KIT $KD | head -3
done; echo ALL_DONE
