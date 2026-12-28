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
    # push esi / mov esi,ecx / call base (rel 4) / mov [esi],table / mov eax,esi / pop esi / ret
    s=code.index(b'\xc7\x06'); m=code.index(b'\x8b\xc6'); yield 'store of the table left out',s,b'\x90'*6
    yield 'returns 0',m,b'\x33\xc0'
    yield 'call of the base left out',3,b'\x3d'
    yield 'base called with another object',1,b'\x8d\x71'[:0]+b'\x33\xf6'
for a in sys.argv[2:]:
    w=Path(os.environ['S'])/'cb1tmp'/('mut_'+a); w.mkdir(parents=True,exist_ok=True); tp=w/'t.cpp'; tp.write_bytes((D/'test'/(a+'.cpp')).read_bytes()); to=w/'t.obj'; to.unlink(missing_ok=True)
    r=V.cl(['-I'+str(D/'tt2/rebuild/include'),'/nologo','/c','/Od','/W3','/Fo%s'%to,str(tp)],e); assert to.exists(),r.stdout[-500:]
    patt=re.search(r"PassPattern = '([^']*)'",cand.split("Address = '%s'"%a)[1].split('\n    }')[0]); patt=patt[1] if patt else a; d=(D/'obj'/(a+'.obj')).read_bytes(); name=re.search(r'Leaf: (\S+)',(D/'src'/(a+'.cpp')).read_text())[1]; at,code,rel=own(d,name)
    def runit(blob):
        so,exe=w/'r.obj',w/'r.exe'; exe.unlink(missing_ok=True); so.write_bytes(blob); l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%exe,str(so),str(to)],V.toolset_env(e)); assert exe.exists(),l.stdout[-600:]
        try: p=subprocess.run(([V.WINE] if V.WINE else [])+[str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=20)
        except subprocess.TimeoutExpired: return 'no end'
        return 'PASS' if p.returncode==0 and patt in p.stdout else 'fails'
    assert runit(d)=='PASS',a+' does not pass unchanged'; n=0; left=[]
    for t,off,b in changes(code,rel):
        n+=1; z=bytearray(d); z[at+off:at+off+len(b)]=b
        if runit(bytes(z))=='PASS': left.append(t)
    print(a,'%d changed objects, %d fail, %d pass'%(n,n-len(left),len(left)),*['| '+x for x in left],flush=True)

