# the unit without /Gy: where the functions stand
K=$L/kit_C_STRONG_2C; U=$(echo $K/u/rebuild/src/compiled/00/c1/*_00c1ac40.cpp); (cd $K/trial; cp ccraw.py seq.py $K/ 2>/dev/null)
(cd $W; FABLE_HDR_OVERLAY=$K/u/rebuild/include FABLE_ROOT=$W FABLE_REPO=$W timeout -k 2 60 nice -n 10 python3 -I -B $K/ccraw.py $U $K/o/nogy.obj /Og /Oi /Ot /Oy /Ob1 /Gs /GF /W3 /EHsc); cd $K/trial; python3 seq.py $K/o/nogy.obj | grep -v ehhandler
