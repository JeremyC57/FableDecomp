# cmp.sh STAGE : compile a trial stage of C_USED_3, per row: own function, differing copies before -> now, new ones
. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/keep/ED6/e.sh; K=$S/keep/ED6; D=w/$1
bash $K/L1/tc.sh $D 2>&1 | cut -c1-260; python3 $K/UI/ownfull.py $D -v > $D/own.txt; python3 $K/UI/tab.py $D > $D/tab.tsv
python3 - $D <<'P'
import sys,os
D=sys.argv[1]; S=os.environ['S']
def rd(d):
    X={}; T={tuple(l.split('\t')[i] for i in(2,1)):l.split('\t')[0] for l in open(d+'/tab.tsv',encoding='latin1') if not l.startswith('##') and l.count('\t')>4}
    for l in open(d+'/own.txt',encoding='latin1'):
        q=l.split()
        if len(q)<6 or q[1] not in('copy','strong'): continue
        ok='EQUAL targets ok' in l and 'DIFFERS' not in l; X.setdefault(q[0],[]).append((q[4],q[3],ok,q[1],'own' if q[4]==q[0] else T.get((q[0],q[4]),'strong' if q[1]=='strong' else '-'),'bytes' if 'DIFFERS' not in l else 'DIFF'))
    return X
H,N=rd('w/U3H'),rd(D)
for a in open(D+'/rows').read().split():
    if a not in N: print(a,'NO OBJECT'); continue
    h=[x for x in H[a] if not x[2]]; n=[x for x in N[a] if not x[2]]; own=[x for x in N[a] if x[0]==a]; hh={x[0] for x in h}; f=lambda x:'%s(%s,%s,%s)'%(x[0],x[1],x[4],x[5])
    print(a,'own','EQUAL' if own and own[0][2] else own and own[0][5]+' '+own[0][1] or 'not listed','| before',' '.join(f(x) for x in h if x[0]!=a),'| now',' '.join(f(x)+('' if x[0] in hh else ' NEW') for x in n if x[0]!=a) or 'none')
P
