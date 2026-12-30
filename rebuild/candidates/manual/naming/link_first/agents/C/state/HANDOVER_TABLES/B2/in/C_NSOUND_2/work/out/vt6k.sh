# vt6.sh KIT LANE: gate step 6 (vtgate2.py, vtbetter.py) on the lane's objects before a build: every row that writes a class table now or at HEAD. Ends with VT6 KIT PASS or STOP
S=SCRATCH; L=SCRATCH/lanes/CD2; source $L/ht.sh >/dev/null; S=SCRATCH; L=SCRATCH/lanes/CD2; W=SCRATCH/lanes/CD2/n2/vw; export S L W FABLE_EXE; K=$1; A=$L/$2; X=$A/out/vt6; rm -rf $X; mkdir -p $X; cd $L/tree
C=tools/decomp_pipeline/linux_lane/lane_tools/coordinator; export VTG_HEAD_BINDINGS=$PWD/rebuild/oracles/reloc_bindings.tsv; awk -F'\t' '{print $1"\t"$2"\tRELOCATION_MATCH\t"$2}' $A/names.tsv > $X/self.tsv; n=0; b=0
printf 'address\thead_table\temitter\temitter_table\n' > $X/gone.tsv; [ -s $L/in/$K/VT_GONE.tsv ] && cp $L/in/$K/VT_GONE.tsv $X/gone.tsv
for r in $(cat $A/rows.txt); do VTG_EXTRA= python3 $C/vtgate2.py $A/obj/h/$r.obj > $X/h_$r.txt 2>&1; VTG_EXTRA=$X/self.tsv python3 $C/vtgate2.py $A/obj/n/$r.obj > $X/vt_$r.txt 2>&1; done
for r in $(cat $A/rows.txt); do grep -q '??_7' $X/h_$r.txt $X/vt_$r.txt || continue; n=$((n+1)); [ "$(tail -1 $X/vt_$r.txt)" = "GATE2 OK" ] && ! grep -q "^STOP" $X/vt_$r.txt && python3 $C/vtbetter.py $r $X/h_$r.txt $X/vt_$r.txt $X/gone.tsv $X > $X/b_$r.txt 2>&1 && continue
  VTB_HEAD_OBJ=$A/obj/h/$r.obj python3 $C/vtbetter.py $r $X/h_$r.txt $X/vt_$r.txt $X/gone.tsv $X > $X/b_$r.txt 2>&1 || { b=$((b+1)); echo "$r"; grep STOP $X/b_$r.txt | cut -c1-260 || tail -2 $X/b_$r.txt | cut -c1-200; }; done
[ $b = 0 ] && echo "VT6 $K PASS, $n rows with tables" || echo "VT6 $K STOP, $b of $n rows"
