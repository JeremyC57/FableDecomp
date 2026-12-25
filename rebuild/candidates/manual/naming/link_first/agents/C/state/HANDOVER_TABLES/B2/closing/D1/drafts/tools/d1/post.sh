# post.sh KIT: checks on the BUILT objects: clash, newdef (census), selection, slot0, stage files against FILES.tsv, stagecheck of all rows
K=$1; S=SDIR; L=$S/lanes/CB3; source $L/ht.sh; cd $W; O=$L/b/$K/_work/obj; KD=$S/codex_review/kits/$K; C=$L/d1/chk/$K; export S
for r in $(cat $L/in/$K/rows.txt); do ln -sfn $O/$r.new.obj $L/qk/$K/c/$r.n.obj; ln -sfn $O/$r.head.obj $L/qk/$K/c/$r.h.obj; done
python3 $L/tools/clash.py $K | cut -c1-250
mkdir -p $C/nd3; python3 $L/tools/newdef_census.py --objs $O --rows $L/in/$K/rows.txt --src $L/in/$K/src --out $C/nd3 --tree $W 2>&1 | grep -v 'SELECTION.*pickany -> strong'
python3 $L/d1/selall.py $K $O $O .head.obj .new.obj | grep -v 'pickany -> strong ??0CTC'
for r in $(cat $L/in/$K/rows.txt); do W=$S/wt_cb3_t FABLE_ROOT=$S/wt_cb3_t VTG_EXTRA=$L/nv/vtp/$K/extra.tsv python3 -B $LT/coordinator/vtgate2.py $O/$r.new.obj; done | sed 's/\.new\.obj/.obj/' > $C/built.vtlog; echo "tables OK $(grep -c '^GATE2 OK' $C/built.vtlog)"
python3 $S/lanes/CB1/t/slot0.py $C/built.vtlog $L/in/$K/HAND.tsv | cut -c1-150
python3 - $KD <<'P'
import sys,os,hashlib
D=sys.argv[1]; F={}
for l in open(D+'/FILES.tsv').read().splitlines()[1:]: q=l.split('\t'); F[q[3]]=q[1]
st={os.path.relpath(os.path.join(p,f),D) for p,_,fs in os.walk(D+'/stage') for f in fs}
bad=[f for f in F if f not in st or hashlib.sha1(open(D+'/'+f,'rb').read()).hexdigest()!=F[f]]; print('FILES',len(F),'stage',len(st),'not in FILES',sorted(st-set(F)),'bad',bad)
P
nice -n 10 bash $S/research/stagecheck.sh $K 99 2>&1 | tail -12 | cut -c1-260; echo POSTDONE
