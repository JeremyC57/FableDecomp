source SCRATCH/lanes/CD2/ht.sh; export S=SCRATCH L=SCRATCH/lanes/CD2 FABLE_EXE; cd $L/n2; O=$L/n2/obj/n
echo "== reach"; python3 reach.py $O names.tsv | cut -c1-260
echo "== calls"; python3 $L/tools/calls.py $O names.tsv | cut -c1-260
echo "== copies"; for r in $(cat rows.txt); do bash two.sh $r $O/$r.obj | grep -v "READ ALL" | sed "s/^/$r: /" | cut -c1-300; done
echo "== copies HEAD"; for r in $(cat rows.txt); do bash two.sh $r $L/n2/obj/h/$r.obj | grep -v "READ ALL" | sed "s/^/$r: /" | cut -c1-260; done
echo "== gained"; python3 $L/tools/gained.py $L/n2 rows.txt names.tsv | cut -c1-260
echo "== access"; S=$L/acc python3 $S/research/access.py $O | tail -8
echo "== access_def"; python3 $L/access_def.py rows.txt $O | tail -6
echo "== pdbname"; python3 $L/tools/pdbname.py n2 | tail -40
echo CHKALLDONE
