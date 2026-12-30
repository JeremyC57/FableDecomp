import sys,re,struct,subprocess
B='SCRATCH/lanes/CD2/';N='SCRATCH/lanes/CB3/nc6/tstH/';sys.path[:0]=[B+'x5'];import fn
from capstone import *
from capstone.x86 import *
NM=dict(l.rstrip('\n').split('\t') for l in open(N+'names.tsv'))
src=open(B+'nstl1/th.py').read();i=src.index('def reach(');exec(src[i:src.index('SPEC={}')])
def und(L):
    if not L:return {}
    o=subprocess.run(['llvm-undname']+L,capture_output=True,text=True).stdout.split('\n');r={};k=0
    for a in L:
        while k<len(o) and o[k]!=a:k+=1
        r[a]=o[k+1] if k+1<len(o) else '?'
    return r
def syms(o):
    b=open(o,'rb').read();ps,ns=struct.unpack_from('<II',b,8);st=ps+18*ns;i=0;R=[]
    while i<ns:
        x=b[ps+18*i:ps+18*i+18];nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1');R.append((nm,)+struct.unpack_from('<IhHBB',x,8));i+=1+x[17]
    return R
def own_name(o,r):
    k=re.sub('A0x[0-9a-f]{8}','A0x',NM[r]);return next(y[0] for y in syms(o) if y[2]>0 and re.sub('A0x[0-9a-f]{8}','A0x',y[0])==k)
def info(r):
    o=N+f'obj/n/{r}.obj';nm=own_name(o,r);d,R=fn.fn(o,nm);un=undef(o);own=reach(o,R,un);ext=[u for u in own if u in un]
    cs=Cs(CS_ARCH_X86,CS_MODE_32);cs.detail=True;disp=set()
    for u in [nm]+[u for u in own if u not in un and u[:1] in '?_@' and not u.startswith(('??_7','??_C'))]:
        q=fn.fn(o,u)
        if not q:continue
        for z in cs.disasm(bytes(q[0]),0):
            if z.id in(X86_INS_CALL,X86_INS_JMP) and z.operands[0].type==X86_OP_MEM and z.operands[0].mem.base:disp.add(z.operands[0].mem.disp)
    return ext,sorted(x//4 for x in disp),un,own
if __name__=='__main__':
    for r in sys.argv[1:]:
        e,d,un,own=info(r);print('==',r,len(e),'ext','slots',d);q=und(e)
        for a in e:print('  ',q[a][:210])
