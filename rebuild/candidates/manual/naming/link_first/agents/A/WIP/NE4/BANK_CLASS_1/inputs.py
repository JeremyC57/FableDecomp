"""inputs.py : (worktree root, clean; ST=<NAMES.tsv>) the kit's hand files from changed.tsv (address, self before, self now), pairs.txt, extra.tsv and funclets.tsv"""
import os,re
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_BANK_CLASS_1'; exec(open(I+'/spec.py').read())
rows=lambda f:[l.rstrip('\n').split('\t') for l in open(I+'/'+f)] if os.path.exists(I+'/'+f) else []
new={a:n for a,o,n in rows('changed.tsv')}; old={a:o for a,o,n in rows('changed.tsv')}; new.update(dict(rows('extra.tsv'))); old.update({a:new[a] for a in new if a not in old}); own=sorted(new)
FUN=[tuple(l.split()) for l in open(I+'/funclets.tsv')]; IDENT={h[0]:h[4] for h in HAND}; IDENT.update({c[0]:c[3] for c in CHAIN})
T={new[a]:a for a in own if a.startswith('00')}
for n,t in {'CStreamSoundBank':'012b25a8','CStreamedSample':'012b32a0','CBufferedSample':'012b33c0','CMemorySample':'012b3390','CSample':'012b3404','CDriverVisitor':'012b2238','CFindDriverByIndex':'012b2240','CSoundSystemList':'012b1c98'}.items(): T['??_7%s@@6B@'%n]=t
T.update(dict(rows('targets.tsv')))
P={}
for q in rows('pairs.txt'):
    if len(q)==4 and not q[2].startswith('$T') and (q[2],q[3]) not in P.setdefault(q[0],[]): P[q[0]].append((q[2],q[3]))
out=[(a,old[a],new[a],a) for a in own if old[a]!=new[a]]
for a in own: out+=[(a,o,n,T.get(n,'-')) for o,n in P.get(a,[])]
for f,p in sorted(FUN): out+=[(f,o,n,T.get(n,'-')) for o,n in ([(old[p],new[p])] if old[p]!=new[p] else [])+P.get(p,[])]
out+=[(a,new[a],new[a],a) for a in own if not any(x[0]==a for x in out)]      # its unit changes, its name does not
def w(n,h,L): open(I+'/'+n,'w').write('\t'.join(h.split())+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w(K+'.tsv','address family kind side route target_spelling owner_rows flags',[(a,'NE4','self','self','hand_port',new[a],a,'') for a in own])
w('HAND.tsv','owner old new target',out)
desc={l.split('\t')[0]:l.split('\t')[2] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace') if l.count('\t')>1}
A=[a for a in own if old[a]!=new[a] and a.startswith('00')]
def cm(a):
    s=new[a]; m=re.match(r'\?(\?_G|\?0|\?1|\w+@)(.*)$',s); r=m[2]
    if r.startswith('@'): return '_global',m[1][:-1]
    q=re.match(r'\?\$(\w+)@[VU](\w+)@@@@',r); c='%s<%s>'%(q[1],q[2]) if q else r.split('@')[0]; b=c.split('<')[0]
    return c,{'?0':b,'?1':'~'+b,'?_G':"`scalar deleting destructor'"}.get(m[1]) or m[1][:-1]
BANK='CStreamSoundBank'
def why(a): return (IDENT.get(a) or 'the class of table 0x012B25A8 is %s; the row said CScriptHost'%BANK).rstrip('.').replace('libpk has no PDB or RTTI, the name is descriptive. ','').replace('Descriptive: libpk has no PDB or RTTI','').replace(' Descriptive','').rstrip('. ;')
SLOT={l.split()[0]:l.split()[1] for l in '''00c0e970 DeleteMe
00c0e980 GetAudioDriverCount
00c0eb70 GetAudioDriver
00c0ea10 RemoveDeferredTriggerTable
00c0e6b0 GetDeferredTriggerParams
00c0e600 SetBinaryLocation'''.splitlines()}
N='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '
def basis(a):
    if a in SLOT: return 'one-source:LHA::CBank::%s, class records of FableWin.pdb and Ego_r.pdb (0x62D2D)'%SLOT[a]
    return 'one-source:LHA::CSystem::LoadBank, class records of FableWin.pdb and Ego_r.pdb' if a=='00c08d40' else 'style'
w('DESCRIPTIVE.tsv','action address symbol basis note',[('replace' if a in desc else 'add',a,new[a],basis(a),N+why(a)) for a in A])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%cm(a) if cm(a)[0]!='_global' else cm(a)[1],('LHA::CBank slot (PDB type records): ' if a in SLOT else 'descriptive (libpk, no PDB or RTTI): ')+why(a)) for a in A])
man={l[:8]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in A}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
fl=lambda a,f:re.search(r"Address = '%s'\s.*?%s\s*=\s*'([^']*)'"%(a,f),ps,re.S)[1]; mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,)+cm(a)+(man[a][0],man[a][1]) for a in A if a in man and cm(a)!=(man[a][1],man[a][0])]); print('no manifest line:',[a for a in A if a not in man])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',mod[a],cm(a)[0]) for a in A if mod[a]!=cm(a)[0]]+[tuple(x) for x in rows('flagedits.tsv')]+[(a,'PassPattern',fl(a,'PassPattern'),n) for a,n in rows('newpat.tsv')])
st={l.split('\t')[0]:l.split('\t')[3] for l in open(os.environ['ST'],errors='replace') if l.count('\t')>3}
fo=[a for a in own if a.startswith('01') and old[a]!=new[a]]
mv=[(a,st.get(a,'-'),'agree_descriptive') for a in A]+[(f,st.get(f,'-'),'agree_std') for f,p in FUN if p in A]+[(f,st.get(f,'-'),'agree_std') for f in fo]
w('EXPECTED_MOVES.tsv','address from to',sorted(x for x in mv if x[1] not in('-',x[2]) and not(x[1]=='standin' and new.get(x[0],'').startswith('??0?$PKCTRList@'))))
print(len(own),'rows',len(A),'renamed',len(out),'hand lines',len(mv),'moves; no status:',[x[0] for x in mv if x[1]=='-']); print('no target:',sorted({x[2] for x in out if x[3]=='-' and not x[2].startswith('__eh')}))
open(os.path.dirname(os.path.abspath(__file__))+'/tables.tsv','w').write(''.join('%s\t%s\n'%(n,x) for n,x in sorted(T.items()) if n.startswith('??_7')))      # for KEEP/extra.py
