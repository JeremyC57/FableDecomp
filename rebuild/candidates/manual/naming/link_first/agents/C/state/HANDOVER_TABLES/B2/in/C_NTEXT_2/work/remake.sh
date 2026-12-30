# remake.sh: nt2/st from the prepared texts and the hand edits, then src, hdr, t/ and the objects of the rows whose text changed (all with the word all). Own files of the lane (names6.py, gent.py, tests) are kept.
S=SCRATCH; L=$S/lanes/CD2; cd $L/nt2; python3 edit.py || exit 1; mkdir -p hdr/engine; cp st/rebuild/include/engine/*.h hdr/engine/; cp -r hdr/. t/rebuild/include/
ch=""; for r in $(cat rows.txt); do f=$(ls st/rebuild/src/compiled/00/*/*_$r.cpp); cmp -s $f src/$r.cpp || { cp $f src/$r.cpp; ch="$ch $r"; }; done; echo "changed:$ch"; [ "$1" = all ] && ch=$(cat rows.txt)
source $L/ht.sh >/dev/null 2>&1; export S=SCRATCH; export L=$S/lanes/CD2 FABLE_EXE; cd $L; bash tools/ovsrc.sh $L/nt2; cd nt2; [ -n "$ch" ] && nice -n 19 python3 all.py $ch; echo REMAKEDONE
