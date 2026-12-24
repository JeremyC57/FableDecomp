. $L/n.sh; f=$(ls rebuild/src/compiled/*/*/*_00bd6df0.cpp); g=$(ls rebuild/src/compiled/*/*/*_00bd6b90.cpp)
D=$L/inl/src; mkdir -p $D
for a in 00bd6df0 00bd6b90; do s=$(ls rebuild/src/compiled/*/*/*_$a.cpp); sed 's/^FABLE_FORCEINLINE \(CEngineInternalPrimitive\)/inline \1/; s/^inline inline/inline/' $s > $(dirname $s)/zz_inl_$a.cpp; done
r(){ for a in 00bd6df0 00bd6b90; do s=$(ls rebuild/src/compiled/*/*/zz_inl_$a.cpp); timeout 100 python3 -I $LT/c32x/fx/cc.py $s $L/inl/$a.obj $1 >/dev/null 2>&1 </dev/null; echo "$1 $a $(python3 $L/tools/objsym.py $L/inl/$a.obj 'CreateInternalPrimitive' | awk '{print $2}')"; done; }
r; for n in 100 200 400 800 1600 5000; do r /d2inlT$n; r /d2inlS$n; done; rm -f rebuild/src/compiled/00/bd/zz_inl_*.cpp; echo DONE
