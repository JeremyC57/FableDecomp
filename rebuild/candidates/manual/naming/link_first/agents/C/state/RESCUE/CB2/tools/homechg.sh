# homechg.sh KIT : main's gate step 7d (home_change.py --report of wt_coord) on a built kit, before its sha. Measure file from LEAFEQ.tsv (leaves of HEAD and new) and _work/obj; a row without a LEAFEQ line gets its name of SELF_SYMBOLS.tsv for both.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; D=$L/w_$K/$K; O=$L/r/$K/homechg.tsv
python3 - $D $O <<'P'
import sys,os
d,o=sys.argv[1:]; le={}; se={}
for l in open(d+'/LEAFEQ.tsv').read().splitlines()[1:]:
    q=l.split('\t'); le[q[0]]=(q[1],q[2])
for l in open(d+'/SELF_SYMBOLS.tsv').read().splitlines():
    q=l.split('\t'); se[q[0]]=(q[1],q[1])
rows=[l.split()[0] for l in open(d+'/rows.txt').read().splitlines() if l.strip()]
with open(o,'w') as f:
    for a in rows:
        x=le.get(a) or se.get(a)
        if not x: print('NO LEAF',a); continue
        f.write('\t'.join([a,'%s/_work/obj/%s.head.obj'%(d,a),'%s/_work/obj/%s.new.obj'%(d,a),*x])+'\n')
print('rows',len(rows))
P
python3 -B $S/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py --report $D $O; echo "HOMECHG $K rc $?"
