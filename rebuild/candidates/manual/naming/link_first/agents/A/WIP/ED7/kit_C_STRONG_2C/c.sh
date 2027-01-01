# c.sh [flags] : compiles the stage's unit (catalog flags of the unit unless given) and compares every function with Fable.exe
K=$L/kit_C_STRONG_2C; O=${O:-unit}; U=$(echo $K/u/rebuild/src/compiled/00/c1/*_00c1ac40.cpp)
rm -f $K/o/$O.obj; (cd $W; FABLE_HDR_OVERLAY=$K/u/rebuild/include FABLE_ROOT=$W FABLE_REPO=$W timeout -k 2 60 nice -n 10 python3 -I -B $W/tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py $U $K/o/$O.obj ${@:-/EHsc /Ob1} 2>&1 | head -20); python3 $K/trial/order.py $K/o/$O.obj | grep -v "sel 5"
