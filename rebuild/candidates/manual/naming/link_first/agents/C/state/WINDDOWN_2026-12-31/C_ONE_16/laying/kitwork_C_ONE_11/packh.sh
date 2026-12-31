#!/bin/bash
# packh.sh KIT TREE: t/packb.sh for a kit with a new header and thin-row flags: the steps of pm/b3.sh (hdrcommit.sh, flagcommit.sh: local objects, never pushed) and addhdr.py put in, all else unchanged. Only the packing of a new kit folder (main, 30 Dec): the builder with the drafts of k/KIT, finish, the kit's own hand-made tables, LEFT check, README, stage sha. It is build_check.sh of the kit without
# allchecks.sh (kit_tests, s56, step 6): those checks run on the objects of gateb.sh's run. Uses kitwork/KIT/taken_ok.sh when it is there, else t/taken.py. Ends PACKB KIT sha | PACKB KIT FAILED, then PACKEND.
S=/tmp/claude-0/s/912842151751/scratchpad; source $S/lanes/CB1.env >/dev/null 2>&1; K=${1:?}; T=${2:?}; P=$S/swarm/kitwork/$K; export GIT_OPTIONAL_LOCKS=0
stop() { echo "PACKB $K FAILED: $1"; [ -d "$T" ] && (cd $T; git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out); echo "PACKEND $(date +%T)"; exit 1; }
[ -s $L/k/$K/HAND.tsv ] && [ -s $L/k/$K.patch ] && [ -s $L/k/$K.spec.tsv ] || stop "k/$K is not laid out (lanekit.sh)"
exec 8>$L/pm/b3_$(basename $T).lock; flock 8; cd $T || stop "no tree"; [ -z "$(git status --porcelain | grep -v '^??')" ] || stop "$T is not clean"
export W=$T TREE=$T FABLE_ROOT=$T FABLE_REPO=$T PYTHONPATH=$L/t; c() { git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; }
c; git checkout -q --detach ${HD:-origin/FullDecomp-C}; HB=$(git rev-parse HEAD); echo "packb $K base ${HB:0:10} $(date +%T)"; echo $HB > $P/base.txt; rm -f $L/mk_$K.log
for x in HOME_CHANGE LEAFEQ_SITE; do rm -f $L/k/$K/$x.tsv; [ -f $L/k/$K/kitfiles/$x.tsv ] && cp $L/k/$K/kitfiles/$x.tsv $L/k/$K/; done
bash $L/t/testsfirst.sh $K || stop testsfirst; python3 $L/t/censuspre.py $K || stop censuspre
if [ -s $P/taken_ok.sh ]; then bash $P/taken_ok.sh $K || stop taken; else python3 $L/t/taken.py $K || stop taken; fi
python3 $L/t/censusfull.py $L/pm/census_missing.txt || stop "census not complete"
unset BASE DROP
if [ -s $L/k/$K/newhdr.txt ]; then set -- $(cat $L/k/$K/newhdr.txt); R=$1; shift; o=$(BT=$(basename $T) HROOT=$R bash $L/t/hdrcommit.sh $K $(for h in "$@"; do echo rebuild/include/$h; done) 2>&1 | tail -1); [[ $o == BASE=* ]] || stop "hdrcommit: $o"; echo "$o"; eval "$o"; fi
if grep -q "=flags" $L/k/$K.spec.tsv; then o=$(set -o pipefail; BT=$(basename $T) HC=${BASE:-} bash $L/t/flagcommit.sh $K | tail -1) && [[ $o == BASE=* ]] || stop "flagcommit: $o"; echo "$o"; eval "$o"; fi
[ -z "$BASE" ] || git checkout -q --detach $BASE; m=; [ -s $L/k/$K/model.tsv ] && m="--model $L/k/$K/model.tsv"; [ -s $L/k/$K/harm/DIFFCOPY_REF.tsv ] && m="$m --harmless $L/k/$K/harm"
c; BT=$(basename $T) bash $L/t/mk2w.sh $K --headers $m > $L/mk_$K.log 2>&1; tail -4 $L/mk_$K.log | cut -c1-300; grep -q "^build exit 0" $L/mk_$K.log || stop "the builder (mk_$K.log)"
c; [ -z "$DROP" ] || git checkout -q --detach $DROP; N=$K; [ -f $L/k/$K/post_build.sh ] && . $L/k/$K/post_build.sh; python3 $L/t/finish.py $K 2>&1 | tail -2 | cut -c1-200; [ -f $L/k/$K/after_finish.sh ] && . $L/k/$K/after_finish.sh
[ -s $L/k/$K/newhdr.txt ] && python3 $L/t/addhdr.py $K $(cat $L/k/$K/newhdr.txt)
[ -d $L/k/$K/kitfiles ] && cp $L/k/$K/kitfiles/* $KITS/$K/
[ -s $KITS/$K/LEFT.tsv ] && { bash $L/t/leftck.sh $K || stop "the packer left rows or lines out (LEFT.tsv)"; }
python3 $L/t/selfmulti.py $K; cp $L/k/$K.README.md $KITS/$K/README.md; c
echo "PACKB $K $(bash $L/t/stagesha.sh $K | tail -1)"; echo "PACKEND $(date +%T)"
