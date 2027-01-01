"""var7.py OUT ROW.. : as var6.py (every jump turned, number changed, place moved, call left out), but each test is compiled and linked once with the row's object
and the changes go into the code of the exe. Functions: the row's own one and those named in FN. Each run may take 10 s."""
import sys,os,re,shutil,struct,subprocess,collections; A_=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *
import capstone; from capstone import x86; from pathlib import Path; from concurrent.futures import ThreadPoolExecutor
N=S+'/lanes/ED2/n1/'; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); md.detail=True; os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]
sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
CT='??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z'
CW='@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@'
PAT={'00550a70':[r'\?\?0CEnginePrimitive2DAnimatingMesh@',r'\?\?_GC3DAnimation'],'00a36e70':[r'\?\?0C3DMeshObject',r'\?\?_GC3DMeshObject'],'004c31e0':[r'\?\?0C3DMeshObject',r'\?\?_GC3DMeshObject'],'00905330':[r'\?\?0CScriptGame',r'\?\?_GCScriptGame'],'009f9cd0':[r'\?\?0CRenderTarget',r'\?\?_G(CRenderTarget|CSurface)',r'\?\?1(CRenderTarget|CSurface)'],'0076b950':[r'\?_M_fill_insert',r'\?\?\$fill@',r'\?\?\$__copy_backward@',r'\?\?\$__uninitialized_(copy|fill_n)@']}
wk=Path(N+'w/F7/v7'); wk.mkdir(exist_ok=True); out=open(A_[0],'w'); cn=collections.Counter(); e=V.env()
def go(x):
    a,exe,img,at,new,txt=x; q=Path(str(exe)[:-4]+'_%x_%s.exe'%(at,abs(hash(txt)))); b=bytearray(img); b[at:at+len(new)]=new; q.write_bytes(b)
    p=subprocess.Popen(([V.WINE] if V.WINE else [])+[str(q)],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,stdin=subprocess.DEVNULL,env=e)
    try: r='PASS' if (p.communicate(timeout=10)[0].decode('latin1').find(C()[a]['PassPattern'])>=0 and p.returncode==0) else 'FAIL'
    except subprocess.TimeoutExpired: p.kill(); p.communicate(); r='NO END'
    q.unlink(); return txt+(r,)
for a in A_[1:]:
    p=N+'w/F7/st/on/%s.obj'%a; o=Ob(p); q=[x for x in o.fn if any(re.match(y,x) for y in PAT[a])]; print(a,[x[:70] for x in q])
    V.use_toolset(C()[a].get('Compiler','')); t=wk/(a+'.cpp'); ob=wk/(a+'.t.obj'); exe=wk/(a+'.exe'); mp=wk/(a+'.map'); shutil.copy(N+'w/F7/st/rebuild/tests/'+C()[a]['TestSource'],t)
    r=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%ob,str(t)],e); assert r.returncode==0,r.stdout
    r=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%exe,'/map:'+V.wpath(mp),p,str(ob)],V.toolset_env(e)); assert r.returncode==0,r.stdout
    img=exe.read_bytes(); pe=struct.unpack_from('<I',img,0x3c)[0]; n=struct.unpack_from('<H',img,pe+6)[0]; so=struct.unpack_from('<H',img,pe+20)[0]+pe+24; ba=struct.unpack_from('<I',img,pe+52)[0]
    SE=[struct.unpack_from('<IIII',img,so+40*i+8) for i in range(n)]; MP={m[1]:int(m[2],16) for m in re.finditer(r'^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8}) ',mp.read_text(errors='replace'),re.M)}; M=[]
    base=go((a,exe,img,0,b'MZ',(a,'unchanged','','',''))); assert base[-1]=='PASS',base
    for n_ in q:
        if n_ not in MP: print('not linked, nothing calls it:',n_[:90]); continue
        d,R,sc,v=o.code(n_); va=MP[n_]-ba; at=next(va-s1+rp for vs,s1,rs,rp in SE if s1<=va<s1+max(vs,rs)); rel={x for p_,_,_ in R for x in range(p_,p_+4)}
        z=bytearray(img[at:at+len(d)]); y=bytearray(d)
        for x in rel: z[x]=y[x]=0
        assert z==y,(a,n_)
        for i in md.disasm(d,0):
            esp=i.operands and i.operands[0].type==x86.X86_OP_REG and i.reg_name(i.operands[0].reg)=='esp'; w=None
            if i.bytes[0]&0xf0==0x70: w=('jump turned round',0,bytes([i.bytes[0]^1]))
            elif i.bytes[0]==0x0f and i.bytes[1]&0xf0==0x80: w=('jump turned round',1,bytes([i.bytes[1]^1]))
            elif i.mnemonic=='call' and not esp: w=('call left out',0,b'\x90'*i.size)
            elif i.imm_offset and not esp and i.mnemonic!='ret' and i.address+i.imm_offset not in rel: w=('number changed by 1',i.imm_offset,bytes([i.bytes[i.imm_offset]^1]))
            elif i.disp_offset and i.address+i.disp_offset not in rel and '[esp' not in i.op_str and '[ebp' not in i.op_str: w=('place 4 further',i.disp_offset,bytes([(i.bytes[i.disp_offset]+4)&255]))
            if w: M.append((a,exe,img,at+i.address+w[1],w[2],(a,n_[:60],'%x'%i.address,i.mnemonic+' '+i.op_str,w[0])))
    with ThreadPoolExecutor(3) as ex:
        for r in ex.map(go,M): cn[r[-1]]+=1; out.write('\t'.join(r)+'\n'); out.flush()
    print(a,len(M),dict(cn),flush=True)
