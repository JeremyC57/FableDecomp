# again2.sh : tree $L/bkT back to the state of tree A for the kit's files, then edit.py
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; A=$(cat $L/treeA.path); cd $A
cp rebuild/include/libpk/{PKCTRKeyedList,CCustomDriver,CDriverGroup,CStreamSoundBank}.h $L/bkT/rebuild/include/libpk/
for a in $(cut -f1 $KEEP/BANK_LISTS_1/leaf.tsv) 00c0ece0 00c0edf0 $(cut -f1 $KEEP/BANK_LISTS_1/funclets.tsv 2>/dev/null); do for f in rebuild/src/compiled/*/*/*_$a.cpp rebuild/tests/*/*/*_${a}_test.cpp; do [ -e $f ] && cp $f $L/bkT/$f; done; done
cd $L/bkT; python3 $KEEP/BANK_LISTS_1/edit.py
