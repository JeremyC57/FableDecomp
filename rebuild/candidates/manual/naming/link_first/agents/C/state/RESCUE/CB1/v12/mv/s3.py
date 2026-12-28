import sys,os,itertools; sys.path.insert(0,os.environ['L']+'/v12/mv'); from d import *
R='return _Fail_Val.Return();'
src=open(V12+'x/00e96660.cpp').read().replace('#define FABLE_RETAIL_NSCRIPT\n','#define FABLE_RETAIL_SCRIPT_RESOURCE_BASE_EXPAND_PASS31\n//PTR\n#define FABLE_RETAIL_NSCRIPT\n',1).split('\n'); leaf=leafof('\n'.join(src))
keys=[i for i,l in enumerate(src) if R in l or 'CreatePhysicalBarrier' in l]; END=max(i for i,l in enumerate(src) if l=='}'); BEG=next(i for i,l in enumerate(src) if 'TRetVoid _Fail_Val' in l)
def mk(S,ptr):
    o=[]
    for i,l in enumerate(src):
        if i in S: o+=['#pragma inline_depth(0)',l.replace(R,'return;'),'#pragma inline_depth()']
        elif i==BEG: o+=[l,'    {']
        elif i==END: o+=['#pragma inline_depth(0)','    }','#pragma inline_depth()',l]
        elif l=='//PTR': o+=['#define TRY_PTR'] if ptr else []
        else: o.append(l)
    return '\n'.join(o)
J=[(ptr,v,tuple(k for k,b in zip(keys,bits) if b)) for ptr in (1,0) for v in (8,9) for bits in itertools.product((1,0),repeat=len(keys))]
out=[]
for z in range(0,len(J),32):
    B=J[z:z+32]
    r=[]
    for v in (8,9):
        C=[(k,j) for k,j in enumerate(B) if j[1]==v]
        if C:
            q=allrun([('w/s3_%d'%k,mk(set(j[2]),j[0]),['/Og-','/d2vol%d'%v],[V12+'inc']) for k,j in C],3)
            for (k,j),x in zip(C,q): out.append((cmp('00e96660',V12+'o/w/s3_%d/x.obj'%k,leaf,0,False) if not isinstance(x[1],str) else 'ERR',j))
    out.sort(key=lambda t:int(str(t[0]).split('difflines')[1]) if 'difflines' in str(t[0]) else (-1 if 'ERR' not in str(t[0]) else 9999)); print(z,out[:4],flush=True)
