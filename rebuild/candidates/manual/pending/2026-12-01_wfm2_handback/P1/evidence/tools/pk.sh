#!/usr/bin/env bash
# pk.sh <addr>... : pk_all on the strict object -> work/pay/<addr>/pk.tsv
export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
P=$S/w22/wfm2/P1; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp
declare -A LEN=([00700ae0]=1322 [0076cce0]=754 [00881c90]=874 [0096a3c0]=872 [0097a1b0]=1143 [0098e7d0]=840 [009f3da0]=582 [00a1b5a0]=1136 [00a4cec0]=1128 [00a4d330]=1083)
for a in "$@"; do
  D=$P/work/pay/$a; obj=$D/wd_st/${a:0:2}/${a:2:2}/$a/$a.obj
  leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $P/rows/$a.cpp)
  X=""; [ -f $D/addrs.tsv ] && X="--addrs=$D/addrs.tsv"
  python3 -I -B tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py $obj $a "--leaf=$leaf" --row-length=${LEN[$a]} --tsv $X > $D/pk.tsv 2> $D/pk.err
  echo "== $a $(grep -c . $D/pk.tsv) lines; $(grep '^# leaf' $D/pk.tsv | cut -c1-160)"
  grep -v '^#' $D/pk.tsv | cut -f1 | sort | uniq -c | tr '\n' ' '; echo
done
