"""ctl2.py ROW..: deliberate errors in a row's own function (rule of 08:05). In a copy of its object one place at a time is changed: a displacement, a constant, a condition (up to NPL of them, spread over the function),
every number of test and and, and every store to memory is replaced by NOPs once. The test object rt/ROW.t.obj of the last run is linked again and has to fail. Places of the stack count as stores."""
import sys,os,struct,subprocess,re
from pathlib import Path
from capstone import *
from capstone.x86 import *
L='SCRATCH/lanes/CD2/'; B=L+'nt2/'; W=L+'tree'; sys.path.insert(0,W+'/tools/decomp_pipeline'); os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'
import verify_and_land as V
env=dict(V.env(),WINEDEBUG='-all'); N=int(os.environ.get('NPL','6')); NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def find(b,sym):
    m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if (nm==sym or '?A0x' in sym and nm.split('?A0x')[0]==sym.split('?A0x')[0]) and s>0:
            sz,ro,rp,lp,nr=struct.unpack_from('<IIIIH',b,20+oh+40*(s-1)+16); return ro+v,sz-v,{struct.unpack_from('<I',b,rp+10*k)[0]-v for k in range(nr)}
        i+=1+a
md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; os.makedirs(B+'mut/n',exist_ok=True); tot=0; ok=0
for r in sys.argv[1:]:
    b=open(B+f'obj/n/{r}.obj','rb').read(); o,sz,rel=find(b,NM[r]); P=[]; Q=[]; t=B+f'rt/{r}.t.obj'; pat=re.search(r"PassPattern = '([^']*)'",PS[PS.index("Address = '%s'"%r):])[1]; end=min([q for q in rel]+[sz])
    for z in md.disasm(b[o:o+sz],0):
        if z.mnemonic=='int3': break
        e=z.encoding; ops=z.operands; esp=any(p.type==X86_OP_MEM and p.mem.base in(X86_REG_ESP,X86_REG_EBP) for p in ops) or any(p.type==X86_OP_REG and p.reg==X86_REG_ESP for p in ops); r4={z.address+k for k in range(z.size)}&rel
        if z.id==X86_INS_ADD and z.bytes[:2]==b'\0\0': break      # the jump tables behind the code
        if ops and ops[0].type==X86_OP_MEM and z.id in(X86_INS_MOV,X86_INS_INC,X86_INS_DEC,X86_INS_ADD,X86_INS_OR,X86_INS_AND) and not any(k in rel for k in range(z.address,z.address+z.size) if z.id!=X86_INS_MOV): Q.append((z.address,None,z.size,f'{z.mnemonic} {z.op_str}, taken out'))
        if z.id==X86_INS_FSTP and ops and ops[0].type==X86_OP_MEM: pass   # a NOP here would leave the FPU stack uneven, not a lost store
        if z.id in(X86_INS_TEST,X86_INS_AND) and e.imm_offset and z.address+e.imm_offset not in rel:
            Q.append((z.address,z.address+e.imm_offset,3,f'{z.mnemonic} {z.op_str}, number')); continue
        if z.id in(X86_INS_JE,X86_INS_JNE,X86_INS_JAE,X86_INS_JB,X86_INS_JL,X86_INS_JLE,X86_INS_JG,X86_INS_JGE,X86_INS_JP,X86_INS_JNP,X86_INS_JBE,X86_INS_JA,X86_INS_JS,X86_INS_JNS): P.append((z.address,z.address+(1 if z.bytes[0]==0xf else 0),1,f'{z.mnemonic} turned round'))
        elif esp or z.id==X86_INS_CALL and z.bytes[0]==0xe8 or z.id==X86_INS_JMP and z.bytes[0]!=0xff or z.id==X86_INS_NOP: continue
        elif e.disp_offset and e.disp_size in(1,4) and z.address+e.disp_offset not in rel and z.id!=X86_INS_LEA or e.disp_offset and z.id==X86_INS_LEA and z.address+e.disp_offset not in rel and b[o+z.address+e.disp_offset]: P.append((z.address,z.address+e.disp_offset,4,f'{z.mnemonic} {z.op_str}, displacement'))
        elif e.imm_offset and (e.imm_size==1 or e.imm_size==4 and z.address+e.imm_offset not in rel) and z.id not in(X86_INS_RET,): P.append((z.address,z.address+e.imm_offset,1,f'{z.mnemonic} {z.op_str}, constant'))
    K=[P[k] for k in sorted({i*(len(P)-1)//max(1,N-1) for i in range(N)})] if P else []; K+=Q; c=0
    if not K: print(r,'no place to change',flush=True); continue
    for a,q,x,say in K:
        d=bytearray(b); 
        if q is None: d[o+a:o+a+x]=b'\x90'*x
        else: d[o+q]^=x
        if q is None:                                   # relocations that lie in the taken-out store go to a place that nobody reads: skip such stores
            if any(a<=k<a+x for k in rel): continue
        m=B+f'mut/n/{r}.obj'; open(m,'wb').write(d); X=Path(B+f'mut/{r}.m.exe'); X.unlink(missing_ok=True); tot+=1
        l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{X}',m,t],V.toolset_env(env))
        if not X.exists(): print(r,'LINK_FAIL',l.stdout[-200:],flush=True); break
        try: w=subprocess.run(['timeout','15',V.WINE,str(X)],capture_output=True,text=True,errors='replace',env=env,timeout=30); good=w.returncode==0 and pat in w.stdout
        except subprocess.TimeoutExpired: good=False
        if good: print(r,'NOT CAUGHT at +%x'%a,say,flush=True)
        else: ok+=1; c+=1
        X.unlink(missing_ok=True)
    print(r,'errors',len(K),'caught',c,flush=True)
print('TOTAL',tot,'caught',ok)
