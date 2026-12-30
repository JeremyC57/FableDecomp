S=SCRATCH; L=$S/lanes/CB3; N=$L/nx1
for d in $S/swarm/hdr/C_NTEXT_1/*.h.diff; do h=$(basename $d .diff); echo "== $h"; flock -s $S/lanes/head3.lock flock $S/lanes/hdrcmp.lock nice -n 19 bash $L/tools/offcheck_ht.sh $d engine/$h; rm -rf $L/nv/off_$(basename $h .h); done > $N/off.out 2>&1; echo OFFDONE >> $N/off.out
