#!/bin/bash
# homerep.sh KIT LANEINPUT EQO BASESHA : home_change.py --report on EVERY row of a built kit (EQO/h, EQO/n objects), names of HEAD from self_symbols / HAND / Leaf. Prints rc, summary, not measured, and compares the changed homes with the addresses of the README
S=SCRATCH; K=$1; I=$2; Q=$3; B=$4; KD=$S/codex_review/kits/$K; M=$S/swarm/tmp/$K.measure.tsv; cd $S/wt_gate; K=$K I=$I Q=$Q B=$B M=$M KD=$KD python3 - <<'P'
import os,sys,re
e=os.environ; KD,I,Q,B=e['KD'],e['I'],e['Q'],e['B']; sys.path.insert(0,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); import objeq_rename as OQ
old={}; new={}; h={}
for l in os.popen('git show %s:rebuild/oracles/self_symbols.tsv'%B).buffer.read().decode('latin1').split('\n') if hasattr(os.popen('true'),'buffer') else os.popen('git show %s:rebuild/oracles/self_symbols.tsv'%B).read().split('\n'):
    q=l.split('\t'); len(q)>1 and old.setdefault(q[0],q[1])
for l in open(KD+'/SELF_SYMBOLS.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); len(q)>1 and new.setdefault(q[0],q[1])
for l in open(I+'/HAND.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[0]==q[3]: h[q[0]]=(q[1],q[2])
o=open(e['M'],'w')
for a in [l.split('\t')[0] for l in open(KD+'/OWNERS.tsv')][1:]:
    x,y=h.get(a) or (old.get(a,'?'),new.get(a,old.get(a,'?'))); N={s['name'] for s in OQ.coff(Q+'/h/%s.obj'%a)[1].values()}
    if x not in N:
        t=os.popen("git show %s:$(git ls-tree -r --name-only %s rebuild/src/compiled/%s/%s | grep _%s.cpp)"%(B,B,a[:2],a[2:4],a)).read(); m=re.search(r'(?m)^// Leaf: *(\S+)',t); x=m[1] if m else x
        if a not in h and a not in new: y=x
    o.write('\t'.join([a,Q+'/h/%s.obj'%a,Q+'/n/%s.obj'%a,x,y])+'\n')
P
T=tools/decomp_pipeline/linux_lane/lane_tools; PYTHONPATH=$T/coordinator/kit:$T/coordinator:$T/naming_batch python3 $T/coordinator/kit/home_change.py --report $KD $M > $S/swarm/tmp/$K.hc.txt; echo "home_change rc $?"; tail -1 $S/swarm/tmp/$K.hc.txt; grep 'not measured:' $S/swarm/tmp/$K.hc.txt | cut -c1-200
for a in $(grep -oP 'SELECTION_CHANGE \K[0-9a-f]{8}(?= [A-Z_]+ -> )' $S/swarm/tmp/$K.hc.txt); do grep -qi "0x$a" <(sed '/^## 1/,$d' $KD/README.md) || echo "NOT IN README $a"; done
