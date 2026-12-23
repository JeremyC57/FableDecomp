#!/bin/bash
# chk6.sh KIT: the hand-over checks that the pre-check leaves out, on the kit's own rows: HEAD and new object of every row (kit tables applied), then
# strongdef_check, vtgate2, leafeq (gate step 7d), pk_all (NEQ / reached no-home copies gained). The worktree is reset at the end.
K=$1; D=$KITS/$K; O=$L/chk/$K; cd $W; LT=tools/decomp_pipeline/linux_lane/lane_tools; CO=$LT/coordinator; KT=$CO/kit; NH=rebuild/oracles/nohome_copies.tsv
[ -z "$(git status --porcelain -- rebuild/src rebuild/include rebuild/oracles)" ] || { echo "tree not clean"; exit 1; }
rm -rf $O; mkdir -p $O/own_head; cc1() { f=$(cd rebuild/src/compiled; ls */*/*_$1.cpp); mkdir -p $(dirname $2); timeout 200 python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$f $2 $(python3 $L/flags.py $1) > ${2%.obj}.log 2>&1 || echo "COMPILE FAILS $1 $2"; }; export -f cc1; export LT O KT NH D
xargs -P 2 -I{} nice -n 8 bash -c 'cc1 {} $O/own_head/{}.obj' < $D/rows.txt
cp rebuild/oracles/reloc_bindings.tsv $O/bind_head.tsv; cp rebuild/oracles/self_symbols.tsv $O/self_head.tsv
cp -r $D/stage/rebuild/. rebuild/; python3 $KT/catalog_edits.py $D
python3 - $D <<'P'
import sys,os
d=sys.argv[1]; p='rebuild/oracles/self_symbols.tsv'; new={l.split('\t')[0]:l for l in open(d+'/SELF_SYMBOLS.tsv').read().splitlines() if l.strip()}
L=open(p,errors='replace').read().rstrip('\n').split('\n'); have={l.split('\t')[0] for l in L}; open(p,'w').write('\n'.join([new.get(l.split('\t')[0],l) for l in L]+[l for a,l in new.items() if a not in have])+'\n')
P
python3 $LT/naming_batch/apply_table.py $D/TABLE_CHANGES.tsv | tail -1
[ -s $D/NOHOME_BOOK.tsv ] && tail -n +2 $D/NOHOME_BOOK.tsv | awk -F'\t' '{print}' >> $NH
xargs -P 2 -I{} nice -n 8 bash -c 'a={}; cc1 $a $O/lv/${a:0:2}/${a:2:2}/$a/$a.obj' < $D/rows.txt
echo "== strongdef"; python3 $KT/strongdef_check.py $D $O $(cat $D/rows.txt) > $D/logs/strongdef.log 2>&1; tail -15 $D/logs/strongdef.log | cut -c1-300
export VTG_HEAD_BINDINGS=$O/bind_head.tsv; echo "== orphans"; cp $D/rows.txt $O/rows.txt; ORPHAN_JOBS=2 nice -n 8 python3 $KT/orphan_check.py $D $O $O/self_head.tsv $O/bind_head.tsv $(cat $D/rows.txt) > $O/ORPHAN.txt 2>&1; echo "rc $?"; tail -2 $O/ORPHAN.txt | cut -c1-300; grep -P '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $O/ORPHANS.tsv | head -30 | cut -c1-220
echo "== vtgate2"; for a in $(cat $D/rows.txt); do n=$O/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ "$(llvm-objdump -t $n | grep -cF '??_7')" -gt 0 ] || continue
 v=$(python3 -B $CO/vtgate2.py $n 2>&1); h=$(python3 -B $CO/vtgate2.py $O/own_head/$a.obj 2>&1); [ "$(tail -1 <<<"$v")" = "GATE2 OK" ] || printf '%s\n' "$v" > $D/logs/vt_$a.expected; echo "$a new $(tail -1 <<<"$v") HEAD $(tail -1 <<<"$h")"; grep -E "BAD|LONGER|not found" <<<"$v" | grep -v ^GATE2 | cut -c1-200; done
echo "== leafeq"; { cat $O/bind_head.tsv; tail -n +2 rebuild/oracles/reloc_bindings.tsv; } > $O/bind.tsv
for a in $(tail -n +2 $D/LEAFEQ.tsv | cut -f1 | sort -u); do n=$O/lv/${a:0:2}/${a:2:2}/$a/$a.obj; hl=$(awk -F'\t' -v a=$a '$1""==a""{print $2;exit}' $D/LEAFEQ.tsv); nl=$(awk -F'\t' -v a=$a '$1""==a""{print $3;exit}' $D/LEAFEQ.tsv)
 awk -F'\t' -v a=$a 'BEGIN{print "old\tnew"} $1""==a"" && NF>4{print $4"\t"$5 (NF>5 && $6!="" ? "\t"$6 : "")}' $D/LEAFEQ.tsv > $O/map; { cat $O/map; printf '%s\t%s\n' "$hl" "$nl"; } > $O/lkey; python3 $KT/lmap.py $O/own_head/$a.obj $n $O/lkey >> $O/map
 DA=; [ -f $D/DATA_ADDEND.tsv ] && DA="--data-addend $D/DATA_ADDEND.tsv $O/bind.tsv"; s=$(cd rebuild/src/compiled; ls */*/*_$a.cpp); git show HEAD:rebuild/src/compiled/$s > $O/src
 EH=$(python3 $KT/funclet_row.py $a $O/src rebuild/src/compiled/$s $D $O/self_head.tsv "$hl" 2>&1) || { echo "$a $EH"; continue; }; Q="--retail-addr $a $DA"; if [ -n "$EH" ]; then grep -q -- --data-addend $KT/leafeq_eh.py && Q="$EH $DA" || Q="$EH"; fi
 python3 $KT/leafeq.py $Q $O/own_head/$a.obj $n "$hl" "$nl" $O/map > $O/leq_$a.txt 2>&1; echo "$a $(grep -c '^LEAFEQ_DATA' $O/leq_$a.txt) addend(s) $(tail -1 $O/leq_$a.txt | cut -c1-150)"; done > $O/leafeq.txt; grep -v "LEAFEQ PASS" $O/leafeq.txt; echo "$(grep -c 'LEAFEQ PASS' $O/leafeq.txt) pass"
echo "== copies gained"; for a in $(cat $D/rows.txt); do nl=$(awk -F'\t' -v a=$a '$1""==a""{print $2;exit}' $D/OWNERS.tsv); hl=$(awk -F'\t' -v a=$a '$1""==a""{print $2;exit}' $D/LEAFEQ.tsv); [ -n "$hl" ] || hl=$nl
 for k in "$O/lv/${a:0:2}/${a:2:2}/$a/$a.obj|$nl|n" "$O/own_head/$a.obj|$hl|h"; do IFS='|' read o l t <<<"$k"; python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$l" --tsv --nohome=$NH --reach-vtables 2>/dev/null | grep -P '^(NEQ|NEQ_AMBIG|NOADDR|NOHOME[A-Z_]*)\t' | grep -v "__ehhandler\|\\\$L[0-9]" | awk -F'\t' '{print $1"\t"$5"\t"$9"\t"$10"\t"$11}' | sort -u > $O/$t; done
 grep -m1 "^# leaf" <(python3 -I -B $LT/pk_all/pk_all.py $O/lv/${a:0:2}/${a:2:2}/$a/$a.obj $a "--leaf=$nl" --tsv 2>/dev/null) | grep -q "source_a=yes" || echo "$a LEAF LINE?"; comm -23 $O/n $O/h | sed "s/^/$a /"; done
KEEPTOOLS=1 $L/unnew.sh $KEEP/GEN_OPEN_1/edits.patch $KEEP/GEN_SDK_3/edits.patch; git status --porcelain | head -3; echo CHK6_END
