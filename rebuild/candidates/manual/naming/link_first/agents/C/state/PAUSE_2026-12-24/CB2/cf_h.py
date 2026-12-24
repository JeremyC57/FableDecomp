import os,sys,re
L=os.environ['L']; src=open(L+'/tools/intra.py').read(); i=src.index('def syms'); j=src.index('\n',src.index('out[n]= sel.get')); 
import struct,glob,collections
exec(src[i:j+1]+'    return out\n')
D=L+'/cfcmp/'; rows=open(L+'/cf_all.txt').read().split(); H={a:syms(D+a+'.head.obj') for a in rows}; N={a:syms(D+a+'.new.obj') for a in rows}
for l in os.popen('python3 $L/tools/intra.py $L/cfcmp $L/cf_all.txt'):
    if not l.startswith('TWICE'): continue
    s=l.split()[1]; print(s[:80],'NEW',{a:N[a][s] for a in rows if s in N[a]},'HEAD',{a:H[a][s] for a in rows if s in H[a]})
