"""rt.py KIT OBJDIR [ROW...]: tests of in/KIT on the objects: plain, operator delete filling the block with 0xDD is not needed where the test has its own; without the object; each conditional jump of the own function turned round"""
import sys,os,subprocess,shutil,re
from pathlib import Path
S=os.environ["S"]; L=S+"/lanes/CD2/"; H=os.environ["T"]; os.environ.update(FABLE_ROOT=H,W=H,FABLE_REPO=H); os.chdir(H); K,OD=sys.argv[1:3]; OD=os.path.abspath(OD); only=sys.argv[3:]; I=os.environ["X"]+"/tt/"
sys.path[:0]=[H+'/tools/decomp_pipeline',S+"/lanes/CB3/in/C_NEWROWS_1/control"]; sys.argv=['x']; sys.dont_write_bytecode=True
from capstone import *
import verify_and_land as V, fill_bytes as F; e=V.env(); T=Path(os.environ["X"]+"/rt_"+str(os.getpid())); shutil.rmtree(T,ignore_errors=True); T.mkdir(); bad=0
PAT={a:p for a,p in re.findall(r"Address = '(\w{8})'.*?PassPattern = '([^']*)'",open(H+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S)}
def run(objs):
    x=T/'x.exe'; x.unlink(missing_ok=True); lk=subprocess.run([V.WINE,str(V.VC/'bin'/'link.exe')]+V.tool_args(['/nologo',f'/out:{x}']+[str(o) for o in objs]),capture_output=True,text=True,errors='replace',env=V.toolset_env(e),stdin=subprocess.DEVNULL)
    if not x.exists(): return 'NO EXE',lk.stdout
    try: q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=e,timeout=15,stdin=subprocess.DEVNULL)
    except subprocess.TimeoutExpired: return 'TIMEOUT',''
    return ('PASS' if q.returncode==0 and re.search(PAT[r],q.stdout) else 'FAIL exit %d'%(q.returncode&0xffffffff)),q.stdout+q.stderr
for f in sorted(os.listdir(I+'tests')):
    r=f[:8]
    if only and r not in only: continue
    p=T/(r+'.t.cpp'); p.write_text(open(I+'tests/'+f).read()); t=T/(r+'.t.obj'); c=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{t}',str(p)],e)
    if not t.exists(): print(r,'DOES NOT COMPILE',[x for x in c.stdout.split('\n') if 'error' in x][:4]); bad+=1; continue
    o=OD+'/'+r+'.obj'; a,x=run([o,t]); b,_=run([t]); print(r,a,'| without the object',b,flush=True)
    if a!='PASS': print('   ',x[:900]); bad+=1; continue
    if os.environ.get('NOCTL'): continue
    lf=re.search(r'^// Leaf: *(\S+)',open(I+'src/'+f).read(),re.M)[1]; d,sec,sy=F.read(o); h=sec[[x[2] for x in sy.values() if x[0]==lf and x[2]>0][0]-1]; c=d[h[4]:h[4]+h[3]]; J=[]
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c,0):
        if i.mnemonic[0]=='j' and i.mnemonic!='jmp': J.append(('jump',i,h[4]+i.address+(1 if c[i.address]==0x0f else 0),1))
        elif i.mnemonic=='mov' and i.bytes[0] in(0x89,0x88) and i.bytes[1]>>6==1 and '[esp' not in i.op_str and '[ebp' not in i.op_str: J.append(('store',i,h[4]+i.address+2,4))
    if not any(x[0]=='store' for x in J) or len(J)<3:
        md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; ks={__import__('struct').unpack_from('<I',d,h[5]+10*k)[0] for k in range(h[7])}
        for i in md.disasm(c,0):
            if i.disp_offset and '[esp' not in i.op_str and i.address+i.disp_offset not in ks: J.append(('field',i,h[4]+i.address+i.disp_offset,4))
            elif i.imm_offset and i.mnemonic in('add','push','cmp','mov','shr','imul') and i.address+i.imm_offset not in ks: J.append(('number',i,h[4]+i.address+i.imm_offset,4))
    md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; kr=sorted(__import__('struct').unpack_from('<I',d,h[5]+10*k)[0] for k in range(h[7]))
    for i in md.disasm(c,0):                                                   # rule of 08:05: every store of the function taken out once; other numbers in test and and
        o0=i.operands[0] if i.operands else None
        if o0 is not None and o0.type==3 and i.mnemonic in('mov','and','or','inc','dec','add','sub','setne','sete'): J.append(('without',i,None,0))
        if i.mnemonic in('test','and') and i.imm_offset and i.address+i.imm_offset not in kr and not(o0.type==3 and i.mnemonic=='and' and i.operands[1].imm==0): J.append(('mask',i,h[4]+i.address+i.imm_offset,1))
    n=0; miss=[]
    for w,i,at,m in J:
        q=bytearray(d)
        if at is None:
            q[h[4]+i.address:h[4]+i.address+i.size]=b'\x90'*i.size
            for k in kr:
                if i.address<k<i.address+i.size: q[h[4]+k-1]=0xA9; q[h[4]+k:h[4]+k+4]=d[h[4]+k:h[4]+k+4]     # the address becomes the number of a test eax
        else: q[at]^=m
        z=T/'m.obj'; z.write_bytes(q); v,_=run([z,t]); n+=1
        if v=='PASS': miss.append('%s at +%x %s %s'%(w,i.address,i.mnemonic,i.op_str))
    print('    errors',n,'noticed',n-len(miss),miss or '',flush=True)
print('bad',bad); shutil.rmtree(T,ignore_errors=True)
