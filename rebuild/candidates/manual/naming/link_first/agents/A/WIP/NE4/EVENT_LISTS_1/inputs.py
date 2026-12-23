"""inputs.py : (worktree root, clean; ST=<NAMES.tsv>) the kit's hand files from pairs.txt, oldself.tsv, leaf.tsv, slots.tsv and funclets.tsv"""
import os,re
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_EVENT_LISTS_1'; exec(open(I+'/spec.py').read())
rows=lambda f:[l.rstrip('\n').split('\t') for l in open(I+'/'+f)]
new=dict(rows('leaf.tsv')); old=dict(rows('oldself.tsv')); own=list(new); FUN=dict(rows('funclets.tsv')); SL={}
for a,t,i,c in rows('slots.tsv'): SL.setdefault(a,[]).append((t,int(i),c))
T={new[a]:a for a in own}
for C,M_,mg,*r in LISTS: T['??_7%s6B@'%mg]=r[2].lower(); T['??_7%s@@6B@'%C]=r[1].lower()
for n,t in {'CMixerConfiguration@LHA@':'012b2828','CFlagOverride@':'012b4630','CAtmos@LHA@':'012b463c','CSoundAtmos@':'012b46fc','CChannel@LHA@':'012b53a0','CSoundAtmosChannel@':'012b53b0','?$PKCTRList@VCSoundAtmos@@@':'012b2888','?$PKCTRList@VCSoundAtmosChannel@@@':'012b2848',
 'CSoundAtmosChannelList@':'012b46b8','?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@':'012b4670','?$PKCTRItemAdapter@VCSoundAtmos@@@':'012b28d0','?$PKCTRItemAdapter@VCSoundAtmosChannel@@@':'012b28c8','CTypedListBase@':'012b1ab0'}.items(): T['??_7%s@6B@'%n]=t
T.update({'??1?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@@UAE@XZ':'00c2cd90','?g_pfnAssertHook@@3P6IXPBD@ZA':'0143bb2c','??0PKCTRRedblackTree@@QAE@PAUPKCTRAllocator@@@Z':'00c194f0'})
P={}
for q in rows('pairs.txt'):
    if len(q)==4 and not q[2].startswith('$T') and (q[2],q[3]) not in P.setdefault(q[0],[]): P[q[0]].append((q[2],q[3]))
out=[(a,old[a],new[a],a) for a in own if old[a]!=new[a]]
for a in own: out+=[(a,o,n,T.get(n,'-')) for o,n in P.get(a,[])]
for f,p in sorted(FUN.items()): out+=[(f,o,n,'-') for o,n in ([(old[p],new[p])] if old[p]!=new[p] else [])+P.get(p,[])]
out+=[(a,new[a],new[a],a) for a in own if not any(x[0]==a for x in out)]      # its unit changes, its name does not
def w(n,h,L): open(I+'/'+n,'w').write('\t'.join(h.split())+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w(K+'.tsv','address family kind side route target_spelling owner_rows flags',[(a,'NE4','self','self','hand_port',new[a],a,'') for a in own])
w('HAND.tsv','owner old new target',out)
desc={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace') if '\t' in l}
def cm(a):
    s=new[a]; m=re.match(r'\?(\?_G|\?0|\?1|\w+@)(.*)$',s); r=m[2]; Q=[(x[2],x[1].replace(', ',',').replace('LHA::CBank*','LHA::CBank *')) for x in LISTS]+[('?$PKCTRList@VCSoundAtmosChannel@@@@','PKCTRList<CSoundAtmosChannel>')]
    c=next((c for g,c in Q if r.startswith(g)),None) or r.split('@')[0]; b=c.split('<')[0]
    return c,{'?0':b,'?1':'~'+b,'?_G':"`scalar deleting destructor'"}.get(m[1]) or m[1][:-1]
A=[a for a in own if old[a]!=new[a]]     # rows whose own name changes
CALL={'00c15150':'called by the deleting destructor 0x00C15270','00c15170':'called by the deleting destructor 0x00C158E0','00c15440':'called by the deleting destructor 0x00C158A0','00c154f0':'called by the deleting destructor 0x00C15660','00c15950':'called by the deleting destructor 0x00C159F0','00c15900':'stores table 0x012B29B0','00c159a0':'stores table 0x012B28D8'}
def why(a):
    if a in CALL: return CALL[a]
    q=SL[a]; assert len({i for t,i,c in q})==1; return 'slot %d of table%s %s'%(q[0][1],'s'*(len(q)>1),', '.join('0x'+t.upper() for t,i,c in q))
N='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '
LH=lambda a:'@LHA@@' in new[a].split('@@')[0]+'@@'      # members of the PDB classes themselves
w('DESCRIPTIVE.tsv','action address symbol basis note',[('replace' if a in desc else 'add',a,new[a],'best-evidence:pdb-type-record+vtable-slot' if LH(a) else 'style',('the class, its slots and its destructor stand in the type records of FableWin.pdb and Ego_r.pdb (NE4 2026-12-23); ' if LH(a) else N)+why(a)+('; was:'+desc[a] if a in desc else '')) for a in sorted(A)])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%cm(a),('PDB type records, class LHA::'+cm(a)[0][5:] if cm(a)[0].startswith('LHA') else 'descriptive (libpk, no PDB or RTTI)')+': '+why(a)) for a in sorted(A)])
man={l[:8]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in A}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
fl=lambda a,f:re.search(r"Address = '%s'\s.*?%s\s*=\s*'([^']*)'"%(a,f),ps,re.S)[1]
mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,)+cm(a)+(man[a][0],man[a][1]) for a in sorted(A) if a in man and cm(a)!=(man[a][1],man[a][0])]); print('no manifest line:',[a for a in A if a not in man])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',mod[a],cm(a)[0]) for a in sorted(A) if mod[a]!=cm(a)[0]]+[(a,'CompilerFlags','-','/O2 /Oy /W3 /EHsc') for a in '00c159f0 00c158a0 00c15440 00c15660 00c158e0 00c15170 00c2cfc0'.split()]+[(a,'PassPattern',fl(a,'PassPattern'),n) for a,n in rows('newpat.tsv')])
w('HOME_CHANGE.tsv','address from to rule',[(a,'NODUPLICATES','ANY',r) for a,r in [(a,'inline function of a shared header with a harness home; for the coordinator to decide with this kit (README)') for a in '00c154f0 00c15900 00c15950 00c159a0'.split()]+[(a,'member of a class template, instantiated in its row; for the coordinator to decide with this kit (README)') for a in '00c15740 00c157f0 00c2ce60 00c2cf10'.split()]])
st={l.split('\t')[0]:l.split('\t')[3] for l in open(os.environ['ST'],errors='replace') if l.count('\t')>3}
mv=[(a,st.get(a,'-'),'agree_descriptive') for a in sorted(A)]+[(f,st.get(f,'-'),'agree_std') for f in FUN if FUN[f] in A]
w('EXPECTED_MOVES.tsv','address from to',sorted(x for x in mv if x[1] not in('-',x[2]) and not(x[1]=='standin' and new.get(x[0],'').startswith('??0?$PKCTRList@'))))
print(len(own),'rows',len(out),'hand lines',len(mv),'moves; no status:',[x[0] for x in mv if x[1]=='-']); print('no target:',sorted({x[2] for x in out if x[3]=='-' and x[0] in own and not x[2].startswith('__eh')}))
open(os.path.dirname(os.path.abspath(__file__))+'/tables.tsv','w').write(''.join('%s\t%s\n'%(n,x) for n,x in sorted(T.items()) if n.startswith('??_7')))      # for KEEP/extra.py
