#!/bin/bash
# exekit.sh KIT LV : owner, 2026-12-28 ("ensure we are comparing our code to retail, not code we wrote"). The BUILT kit's objects (LV = the gate's working folder lv/<xx>/<xx>/<addr>/<addr>.obj, or a flat folder)
# against Fable.exe: all bytes and every relocation's target (swarm/tool/exe.py). Writes research/rd_KIT/exe.out with the stage sha; store.sh reads it.
S=/tmp/claude-0/s/912842151751/scratchpad; N=${1:?}; V=${2:?}; K=$S/codex_review/kits/$N; F=$S/tmp1/exeflat_$N; [ "$(realpath -m $V)" != "$(realpath -m $F)" ] || { echo "exekit: LV must not be exeflat_$N"; exit 2; }; rm -rf "${F:?}"; mkdir -p $F $S/research/rd_$N
# main, 2026-12-29 (C_NR3P3_2): rows whose own text the kit leaves as it is are not in the stage (thin rows with a changed parent); their text comes from HEAD, laid under the stage
X=$S/tmp1/exetext_$N; rm -rf "${X:?}"; mkdir -p $X; cp -r $K/stage/. $X/; for a in $(cat $K/rows.txt); do [ -n "$(ls $X/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp 2>/dev/null)" ] || { f=$(git -C $S/wt_coord ls-files "rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp"); [ -n "$f" ] || { echo "NO TEXT $a"; continue; }; mkdir -p $X/${f%/*}; git -C $S/wt_coord show HEAD:$f > $X/$f; }; done
for a in $(cat $K/rows.txt); do o=$V/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $o ] || o=$V/$a.obj; [ -f $o ] && ln -s $o $F/$a.obj || echo "NO OBJECT $a"; done
sha=$(KITS=$S/codex_review/kits bash $S/lanes/CB1/t/stagesha.sh $N | head -1)
# SELF_ADD.tsv (main, 2026-12-30, C_WCURE_13): unwind rows without a line in self_symbols.tsv, "address parent-name RELOCATION_MATCH Unwind@address"; only the mark, bytes and targets decide
if [ -f $K/SELF_ADD.tsv ] && grep -vqP '^([0-9a-f]{8})\t[^\t]+\tRELOCATION_MATCH\tUnwind@\1$' $K/SELF_ADD.tsv; then echo "exekit: SELF_ADD.tsv holds a line that is no unwind mark"; exit 2; fi
# names_here.tsv (main only): symbol<TAB>address of a datum in an unnamed namespace, whose ?A0x hash depends on the folder
{ [ -f $S/research/rd_$N/names_here.tsv ] && sed "s/^/NAMES_HERE /" $S/research/rd_$N/names_here.tsv; python3 $S/swarm/tool/exe.py $N $X $F $K/rows.txt $K/SELF_SYMBOLS.tsv $K/TABLE_CHANGES.tsv $(ls $K/SELF_MULTI_OK.tsv $K/SELF_ADD.tsv $S/research/rd_$N/names_here.tsv 2>/dev/null); r=$?; bash $S/swarm/tool/retail.sh $N $X $F $K/rows.txt $K/SELF_SYMBOLS.tsv $K/TABLE_CHANGES.tsv $(ls $K/SELF_MULTI_OK.tsv $K/SELF_ADD.tsv $S/research/rd_$N/names_here.tsv 2>/dev/null); r2=$?; [ $r = 0 ] && [ $r2 = 0 ]; echo "rc $? stage $sha"; } > $S/research/rd_$N/exe.out 2>&1
grep -vP '^EQUAL|\tEQUAL\t' $S/research/rd_$N/exe.out | cut -c1-300
tail -1 $S/research/rd_$N/exe.out | grep -q "^rc 0 stage "   # exit code = result (main, 30 Dec: it was that of the grep above)
