# setup.sh: the include trees and sources of the lane ON TOP OF C_NSOUND_2: x = tree + n2 (headers and sources), t = x + n3/hdr + n3/src. When C_NSOUND_2 has landed, N2=0 leaves it out
S=SCRATCH; L=$S/lanes/CD2; A=$L/n3; N2=${N2:-1}; cd $L; bash tools/refresh.sh n3 > $A/refresh.log 2>&1; tail -1 $A/refresh.log
if [ $N2 = 1 ]; then for v in x t; do cp -r n2/hdr/. $A/$v/rebuild/include/; done; cp -r $A/hdr/. $A/t/rebuild/include/; for v in x t; do cp $L/../CB3/in/C_NHEAD_3/hdr/CPKDecompressedStream.h $A/$v/rebuild/include/libpk/; done; for r in $(cat $A/rows.txt); do [ -f n2/src/$r.cpp ] && cp n2/src/$r.cpp $A/head/$r.cpp; done
 python3 $A/ov.py $L/n2/src $A/x; python3 $A/ov.py $L/n2/src $A/t; fi
python3 $A/ov.py $A/src $A/t; echo SETUPDONE
