# mkkit.sh KIT FOLDER: kit inputs from a trial folder: LST, KIT/HAND/VT_GONE, new-header list, patch, thin-row flags, descriptive lines, unwind rows
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=$1; P=$2; H=$(ls -d $L/v12/kt/head_*); mkdir -p $L/k/$K; cd $W
grep -v '^#' $P/handrun.out > $P/hand_new.tsv; cp $P/all.lst $L/v12/$K.lst; python3 $L/v12/ui/mkkt.py $K $P/hand_new.tsv
E=; NW=; for h in $(cd $P/inc; ls */*.h); do [ -f $H/rebuild/include/$h ] && E="$E $h" || NW="$NW $h"; done; echo "edited:$E"; echo "new:$NW"; if [ -n "$NW" ]; then echo "$P/inc$NW" > $L/k/$K/newhdr.txt; else rm -f $L/k/$K/newhdr.txt; fi
bash $L/t/mkpatch2.sh $K $P/all.lst $P $E | tail -n 1; python3 $L/t/thinflags.py $K $P/all.lst $P/src; if [ -f $P/desc.py ]; then python3 $P/desc.py; else python3 $L/v12/pk/desc3.py $K $P; fi
rm -f $L/k/$K/model.tsv $L/k/$K/unw.patch; python3 $L/t/unwadd.py $K $P/all.lst write; bash $L/t/patchfresh.sh $K | tail -n 2; python3 $L/t/ehself.py $K $(basename $P) write; echo MKKITEND
