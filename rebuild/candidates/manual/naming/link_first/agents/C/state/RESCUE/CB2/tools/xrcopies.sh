# xrcopies.sh KIT : copies in the objects of the landed rows that the build took in beside the kit's own rows (rows.txt minus in.txt), read against Fable.exe; the build's objects
S=/tmp/claude-0/s/912842151751/scratchpad; B=$S/lanes/CB2; K=$1; X=$S/codex_review/kits/$K; D=$B/tmp/xr_$K; mkdir -p $D
comm -13 <(sort $B/r/$K/in.txt) <(grep -o '^[0-9a-f]\{8\}' $X/rows.txt | sort -u) > $D.txt; [ -s $D.txt ] || { echo "XRCOPIES $K no extra rows"; exit; }
for a in $(cat $D.txt); do cp $B/w_$K/$K/_work/obj/$a.new.obj $D/$a.obj; done
source $S/wine/env.sh >/dev/null 2>&1; export S K FABLE_ROOT=$S/wt_coord W=$S/wt_coord L=$S/research/gs CENSUS_CACHE=$S/census/cache PYTHONPATH=$S/research/nn LEAFHOMES=$S/research/gs/leafhomes.tsv KITBOOK=$X KITSELF=$X/SELF_SYMBOLS.tsv FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"
cd $S/wt_coord; timeout 300 python3 $S/research/gs/uc_count.py --all $D $D.txt > $D.out 2>&1; grep -q "^READ ALL" $D.out && echo "XRCOPIES $K rows $(grep -c . $D.txt) differing $(grep -c 'DIFF' $D.out)" || { echo "XRCOPIES $K FAILED"; tail -2 $D.out; }; grep DIFF $D.out | cut -c1-250
