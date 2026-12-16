#!/bin/bash
# text-only replay of include_gate.py over every plan3 kit with a delete / replace: landed kits at their landing commit's first parent,
# with the kit's files taken from the landing commit (the gate's post-loop tree); pending kits at the tip with their stage copies.
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; WT=$S/wt_tools2; O=$S/tools2/replay
cd $WT
while read k d c; do
  [ -s $O/$k.log ] && continue
  if [ "$c" = PENDING ]; then git checkout -q -f --detach origin/FullDecomp; python3 $S/tools2/include_gate.py --root . $S/tools2/kits/$k > $O/$k.log 2>&1; echo "rc=$?" >> $O/$k.log
  else
    git checkout -q -f --detach $c^ || { echo "checkout fail" > $O/$k.log; continue; }
    awk -F'\t' 'NR>1 && $5!="delete"{print $1}' $S/tools2/kits/$k/FILES.tsv > $O/.add
    awk -F'\t' 'NR>1 && $5=="delete"{print $1}' $S/tools2/kits/$k/FILES.tsv > $O/.del
    [ -s $O/.add ] && git checkout $c -- $(cat $O/.add) 2>>$O/$k.err
    [ -s $O/.del ] && rm -f $(cat $O/.del)
    python3 $S/tools2/include_gate.py --root . $S/tools2/kits/$k > $O/$k.log 2>&1; echo "rc=$?" >> $O/$k.log
    git reset -q --hard; git clean -fdq rebuild/src rebuild/tests
  fi
  echo "$k $(tail -1 $O/$k.log) $(grep -c NOT_CARRIED $O/$k.log)"
done < $S/tools2/kits.txt
git checkout -q -f --detach origin/FullDecomp
