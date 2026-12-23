"""inputs.py : (worktree root, clean; ST=<NAMES.tsv>) the kit's hand files from pairs.txt, oldself.tsv, leaf.tsv, slots.tsv and funclets.tsv"""
import os,re
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_ATMOS_1'
rows=lambda f:[l.rstrip('\n').split('\t') for l in open(I+'/'+f)]
new=dict(rows('leaf.tsv')); old=dict(rows('oldself.tsv')); own=list(new); FUN=dict(rows('funclets.tsv')); SL={}
for a,t,i,c in rows('slots.tsv'): SL.setdefault(a,[]).append((t,int(i),c))
T={new[a]:a for a in own}
for n,t in {'CMixerConfiguration@LHA@':'012b2828','CFlagOverride@':'012b4630','CAtmos@LHA@':'012b463c','CSoundAtmos@':'012b46fc','CChannel@LHA@':'012b53a0','CSoundAtmosChannel@':'012b53b0','?$PKCTRList@VCSoundAtmos@@@':'012b2888','?$PKCTRList@VCSoundAtmosChannel@@@':'012b2848',
 'CSoundAtmosChannelList@':'012b46b8','?$PKCTRUnkeyedList@VCSoundAtmosChannel@@@':'012b4670','?$PKCTRItemAdapter@VCSoundAtmos@@@':'012b28d0','?$PKCTRItemAdapter@VCSoundAtmosChannel@@@':'012b28c8','CTypedListBase@':'012b1ab0'}.items(): T['??_7%s@6B@'%n]=t
T.update({'??1CChannel@LHA@@UAE@XZ':'00c383a0','?Create@CEventFactory_00c2ca40@@QAEHPAVCSoundAtmos@@IMMMMM@Z':'00c2a490','?Create@CFactory_00c2cad0@@QAEHPAVCSoundAtmos@@JIMPBVCVector@LHA@@_N2@Z':'00c2bb10','?SetMaskBit16@@YIXK_NPAG1@Z':'00c0aee0','?SetMaskBit8@@YIXK_NPAG1@Z':'00c0af00','??0PKCTRRedblackTree@@QAE@PAUPKCTRAllocator@@@Z':'00c194f0'})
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
    s=new[a]; m=re.match(r'\?(\?_G|\?0|\?1|\w+@)(.*)$',s); r=m[2]
    c='PKCTRUnkeyedList<CSoundAtmosChannel>' if r.startswith('?$PKCTRUnkeyedList') else 'PKCTRMultiKeyedList<CSoundAtmosChannel,LHA::CBank *,&CSoundAtmosChannel::GetBank>' if r.startswith('?$PKCTRMultiKeyedList') else 'PKCTRList<CSoundAtmosChannel>' if r.startswith('?$PKCTRList@VCSoundAtmosChannel') else 'PKCTRList<CSoundAtmos>' if r.startswith('?$PKCTRList') else 'PKCTRItemAdapter<CSoundAtmosChannel>' if r.startswith('?$PKCTRItemAdapter@VCSoundAtmosChannel') else 'PKCTRItemAdapter<CSoundAtmos>' if r.startswith('?$') else 'LHA::'+r.split('@')[0] if r.split('@@')[0].endswith('@LHA') else r.split('@')[0]
    b=c.split('<')[0].split('::')[-1]; return c,{'?0':b,'?1':'~'+b,'?_G':"`scalar deleting destructor'"}.get(m[1]) or m[1][:-1]
A=[a for a in own if old[a]!=new[a]]     # rows whose own name changes
CALL={'00c147d0':'called by the deleting destructor 0x00C2C6E0','00c14ad0':'deletes every channel of one bank; called by 0x00C08940 alone','00c08940':'an event of the sound system','00c15160':'called by the deleting destructor 0x00C15380','00c15290':'stores table 0x012B2888','00c153f0':'called by the deleting destructor 0x00C15420','00c154a0':'called by the deleting destructor 0x00C154D0',
 '00c2c700':'stores table 0x012B463C; the unwind funclets of 0x00C2CBD0 and 0x00C2CC60 jump to it','00c2c8f0':'takes a channel from both parts of the system and deletes it; called by CSoundAtmosChannel::DeleteMe, CSoundAtmos::~CSoundAtmos and PKCDeferredBank::DeleteBankChannels','00c2cbd0':'stores table 0x012B46FC; called by 0x00C14C20','00c2cc60':'called by the deleting destructor 0x00C2D0A0',
 '00c2cd90':'called by the deleting destructor 0x00C2CFC0','00c2cfe0':'stores table 0x012B46B8','00c2d030':'called by the deleting destructor 0x00C2D080','00c38470':'called by the deleting destructor 0x00C38680','00c38570':'stores table 0x012B53B0; called by CSoundAtmos::NewChannel 0x00C2C7E0'}
