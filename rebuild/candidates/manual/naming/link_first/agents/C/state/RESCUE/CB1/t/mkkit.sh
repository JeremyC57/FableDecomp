# mkkit.sh KIT FOLDER: kit inputs from a trial folder: LST, KIT/HAND/VT_GONE, new-header list, patch, thin-row flags, descriptive lines, unwind rows
[ -n "$1" ] && [ -d "$2" ] && [ -f "$2/all.lst" ] || { echo "usage: mkkit.sh KIT FOLDER (the folder must hold all.lst); nothing was done"; exit 2; }
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; K=$1; P=$2; H=$(ls -d $L/v12/kt/head_*); mkdir -p $L/k/$K; basename $P > $L/k/$K/folder.txt; cd $W
python3 $L/t/packleft.py $P || { echo "MKKIT STOP: rows above would be left out by the packer"; exit 1; }
python3 $L/t/stalestage.py $K $P || { echo "MKKIT STOP: leftovers of an earlier build, see above"; exit 1; }
grep -v '^#' $P/handrun.out > $P/hand_new.tsv; cp $P/all.lst $L/v12/$K.lst; python3 $L/v12/ui/mkkt.py $K $P/hand_new.tsv
E=; NW=; for h in $(cd $P/inc; ls */*.h); do [ -f $H/rebuild/include/$h ] && E="$E $h" || NW="$NW $h"; done; echo "edited:$E"; echo "new:$NW"; if [ -n "$NW" ]; then echo "$P/inc$NW" > $L/k/$K/newhdr.txt; else rm -f $L/k/$K/newhdr.txt; fi
bash $L/t/mkpatch2.sh $K $P/all.lst $P $E | tail -n 1; python3 $L/t/thinflags.py $K $P/all.lst $P/src; if [ -f $P/desc.py ]; then python3 $P/desc.py; else python3 $L/v12/pk/desc3.py $K $P; fi
python3 $L/t/specck.py $K || { echo "MKKIT STOP: k/$K.spec.tsv has a class that was cut inside a template"; exit 1; }
rm -f $L/k/$K/model.tsv $L/k/$K/unw.patch; python3 $L/t/unwadd.py $K $P/all.lst write; bash $L/t/patchfresh.sh $K | tail -n 2; python3 $L/t/ehself.py $K $(basename $P) write; bash $L/t/xhandall.sh $K $(basename $P); python3 $L/t/bindfix.py $K write | cut -c1-240; python3 $L/t/ehconf.py $K $(basename $P) write | tail -n 1; python3 $L/t/residual.py $K | grep 'KITROW\|kit rows'; mkdir -p $L/k/$K/kitfiles; cp $L/k/$K/kitfiles/HOME_CHANGE.tsv $L/k/$K/ 2>/dev/null; [ -s $L/k/$K/model.tsv ] && python3 $L/t/ehtest.py $K $(basename $P) write | cut -c1-300; echo MKKITEND
