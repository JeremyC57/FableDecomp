# addrproof.py <retail exe> <ego_r.exe> <FableWin.exe> <out.tsv> name:retail_va:retail_len ... :
# for each member, find its decorated name in both PDB object tables, then compare the retail body with each PDB build's body of that name:
#   masked instruction similarity, the ordered callee-name sequence (retail callees named by the catalog / manifest, PDB-build callees by that PDB),
#   and the `ret N` operand set. No bytes are written, only names and counts.
import sys,os,re,subprocess,tempfile,difflib,struct,csv
sys.path.insert(0,os.path.dirname(__file__)); import pecut
R=os.environ.get('FABLE_ROOT','/home/user/FableDecomp')
def table(f):
    t={}; byname={}
    for l in open(R+'/ghidra_out/'+f,errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>=7 and re.fullmatch(r'[0-9a-f]{8}',q[2]):
            t[int(q[2],16)]=q[5]; byname.setdefault(q[6],[]).append((q[0],int(q[1]),int(q[2],16),int(q[3])))
    return t,byname
EG,EGN=table('egor_obj_functions.tsv'); FW,FWN=table('fablewin_obj_functions.tsv')
cat={}
for l in open(R+'/rebuild/oracles/auto-re-candidates.tsv').read().splitlines()[1:]:
    q=l.split('\t'); cat[int(q[0],16)]=q[1]
for r in csv.DictReader(open(R+'/rebuild/manifest/functions.tsv',encoding='utf-8-sig'),delimiter='\t'):
    try: a=int(r['address'],16)
    except: continue
    cat.setdefault(a,r['module']+'::'+r['name'])
def dis(img,a,n):
    b=pecut.cut(img,a,n); f=tempfile.NamedTemporaryFile(delete=False); f.write(b); f.close()
    o=subprocess.run(['objdump','-D','-b','binary','-mi386','-Mintel','--adjust-vma=%#x'%a,f.name],capture_output=True,text=True).stdout; os.unlink(f.name)
    ins=[]; calls=[]; rets=set()
    for l in o.splitlines():
        p=l.split('\t')
        if len(p)<3: continue
        t=re.sub(r'\s+',' ',p[2].strip()); m=re.match(r'(call|jmp) 0x([0-9a-f]+)$',t)
        if m and not (a<=int(m.group(2),16)<a+n): calls.append(int(m.group(2),16))
        m=re.match(r'ret\s*(0x[0-9a-f]+)?$',t)
        if m: rets.add(int(m.group(1) or '0',16))
        t=re.sub(r'^(j\w+|call|loop\w*) 0x[0-9a-f]+',r'\1 T',t); t=re.sub(r'0x[0-9a-f]{6,8}\b','ADDR',t); ins.append(t)
    return ins,calls,rets
def thunk(img,t):
    try: b=pecut.cut(img,t,5)
    except Exception: return t
    return (t+5+struct.unpack('<i',b[1:])[0])&0xffffffff if b[0]==0xE9 else t
def leaf(n):  # last scope component, template arguments and spacing dropped (retail callees are catalog names, PDB callees PDB names)
    n=re.sub(r'\b(enum|class|struct) ','',n).replace(' ','')
    while True:
        m=re.sub(r'<[^<>]*>','',n)
        if m==n: break
        n=m
    return n.split('::')[-1]
def subseq(a,b):
    it=iter(b); return all(x in it for x in a)
RI=pecut.load(sys.argv[1]); EI=pecut.load(sys.argv[2]); FI=pecut.load(sys.argv[3]); out=open(sys.argv[4],'w')
out.write('retail_va\tsymbol\tpdb\tobject\tindex_in_object\tpdb_va\tpdb_size\tretail_len\tmasked_instruction_ratio\tretail_callees\tpdb_callees\tcallee_sequence_equal\tretail_callees_in_pdb_order\tret_retail\tret_pdb\n')
for spec in sys.argv[5:]:
    sym,rv,rl=spec.rsplit(':',2); rv=int(rv,16); rl=int(rl); ri,rc,rr=dis(RI,rv,rl); rnames=[leaf(cat.get(c,'?%08x'%c)) for c in rc]
    for tag,img,names,byn in (('Ego_r',EI,EG,EGN),('FableWin',FI,FW,FWN)):
        hits=byn.get(sym,[])
        if not hits: out.write(f'{rv:08x}\t{sym}\t{tag}\tABSENT\n'); continue
        obj,idx,va,size=hits[0]; pi,pc,pr=dis(img,va,size); pnames=[leaf(names.get(thunk(img,c),'?')) for c in pc]
        ratio=difflib.SequenceMatcher(None,ri,pi,autojunk=False).ratio()
        out.write(f'{rv:08x}\t{sym}\t{tag}\t{obj}\t{idx}\t{va:08x}\t{size}\t{rl}\t{ratio:.3f}\t{" > ".join(rnames) or "-"}\t{" > ".join(pnames) or "-"}\t{"yes" if rnames==pnames else "no"}\t{"yes" if subseq(rnames,pnames) else "no"}\t{sorted(rr)}\t{sorted(pr)}\n')
