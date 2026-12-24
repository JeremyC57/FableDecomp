# bg.sh KIT: build a kit of in/KIT in wt_cb4_t (kit 1's build paused meanwhile), then step6; edits stay in the tree
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/t.sh; K=$1; I=$L/in/$K; E="python3 $L/tools/aprs1.py $K"; [ -f $I/EDITS.tsv ] || E="git apply $I/edit.patch && echo $(wc -l < $L/in/$K/MODEL.tsv) patch lines applied"
# bookings of copies without a home that the build itself has to know (a binding goes in this kit): NOHOME.add, lines of NOHOME_BOOK.tsv without its header
[ -f $I/NOHOME.add ] && E="$E && cat $I/NOHOME.add >> rebuild/oracles/nohome_copies.tsv"
ENVF=$L/t.sh bash $L/tools/mk.sh $K $I/KIT.tsv $I/MODEL.tsv "$E" --hand $I/HAND.tsv $([ -f $I/HEADERS ] && echo --headers) > $L/$K.build.log 2>&1
cd $W; rm -f $L/b/$K/VT_GONE.tsv
# rows without the NOVTABLE line (edit NOSWITCH) keep ??_7CPredicateBase, so RS1's VT_GONE lines hold only for the kit's other rows
grep -q "	NOSWITCH	" $I/EDITS.tsv 2>/dev/null && awk -F'\t' 'NR==FNR{if($2=="NOSWITCH")x[$1]=1;if($2=="RS1")r[$1]=1;next} FNR==1||(($1 in r)&&!($1 in x))' $I/EDITS.tsv $RS/RS1/VT_GONE.tsv > $L/b/$K/VT_GONE.tsv
# further VT_GONE lines, found by hand
[ -f $I/VT_GONE.extra.tsv ] && if [ -f $L/b/$K/VT_GONE.tsv ]; then tail -n +2 $I/VT_GONE.extra.tsv >> $L/b/$K/VT_GONE.tsv; else cp $I/VT_GONE.extra.tsv $L/b/$K/VT_GONE.tsv; fi
grep -q "^BUILT" $L/$K.build.log && bash $RS/RS1/tools/step6.sh $L/b/$K write > $L/$K.step6.txt 2>&1
[ "$(wc -l < $L/b/$K/VT_GONE.tsv 2>/dev/null || echo 2)" -gt 1 ] || rm -f $L/b/$K/VT_GONE.tsv
echo BGDONE >> $L/$K.build.log
