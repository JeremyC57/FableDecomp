# hdr.sh : headers from the reading tree's head with the switches of hdr.py, line numbers of the static asserts pinned, copies in the input, diffs in swarm/hdr
S=SCRATCH; cd $S/lanes/CB3/nx1; H=$S/wt_cb3_t; D=$S/swarm/hdr/C_NTEXT_1; I=$S/lanes/CB3/in/C_NTEXT_1/hdr
python3 hdr.py || exit 1; rm -f mv/inc/engine/*.orig $I/*.h $D/*.diff; mkdir -p $D
for h in $(ls mv/inc/engine); do python3 $H/tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/pin_asserts.py $H/rebuild/include $PWD/mv/inc engine/$h > /dev/null || echo PIN $h
 cmp -s mv/inc/engine/$h $H/rebuild/include/engine/$h && { echo SAME $h; continue; }
 cp mv/inc/engine/$h $I/; [ -f $H/rebuild/include/engine/$h ] || { diff -u --label /dev/null --label b/rebuild/include/engine/$h /dev/null mv/inc/engine/$h > $D/$h.diff; continue; }; diff -u --label a/rebuild/include/engine/$h --label b/rebuild/include/engine/$h $H/rebuild/include/engine/$h mv/inc/engine/$h > $D/$h.diff; done; ls $D | wc -l
h=CCombatManager.h; diff -u --label a/rebuild/include/engine/$h --label b/rebuild/include/engine/$h cure/base2/$h $I/$h > $D/$h.diff   # on top of the text of C_NTEXT_2
