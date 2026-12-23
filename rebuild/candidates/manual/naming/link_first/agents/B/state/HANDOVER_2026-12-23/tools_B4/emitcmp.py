"""emitcmp.py EMIT.txt [kit ..] : compile each landed emitter of emit.txt once (HEAD text, one at a time) and comdat_cmp its copy with the new home object"""
import os,re,subprocess,sys
S=os.environ['S'];R=S+'/p9_b4/w2';os.environ['FABLE_ROOT']=R;A=sys.argv[1:]
E=[l.split() for l in open(A[0])]; E=[e for e in E if len(A)==1 or e[0] in A[1:]]
src=open(S+'/p9_b4/k10/grade.py').read().split('def one(')[0].replace("K+'/g/%s_%s'%(a,t)","S+'/p9_b4/land/%s'%a"); exec(src)
own={k:{q[0]:q[2] for q in (l.rstrip('\n').split('\t') for l in open(S+'/p9_b4/%s/own.tsv'%k)) if len(q)>2} for k in {e[0] for e in E}}
for k,h,a in E:
    o=S+'/p9_b4/land/%s/%s.obj'%(a,a)
    if not os.path.exists(o): r=g(a,subprocess.run(['git','ls-files','rebuild/src/compiled/*_%s.cpp'%a],capture_output=True,text=True).stdout.strip(),'l')
    n=K+'/f/%s/%s.obj'%(h,h); n=n if os.path.exists(n) else K+'/g/%s_n/%s.obj'%(h,h)
    v=subprocess.run(['python3',LT+'/coordinator/kit/comdat_cmp.py',own[k][h],n,o],capture_output=True,text=True).stdout.strip().split('\n')
    print(k,h,a,v[-1][:160],flush=True)
