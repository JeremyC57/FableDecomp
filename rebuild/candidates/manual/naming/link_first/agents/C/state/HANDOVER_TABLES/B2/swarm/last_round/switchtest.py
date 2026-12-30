# switchtest: a row with and without an inline switch, all functions of the object compared (run in names1d after "source ./e8.sh"; list P in the text)
import sys,glob,shutil,os,re; sys.path.insert(0,'.')
from grade import *; from copyhome import *; import copyhome as C
k=lambda v:(v[0],[(x[0],x[1],x[2]) for x in v[1]])
P=[l.split() for l in '''008b2c60 STLP_MAP_FORCEINLINE_DTOR
008b2cf0 STLP_MAP_FORCEINLINE_DTOR
008b2d80 STLP_MAP_FORCEINLINE_DTOR
0098dbe0 STLP_MAP_FORCEINLINE_DTOR
009ac200 STLP_MAP_FORCEINLINE_DTOR
009b02e0 STLP_MAP_FORCEINLINE_DTOR
009b6f80 STLP_MAP_FORCEINLINE_DTOR
009d4710 STLP_MAP_FORCEINLINE_DTOR
008ee790 STLP_TREE_CONSTFIND_TEMPLATE_NOINLINE
0090b8e0 STLP_LIST_REMOVE_NOINLINE
009ab2f0 CCHARSTRING_FORCEINLINE_LESS
009d40b0 CCHARSTRING_FORCEINLINE_LESS'''.split('\n')]
shutil.copytree('w/C_ONE_10/rebuild','t_var/sw/rebuild')
for a,m in P:
    f=glob.glob('t_var/sw/rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; t=open(f,encoding='latin1',newline='').read(); u,n=re.subn(r'(?m)^#define FABLE_RETAIL_%s\r?\n'%m,'',t); assert n==1,(a,n); open(f,'w',encoding='latin1',newline='').write(u)
R=[a for a,m in P]; A=new('w/C_ONE_10',R); B=new('t_var/sw',R)
for a,m in P:
    x,y=C.fns(A[a]),C.fns(B[a]); d=[(n[:50],len(x[n][0]) if n in x else None,len(y[n][0]) if n in y else None) for n in sorted(set(x)|set(y)) if n not in x or n not in y or k(x[n])!=k(y[n])]
    print(a,m,len(x),len(y),B[a].get('err') or '','DIFFER' if d else 'NO EFFECT',d[:2])
