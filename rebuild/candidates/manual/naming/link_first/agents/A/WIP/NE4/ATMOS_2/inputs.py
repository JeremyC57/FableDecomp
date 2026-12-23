"""inputs.py : (worktree root, clean; ST=<NAMES.tsv>) the kit's hand files from pairs.txt, oldself.tsv, leaf.tsv, extra.tsv and funclets.tsv"""
import os,re
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_ATMOS_2'; exec(open(I+'/spec.py').read())
rows=lambda f:[l.rstrip('\n').split('\t') for l in open(I+'/'+f)]
new=dict(rows('leaf.tsv')); old=dict(rows('oldself.tsv')); X=dict(rows('extra.tsv')); new.update(X); old.update(X); own=sorted(new)
FUN=[tuple(l.split()) for l in open(I+'/funclets.tsv')]+[(f,'00c09380') for f in '01210b7e 01210b86 01210b91 01210b9c'.split()]
T={new[a]:a for a in own}; T.update({'?HasEntry@CResourceRegistry@@QAE_NK@Z':'00c2a320','?ReleaseByKey@CResourceRegistry@@QAEXK@Z':'00c2a6d0','??0CSoundAtmos@@QAE@PAVPKCDeferredBank@@@Z':'00c2cbd0','?g_lock_0143bb14@@3VPKCCriticalSection@@A':'0143bb14'})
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
desc={l.split('\t')[0] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace') if '\t' in l}
A=[a for a in own if old[a]!=new[a]]; SL={r[0]:(r[1],r[2]) for r in ROWS}
def cm(a): m=re.match(r'\?(\w+)@(\w+)@',new[a]); return m[2],m[1]
WHY={'00c2a300':'only caller PKCDeferredBank::SetMapHandleGain 0x00C148C0, which passes the float of LHA::CAtmosSystem::SetMapHandleGain(uint, float); it writes the value to +0x160 of the entry found; the parameter was long',
 '00c088d0':'called on the sound system by its destructor 0x00C09380 and by PKCDeferredBank::DeleteMe 0x00C14C30; deletes the member +0x64 that LHA::CSystem::GetAtmosSystem returns'}
def d(a):
    if a in WHY: return 'style','libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '+WHY[a]
    s,n=SL[a]; return 'one-source:LHA::CAtmosSystem::%s, FableWin TPI 70afa and Ego_r 62bce, slot %d'%(n,s),'slot %d of table 0x012B29F8; the member name comes from the interface that the table implements, the class name PKCDeferredBank is descriptive (NE4 2026-12-23)'%s
w('DESCRIPTIVE.tsv','action address symbol basis note',[('replace' if a in desc else 'add',a,new[a])+d(a) for a in A])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%cm(a),d(a)[1] if a in WHY else 'slot %d of LHA::CAtmosSystem (PDB type records), table 0x012B29F8'%SL[a][0]) for a in A])
man={l[:8]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in A}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,)+cm(a)+(man[a][0],man[a][1]) for a in A if a in man and cm(a)!=(man[a][1],man[a][0])]); print('no manifest line:',[a for a in A if a not in man])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',mod[a],cm(a)[0]) for a in A if mod[a]!=cm(a)[0]])
st={l.split('\t')[0]:l.split('\t')[3] for l in open(os.environ['ST'],errors='replace') if l.count('\t')>3}
mv=[(a,st.get(a,'-'),'agree_descriptive') for a in A]+[(f,st.get(f,'-'),'agree_std') for f,p in FUN if p in A]
w('EXPECTED_MOVES.tsv','address from to',sorted(x for x in mv if x[1] not in('-',x[2]) and not(x[1]=='standin' and new.get(x[0],'').startswith('??0?$PKCTRList@'))))
print(len(own),'rows',len(out),'hand lines',len(mv),'moves; no status:',[x[0] for x in mv if x[1]=='-']); print('no target:',sorted({x[2] for x in out if x[3]=='-' and not x[2].startswith('__eh')}))
open(os.path.dirname(os.path.abspath(__file__))+'/tables.tsv','w').write(''.join('%s\t%s\n'%(n,x) for n,x in sorted(T.items()) if n.startswith('??_7')))      # for KEEP/extra.py
