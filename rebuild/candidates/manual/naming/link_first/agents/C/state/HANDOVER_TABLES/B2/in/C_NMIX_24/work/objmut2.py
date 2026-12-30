"""objmut2.py [ROW..]: deliberate errors in a row's own function: in a copy of its object one place is changed (a displacement, a small constant, a condition), the row's test has to fail.
Up to N places a row, spread over the function; places on the stack and relocated fields are left alone."""
import sys,os,struct,subprocess
from capstone import *
from capstone.x86 import *
B='SCRATCH/lanes/CD2/x24/'; N=int(os.environ.get('NPL','3')); NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); R=sys.argv[1:] or open(B+'rows.txt').read().split()
def find(b,sym):
    m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if nm==sym and s>0:
            sz,ro,rp,lp,nr=struct.unpack_from('<IIIIH',b,20+oh+40*(s-1)+16); return ro+v,sz-v,{struct.unpack_from('<I',b,rp+10*k)[0]-v for k in range(nr)}
        i+=1+a
md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; os.makedirs(B+'mut2/n',exist_ok=True); tot=ok=0; miss=[]
for r in R:
    b=open(B+f'obj/n/{r}.obj','rb').read(); o,sz,rel=find(b,NM[r]); P=[]; Q=[]
    for z in md.disasm(b[o:o+sz],0):
        if z.mnemonic in('mov','fstp','fst') and z.operands and z.operands[0].type==X86_OP_MEM and not (z.mnemonic[0]=='f' and any(z.address<=x<z.address+z.size for x in rel)): Q.append((z.address,z.size,f'{z.mnemonic} {z.op_str}, store taken out'))
        e=z.encoding; esp=any(p.type==X86_OP_MEM and p.mem.base in(X86_REG_ESP,X86_REG_EBP) for p in z.operands) or any(p.type==X86_OP_REG and p.reg==X86_REG_ESP for p in z.operands)
        if z.id in(X86_INS_JE,X86_INS_JNE,X86_INS_JAE,X86_INS_JB,X86_INS_JL,X86_INS_JLE,X86_INS_JP) and z.size==2: P.append((z.address,z.address,1,f'{z.mnemonic} turned round'))
        elif (esp and not os.environ.get('STACK')) or z.id in(X86_INS_CALL,) and z.bytes[0]==0xe8 or z.id==X86_INS_JMP and z.bytes[0]!=0xff: continue
        elif e.disp_offset and e.disp_size==1 and z.address+e.disp_offset not in rel: P.append((z.address,z.address+e.disp_offset,4,f'{z.mnemonic} {z.op_str}, displacement'))
        elif e.disp_offset and e.disp_size==4 and z.address+e.disp_offset not in rel: P.append((z.address,z.address+e.disp_offset,4,f'{z.mnemonic} {z.op_str}, displacement'))
        elif e.imm_offset and (e.imm_size==1 or e.imm_size==4 and z.address+e.imm_offset not in rel) and z.id not in(X86_INS_RET,): P.append((z.address,z.address+e.imm_offset,1,f'{z.mnemonic} {z.op_str}, constant'))
    if not P and not Q: print(r,'no place to change'); miss.append(r); continue
    V=[P[k] for k in sorted({i*(len(P)-1)//max(1,N-1) for i in range(N)})] if P else []
    M=int(os.environ.get('NST','0')); V+=[(Q[k][0],None,Q[k][1],Q[k][2]) for k in sorted({i*(len(Q)-1)//max(1,M-1) for i in range(M)})] if Q and M else []
    for a,q,x,say in V:
        d=bytearray(b)
        if q is None: d[o+a:o+a+x]=(b'\xdd\xd8'+b'\x90'*(x-2) if say.startswith('fstp') else b'\xeb'+bytes([x-2])+b[o+a+2:o+a+x])
        else: d[o+q]^=x
        open(B+f'mut2/n/{r}.obj','wb').write(d); tot+=1
        try: t=subprocess.run(['bash',B+'run7.sh',r],capture_output=True,text=True,timeout=90,env=dict(os.environ,OBJD=B+'mut2/n')).stdout
        except subprocess.TimeoutExpired: t='FAIL timeout'
        if ' PASS' in t and 'FAIL' not in t: print(r,'NOT CAUGHT at +%x'%a,say,flush=True)
        else: ok+=1
print(ok,'of',tot,'errors caught; rows',len(R),'without a place',len(miss))
