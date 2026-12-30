S=SCRATCH; export S L=$S/lanes/CD2; cd $L/x24; source $L/ht.sh; export S=SCRATCH L=SCRATCH/lanes/CD2; export FABLE_EXE; cd $L/x24; : > q3.log.5
say(){ echo "== $* $(date +%H:%M)" >> q3.log.5; }
say 6b; bash chkt.sh > kitchk.log 2>&1; cut -c1-300 kitchk.log >> q3.log.5
say 6bx; I=$L/in/C_NMIX_24X; rm -rf ${I:?}; cp -r $L/in/C_NMIX_24 $I; echo 0065b854 >> $I/rows.txt; sort -o $I/rows.txt $I/rows.txt; cp $S/lanes/CB3/in/C_NENGINE_1/src/0065b854.cpp $I/src/; cp j/o/ne1_0065b854.obj obj/n/0065b854.obj; cp $S/lanes/CB3/ne1/obj/h/0065b854.obj obj/h/; bash chktx.sh > kitchkx.log 2>&1; cut -c1-300 kitchkx.log >> q3.log.5; rm -f obj/n/0065b854.obj obj/h/0065b854.obj; rm -rf ${I:?} $L/qk/C_NMIX_24X $L/nv/vtp/C_NMIX_24X
say vt6; bash $L/tools/vt6.sh C_NMIX_24 x24 > vt6.log 2>&1; tail -3 vt6.log >> q3.log.5
echo Q5DONE >> q3.log.5
