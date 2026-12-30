# the lines of new.sh (and old.sh) between the 6b run and the clean-up, on the existing 6b output, in a folder of its own
S=SCRATCH; X=$S/lanes/CB3/nc6/prebt; A=$S/lanes/ahead/6b; K=C_NCURE_6; export L=$X/L KITS=$X/kits
part(){ awk '/^\s*grep -q .*, 0 clashes,/{p=1} /^git checkout -q -- \. ; git clean/{p=0} p' $1; }
reset(){ rm -rf $L $KITS; mkdir -p $L/in/$K $KITS/$K; cp $A/$K.log $L/$K.sd.txt; mkdir $L/st4b_$K; cp $A/out/$K/OUTSIDE_COPIES.txt $A/out/$K/COMDAT_CMP_head_* $L/st4b_$K/; cp $X/OK33.txt $L/in/$K/DIFFCOPY_OK.txt; }
run(){ part $X/$2 > $X/part.sh; K=$K bash -c 'source '$X'/part.sh' > $X/o.txt 2>&1; w=$(grep -q STOP $X/o.txt && echo stop || echo pass); echo "$([ $w = $3 ] && echo ok || echo WRONG) | $1 | $w | $(ls $KITS/$K | tr '\n' ' ')| $(cut -c1-210 $X/o.txt | tr '\n' ' ' | cut -c1-430)"; }
O=$L/in/$K/DIFFCOPY_OK.txt; U=$L/st4b_$K/OUTSIDE_COPIES.txt
reset; run "good: 33 listed, 33 there" new.sh pass
reset; sed -i '9s/VillageMember/VillageMembar/' $O; run "wrong letter in a symbol" new.sh stop
reset; sed -i '9s/, 67 bytes/, 68 bytes/' $O; run "wrong size" new.sh stop
reset; sed -i '9s/: 0x00/: 0x10/' $O; run "wrong row" new.sh stop
reset; sed -i '20d' $O; run "line missing" new.sh stop
reset; sed '5!d;s/: 0x......../: 0x00401067/' $O >> $O.2; cat $O.2 >> $O; rm $O.2; run "line too many" new.sh stop
reset; sed -n 5p $O > $O.2; cat $O.2 >> $O; rm $O.2; run "line twice" new.sh stop
reset; rm $O; run "no list, 33 copies" new.sh stop; run "no list, 33 copies, HEAD's script" old.sh stop
reset; rm $O; sed -i 's/ 33 pre-existing outside/ 0 pre-existing outside/' $L/$K.sd.txt; run "no list, 0 copies" new.sh pass; run "no list, 0 copies, HEAD's script" old.sh pass
reset; : > $O; run "empty list, 33 copies" new.sh stop
reset; sed -i 's/, 0 clashes,/, 1 clashes,/' $L/$K.sd.txt; run "good list, 1 clash" new.sh stop
reset; sed -i "7s/; unreferenced\]/; referenced from data (.rdata)]/" $U; run "a copy referred to" new.sh stop
reset; sed -i '7d' $U; run "a copy gone from the listing, count 33" new.sh stop
reset; f=$(ls $L/st4b_$K/COMDAT_CMP_head_* | sed -n 4p); sed -i 's/^IDENTICAL$/DIFFERENT/' $f; run "copy not as at HEAD" new.sh stop
reset; rm $(ls $L/st4b_$K/COMDAT_CMP_head_* | sed -n 4p); run "comparison with HEAD missing" new.sh stop
reset; rm -r $L/st4b_$K; run "no 6b folder" new.sh stop
rm -rf $L $KITS
