for n in "$@"; do rm -f $L/v2/$n.obj; timeout 60 nice -n 10 python3 -I $T/c32x/fx/cc.py $L/v2/$n.cpp $L/v2/$n.obj /O2 /Oy /W3 2>&1 | grep -E "error" | head -2 | cut -c1-200; python3 - $n <<'P'
import os,sys,struct; W=os.environ['W']; L=os.environ['L']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
p=L+'/v2/%s.obj'%sys.argv[1]
if os.path.exists(p):
    D=open(p,'rb').read(); S,y=coff(p); print(sys.argv[1],[(v['name'][:30],hex(struct.unpack_from('<I',D,20+40*(v['sec']-1)+36)[0]),struct.unpack_from('<I',D,20+40*(v['sec']-1)+16)[0]) for v in y.values() if v['sec']>0 and v['cls']==2 and v['name'][:4]!='??_7'])
P
done
