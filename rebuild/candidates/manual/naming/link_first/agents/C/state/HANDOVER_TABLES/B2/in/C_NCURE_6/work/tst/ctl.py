"""ctl.py ROW..: errors planted in the machine code of the row's own function inside the linked test: every conditional jump turned round, every store replaced by NOPs,
displacements of fields, numbers of cmp test and add sub push mov. At most MAXN a function, spread evenly over each kind. Each has to be noticed by the test."""
import sys,os,re,subprocess,struct
from pathlib import Path
R=sys.argv[1:];sys.argv=['x']
import tg
from capstone import *
from capstone.x86 import *
sys.path.insert(0,'SCRATCH/wt_cb3_t/tools/decomp_pipeline');import verify_and_land as V
MAXN=int(os.environ.get('MAXN','60'));E=V.env();E['WINEDLLOVERRIDES']='winedbg.exe=d';E['WINEDEBUG']='-all'
os.makedirs(tg.N+'ctl',exist_ok=True)
def exe(r):
    s=open(tg.N+f'tests/{r}.cpp').read();
    if r in('005cacb9','0066a1e0','008099b0'):
        import objl;tg.tabs();s=objl.src(r)                                                          # the row's own object in place of its source
    T=Path(tg.N+'rt');q=tg.run(r,s);assert 'FAIL' not in q,q[:300]
    o=T/(r+'.r.obj');x=T/(r+'.m.exe');m=T/(r+'.map');[p.unlink(missing_ok=True) for p in(x,m)];inc='#include "%s.cpp"'%r in s
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{x}','/map:'+V.wpath(m)]+([] if inc else [f'{tg.OD}/{r}.obj'])+[str(o)],V.toolset_env(V.env()))
    assert x.exists(),l.stdout[-800:]
    return x,m,inc
def place(r,m,inc):
    n=re.sub('A0x[0-9a-f]{8}','A0x',tg.NM[r]);t=m.read_text(errors='replace');F=[]
    for l in t.split('\n'):
        q=l.split()
        if len(q)>3 and re.fullmatch('[0-9a-f]{4}:[0-9a-f]{8}',q[0]) and re.fullmatch('[0-9a-f]{8}',q[2]):F.append((int(q[2],16),q[1]))
    F.sort();a=next(v for v,s in F if re.sub('A0x[0-9a-f]{8}','A0x',s)==n);e=min([v for v,_ in F if v>a]+[a+40000])
    return a,e
def off(b,va):
    pe=struct.unpack_from('<I',b,60)[0];k=struct.unpack_from('<H',b,pe+6)[0];o=pe+24+struct.unpack_from('<H',b,pe+20)[0]
    for i in range(k):
        vs,v,rs,rp=struct.unpack_from('<IIII',b,o+40*i+8)
        if v<=va-0x400000<v+rs:return rp+va-0x400000-v
def muts(code,base):
    cs=Cs(CS_ARCH_X86,CS_MODE_32);cs.detail=True;J=[];S=[];K=[];X=[]
    for z in cs.disasm(code,base):
        a=z.address-base;e=z.encoding
        if z.mnemonic[0]=='j' and z.mnemonic not in('jmp','jecxz'):J.append((a,'jump '+z.mnemonic,[(a+(1 if code[a]==0x0f else 0),code[a+(1 if code[a]==0x0f else 0)]^1)]));continue
        if z.id==X86_INS_CALL and z.operands[0].type==X86_OP_MEM and z.operands[0].mem.base and z.operands[0].mem.disp in(0,4):S.append((a,'last %s %s'%(z.mnemonic,z.op_str),[(a+i,0x90) for i in range(z.size)]))
        if z.id in(X86_INS_CALL,X86_INS_JMP,X86_INS_RET,X86_INS_LEAVE,X86_INS_NOP,X86_INS_INT3):continue
        ops=z.operands;esp=any(p.type==X86_OP_REG and p.reg==X86_REG_ESP for p in ops)
        if esp:continue
        st=ops and ops[0].type==X86_OP_MEM and z.mnemonic in('mov','fstp','fst','fistp','and','or','inc','dec','add','sub','movss')
        if st:S.append((a,'store %s %s'%(z.mnemonic,z.op_str),[(a+i,0x90) for i in range(z.size)]) if z.mnemonic!='fstp' else (a,'store fstp '+z.op_str,None))
        im=[(e.imm_offset,e.imm_size)] if e.imm_offset else []
        for o,n in im:
            v=int.from_bytes(code[a+o:a+o+n],'little')
            if n==4 and 0x400000<=v<0x500000:continue                                                    # an address
            K.append((a,'number %s %s'%(z.mnemonic,z.op_str),[(a+o,code[a+o]^(1 if z.mnemonic not in('shl','sar','shr') else 1))]))
        if e.disp_offset:
            v=int.from_bytes(code[a+e.disp_offset:a+e.disp_offset+e.disp_size],'little')
            mem=[p.mem for p in ops if p.type==X86_OP_MEM]
            if (e.disp_size==4 and 0x400000<=v<0x500000) or not mem or mem[0].base in(X86_REG_ESP,X86_REG_EBP):continue
            X.append((a,'field %s %s'%(z.mnemonic,z.op_str),[(a+e.disp_offset,code[a+e.disp_offset]^4)]))
    S=[q for q in S if q[2]]
    def pick(L,n):return L if len(L)<=n else [L[i*(len(L)-1)//(n-1)] for i in range(n)]
    n=MAXN//4;return pick(J,n)+S+pick(K,n)+pick(X,n),(len(J),len(S),len(K),len(X))
def go(r):
    x,m,inc=exe(r);b=x.read_bytes();a,e=place(r,m,inc);o=off(b,a);code=b[o:o+e-a]
    M,full=muts(code,a);ok=0;miss=[];y=x.with_suffix('.c.exe')
    for at,say,ch in M:
        d=bytearray(b)
        for i,v in ch:d[o+i]=v
        y.write_bytes(d)
        try:q=subprocess.run([V.WINE,str(y)],capture_output=True,text=True,errors='replace',env=E,timeout=8);good=q.returncode==0 and 'FAIL' not in q.stdout and re.search(tg.pat(r),q.stdout)
        except subprocess.TimeoutExpired:good=False
        if good:miss.append('+%x %s'%(at,say))
        else:ok+=1
    print(r,'size',e-a,'places jumps/stores/numbers/fields',*full,'| planted',len(M),'noticed',ok,'| not noticed:',miss or 'none',flush=True)
for r in R:
    try:go(r)
    except Exception as z:print(r,'ERROR',repr(z)[:300],flush=True)
print('CTLDONE')
