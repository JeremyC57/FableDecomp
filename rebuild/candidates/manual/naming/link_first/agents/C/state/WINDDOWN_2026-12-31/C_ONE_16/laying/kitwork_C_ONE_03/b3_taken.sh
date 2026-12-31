#!/bin/bash
# b3.sh KIT: as b1.sh for a kit with new headers and/or flags (local header and flag commits, dropped after the build); ends B1END
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $W; K=${1:?}
exec 9>$L/pm/b3${BT:+_$BT}.lock; flock -n 9 || { echo "a build of mine is still running in W"; exit 1; }; rm -f $L/bc_$K.log $L/mk_$K.log
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach ${BASEREF:-origin/FullDecomp-C}; unset BASE DROP
rm -f $L/ac_$K.log $L/$K.precheck.log $L/pm/chain_$K.out
if [ -s $L/k/$K/newhdr.txt ]; then set -- $(cat $L/k/$K/newhdr.txt); R=$1; shift; o=$(HROOT=$R bash $L/t/hdrcommit.sh $K $(for h in "$@"; do echo rebuild/include/$h; done) 2>&1 | tail -1); echo "$o"; eval "$o"; export BASE DROP; fi
if grep -q "=flags" $L/k/$K.spec.tsv; then r=$(HC=${BASE:-} bash $L/t/flagcommit.sh $K); echo "$r" | tail -2; eval $(echo "$r" | tail -1); export BASE DROP; fi
m=; [ -s $L/k/$K/model.tsv ] && m="--model $L/k/$K/model.tsv"
[ -s $L/k/$K/harm/DIFFCOPY_REF.tsv ] && m="$m --harmless $L/k/$K/harm"
[ $K = C_ONE_03 ] || exit 1; bash /tmp/claude-0/s/912842151751/scratchpad/swarm/kitwork/C_ONE_03/build_check_taken.sh $K --headers $m > $L/bc_$K.log 2>&1; git log ${BASEREF:-origin/FullDecomp-C}..HEAD --oneline | cat
grep -q "BUILD_FAILED" $L/bc_$K.log && { echo "BUILD_FAILED: no chain" > $L/pm/chain_$K.out; echo B1END >> $L/pm/chain_$K.out; exit 1; }
bash $L/t/chain.sh $K > $L/pm/chain_$K.out 2>&1; echo B1END >> $L/pm/chain_$K.out
