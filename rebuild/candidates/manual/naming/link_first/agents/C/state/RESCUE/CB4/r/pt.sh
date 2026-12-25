# pt.sh KIT: pre_tables.sh on in/KIT with self lines from names.txt/self_symbols; output r/KIT.pt.out
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB4; K=$1; D=$L/r/pt_$K; rm -rf $D $L/r/pto_$K; mkdir -p $D $L/r/pto_$K; for x in rows.txt src; do [ -e $L/in/$K/$x ] && ln -s $L/in/$K/$x $D/$x; done
[ -d $L/in/$K/hdr ] && mkdir -p $D/hdr/engine && cp $L/in/$K/hdr/*.h $D/hdr/engine/   # with its path: pre_tables.sh would take engine/_quarantine/CMap.h for CMap.h
python3 - $K $D <<'P'
import sys,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; K,D=sys.argv[1:]; I=S+f'lanes/CB4/in/{K}/'
H={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(S+'wt_cb4_t/rebuild/oracles/self_symbols.tsv') if '\t' in l}
n=dict(l.rstrip('\n').split('=',1) for l in open(I+'names.txt') if '=' in l) if os.path.exists(I+'names.txt') else {}
if os.path.exists(I+'HAND.tsv'):
    for l in open(I+'HAND.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)>3 and q[0]==q[3]: n.setdefault(q[0],q[2])
with open(D+'/HAND.tsv','w') as f:
    for r in open(I+'rows.txt').read().split():
        if n.get(r,H.get(r,'-'))!='-': f.write('\t'.join([r,H.get(r,'-'),n.get(r,H.get(r,'-')),r])+'\n')
P
nice -n 19 bash $S/research/pre_tables.sh $D $L/r/pto_$K > $L/r/$K.pt.out 2>&1; 
# step 6 alone, with the kit's VT_GONE.tsv: the emitters' verdicts come from the same trial objects
source $L/e.sh; O=$L/r/pto_$K; mkdir -p $O/em; for f in $O/n/*.obj.vt; do b=$(basename $f .obj.vt); cp $f $O/em/vt_$b.txt; done; G=$L/in/$K/VT_GONE.tsv; [ -f $G ] || G=
for r in $(cat $L/in/$K/rows.txt); do [ -f $O/n/$r.obj.vt ] || { echo "$r ST6 NO VERDICT"; continue; }; if [ "$(tail -1 $O/n/$r.obj.vt)" = "GATE2 OK" ] && ! { [ -n "$G" ] && grep -q "^$r" $G; }; then continue; fi
python3 -B $LT/coordinator/vtbetter.py $r $O/h/$r.obj.vt $O/n/$r.obj.vt "$G" $O/em > $O/st6 2>&1 && echo "$r ST6 PASS" || { echo "$r ST6 STOP"; cat $O/st6 | cut -c1-300; }; done >> $L/r/$K.pt.out
rm -rf $L/r/pto_$K $D; echo "PTDONE $K" >> $L/r/$K.pt.out
