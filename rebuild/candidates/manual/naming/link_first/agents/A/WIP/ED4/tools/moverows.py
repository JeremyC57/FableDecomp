"""moverows.py FROM KITFROM TO KITTO ADDR... : moves rows with their KIT and HAND lines from one calls kit folder to another"""
import sys,os
f,kf,t,kt=sys.argv[1:5]; A=sys.argv[5:]; K=os.environ['KEEP']+'/'; rd=lambda p:open(p).read().rstrip('\n').split('\n'); wr=lambda p,L:open(p,'w').write('\n'.join(L)+'\n')
R=rd(K+f+'/rows.txt'); wr(K+f+'/rows.txt',[r for r in R if r not in A]); wr(K+t+'/rows.txt',rd(K+t+'/rows.txt')+[a for a in A if a in R])
G=rd(K+f+'/groups.txt'); wr(K+f+'/groups.txt',[l for l in G if l.split()[0] not in A]); wr(K+t+'/groups.txt',rd(K+t+'/groups.txt')+[l for l in G if l.split()[0] in A])
H=rd(K+f+'/HAND.tsv'); wr(K+f+'/HAND.tsv',[l for l in H if l.split('\t')[0] not in A]); wr(K+t+'/HAND.tsv',rd(K+t+'/HAND.tsv')+[l for l in H if l.split('\t')[0] in A])
a=rd(K+f+'/'+kf+'.tsv'); b=rd(K+t+'/'+kt+'.tsv'); o=[a[0]]; B={(q[0],q[2],q[5]):q for q in (l.split('\t') for l in b[1:])}
for l in a[1:]:
    q=l.split('\t'); own=q[6].split(','); m=[x for x in own if x in A]; s=[x for x in own if x not in A]
    if s: o.append('\t'.join(q[:6]+[','.join(s)]+q[7:]))
    if m:
        k=(q[0],q[2],q[5])
        if k in B: B[k][6]=','.join(sorted(set(B[k][6].split(','))|set(m)))
        else: B[k]=q[:6]+[','.join(m)]+q[7:]
wr(K+f+'/'+kf+'.tsv',o); wr(K+t+'/'+kt+'.tsv',[b[0]]+['\t'.join(q) for q in B.values()]); print(len(rd(K+f+'/rows.txt')),len(rd(K+t+'/rows.txt')))
