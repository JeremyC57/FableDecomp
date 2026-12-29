#!/bin/bash
# exekit.sh KIT LV : owner, 2026-12-28 ("ensure we are comparing our code to retail, not code we wrote"). The BUILT kit's objects (LV = the gate's working folder lv/<xx>/<xx>/<addr>/<addr>.obj, or a flat folder)
# against Fable.exe: all bytes and every relocation's target (swarm/tool/exe.py). Writes research/rd_KIT/exe.out with the stage sha; store.sh reads it.
S=/tmp/claude-0/s/912842151751/scratchpad; N=${1:?}; V=${2:?}; K=$S/codex_review/kits/$N; F=$S/tmp1/exeflat_$N; rm -rf "${F:?}"; mkdir -p $F $S/research/rd_$N
for a in $(cat $K/rows.txt); do o=$V/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $o ] || o=$V/$a.obj; [ -f $o ] && ln -s $o $F/$a.obj || echo "NO OBJECT $a"; done
sha=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $N | head -1)
{ python3 $S/swarm/tool/exe.py $N $K/stage $F $K/rows.txt $K/SELF_SYMBOLS.tsv $K/TABLE_CHANGES.tsv $(ls $K/SELF_MULTI_OK.tsv 2>/dev/null); r=$?; bash $S/swarm/tool/retail.sh $N $K/stage $F $K/rows.txt $K/SELF_SYMBOLS.tsv $K/TABLE_CHANGES.tsv $(ls $K/SELF_MULTI_OK.tsv 2>/dev/null); r2=$?; [ $r = 0 ] && [ $r2 = 0 ]; echo "rc $? stage $sha"; } > $S/research/rd_$N/exe.out 2>&1
grep -vP '^EQUAL|\tEQUAL\t' $S/research/rd_$N/exe.out | cut -c1-300
