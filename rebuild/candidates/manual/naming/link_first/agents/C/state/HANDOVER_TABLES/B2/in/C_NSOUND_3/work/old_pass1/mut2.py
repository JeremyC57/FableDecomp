"""mut2.py ROW..: (compiles nothing: takes the test programs of run7.sh) deliberate errors in the row's own function inside the linked test program (the row's object unchanged, linked once): NPL displacements / constants / conditions spread over the function, those of the stack too (as objmut.py with STACK=1), every store taken out (NOPs; an fstp only pops), every number of a test / and changed. The test has to fail each time. Whole log per row in kk/ROW.log"""
import sys,os,struct,subprocess,re
from pathlib import Path
from capstone import *
from capstone.x86 import *
B='SCRATCH/lanes/CD2/n3/'; W='SCRATCH/lanes/CD2/tree'; NPL=int(os.environ.get('NPL','8'))
sys.path.insert(0,W+'/tools/decomp_pipeline'); os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'; import verify_and_land as V
src=open(B+'objmut.py').read(); ns={}; exec(src[src.index('def find'):src.index('md=Cs')],{'struct':struct},ns); find=ns['find']
NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); env=V.env(); md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; TD=os.environ.get('TD',B+'tests'); OD=os.environ.get('OBJD',B+'obj/n'); T=Path(B+'mut/x'); T.mkdir(parents=True,exist_ok=True)
def run(x,r):
    try: q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=env,timeout=20)
    except subprocess.TimeoutExpired: return False
    return q.returncode==0 and f'_TEST PASS' in q.stdout and 'FAIL' not in q.stdout
for r in sys.argv[1:]:
    x=Path(B+f'rt/p/{r}.exe')   # the program that run7.sh has built and passed
    if not x.exists(): print(r,'NO PROGRAM'); continue
    b=open(f'{OD}/{r}.obj','rb').read(); a,sz,rel=find(b,NM[r]); body=b[a:a+sz]; hole={k+i for k in rel for i in range(4)}
    pat=b''.join(b'.' if i in hole else re.escape(body[i:i+1]) for i in range(sz)); e=x.read_bytes(); hit=[m.start() for m in re.finditer(pat,e,re.S)]
    if len(hit)>1:   # another function of the program has the same bytes: the one that the test runs is the row's
        used=[]
        for q in hit: d=bytearray(e); d[q]=0xCC; (T/f'{r}.m.exe').write_bytes(d); used+=[q]*(not run(T/f'{r}.m.exe',r))
        hit=used
    if len(hit)!=1: print(r,'FUNCTION FOUND',len(hit),'times'); continue
    h=hit[0]
    if not run(x,r): print(r,'UNCHANGED PROGRAM FAILS'); continue
    P=[];Q=[]
    for z in md.disasm(body,0):
        en=z.encoding; esp=any(p.type==X86_OP_MEM and p.mem.base in(X86_REG_ESP,X86_REG_EBP) and p.mem.base==X86_REG_ESP for p in z.operands) or any(p.type==X86_OP_REG and p.reg==X86_REG_ESP for p in z.operands)
        if z.id in(X86_INS_JE,X86_INS_JNE,X86_INS_JAE,X86_INS_JB,X86_INS_JL,X86_INS_JLE,X86_INS_JP) and z.size==2: P.append((z,'turned round',[(z.address,b'x')]))
        elif not(esp and not int(os.environ.get('STACK','1')) or z.id==X86_INS_CALL and z.bytes[0]==0xe8 or z.id==X86_INS_JMP and z.bytes[0]!=0xff):
            if en.disp_offset and en.disp_size in(1,4) and z.address+en.disp_offset not in rel: P.append((z,'displacement',[(z.address+en.disp_offset,4)]))
            elif en.imm_offset and (en.imm_size==1 or en.imm_size==4 and z.address+en.imm_offset not in rel) and z.id not in(X86_INS_RET,): P.append((z,'constant',[(z.address+en.imm_offset,1)]))
        if z.id in(X86_INS_TEST,X86_INS_AND) and en.imm_offset and z.address+en.imm_offset not in rel: Q.append((z,'number changed',[(z.address+en.imm_offset,1)]))
        op=z.operands[0] if z.operands else None
        if op is not None and op.type==X86_OP_MEM and z.id in(X86_INS_MOV,X86_INS_FSTP,X86_INS_FST,X86_INS_FISTP,X86_INS_MOVSS,X86_INS_OR) or z.mnemonic.startswith('rep ') or z.id in(X86_INS_MOVSD,X86_INS_STOSD): Q.append((z,'store gone','store'))
    if len(P)>NPL: P=[P[k] for k in sorted({i*(len(P)-1)//max(1,NPL-1) for i in range(NPL)})]
    ok=0; y=T/f'{r}.m.exe'
    for z,say,ch in P+Q:
        d=bytearray(e); s=h+z.address
        if ch=='store': d[s:s+z.size]=(b'\xdd\xd8' if z.id in(X86_INS_FSTP,X86_INS_FISTP) else b'')+b'\x90'*(z.size-(2 if z.id in(X86_INS_FSTP,X86_INS_FISTP) else 0))
        else:
            for q,v in ch: d[h+q]^=1 if v==b'x' else v
        y.write_bytes(d)
        if run(y,r): print(r,'NOT CAUGHT at +%x'%z.address,say+':',z.mnemonic,z.op_str,flush=True)
        else: ok+=1
    print(r,ok,'of',len(P+Q),'errors caught',flush=True)
    for f in T.glob(r+'.*'): f.unlink()
