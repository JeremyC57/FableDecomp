# again.sh : tree $L/a2T back to the state of $L/evT for the kit's files, then edit.py
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; . $S/lanes/NE4.env; cd $L/evT; cp rebuild/include/libpk/*.h $L/a2T/rebuild/include/libpk/
for a in $(cut -f1 $KEEP/ATMOS_2/oldself.tsv) $(cut -d' ' -f1 $KEEP/ATMOS_2/funclets.tsv) 00c08b80 00c09380; do for f in rebuild/src/compiled/*/*/*_$a.cpp rebuild/tests/*/*/*_${a}_test.cpp; do [ -e $f ] && cp $f $L/a2T/$f; done; done; cd $L/a2T; python3 $KEEP/ATMOS_2/edit.py