def why(a):
    if a in CALL: return CALL[a]
    q=SL[a]; s='slot %d of table%s %s'%(q[0][1],'s'*(len(q)>1),', '.join('0x'+t.upper() for t,i,c in q)); assert len({i for t,i,c in q})==1 or a in('00c2c750','00c15400','00c15420'),(a,q)
    if a=='00c2c750': s='slot 0 of table 0x012B46FC'
    if a in('00c15400','00c15420'): s='slot %d of table 0x012B28C8'%(a=='00c15420')
    return s+('; the slot is named by the type records of LHA::%s in FableWin.pdb and Ego_r.pdb'%{'CSoundAtmos':'CAtmos','CSoundAtmosChannel':'CChannel','CFlagOverride':'CMixerConfiguration'}[cm(a)[0]] if cm(a)[0] in('CSoundAtmos','CSoundAtmosChannel','CFlagOverride') and '`' not in cm(a)[1] else '')
N='libpk, no PDB or RTTI for the class; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '
LH=lambda a:'@LHA@@' in new[a].split('@@')[0]+'@@'      # members of the PDB classes themselves
w('DESCRIPTIVE.tsv','action address symbol basis note',[('replace' if a in desc else 'add',a,new[a],'best-evidence:pdb-type-record+vtable-slot' if LH(a) else 'style',('the class, its slots and its destructor stand in the type records of FableWin.pdb and Ego_r.pdb (NE4 2026-12-23); ' if LH(a) else N)+why(a)+('; was:'+desc[a] if a in desc else '')) for a in sorted(A)])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%cm(a),('PDB type records, class LHA::'+cm(a)[0][5:] if cm(a)[0].startswith('LHA') else 'descriptive (libpk, no PDB or RTTI)')+': '+why(a)) for a in sorted(A)])
man={l[:8]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in A}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
fl=lambda a,f:re.search(r"Address = '%s'\s.*?%s\s*=\s*'([^']*)'"%(a,f),ps,re.S)[1]
mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,)+cm(a)+(man[a][0],man[a][1]) for a in sorted(A) if a in man and cm(a)!=(man[a][1],man[a][0])]); print('no manifest line:',[a for a in A if a not in man])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',mod[a],cm(a)[0]) for a in sorted(A) if mod[a]!=cm(a)[0]]+[(a,'CompilerFlags','-','/O2 /Oy /W3 /EHsc') for a in '00c147b0 00c2c6b0 00c2c6e0 00c2c710 00c38680'.split()]+[(a,'PassPattern',fl(a,'PassPattern'),n) for a,n in rows('newpat.tsv')])
w('HOME_CHANGE.tsv','address from to rule',[('00c2cfe0','NODUPLICATES','ANY','inline function of a shared header with a harness home; for the coordinator to decide with this kit (README)')])
st={l.split('\t')[0]:l.split('\t')[3] for l in open(os.environ['ST'],errors='replace') if l.count('\t')>3}
mv=[(a,st.get(a,'-'),'agree_descriptive') for a in sorted(A)]+[(f,st.get(f,'-'),'agree_std') for f in FUN if FUN[f] in A]
w('EXPECTED_MOVES.tsv','address from to',sorted(x for x in mv if x[1] not in('-',x[2]) and not(x[1]=='standin' and new.get(x[0],'').startswith('??0?$PKCTRList@'))))
print(len(own),'rows',len(out),'hand lines',len(mv),'moves; no status:',[x[0] for x in mv if x[1]=='-']); print('no target:',sorted({x[2] for x in out if x[3]=='-' and x[0] in own and not x[2].startswith('__eh')}))
open(os.path.dirname(os.path.abspath(__file__))+'/tables.tsv','w').write(''.join('%s\t%s\n'%(n,x) for n,x in sorted(T.items()) if n.startswith('??_7')))      # for KEEP/extra.py
