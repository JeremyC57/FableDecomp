# thunk.sh : after the build of k_d4: lib_verify.py on the seven staged thunk rows, and the thunk's COMDAT in the row's HEAD object against the parent's and the row's new object
cd /opt/fable_lane/p9_b4; source ../p9_b4.env; export S W FABLE_ROOT=$PWD/w2; D=$PWD/k_d4; O=$D/out/_work/obj; : > $D/thunk_verify.txt; : > $D/thunk_comdat.txt; bad=0
for a in 00ca6170:00ca4f40 00ca6180:00ca4f40 00ca6190:00ca4f40 00caa720:00ca9690 00caa730:00ca9690 00caa740:00ca9690 00caa770:00ca9690; do p=${a#*:}; a=${a%:*}
 n=$(sed -n 's/^\/\/ Leaf: //p' k10/src/$a.cpp); f=$(ls $D/out/stage/rebuild/src/compiled/00/ca/*_$a.cpp)
 ( cd w2; python3 tools/decomp_pipeline/libsig/lib_verify.py --source $f ) 2>&1 | tail -1 | sed "s#$S/#\$S/#g" >> $D/thunk_verify.txt
 for x in $p $a; do r=$(python3 w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py "$n" $O/$a.head.obj $O/$x.new.obj 2>&1); echo "== 0x$a at HEAD against the new object of 0x$x: $n"; echo "$r"; echo "$r" | tail -1 | grep -q '^IDENTICAL' || bad=1; done >> $D/thunk_comdat.txt
done
echo "verify MATCH $(grep -c '\bMATCH' $D/thunk_verify.txt) of 7, MISMATCH $(grep -c MISMATCH $D/thunk_verify.txt)"; echo "comdat IDENTICAL $(grep -c '^IDENTICAL' $D/thunk_comdat.txt) of 14, selection lines: $(grep -i select $D/thunk_comdat.txt | sort | uniq -c | tr '\n' ' ' | cut -c1-200)"; echo THUNK_DONE
