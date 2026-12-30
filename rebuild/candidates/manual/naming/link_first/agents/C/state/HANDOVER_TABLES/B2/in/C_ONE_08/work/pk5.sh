# pk5.sh : lanes/CD2/tools/pk5.py (unchanged) on the trial objects of this kit; output chk/pk5.txt
source ./e8.sh; P=$PWD/w/pk; rm -rf SCRATCH/swarm/names1c/w/pk; mkdir -p $P/b/$K/_work/obj $P/in/$K; KD=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits
[ -d $KD/$K ] || KD=$PWD/ahead/run; cp $KD/$K/OWNERS.tsv $P/b/$K/ || exit 1; [ -f $KD/$K/NOHOME_BOOK.tsv ] && cp $KD/$K/NOHOME_BOOK.tsv $P/b/$K/
for a in $(cat w/$K/rows); do cp w/$K/one/obj/$a.obj $P/b/$K/_work/obj/$a.new.obj; cp w/$K/headobj/obj/$a.obj $P/b/$K/_work/obj/$a.head.obj; done
for x in 007ed420:007ed560; do cp w/$K/one/obj/${x#*:}.obj $P/b/$K/_work/obj/${x%:*}.new.obj; cp w/$K/headobj/obj/${x#*:}.obj $P/b/$K/_work/obj/${x%:*}.head.obj; done
export L=$P KITS=$KD LT=$W/tools/decomp_pipeline/linux_lane/lane_tools; export FABLE_ROOT=$W FABLE_REPO=$W W=$W; H=$PWD; nice python3 -B $S/lanes/CD2/tools/pk5.py $K > $H/chk/pk5.txt 2>&1; tail -20 $H/chk/pk5.txt | cut -c1-300; rm -rf SCRATCH/swarm/names1c/w/pk
