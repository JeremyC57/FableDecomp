"""mut.py ROW FUNC.. : the test of ROW against its object with one instruction changed at a time (every jump turned, every number changed, every place moved, every call left out); the test is compiled once"""
import sys,os; A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import capstone,subprocess,shutil; from capstone import x86
from pathlib import Path
T0=os.path.abspath(os.environ['T0D']); a=A[0]; os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
wk=Path(T0+'/mw%d'%os.getpid()); wk.mkdir(); V.use_toolset(C()[a].get('Compiler','')); cap=[]; rt=V.run_tool
def keep(x,ar,en):
    r=rt(x,ar,en)
    if 'link' in str(x).lower(): cap.append((x,ar,en))
    return r
V.run_tool=keep; p=T0+'/on/%s.obj'%a; mo=wk/'m.obj'; shutil.copy(p,mo); t=T0+'/rebuild/tests/'+C()[a]['TestSource']; (wk/(a+'.cpp')).write_text(V.vc71(open(W+'rebuild/src/compiled/'+C()[a]['Source'],encoding='utf-8',errors='replace').read()),encoding='utf-8')
print('unchanged',V.behaviour_of(open(t).read(),a,C()[a]['PassPattern'],wk,V.env(),mo),flush=True); x0,L,en=cap[-1]; exe=Path([x[5:] for x in L if x.startswith('/out:')][0])
sr=V.subprocess.run; runs=[]
def run():
    exe.unlink(missing_ok=True); r=rt(x0,L,en)
    if not exe.exists(): return 'NO LINK'
    try: q=sr(RUN+[str(exe)],capture_output=True,text=True,errors='replace',stdin=subprocess.DEVNULL,env=en2,timeout=25)
    except subprocess.TimeoutExpired: return 'rejected (no end)'
    return 'pass' if C()[a]['PassPattern'] in (q.stdout or '') and q.returncode==0 else 'rejected'
import inspect; print(inspect.getsource(V.behaviour_of)[:2200] if 'SHOW' in os.environ else '')
RUN=[V.WINE] if V.WINE else []; en2=V.env()
md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; b=open(p,'rb').read(); o=Ob(p); cn=collections.Counter()
print('runner',run(),flush=True)
if 'ONLY' in os.environ: shutil.rmtree(wk); sys.exit()
out=open(T0+'/var_%s.tsv'%a,'w')
for w in A[1:]:
    n=[x for x in o.fn if w in x][0]; d,R,sc,v=o.code(n); k=20+40*(sc-1); base=struct.unpack_from('<I',b,k+20)[0]+v; rel={x for y,_,_ in R for x in range(y,y+4)}
    for i in md.disasm(d,0):
        esp=i.operands and i.operands[0].type==x86.X86_OP_REG and i.reg_name(i.operands[0].reg)=='esp'; M=None
        if i.bytes[0]&0xf0==0x70: M=('jump turned round',i.address,bytes([i.bytes[0]^1]))
        elif i.bytes[0]==0x0f and i.bytes[1]&0xf0==0x80: M=('jump turned round',i.address+1,bytes([i.bytes[1]^1]))
        elif i.mnemonic=='call' and not esp: M=('call left out',i.address,b'\x90'*i.size)
        elif i.imm_offset and not esp and i.mnemonic!='ret' and i.address+i.imm_offset not in rel: M=('number changed by 1',i.address+i.imm_offset,bytes([i.bytes[i.imm_offset]^1]))
        elif i.disp_offset and i.address+i.disp_offset not in rel and '[esp' not in i.op_str and '[ebp' not in i.op_str: M=('place 4 further',i.address+i.disp_offset,bytes([(i.bytes[i.disp_offset]+4)&255]))
        if not M: continue
        x=bytearray(b); x[base+M[1]:base+M[1]+len(M[2])]=M[2]; open(mo,'wb').write(x); r=run(); cn[w,r]+=1; out.write('\t'.join((a,n[:60],'%x'%i.address,i.mnemonic+' '+i.op_str,M[0],r))+'\n'); out.flush()
shutil.rmtree(wk); print(dict(cn))
