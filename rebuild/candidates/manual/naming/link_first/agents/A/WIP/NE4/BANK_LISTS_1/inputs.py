"""inputs.py : (worktree root, clean, NE3_ITEM_LISTS_1 landed; ST=<NAMES.tsv>) the kit's hand files from pairs.txt, rows_own.txt and the .leaf files"""
import glob,os,re
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_BANK_LISTS_1'; F=I+'/leaves/'
own=open(I+'/rows_own.txt').read().split()
def lead(a): return re.search(r'^// Leaf: (\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read(),re.M)[1]
lf={a:open(F+a+'.leaf').read().split() if os.path.exists(F+a+'.leaf') else [lead(a)]*2 for a in own}
FUN=dict(l.split() for l in open(I+'/funclets.tsv'))
T={lf[a][1]:a for a in own}
B={'CBufferedSampleList':('012b2560','012b2440','?$PKCTRKeyedList@UCBufferedSample@@K$1?GetPosition@1@QBEABKXZ@@','PKCTRKeyedList<CBufferedSample,unsigned long,&CBufferedSample::GetPosition>'),
 'CDriverList':('012b2350','012b2488','?$PKCTRMultiKeyedList@UCDriver@@PAUCSample@@$1?GetSample@1@QBEABQAU2@XZ@@','PKCTRMultiKeyedList<CDriver,CSample *,&CDriver::GetSample>'),
 'CDeferredTriggerList':('012b23a0','012b24d0','?$PKCTRKeyedList@UCDeferredTrigger@@K$1?GetKey@1@QBEABKXZ@@','PKCTRKeyedList<CDeferredTrigger,unsigned long,&CDeferredTrigger::GetKey>'),
 'CDriverGroupList':('012b23f0','012b2518','?$PKCTRKeyedList@UCDriverGroup@@K$1?GetNumber@1@QBEABKXZ@@','PKCTRKeyedList<CDriverGroup,unsigned long,&CDriverGroup::GetNumber>')}      # list: its table, the keyed base's table, the keyed base
T.update({'??_7CTypedListBase@@6B@':'012b1ab0','??_7?$PKCTRList@UCDeferredTrigger@@@@6B@':'012b22c8'})
for c,(u,v,k,n) in B.items(): T['??_7%s@@6B@'%c]=u; T['??_7%s@6B@'%k]=v
P={}
for l in open(I+'/pairs.txt'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and not q[2].startswith('$T') and (q[2],q[3]) not in P.setdefault(q[0],[]): P[q[0]].append((q[2],q[3]))
out=[(a,lf[a][0],lf[a][1],a) for a in own if lf[a][0]!=lf[a][1]]
for a in own: out+=[(a,o,n,T.get(n,'-')) for o,n in P.get(a,[])]
for f,p in sorted(FUN.items()): out+=[(f,o,n,'-') for o,n in ([tuple(lf[p])] if lf[p][0]!=lf[p][1] else [])+P.get(p,[])]
def w(n,h,L): open(I+'/'+n,'w').write('\t'.join(h.split())+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w(K+'.tsv','address family kind side route target_spelling owner_rows flags',[(a,'NE4','self','self','hand_port',lf[a][1],a,'') for a in own])
w('HAND.tsv','owner old new target',out)
desc={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace') if '\t' in l}
KN={k:n for u,v,k,n in B.values()}; KN['?$PKCTRList@UCDeferredTrigger@@@@']='PKCTRList<CDeferredTrigger>'; KN['?$PKCTRItemAdapter@UCDeferredTrigger@@@@']='PKCTRItemAdapter<CDeferredTrigger>'
def cm(a):
    s=lf[a][1]; m=re.match(r'\?(\?_G|\?0|\?1|\w+@)(.*)$',s); r=m[2]
    c=next((v for k,v in KN.items() if r.startswith(k)),None) or r.split('@')[0]; b=c.split('<')[0]
    return c,{'?0':b,'?1':'~'+b,'?_G':"`scalar deleting destructor'"}.get(m[1]) or m[1][:-1]
A=[a for a in own if lf[a][0]!=lf[a][1]]     # rows whose own name changes
SL={'IsEqual':0,'IsLess':1,'IsKeyEqual':2,'IsKeyLess':3,'MorphToArray':5,'MorphToTree':6,'Find':7,'Remove':8,'Add':9,'GetFirst':10,'GetLast':11,'GetItemByIndex':12,'ForEach':13,'Reserve':14,'GetCount':15,'TransferAllFrom':16,'FindByKey':17}
AD={'00c0f930':'called by the deleting destructor 0x00C0F960','00c0f940':'slot 0 of table 0x012B23E8, the adapter that 0x00C0F8E0 builds','00c0f960':'slot 1 of table 0x012B23E8, the adapter that 0x00C0F8E0 builds'}
def why(a):
    c,m=cm(a); X=lambda q:'0x'+q.upper(); s=lf[a][1]
    if a=='00c0ef90': return 'called by the deleting destructor 0x00C0F380, slot 4 of table 0x012B22C8'
    if a=='00c0f380': return 'slot 4 of table 0x012B22C8'
    if a in AD: return AD[a]
    if c=='PKCTRList<CDeferredTrigger>': return 'slot %d of tables 0x012B22C8, 0x012B23A0 and 0x012B24D0'%SL[m]
    l=c if c in B else [k for k in B if B[k][3]==c][0]; u,v=X(B[l][0]),X(B[l][1]); own_=c==l
    if s.startswith('??0'): return 'stores table %s; the list is a member of the bank that 0x00C0EDF0 builds'%u
    if s.startswith('??1'): return 'called by the deleting destructor in slot 4 of table %s'%(u if own_ else v)
    if s.startswith('??_G'): return 'slot 4 of table %s'%(u if own_ else v)
    return 'slot %d of tables %s and %s'%(SL[m],u,v)
w('DESCRIPTIVE.tsv','action address symbol basis note',[('replace' if a in desc else 'add',a,lf[a][1],'style','libpk, no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '+why(a)+('; was:'+desc[a] if a in desc else '')) for a in sorted(set(A))])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%cm(a),'descriptive (libpk, no PDB or RTTI): '+why(a)) for a in sorted(A)])
man={l[:8]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in A}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,)+cm(a)+(man[a][0],man[a][1]) for a in sorted(A) if cm(a)!=(man[a][1],man[a][0])])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',mod[a],cm(a)[0]) for a in sorted(A) if mod[a]!=cm(a)[0]]+[(a,'CompilerFlags','-','/O2 /Oy /W3 /EHsc') for a in '00c0f040 00c0f050 00c0f060 00c0f4d0 00c0fb80 00c0fba0 00c0fbc0 00c0fd10 00c0fd50 00c0fd90 00c0fdd0 00c0ff80'.split()]+[(a,'PassPattern',re.search(r"Address = '%s'.*?PassPattern\s*=\s*'([^']*)'"%a,ps,re.S)[1],n) for a,n in (l.split('\t') for l in open(I+'/newpat.tsv').read().split('\n') if l)])
w('HOME_CHANGE.tsv','address from to rule',[(a,'NODUPLICATES','ANY','inline function of a shared header with a harness home; for the coordinator to decide with this kit (README)') for a in '00c0f580 00c0f780 00c0f980 00c0fdf0 00c0fe40 00c0fe90 00c0fee0 00c0ff30'.split()])
st={l.split('\t')[0]:l.split('\t')[3] for l in open(os.environ['ST'],errors='replace') if l.count('\t')>3}
mv=[(a,st.get(a,'-'),'agree_descriptive') for a in sorted(set(A))]+[(f,st.get(f,'-'),'agree_std') for f in FUN if FUN[f] in set(A)]
w('EXPECTED_MOVES.tsv','address from to',sorted(x for x in mv if x[1] not in('-',x[2]) and not(x[1]=='standin' and new.get(x[0],'').startswith('??0?$PKCTRList@'))))
print(len(own),'rows',len(out),'hand lines',len(mv),'moves; no status:',[x[0] for x in mv if x[1]=='-'])
open(os.path.dirname(os.path.abspath(__file__))+'/tables.tsv','w').write(''.join('%s\t%s\n'%(n,x) for n,x in sorted(T.items()) if n.startswith('??_7')))      # for KEEP/extra.py
