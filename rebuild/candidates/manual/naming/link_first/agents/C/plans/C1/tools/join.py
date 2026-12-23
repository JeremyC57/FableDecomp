"""join.py: my 4,322 copies x RS4's behaviour and my proven trials -> tmp/join.tsv (function, home, row, my verdict, RS4 behaviour, used, RS4 cause, RS4 method, my causes that select it with trial result)."""
import sys,gzip; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *; import causes
from collections import Counter
T=[l.rstrip('\n').split('\t') for l in open(ME+'/tmp/copies.tsv')]
R={}
for l in gzip.open(ME+'/rs4/COPIES_CAUSES.tsv.gz','rt'):
    p=l.rstrip('\n').split('\t'); R[p[0],p[3]]=p
tr={}
for c in('SPAWNBASE','SCRIPTDTOR','LEVELBASE','STB_NAT','THING_LATE'):
    tr[c]={l.split('\t')[0]:l.split('\t')[1] for l in open(f'{ME}/tmp/trial_{c}.tsv')}
K=Counter(); g=open(ME+'/tmp/join.tsv','w')
for t in T:
    r=R.get((t[0],t[2])); my=';'.join(c+':'+tr[c].get(t[2],'?') for c in tr if causes.C[c]['sel'](t))
    b=r[4] if r else 'ABSENT'; g.write('\t'.join([t[0],t[1],t[2],t[3],b]+(list(r[5:7])+[r[9],r[11]] if r else ['','','',''])+[my])+'\n')
    K[(b,(r[11].split(':')[0] if r else ''),my)]+=1
for k,n in K.most_common(70): print(n,*k,sep=' | ')
