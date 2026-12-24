. /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/n.sh; cd $L/t; F=$(ls rebuild/src/compiled/00/a9/*_00a90900.cpp)
for v in "$@"; do cp $L/mv_00a90900.keep "$F"; for d in ${v//,/ }; do sed -i "0,/^#define FABLE_RETAIL_STLP_VECTOR/s//#define FABLE_RETAIL_$d\n#define FABLE_RETAIL_STLP_VECTOR/" "$F"; done; mkdir -p $L/mvc2; rm -f $L/mvc2/*.new.obj*; echo "== $v"; python3 $L/tools/fnsame.py $L/mvc2 00a90900 | sed -n 1p | cut -c1-200; python3 $L/tools/neq_new.py $L/mvc2 $L/mv_ren.txt 00a90900 | cut -c1-200; python3 - <<'P'
import os
L=os.environ['L']; exec(open(L+'/ba/c.py').read().split("X=fn(")[0]); F=fn(L+'/mvc2/00a90900.new.obj')
for s in('?_M_fill_insert@?$vector@G','?_M_insert_overflow@?$vector@VC3DTriangle2','?_M_fill_insert@?$vector@VC3DTriangle2','?_M_insert_overflow@?$vector@V?$CIVCountedPointer@VCTriangleList'):
    print(s[:60],[len(F[k][0]) for k in F if k.startswith(s)],end=' ')
print('want 269 279 311 245')
P
done; cp $L/mv_00a90900.keep "$F"
