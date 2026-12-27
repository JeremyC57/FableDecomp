#!/bin/bash
# b3.sh KIT: as b1.sh for a kit with new headers and/or flags (local header and flag commits, dropped after the build); ends B1END
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $W; K=${1:?}
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; unset BASE DROP
rm -f $L/ac_$K.log $L/$K.precheck.log $L/pm/chain_$K.out
if [ -s $L/k/$K/newhdr.txt ]; then set -- $(cat $L/k/$K/newhdr.txt); R=$1; shift; o=$(HROOT=$R bash $L/t/hdrcommit.sh $K $(for h in "$@"; do echo rebuild/include/$h; done) 2>&1 | tail -1); echo "$o"; eval "$o"; export BASE DROP; fi
if grep -q "=flags" $L/k/$K.spec.tsv; then r=$(HC=${BASE:-} bash $L/t/flagcommit.sh $K); echo "$r" | tail -2; eval $(echo "$r" | tail -1); export BASE DROP; fi
m=; [ -s $L/k/$K/model.tsv ] && m="--model $L/k/$K/model.tsv"
bash $L/t/build_check.sh $K --headers $m > $L/bc_$K.log 2>&1; git log origin/FullDecomp-C..HEAD --oneline | cat
bash $L/t/chain.sh $K > $L/pm/chain_$K.out 2>&1; echo B1END >> $L/pm/chain_$K.out
