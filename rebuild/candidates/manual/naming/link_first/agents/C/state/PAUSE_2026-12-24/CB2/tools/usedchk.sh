# usedchk.sh KIT : CB1's usedcopies.py on the kit's new objects (gate tree or build tree given by CB2_ENV); result in $L/run_KIT/USEDCOPIES.txt
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; K=$1; O=$L/w_$K/$K/_work/obj; mkdir -p $L/run_$K/objs $L/run_$K; cd $W
for a in $(sed 1d $KITS/$K/logs/HAND.tsv | cut -f1 | sort -u); do cp -f $O/$a.new.obj $L/run_$K/objs/$a.obj; echo $a; done > $L/run_$K/rows.lst
W=$W FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" PYTHONDONTWRITEBYTECODE=1 PYTHONPATH=$S/lanes/CB1/t nice -n 10 python3 $S/lanes/CB1/t/usedcopies.py $2 $L/run_$K/objs $L/run_$K/rows.lst > $L/run_$K/USEDCOPIES.txt 2>&1; echo "usedcopies $K rc=$?" | tee -a $L/run_$K/USEDCOPIES.txt
