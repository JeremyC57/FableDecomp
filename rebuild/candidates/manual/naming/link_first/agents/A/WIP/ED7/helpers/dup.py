"""dup.py : names without an address that two or more landed files define as a plain function (not inline, static, template): every global function or extern "C" function at depth 0 whose name no table and no PDB line has,
used or not; the candidates are compiled from the worktree and read: strong = not a COMDAT section -> dup.tsv"""
import struct,os,re,sys,pickle,collections,subprocess; sys.argv=['x']; W=os.environ['W'].rstrip('/')+'/'; O=os.environ['L']+'/helpers/'; src=open(os.environ['KEEP']+'/helpers/text.py').read()
src=src.replace(r'|extern "|','|').replace("if n not in T and len(re.findall(r'\\b%s\\b'%re.escape(n),x))==1:","if n not in T:").replace("open(O+'text.tsv'","open(O+'all.tsv'").replace("text.py :","x"); exec(src)
sys.path.insert(0,W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
G=collections.defaultdict(set)
for a,n,h in out: G[n].add(a)
C={n:v for n,v in G.items() if len(v)>1}; need={a for v in C.values() for a in v}; print('names in two or more files',len(C),'rows to compile',len(need),flush=True)
t=open(W+'rebuild/build_candidates.ps1',errors='replace').read(); env=dict(os.environ,FABLE_ROOT=W[:-1],FABLE_REPO=W[:-1]); S=collections.defaultdict(set); bad=[]
for a in sorted(need):
    m=re.search(r"Address = '%s'(.*?)\n    }"%a,t,re.S); f=re.search(r"CompilerFlags = '([^']+)'",m[1]); f=[x for x in (f[1].split() if f else []) if x not in('/O2','/Oy','/W3')]; o=O+'o/%s.obj'%a
    r=subprocess.run(['nice','-n','10','python3','-I','-B',W+'tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',W+'rebuild/src/compiled/'+cat[a],o]+f,env=env,capture_output=True,text=True)
    if r.returncode or not os.path.exists(o): bad.append(a); continue
    secs,syms=coff(o); raw=open(o,'rb').read(); ps,=struct.unpack_from('<I',raw,8); sel={}   # selection of each COMDAT section, from the section symbol's aux record: 1 = NODUPLICATES (strong)
    for i,x in syms.items():
        if x['cls']==3 and x['naux'] and x['value']==0 and x['sec']>0: sel[x['sec']]=raw[ps+18*(i+1)+14]
    for x in syms.values():
        if x['sec']>0 and x['cls']==2 and secs[x['sec']-1]['ch']&0x20 and (not secs[x['sec']-1]['ch']&0x1000 or sel.get(x['sec'])==1): S[x['name']].add(a)
    os.remove(o)
K=set(S1.values()); D2={n:v for n,v in S.items() if len(v)>1}
open(O+'dup.tsv','w').write(''.join('%s\t%d\t%s\t%s\n'%(n,len(v),'table name' if n in K else 'no address',' '.join(sorted(v))) for n,v in sorted(D2.items())))
print('not compiled',bad); print('strong in two or more of these objects:',len(D2)); 
for n,v in sorted(D2.items()): print(len(v),n[:110],'table' if n in K else '',sorted(v)[:14])
