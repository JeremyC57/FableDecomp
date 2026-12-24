. $L/n.sh; for a in 00bd6df0 00bd6b90; do s=$(ls rebuild/src/compiled/*/*/*_$a.cpp); sed 's/^FABLE_FORCEINLINE \(CEngineInternalPrimitive\)/\1/' $s > $(dirname $s)/zz_ord_$a.cpp; done
r(){ for a in 00bd6df0 00bd6b90; do s=$(ls rebuild/src/compiled/*/*/zz_ord_$a.cpp); timeout 100 python3 -I $LT/c32x/fx/cc.py $s $L/inl/o$a.obj $1 >/dev/null 2>&1 </dev/null; echo "ordinary $1 $a $(python3 $L/tools/objsym.py $L/inl/o$a.obj 'CreateInternalPrimitive' | awk '{print $2}')"; done; }
for x in "$@"; do r /d2inl$x; done; rm -f rebuild/src/compiled/00/bd/zz_ord_*.cpp; echo DONE
