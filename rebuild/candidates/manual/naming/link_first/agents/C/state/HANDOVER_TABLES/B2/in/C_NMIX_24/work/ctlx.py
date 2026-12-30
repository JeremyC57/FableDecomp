"""ctlx.py ROW..: planted errors in a row's own function. The test is built and linked once with the row's object; in copies of the PROGRAM one place of the function is changed, and the test has to fail.
Places: EVERY store to memory (mov, fst, fstp, movs, stos) is taken out once; EVERY conditional jump is turned round once; every displacement, constant and number of `test` / `and` / `cmp` is changed, up to NPL (12) of them spread over the function.
Left alone: displacements from esp and ebp, targets of calls and jumps, fields with a relocation. Output: a line for each place that no test notices, then the sum."""
import sys,os,re,struct,subprocess,time
from pathlib import Path
from capstone import *
from capstone.x86 import *
B='SCRATCH/lanes/CD2/x24/'; W=B+'../tree'; sys.path[:0]=[W+'/tools/decomp_pipeline']; os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'; import verify_and_land as V
N=int(os.environ.get('NPL','12')); NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); T=B+'rtx/'; os.makedirs(T,exist_ok=True); env=V.env(); PS=open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True
def find(b,sym):
    m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; h=lambda x:re.sub(r'\?A0x[0-9a-f]*@','?A0x@',x)
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,s,t,c,a=struct.unpack_from('<IhHBB',x,8)
        if h(nm)==h(sym) and s>0:
            sz,ro,rp,lp,nr=struct.unpack_from('<IIIIH',b,20+oh+40*(s-1)+16); return b[ro+v:ro+sz],{struct.unpack_from('<I',b,rp+10*k)[0]-v for k in range(nr) if struct.unpack_from('<I',b,rp+10*k)[0]>=v}
        i+=1+a
def run(x,to=6):
    p=subprocess.Popen([V.WINE,x],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,env=env,start_new_session=True)
    try: o=p.communicate(timeout=to)[0]; return p.returncode,o.decode('latin1')
    except subprocess.TimeoutExpired:
        os.killpg(p.pid,9); p.communicate(); return 99,''
tot=ok=0
for r in sys.argv[1:]:
    t0=time.time(); pat=re.search(r"PassPattern = '([^']*)'",PS[PS.index("Address = '%s'"%r):])[1]; o=T+r+'.t.obj'; x=T+r+'.exe'
    for f in(o,x):
        if os.path.exists(f): os.remove(f)
    V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',B+f'tests/{r}.cpp'],env); V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}',B+f'obj/n/{r}.obj',o],V.toolset_env(env))
    if not os.path.exists(x): print(r,'NO PROGRAM',flush=True); continue
    c,rel=find(open(B+f'obj/n/{r}.obj','rb').read(),NM[r]); e=bytearray(open(x,'rb').read()); m=bytearray(c); mask={q+k for q in rel for k in range(4)}
    rx=b''.join(b'.' if i in mask else re.escape(bytes([z])) for i,z in enumerate(m)); H=[z.start() for z in re.finditer(rx,bytes(e),re.S)]
    if len(H)!=1: print(r,'function found',len(H),'times',flush=True); continue
    rc,out=run(x)
    if rc or pat not in out: print(r,'TEST FAILS UNCHANGED',rc,out[-200:],flush=True); continue
    base=H[0]; P=[];Q=[]; z=None; end=0
    ins=list(md.disasm(bytes(c),0))
    for z in ins:
        rl=[q for q in rel if z.address<=q<z.address+z.size]
        if z.id!=X86_INS_LEA and (z.mnemonic in('mov','fstp','fst') and z.operands and z.operands[0].type==X86_OP_MEM or z.mnemonic.split(' ')[-1][:4] in('movs','stos') and z.mnemonic[:3]!='mov' or z.mnemonic.startswith(('rep movs','rep stos')) or z.mnemonic in('movsd','movsb','movsw','stosd','stosb','stosw')):
            Q.append((z.address,(b'\xdd\xd8' if z.mnemonic=='fstp' else b'')+b'\x90'*(z.size-(2 if z.mnemonic=='fstp' else 0)),f'{z.mnemonic} {z.op_str}, store taken out'))
        d=z.encoding; esp=any(p.type==X86_OP_MEM and p.mem.base in(X86_REG_ESP,X86_REG_EBP) for p in z.operands) or any(p.type==X86_OP_REG and p.reg==X86_REG_ESP for p in z.operands)
        g=z.group(CS_GRP_JUMP)
        if g and z.mnemonic!='jmp':
            y=bytearray(z.bytes); k=0 if z.size==2 else 1; y[k]^=1; Q.append((z.address,bytes(y),f'{z.mnemonic} turned round')) if z.mnemonic not in('jecxz','loop') else 0
        elif g or z.id in(X86_INS_CALL,X86_INS_RET) and not d.disp_offset: continue
        else:
            if d.disp_offset and not esp and z.address+d.disp_offset not in rel: P.append((z.address+d.disp_offset,bytes([c[z.address+d.disp_offset]^4]),f'{z.mnemonic} {z.op_str}, displacement, {d.disp_size} byte',z.address))
            if d.imm_offset and z.address+d.imm_offset not in rel and not(esp and z.mnemonic in('add','sub')): P.append((z.address+d.imm_offset,bytes([c[z.address+d.imm_offset]^1]),f'{z.mnemonic} {z.op_str}, constant',z.address))
    if P: Q+=[(p[0],p[1],p[2]) for p in (P[k] for k in sorted({i*(len(P)-1)//max(1,N-1) for i in range(N)}))]
    n=k=0
    for a,y,say in Q:
        d=bytearray(e); d[base+a:base+a+len(y)]=y; f=T+r+'.m.exe'; open(f,'wb').write(d); rc,out=run(f); n+=1
        if rc==0 and pat in out: print(r,'NOT CAUGHT at +%x'%a,say,flush=True)
        else: k+=1
    tot+=n; ok+=k; print(r,k,'of',n,'errors noticed','%.0f s'%(time.time()-t0),flush=True)
    for f in(o,x,T+r+'.m.exe'):
        if os.path.exists(f): os.remove(f)
print(ok,'of',tot,'errors noticed; CTLXDONE')
