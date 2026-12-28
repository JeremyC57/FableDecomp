"""mutbytes.py FOLDER ADDR...: control of a test that links the row's object: one instruction of the row's own function is changed in the object (a jump turned round, a constant or
a field offset + 4, + 8 for a double; a call's target and padding are left alone), the test is linked with it and run. Every changed object must fail; the ones that pass are printed with the instruction, to be read.
Run from wt_cb4_t (reads its verify_and_land only). FOLDER/tt2/rebuild/include must hold the include tree (alltests.sh makes it)."""
import sys,os,re,struct,subprocess; sys.dont_write_bytecode=True; from pathlib import Path
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
from capstone.x86 import X86_OP_MEM,X86_OP_IMM,X86_REG_EBP,X86_REG_ESP
os.environ.setdefault('FABLE_ROOT',os.environ['S']+'/wt_cb4_t'); os.environ.setdefault('FABLE_REPO',os.environ['FABLE_ROOT'])
sys.path.insert(0,os.environ['FABLE_ROOT']+'/tools/decomp_pipeline'); import verify_and_land as V
D=Path(os.environ['L'])/'v12'/sys.argv[1]; e=V.env(); cand=open(os.environ['S']+'/wt_coord/rebuild/build_candidates.ps1').read()
def own(d,name):
    p,c=struct.unpack_from('<II',d,8); st=d[p+18*c:]; i=0
    while i<c:
        q=d[p+18*i:p+18*i+18]; n=(st[struct.unpack_from('<I',q,4)[0]:].split(b'\0',1)[0] if q[:4]==b'\0'*4 else q[:8].rstrip(b'\0')).decode('latin1'); v,s,t,cl,ax=struct.unpack_from('<IhHBB',q,8)
        if n==name and s>0:
            h=20+40*(s-1); sz,ro,rr,_,nr=struct.unpack_from('<IIIIH',d,h+16); return ro+v,d[ro+v:ro+sz],{struct.unpack_from('<I',d,rr+10*j)[0]-v for j in range(nr)}
        i+=1+ax
    raise SystemExit('no function '+name)
def changes(code,rel):
    m=Cs(CS_ARCH_X86,CS_MODE_32); m.detail=True
    for x in m.disasm(code,0):
        r=[a for a in rel if x.address<=a<x.address+x.size]; t='%x %s %s'%(x.address,x.mnemonic,x.op_str); o=x.opcode[0]
        if 0x70<=o<0x80: yield t+' turned round',x.address,bytes([o^1])
        elif o==0x0f and 0x80<=x.opcode[1]<0x90: yield t+' turned round',x.address+1,bytes([x.opcode[1]^1])
        elif x.mnemonic in('jmp','call','ret') or r: continue
        else:
            if x.imm_offset and x.imm_size==1: yield t+' constant+4',x.address+x.imm_offset,bytes([(code[x.address+x.imm_offset]+4)&255])
            elif x.imm_offset and x.imm_size==4: yield t+' constant+4',x.address+x.imm_offset,bytes([(code[x.address+x.imm_offset]+4)&255])
            if x.disp_offset and x.disp_size==1 and any(p.type==X86_OP_MEM and p.mem.base not in(X86_REG_EBP,X86_REG_ESP) for p in x.operands) and not(x.mnemonic=='lea' and x.op_str in ['%s, [%s]'%(r,r) for r in('eax','ecx','edx','ebx','esi','edi')]):
                n=8 if 'qword' in x.op_str else 4; yield t+' offset+%d'%n,x.address+x.disp_offset,bytes([(code[x.address+x.disp_offset]+n)&127])
for a in sys.argv[2:]:
    w=Path(os.environ['S'])/'cb1tmp'/('mut_'+a); w.mkdir(parents=True,exist_ok=True); tp=w/'t.cpp'; tp.write_bytes((D/'test'/(a+'.cpp')).read_bytes()); to=w/'t.obj'; to.unlink(missing_ok=True)
    r=V.cl(['-I'+str(D/'tt2/rebuild/include'),'/nologo','/c','/Od','/W3','/Fo%s'%to,str(tp)],e); assert to.exists(),r.stdout[-500:]
    patt=re.search(r"PassPattern = '([^']*)'",cand.split("Address = '%s'"%a)[1])[1]; d=(D/'obj'/(a+'.obj')).read_bytes(); name=re.search(r'Leaf: (\S+)',(D/'src'/(a+'.cpp')).read_text())[1]; at,code,rel=own(d,name)
    def runit(blob):
        so,exe=w/'r.obj',w/'r.exe'; exe.unlink(missing_ok=True); so.write_bytes(blob); l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%exe,str(so),str(to)],V.toolset_env(e)); assert exe.exists(),l.stdout[-600:]
        try: p=subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20)
        except subprocess.TimeoutExpired: return 'no end'
        return 'PASS' if p.returncode==0 and patt in p.stdout else 'fails'
    print(runit(d)); p=subprocess.run(([V.WINE] if V.WINE else [])+[str(w/'r.exe')],capture_output=True,text=True,errors='replace',env=e); print(p.returncode,p.stdout[-500:],p.stderr[-300:]); sys.exit()
    assert runit(d)=='PASS',a+' does not pass unchanged'; n=0; left=[]
    for t,off,b in changes(code,rel):
        n+=1; z=bytearray(d); z[at+off:at+off+len(b)]=b
        if runit(bytes(z))=='PASS': left.append(t)
    print(a,'%d changed objects, %d fail, %d pass'%(n,n-len(left),len(left)),*['| '+x for x in left],flush=True)
