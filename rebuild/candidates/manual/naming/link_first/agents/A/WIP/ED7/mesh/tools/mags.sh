. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/ED7/e.sh; M=$L/kit_MESH; B=$M/$1; shift
for s in "$@"; do v=$M/v_$s; mkdir -p $v/rebuild/src/compiled/00/ba; f=$(ls $B/rebuild/src/compiled/00/ba/*_00ba5260.cpp)
if [ $s = DEFAULT ]; then sed '/define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_NAMED_SQUARED/d' $f; else sed "s/C3DVECTOR_MAGNITUDE_NAMED_SQUARED/C3DVECTOR_$s/" $f; fi > $v/rebuild/src/compiled/00/ba/$(basename $f)
rm -f $v/on/00ba5260.obj; echo "== $s"; J7=1 python3 $L/kit_C_STRONG_1D/comp2.py $v $v/on 00ba5260 2>&1 | grep -v "see decl" | grep "error" | cut -c1-200 | head -3; python3 $L/kit_C_STRONG_1B/cmp.py $v/on/00ba5260.obj 2>/dev/null | grep "differs\|00ba6240\|GetMagnitude\|Mipmap@" | cut -c1-100; done
