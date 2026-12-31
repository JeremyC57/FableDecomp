#!/bin/bash
# kchecks.sh KIT LST: early checks on kt/obj/KIT: clash.py, callkit.py, vtgate2 before/after + slot0.py, used differing copies. Needs ktree.sh + ktrial.py first.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; N=$1; LST=$2; T=$L/v12/one11/kt; H=$(ls -d $T/head_*); O=$T/obj/$N
mkdir -p $L/clash/in/$N $L/clash/qk/$N; rm -rf "${L:?}/clash/in/$N/src"; mkdir -p $L/clash/in/$N/src; ln -sfn $O $L/clash/qk/$N/c
for a in $(cat $LST); do f=$(ls $T/$N/rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1); cp $f $L/clash/in/$N/src/$a.cpp; done
awk -F'\t' 'NR>1&&$1==$4{print $1"="$3}' $L/k/$N/HAND.tsv > $L/clash/in/$N/names.txt; cp $LST $L/clash/in/$N/rows.txt
echo "== clash"; CLW=$H nice -n 19 python3 $L/v12/one11/t/clash.py $N | cut -c1-260
echo "== callkit"; TREE_AT_HEAD=$H python3 $L/v12/one11/t/callkit.py $N 2>&1 | cut -c1-200
# class tables before / after
for w in h n; do V=$T/vt_$w; rm -rf "${V:?}"; mkdir -p $V/rebuild/oracles; for f in $W/*; do [ $(basename $f) = rebuild ] || ln -s $f $V/$(basename $f); done
 for f in $W/rebuild/*; do b=$(basename $f); [ $b = oracles ] || ln -s $( [ -e $H/rebuild/$b ] && echo $H || echo $W)/rebuild/$b $V/rebuild/$b; done; for f in $H/rebuild/oracles/*; do cp -r $f $V/rebuild/oracles/; done; done
python3 - $T/vt_n $L/k/$N/HAND.tsv <<'P'
import sys
V,H=sys.argv[1:]; Q=[l.rstrip('\n').split('\t') for l in open(H)][1:]; new={q[0]:q[2] for q in Q if q[0]==q[3]}; T={(q[2],q[3]) for q in Q if q[2].startswith('??_7') and q[3]!='-'}
p=V+'/rebuild/oracles/self_symbols.tsv'; o=[l for l in open(p).read().split('\n') if l and l.split('\t')[0] not in new]+['%s\t%s\tMATCH\t%s'%(a,n,n) for a,n in new.items()]; open(p,'w').write('\n'.join(o)+'\n')
p=V+'/rebuild/oracles/reloc_bindings.tsv'; o=[l for l in open(p).read().split('\n') if l and l.split('\t')[1] not in new]+['%s\t%s\t00000000'%(n,a) for a,n in new.items()]+['%s\t%s\t00000000'%x for x in sorted(T)]; open(p,'w').write('\n'.join(o)+'\n')
P
cd $W/tools/decomp_pipeline/linux_lane/lane_tools
for a in $(cat $LST); do for w in h n; do echo "## $a $( [ $w = h ] && echo obj_old || echo obj)"; W=$T/vt_$w VTG_HEAD_BINDINGS=$T/vt_$w/rebuild/oracles/reloc_bindings.tsv nice -n 19 python3 $PWD/coordinator/vtgate2.py $O/$a.$w.obj 2>&1; done; done > $T/$N.tabs.txt
grep "\.n\.obj" $T/$N.tabs.txt | sed 's/\.n\.obj/.obj/' > $T/$N.new.txt; sed -i 's/\.[hn]\.obj/.obj/' $T/$N.tabs.txt
echo "== tables"; python3 $L/v12/one11/t/tabsum.py $T/$N.tabs.txt $L/k/$N/HAND.tsv | cut -c1-230
echo "== slot0"; cd $H; ( cd $W; python3 $L/v12/one11/t/slot0.py $T/$N.new.txt $L/k/$N/HAND.tsv | cut -c1-160 )
echo "== kchecks $N done"
