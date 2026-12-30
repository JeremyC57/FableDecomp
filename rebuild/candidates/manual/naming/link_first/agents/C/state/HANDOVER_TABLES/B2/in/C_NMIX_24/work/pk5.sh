# pk5.sh : lanes/CD2/tools/pk5.py (unchanged) on the trial objects, tables with the kit's own lines (ov/n after tabn.sh)
source SCRATCH/lanes/CD2/nm24/env.sh; P=$X/pk; rm -rf $P; mkdir -p $P/b/$K/_work/obj $P/b/$K/_work/vt $P/in/$K $P/kits; cp -r $X/ahead/kit $P/kits/$K; cp $X/ahead/kit/OWNERS.tsv $X/ahead/kit/NOHOME_BOOK.tsv $P/b/$K/
for a in $(cat $X/out/rowsall.txt); do cp $X/obj/n/$a.obj $P/b/$K/_work/obj/$a.new.obj; cp $X/obj/h/$a.obj $P/b/$K/_work/obj/$a.head.obj; done
export KITS=$P/kits W=$N FABLE_ROOT=$N FABLE_REPO=$N; cd $N; L=$P nice -n 19 python3 -B $S/lanes/CD2/tools/pk5.py $K > $X/out/pk5.txt 2>&1; echo "pk5 rc $?"; tail -12 $X/out/pk5.txt | cut -c1-300; rm -rf $P
