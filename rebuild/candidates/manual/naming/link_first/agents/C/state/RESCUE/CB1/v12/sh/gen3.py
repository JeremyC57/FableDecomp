import os,glob
L=os.environ['L']; D=L+'/v12/sh/src/'; H=glob.glob(L+'/v12/kt/head_*')[0]+'/rebuild/src/compiled/'
N=dict(l.rstrip('\n').split('\t') for l in open(L+'/v12/sh/names.tsv')); C={v.split('@')[0][3:]:k for k,v in N.items() if v.startswith('??0')}
for a,n in N.items():
    if n.startswith('??_G') or a=='004dc9d2':
        o=C[n.split('@')[0].replace('??_G','').replace('??1','')]; p=glob.glob(H+'*/*/*_%s.cpp'%o)[0][len(H):]
        open(D+a+'.cpp','w').write('// Leaf: %s\n#include "../src/compiled/%s"\n'%(n,p)); print(a,n[:70],'<-',o)
