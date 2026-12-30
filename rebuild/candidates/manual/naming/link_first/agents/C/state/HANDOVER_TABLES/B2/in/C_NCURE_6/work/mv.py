"""mv.py FILE.cpp ROW [FLAG...] [vol=3-12] [show]: compiles a trial, own function against Fable.exe: size, equal or first difference, the calls that differ in order; copies by pk_all with 'pk'"""
import sys,os,struct,re,subprocess,difflib
sys.dont_write_bytecode=True; S='SCRATCH'; L=S+'/lanes/CB3/'; H=S+'/wt_cb3_t'; f=os.path.abspath(sys.argv[1]); row=sys.argv[2]; A=sys.argv[3:]
fl=[a for a in A if a[0]=='/']; vol=next((a[4:] for a in A if a.startswith('vol=')),''); vs=[None] if not vol else range(int(vol.split('-')[0]),int(vol.split('-')[-1])+1)
os.environ.update(S=S,W=H,FABLE_ROOT=H,FABLE_REPO=H); os.chdir(H); sys.path[:0]=[H+'/tools/decomp_pipeline',L+'in/C_NEWROWS_1/control']; sys.argv=['x']
import verify_and_land as V, fill_bytes as F; from capstone import *
exe=S+'/dl/game/Fable The Lost Chapters/Fable.exe'; md=Cs(CS_ARCH_X86,CS_MODE_32); src=open(f).read(); lf=re.search(r'^// Leaf: *(\S+)',src,re.M)[1]
NM={}
for l in open(H+'/rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.split('\t'); NM[q[1]]=q[0].lower()
NM.update({l.split('\t')[0]:l.split('\t')[1].lower() for l in open(H+'/rebuild/oracles/reloc_bindings.tsv',encoding='latin1') if l.count('\t')>1 and l.split('\t')[0] not in NM})
size=None
ps=open(H+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); m=re.search(r"Address = '%s'.*?\n    \}"%row,ps,re.S|re.I)
def rfun():
    n=0; b=F.retail(exe,row,20000); # up to the padding after a ret
    end=0; far=0
    for i in md.disasm(b,int(row,16)):
        if i.mnemonic[0]=='j' and i.op_str.startswith('0x'): t=int(i.op_str,16); far=max(far,t) if t<int(row,16)+20000 else far
        if i.mnemonic in('ret','jmp') and i.address>=far: return b[:i.address+i.size-int(row,16)]
R=rfun() or F.retail(exe,row,20000); base=int(row,16)
rc=[('%08x'%int(i.op_str,16) if i.op_str.startswith('0x') else 'v '+i.op_str,i.address) for i in md.disasm(R,base) if i.mnemonic=='call']
def go(v):
    o=L+'nc6/mv/'+os.path.basename(f)[:-4]+('.%s'%v if v is not None else '')+'.obj'; os.path.exists(o) and os.remove(o); e=V.env(); e['INCLUDE']=V.wpath(L+'nc6/inc')+';'+e['INCLUDE']; g=fl+(['/d2vol%d'%v] if v is not None else [])
    c=V.cl(['/nologo','/c']+V.BASE_FLAGS+g+V.row_defines(V.BASE_FLAGS+g)+['/Fo'+o,f],e)
    if not os.path.exists(o): print("\n".join([l for l in c.stdout.split("\n") if "error" in l][:4]) or "NO OBJECT "+(c.stdout+c.stderr)[-600:]); return None
    d,sec,sy=F.read(o); s=[x for x in sy.values() if x[0]==lf and x[2]>0]
    if not s: print('no',lf,[x[0] for x in sy.values() if x[2]>0 and 'Deal' in x[0]]); return None
    h=sec[s[0][2]-1]; b=d[h[4]:h[4]+h[3]]; m=set(); rel={}
    for k in range(h[7]): q,y=struct.unpack_from('<II',d,h[5]+10*k); m|=set(range(q,q+4)); rel[q]=sy[y][0]
    n=min(len(b),len(R)); df=[i for i in range(n) if i not in m and b[i]!=R[i]]
    oc=[]
    for i in md.disasm(b,0):
        if i.mnemonic=='call': k=next((rel[x] for x in range(i.address,i.address+i.size) if x in rel),None); oc.append((NM.get(k,k) if k else 'v '+i.op_str,i.address,k))
    print('vol',v,'size',len(b),'of',len(R),'EQUAL' if len(b)==len(R) and not df else 'first diff %s of %d'%(hex(df[0]) if df else '-',len(df)),flush=True)
    if len(b)!=len(R) or df:
        a=[x[0] for x in rc]; z=[x[0] for x in oc]
        for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a,z,False).get_opcodes():
            if t!='equal': print('    ',t,'Fable.exe',['%s@%x'%(x[0],x[1]) for x in rc[i1:i2]],'| ours',['%s@%x'%((x[2] or x[0])[:46],x[1]) for x in oc[j1:j2]])
    if 'show' in A: 
        ra=['%s %s'%(i.mnemonic,i.op_str if not i.op_str.startswith('0x') else '@') for i in md.disasm(R,base)]; oa=['%s %s'%(i.mnemonic,i.op_str if not i.op_str.startswith('0x') else '@') for i in md.disasm(b,0)]
        nz=lambda l:[re.sub(r'0x[0-9a-f]{6,}|(?<=ptr \[)0\b|, 0$|^push 0$','#',x) for x in l]
        for l in list(difflib.unified_diff(nz(ra),nz(oa),'Fable','ours',lineterm='',n=2))[:120]: print('   ',l)
    if 'pk' in A:
        for l in subprocess.run(['python3','-I','-B',H+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py',o,row,'--leaf='+lf,'--tsv'],capture_output=True,text=True).stdout.split('\n'):
            if l.strip(): print('   ',l[:150])
        p=subprocess.run(['python3','-B',H+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py',o],capture_output=True,text=True); print('   ',p.stdout[-700:])
    return o
for v in vs: go(v)
