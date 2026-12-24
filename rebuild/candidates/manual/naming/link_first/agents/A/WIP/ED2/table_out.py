"""table_out.py : $KEEP/CURE_TABLE.tsv for main, from CURE2.tsv: one line per row with holder, pass, worst behaviour of its open pairs; prints the counts"""
import os,sys,collections
sys.path.insert(0,os.environ['KEEP']); sys.argv[1:]=[]
import curetable as C
L=os.environ['L']+'/cure/'; H={}
for l in open(L+'holder.txt'):
    q=l.split()
    if len(q)>1 and len(q[0])==8: H[q[0]]=q[1]
full=int(open(L+'fullpass_lines.txt').read()); X=[l.rstrip('\n').split('\t') for l in open(L+'CURE2.tsv')]; seen={}
for i,q in enumerate(X[1:],2): seen[q[0]]=(i,q)      # a row that was run again: the last line counts
S2=set(open(L+'second.txt').read().split()) if os.path.exists(L+'second.txt') else set()
o=open(os.environ['KEEP']+'/CURE_TABLE.tsv','w'); o.write('row\tholder\tpass\tbehaviour\tresult\tsetting\tpairs_cured\tpairs_not_cured\tother_landed_better\tother_landed_equal\tother_landed_worse\tunlanded_copies_changed\tcured_by\thomes_not_cured\n')
T=collections.Counter(); P=collections.Counter(); B=collections.Counter()
for a,(i,q) in sorted(seen.items(),key=lambda x:(H.get(x[0],'?')!='free',min(C.O_.index(y[2]) for y in C.P[x[0]]),x[0])):
    q=q+['']*(12-len(q)); ps='all' if i<=full or a in S2 or 'not tried' not in q[2] else 'first'; b=C.O_[min(C.O_.index(y[2]) for y in C.P[a])]; h=H.get(a,'?'); r=q[2].split(' (')[0].split(':')[0]
    o.write('\t'.join([a,h,ps,b,q[2][:160],q[1],q[3],q[4],q[5],q[6],q[7],q[8],q[10],q[9]])+'\n'); T[h,r]+=1
    for x in q[10].split('; '):
        if ' by ' in x: B[x.split(' by ')[1].split(':')[0].split(' ')[0]]+=1
    P[h,'cured']+=int(q[3] or 0); P[h,'open']+=int(q[4] or 0)
o.close(); print(len(seen),'rows of',len(C.P)); [print(k,v) for k,v in sorted(T.items())]; print(dict(P)); print('means',dict(B)); print(os.path.getsize(os.environ['KEEP']+'/CURE_TABLE.tsv'),'bytes')
