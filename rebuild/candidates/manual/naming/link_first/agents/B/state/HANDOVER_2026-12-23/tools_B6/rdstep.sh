# rdstep.sh KDIR : step 4d (rowdata.py) on the build's objects, before the gate
P=LANEROOT/p9_b6; K=$1; rm -rf $K/rdobj; mkdir -p $K/rdobj; ls $K/thin | cut -c1-8 > $K/rdobj/rows.txt; for a in $(cat $K/rdobj/rows.txt); do cp $K/out/_work/obj/$a.new.obj $K/rdobj/$a.obj 2>/dev/null; done; bash $P/tools/rdpre.sh $K/rdobj $K/rdobj | cut -c1-300; exit ${PIPESTATUS[0]}
