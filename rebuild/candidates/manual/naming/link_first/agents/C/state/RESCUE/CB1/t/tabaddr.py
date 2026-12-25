# tabaddr.py FOLDER: every class table symbol that the own function of an object refers to, with the address Fable.exe has there; writes FOLDER/tabs.tsv
import os,sys,re,collections
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
from neqx import read
D=sys.argv[1]; SS={}; R=collections.defaultdict(lambda:collections.defaultdict(list)); allt=collections.defaultdict(list)
for l in open(W+'/rebuild/oracles/self_symbols.tsv'): q=l.split('\t'); SS.setdefault(q[0],q[1])
for a in open(D+'/all.lst').read().split():
    S,Y=read(D+'/obj/%s.obj'%a); m=re.search(r'^// Leaf: *(\S+)',open(D+'/src/%s.cpp'%a,encoding='latin-1').read(),re.M); lf=m[1] if m else SS.get(a,'?')
    for y in Y:
        if y[2]>0 and y[0].startswith('??_7'): allt[y[0]].append(a)
    e=[y for y in Y if y[0]==lf and y[2]>0]
    if not e: print(a,'NOLEAF',lf); continue
    y=e[0]
    for k,sn,ty in S[y[2]][2]:
        k-=y[1]
        if k>=0 and sn.startswith('??_7'): R[sn]['%08x'%dw(int(a,16)+k)].append(a)
o=open(D+'/tabs.tsv','w')
for sn in sorted(set(R)|set(allt)):
    print(sn,{k:len(v) for k,v in R[sn].items()} or 'NO REFERENCE in own functions','defined in',' '.join(allt[sn])[:90])
    for k in R[sn]: o.write(sn+'\t'+k+'\n')
