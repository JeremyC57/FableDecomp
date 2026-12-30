"""ctl3.py ROW..: deliberate errors in a row's own function (rule of 08:05), made in the linked test program: rt/ROW.exe holds the row's object, its function is found by its bytes (relocated fields left out).
One place at a time is changed: a displacement, a constant, a condition (up to NPL of them, spread over the function), every number of test and and; and every store to memory is replaced by NOPs once.
Nothing is compiled or linked. A changed program has to end without its PASS line."""
import sys,os,struct,subprocess,re
from capstone import *
from capstone.x86 import *
L='SCRATCH/lanes/CD2/'; B=L+'nt2/'; W=L+'tree'; sys.path.insert(0,W+'/tools/decomp_pipeline')
import verify_and_land as V
env=dict(V.env(),WINEDEBUG='-all'); N=int(os.environ.get('NPL','6')); NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def find(b,sym):
    m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if (nm==sym or '?A0x' in sym and nm.split('?A0x')[0]==sym.split('?A0x')[0]) and s>0:
            sz,ro,rp,lp,nr=struct.unpack_from('<IIIIH',b,20+oh+40*(s-1)+16); return b[ro+v:ro+sz],{struct.unpack_from('<I',b,rp+10*k)[0]-v for k in range(nr)}
        i+=1+a
md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; os.makedirs(B+'mut',exist_ok=True); tot=ok=0
def NUM(v):
    """another number for test and and: the lowest bit moves up by one place (down when it is the top one); 0 becomes 0x5b"""
    n=int.from_bytes(v,'little'); lo=n&-n
    if not n: return bytes([0x5b])+v[1:]
    m=n^lo|(lo<<1 if lo<<1<1<<8*len(v) else lo>>1)
    if m==n or lo==0x80 and len(v)==1: m=n^lo|lo>>1
    return m.to_bytes(len(v),'little')
def run(x):
    try: w=subprocess.run(['timeout','15',V.WINE,x],capture_output=True,text=True,errors='replace',env=env,timeout=30); return w.returncode==0 and pat in w.stdout
    except subprocess.TimeoutExpired: return False
for r in sys.argv[1:]:
    b,rel=find(open(B+f'obj/n/{r}.obj','rb').read(),NM[r]); X=open(B+f'rt/{r}.exe','rb').read(); pat=re.search(r"PassPattern = '([^']*)'",PS[PS.index("Address = '%s'"%r):])[1]
    rx=b''; i=0
    while i<len(b):
        if i in rel: rx+=b'.{4}'; i+=4
        else: rx+=re.escape(b[i:i+1]); i+=1
    h=[m.start() for m in re.finditer(rx,X,re.S)]
    if len(h)>1:   # the same bytes stand more than once: the row's object is linked first, so its own function is the first thing in .text; only this place is changed
        pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]; T0=next(struct.unpack_from('<I',X,so+40*k+20)[0] for k in range(struct.unpack_from('<H',X,pe+6)[0]) if X[so+40*k:so+40*k+5]==b'.text')
        print(r,'same bytes in',len(h),'places,','only the own one, first in .text, is changed' if T0 in h else 'OWN PLACE NOT FOUND',flush=True)
        if T0 not in h: continue
        h=[T0]
    if not h: print(r,'NOT FOUND in the program',flush=True); continue
    if not run(B+f'rt/{r}.exe'): print(r,'the program itself fails',flush=True); continue
    P=[];Q=[]
    for z in md.disasm(b,0):
        if z.mnemonic=='int3' or z.id==X86_INS_ADD and z.bytes[:2]==b'\0\0': break
        e=z.encoding; ops=z.operands; esp=any(p.type==X86_OP_MEM and p.mem.base in(X86_REG_ESP,X86_REG_EBP) for p in ops) or any(p.type==X86_OP_REG and p.reg==X86_REG_ESP for p in ops)
        if ops and ops[0].type==X86_OP_MEM and z.id in(X86_INS_MOV,X86_INS_INC,X86_INS_DEC,X86_INS_ADD,X86_INS_OR,X86_INS_AND): Q.append((z.address,None,z.size,f'{z.mnemonic} {z.op_str}, taken out'))
        if z.id in(X86_INS_TEST,X86_INS_AND) and e.imm_offset and z.address+e.imm_offset not in rel: Q.append((z.address,z.address+e.imm_offset,NUM(b[z.address+e.imm_offset:z.address+e.imm_offset+e.imm_size]),f'{z.mnemonic} {z.op_str}, number')); continue
        if z.id in(X86_INS_JE,X86_INS_JNE,X86_INS_JAE,X86_INS_JB,X86_INS_JL,X86_INS_JLE,X86_INS_JG,X86_INS_JGE,X86_INS_JP,X86_INS_JNP,X86_INS_JBE,X86_INS_JA,X86_INS_JS,X86_INS_JNS): P.append((z.address,z.address+(1 if z.bytes[0]==0xf else 0),1,f'{z.mnemonic} turned round'))
        elif esp or z.id==X86_INS_CALL and z.bytes[0]==0xe8 or z.id==X86_INS_JMP and z.bytes[0]!=0xff or z.id==X86_INS_NOP: continue
        elif e.disp_offset and e.disp_size in(1,4) and z.address+e.disp_offset not in rel and not(z.id==X86_INS_LEA and not b[z.address+e.disp_offset]): P.append((z.address,z.address+e.disp_offset,4,f'{z.mnemonic} {z.op_str}, displacement'))
        elif e.imm_offset and (e.imm_size==1 or e.imm_size==4 and z.address+e.imm_offset not in rel) and z.id not in(X86_INS_RET,): P.append((z.address,z.address+e.imm_offset,1,f'{z.mnemonic} {z.op_str}, constant'))
    K=[P[k] for k in sorted({i*(len(P)-1)//max(1,N-1) for i in range(N)})] if P else []; K+=Q; c=0
    if not K:   # nothing but calls, jumps and ret: the first instruction becomes int3
        ret=next(m.start() for m in re.finditer(b'\xc3\xcc\xcc',X) if m.start()>=0x400)   # a bare ret somewhere in the program: a changed call or jump goes there and nothing is done
        for z in md.disasm(b,0):
            e=z.encoding
            if z.mnemonic=='int3': break
            if z.bytes[0] in(0xe8,0xe9): K.append((z.address,z.address+1,struct.pack('<i',ret-(h[0]+z.address+5)),f'{z.mnemonic}, goes to a bare ret'))
            elif z.id==X86_INS_RET and e.imm_offset: K.append((z.address,z.address+e.imm_offset,4,f'{z.mnemonic} {z.op_str}, number'))
            elif e.disp_offset and z.address+e.disp_offset not in rel: K.append((z.address,z.address+e.disp_offset,12,f'{z.mnemonic} {z.op_str}, displacement'))
        K.append((0,0,b[0]^0xcc,'int3 in place of the first byte')); print(r,'no offset (esp left out), constant, condition or store: int3, and what else there is:',[k[3] for k in K],flush=True)
    for a,q,x,say in K:
        d=bytearray(X)
        for s in h:
            if q is None: d[s+a:s+a+x]=b'\x90'*x
            elif isinstance(x,bytes): d[s+q:s+q+len(x)]=x
            else: d[s+q]^=x
        m=B+f'mut/{r}.m.exe'; open(m,'wb').write(d); tot+=1
        if run(m): print(r,'NOT CAUGHT at +%x'%a,say,flush=True)
        else: ok+=1; c+=1
    os.remove(m); print(r,'errors',len(K),'caught',c,flush=True)
print('TOTAL',tot,'caught',ok)
