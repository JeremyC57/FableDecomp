"""rt.py KIT OBJDIR [ROW...]: tests of in/KIT on the objects: plain, operator delete filling the block with 0xDD is not needed where the test has its own; without the object; each conditional jump of the own function turned round"""
import sys,os,subprocess,shutil,re
from pathlib import Path
S='SCRATCH'; L=S+'/lanes/CB3/'; H=os.environ['T']; os.environ.update(S=S,W=H,FABLE_ROOT=H,FABLE_REPO=H); os.chdir(H); K,OD=sys.argv[1:3]; OD=os.path.abspath(OD); only=sys.argv[3:]; I=os.environ['X']+'/tt/'
sys.path[:0]=[H+'/tools/decomp_pipeline',L+'in/C_NEWROWS_1/control']; sys.argv=['x']; sys.dont_write_bytecode=True
from capstone import *
import verify_and_land as V, fill_bytes as F; e=V.env(); T=Path(os.environ['X']+'/ov/rt_%d'%os.getpid()); T.mkdir(exist_ok=True); bad=0; RNG=(0x422053-0x41e6d3,0x422101-0x41e6d3)     # 0041e6d3: only the case ASSIGN_SPELL_PC
PAT={a:p for a,p in re.findall(r"Address = '(\w{8})'.*?PassPattern = '([^']*)'",open(H+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S)}
def run(objs):
    x=T/'x.exe'; x.unlink(missing_ok=True); lk=subprocess.run([V.WINE,str(V.VC/'bin'/'link.exe')]+V.tool_args(['/nologo',f'/out:{x}']+[str(o) for o in objs]),capture_output=True,text=True,errors='replace',env=V.toolset_env(e),stdin=subprocess.DEVNULL)
    if not x.exists(): return 'NO EXE',lk.stdout
    try: q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=e,timeout=6,stdin=subprocess.DEVNULL)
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
    lf=re.search(r'^// Leaf: *(\S+)',open(I+'src/'+f).read(),re.M)[1]; d,sec,sy=F.read(o); h=sec[[x[2] for x in sy.values() if (x[0]==lf or lf.endswith('?A0x') and x[0].startswith(lf)) and x[2]>0][0]-1]; c=d[h[4]:h[4]+h[3]]; J=[]; c1,b1=(c[RNG[0]:RNG[1]],RNG[0]) if r=='0041e6d3' else (c,0)
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c1,b1):
        if i.mnemonic[0]=='j' and i.mnemonic!='jmp': J.append(('jump',i,h[4]+i.address+(1 if c[i.address]==0x0f else 0),1))
        elif i.mnemonic=='mov' and i.bytes[0] in(0x89,0x88) and i.bytes[1]>>6==1 and '[esp' not in i.op_str and '[ebp' not in i.op_str: J.append(('store',i,h[4]+i.address+2,4))
    if 1:
        md=Cs(CS_ARCH_X86,CS_MODE_32); md.detail=True; ST={x[2] for x in J}; ks={__import__('struct').unpack_from('<I',d,h[5]+10*k)[0] for k in range(h[7])}
        for i in md.disasm(c1,b1):
            if i.disp_offset and '[esp' not in i.op_str and i.address+i.disp_offset not in ks and h[4]+i.address+i.disp_offset not in ST: J.append(('field',i,h[4]+i.address+i.disp_offset,4))
            if i.imm_offset and i.mnemonic in('add','push','cmp','mov','shr','imul','sub','and','or','test','xor','lea','shl','sar') and i.address+i.imm_offset not in ks: J.append(('number',i,h[4]+i.address+i.imm_offset,4))
        for i in md.disasm(c1,b1):
            if i.mnemonic=='neg' and i.bytes[0] in(0xf6,0xf7): J.append(('neg',i,h[4]+i.address+1,8))                      # neg -> not
            elif i.bytes==b'\x32\xc0': J.append(('result',i,h[4]+i.address,0x82))                                         # xor al, al -> mov al, 0C0h
    if r=='0041e6d3': J=[x for x in J if RNG[0]<=x[1].address<RNG[1]]
    if 1:                                                                                # rule of 08:05: every store of the own function without a relocation replaced by NOPs once
        for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c1,b1):
            if (i.mnemonic in('mov','fstp','movsd','stosb','stosd','and','or','xor','inc','dec','add','sub') and i.op_str.split(',')[0].endswith(']') or i.mnemonic in('movsd','stosb','stosd')) and not any(i.address<=k<i.address+i.size for k in ks): J.append(('store away',i,h[4]+i.address,None))
    for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c1,b1):                                    # the bytes that the return takes off the stack; in a function without any other place the register of a move, or the jump itself
        if i.mnemonic=='ret' and i.size==3: J.append(('return',i,h[4]+i.address+1,4))
    if not J:
        for i in Cs(CS_ARCH_X86,CS_MODE_32).disasm(c1,b1):
            if i.mnemonic=='mov' and i.size==2: J.append(('register',i,h[4]+i.address+1,3))
            elif i.bytes[0]==0xa3: J.append(('load for store',i,h[4]+i.address,2))
            elif i.mnemonic=='jmp' and i.size==5: J.append(('no jump',i,h[4]+i.address,0xe9^0xc3))
    n=0; miss=[]
    for w,i,at,m in J:
        q=bytearray(d)
        if m is None: q[at:at+i.size]=(b'\xdd\xd8' if i.mnemonic=='fstp' else b'')+b'\x90'*(i.size-(2 if i.mnemonic=='fstp' else 0))
        else: q[at]^=m
        z=T/'m.obj'; z.write_bytes(q); v,_=run([z,t]); n+=1
        if v=='PASS': miss.append('%s at +%x %s %s'%(w,i.address,i.mnemonic,i.op_str))
    print('    errors',n,'noticed',n-len(miss),miss or '',flush=True)
print('bad',bad)
