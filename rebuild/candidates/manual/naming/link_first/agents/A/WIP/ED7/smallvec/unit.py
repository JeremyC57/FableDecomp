"""unit.py : one file for the functions of one vector, in the order of Fable.exe; every function beside its home"""
import os,sys,subprocess; sys.argv=['x','x','x']; import mk; from mk import *
os.makedirs(K+'u',exist_ok=True)
SW='#define FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE\n'
U={'nav':(NV,8,[('00a7bf70','Clear'),('00a7dad0','~'),('00a7daf0','clear')]),'set':(E8,8,[('0044c160','Clear'),('0044f6a0','~')]),'ev':(EV,32,[('0066c000','Clear'),('0066c150','~')])}
for n,((t,m,ob),N,R) in U.items():
    x=NEED[t]+SW+('#define FABLE_RETAIL_CSMALLVECTOR_PUBLIC_CLEAR\n' if n=='nav' else '')+INC[t]+''.join('template %sCSmallVector<%s, %d>::%s();\n'%('' if f=='~' else 'void ',t,N,{'~':'~CSmallVector'}.get(f,f)) for _,f in R)
    f=K+'u/%s.cpp'%n; o=K+'u/%s.obj'%n; open(f,'w').write(x); os.path.exists(o) and os.remove(o)
    subprocess.run(['python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',f,o],cwd=W,env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1],FABLE_HDR_OVERLAY=K+os.environ.get('HDR','st/rebuild/include')),capture_output=True); F=funcs(o)
    for a,f2 in R:
        leaf={'Clear':'?Clear@?$CSmallVector@%s@@IAEXXZ','clear':'?clear@?$CSmallVector@%s@@QAEXXZ','~':'??1?$CSmallVector@%s@@QAE@XZ'}[f2]%m; print(n,a,f2,Z7.eq(F[leaf][1],F[leaf][2],int(a,16)) or 'EQ','sel',F[leaf][0])
    print('  in the object:',[k[:70] for k in F])
