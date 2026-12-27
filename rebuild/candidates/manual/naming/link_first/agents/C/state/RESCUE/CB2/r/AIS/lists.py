import json,sys,re,subprocess,os
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/AIS/'); import genthin as T
S=T.G.S; L=T.G.L; A=T.G.A; D=T.G.D; CG=T.CG; J=T.G.J
nm={}
for l in open(S+'wt_cb2_g/rebuild/oracles/self_symbols.tsv'):
    q=l.rstrip('\n').split('\t'); nm[q[0]]=q[1]
pdb={p:open(S+'research/pdbnames/%s.txt'%p,errors='replace').read() for p in ('Ego_r','FableWin')}
rows=[]; tabs={}
for l in open(L+'sw/ais_kind.tsv'):
    a,k,m,kind,leaf,*_=l.split('\t')
    c=T.cls_of(a)[0] if kind in('ctor','fn') else (re.search(r'(CAIStateGroup\w*)@@',leaf) or [None,None])[1]
    rows.append((a,kind,c,leaf))
cl=sorted({r[2] for r in rows if r[2] in J}); vas=['0x'+J[c]['va'] for c in cl]
out=subprocess.run(['python3',S+'research/pe2/tabstores.py']+vas,capture_output=True,text=True,env=dict(os.environ,S=S)).stdout; cur=None; st={}
for x in out.split('\n'):
    if x.startswith('0x'): cur=x.strip()[2:].zfill(8)
    elif x.strip(): q=x.split(); st.setdefault(cur,[]).append((q[0][2:].zfill(8),x[x.find('['):]))
f=open(A+'LIST_A.tsv','w'); f.write('address\tclass\tkind\tEgo_r.pdb\tFableWin.pdb\tAlloc row\tother places that store the class table in Fable.exe\n'); bad=[]; n=0
for a,kind,c,leaf in rows:
    if kind not in('ctor','fn') or c not in J: print('not in the list',a,kind,c,leaf[:60]); continue
    fl=CG[c]; g=lambda s:'compiler-generated' if s.split()[0:]==['cg','cg'] else 'written (%s)'%{'*':'public','P':'private','O':'protected'}.get(s[-1],'?') if 'written' in s else s
    d=D.get(c); al=d[0] if d else '-'
    if d:
        w='?Alloc@%s@@SIPAVCAIStateGroupBase@@XZ'%c
        nl=re.search(r'// Leaf: (\S+)',open(S+'wt_cb2_g/'+T.G.F[al],errors='replace').read()); nl=nm.get(al) or (nl and nl.group(1))
        if nl!=w or w not in pdb['Ego_r'] or w not in pdb['FableWin']: bad.append((al,nl,w in pdb['Ego_r'],w in pdb['FableWin']))
    o=[x for x in st.get(J[c]['va'].lower(),[]) if x[0]!=a]; n+=1
    f.write('\t'.join([a,c,'default constructor',g(fl[1]),g(fl[0]),al,' '.join('0x%s %s'%(x[0].upper(),x[1]) for x in o) or '-'])+'\n')
print('rows',n,'Alloc rows with another name',bad)
