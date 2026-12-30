S=SCRATCH; L=$S/lanes/CB3; N=$L/nx1; I=$L/in/C_NTEXT_1
source $L/ht.sh; N=$S/lanes/CB3/nx1; source $S/wine/env.sh >/dev/null 2>&1; T=$S/wt_cb3_t; export S=SCRATCH W=$T FABLE_ROOT=$T FABLE_REPO=$T LT=$T/tools/decomp_pipeline/linux_lane/lane_tools ORPHAN_CACHE=$L/d1/orphan_cache
python3 -B $L/hn/headpairs.py run C_NTEXT_1 > $N/headpairs.log 2>&1; echo rc $? >> $N/headpairs.log
H=$L/sh2/hp_C_NTEXT_1
python3 - $H $N <<'P'
import sys,re
H,N=sys.argv[1:]; t=open(H+'/new.txt').read(); l=t.split('\n'); i=[k for k,x in enumerate(l) if x.startswith('== ')][0]
l[i]=re.sub(r'(\d+) pairs',lambda m:'%d pairs'%(int(m[1])+1),l[i]); l.insert(i+1,'   0057a5a5 ?ResetDeathRecoverMarkerNameToDefault@CTCHeroStats@@QAEXXZ | strong copy v strong home (HEAD had it: strong) | 00896fd0'); open(N+'/ctl_new.txt','w').write('\n'.join(l))
P
cp $H/HEAD_PAIRS.tsv $I/logs/HEAD_PAIRS.tsv
python3 -B $L/hn/headpairs.py compare C_NTEXT_1 $N/ctl_new.txt $H/head.txt > $N/hpctl.log 2>&1; echo rc $? >> $N/hpctl.log; cp $N/hpctl.log $I/logs/HEAD_PAIRS_CONTROL.txt; echo HPDONE >> $N/headpairs.log
