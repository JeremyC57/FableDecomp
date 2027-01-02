import os,sys; sys.argv=['x','x','x']; import copies7 as Z7; from lib7 import funcs; W=os.environ['W'].rstrip('/')+'/'; K=os.environ['L']+'/kit_C_CLEAN_2/o/'
import re,glob; SS={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); len(q)>1 and SS.setdefault(q[1],q[0])
for l in open(W+'rebuild/oracles/reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); len(q)>1 and SS.setdefault(q[0],q[1])
import subprocess
for l in subprocess.run(['grep','-rhoP',r'^// Leaf: \K\S+|^#x','--include=*.cpp','-H',W+'rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n'):
    p=l.rsplit('.cpp:',1)
    if len(p)==2: SS.setdefault(p[1],p[0][-8:])
A,B=funcs(K+'head.obj'),funcs(K+'new.obj'); print(len(A),len(B)); print('gone',[k for k in A if k not in B]); print('changed',[k for k in A if k in B and A[k][1:]!=B[k][1:]])
for k in B:
    z=(Z7.eq(B[k][1],B[k][2],int(SS[k],16)) or 'EQ') if k in SS else 'no home'; print('new' if k not in A else 'old',B[k][0],len(B[k][1]),SS.get(k),str(z)[:60],k[:130])
