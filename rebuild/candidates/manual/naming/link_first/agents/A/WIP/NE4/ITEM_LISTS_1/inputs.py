"""inputs.py : (worktree root, clean, NE3_CONTAINERS_1 landed) the kit's hand files from pairs.txt, rows_own.txt and the .leaf files"""
import glob,os,re
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_ITEM_LISTS_1'; F=os.environ['L']+'/fa/'
own=open(I+'/rows_own.txt').read().split()
def lead(a): return re.search(r'^// Leaf: (\S+)',open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],errors='replace').read(),re.M)[1]
lf={a:open(F+a+'.leaf').read().split() if os.path.exists(F+a+'.leaf') else [lead(a)]*2 for a in own}
FUN=dict(l.split() for l in open(I+'/funclets.tsv'))
T={lf[a][1]:a for a in own}
T.update({'??_7CTypedListBase@@6B@':'012b1ab0','??_7CItemList@@6B@':'012b1b78','??_7CItemKeyList@@6B@':'012b1c40','??_7?$PKCTRList@UCItem@@@@6B@':'012b1bc0'})
P={}
for l in open(I+'/pairs.txt'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and not q[2].startswith('$T') and (q[2],q[3]) not in P.setdefault(q[0],[]): P[q[0]].append((q[2],q[3]))
out=[(a,lf[a][0],lf[a][1],a) for a in own if lf[a][0]!=lf[a][1]]
for a in own: out+=[(a,o,n,T.get(n,'-')) for o,n in P.get(a,[])]
for f,p in sorted(FUN.items()): out+=[(f,o,n,'-') for o,n in ([tuple(lf[p])] if lf[p][0]!=lf[p][1] else [])+P.get(p,[])]
out+=[('00c1feb0','?GetKey@CHashedItem@@UBEPBXXZ','?GetKey@CHashedItem@@UBEABKXZ','00c1f690'),('00c1feb0','?GetKey@CHashedItem@@UAEPAXXZ','?GetHash@CHashedItem@@UBEABKXZ','00c1f6a0'),('00c1fed0','?GetKey@CKeyedItem@@UBEPBXXZ','?GetKey@CKeyedItem@@UBEABKXZ','00c1f770'),('00c1fed0','?GetKey@CKeyedItem@@UAEPAXXZ','?GetHash@CKeyedItem@@UBEABKXZ','00c1f780')]   # their unit emits the item table
V=lambda c:('?Visit@%s@@UAEXPAUCListItem@@@Z'%c,'?Visit@%s@@UAEXPAUCItem@@@Z'%c)      # rows that emit only the class table of a visitor: slot 0 names its Visit, whose parameter is the item
for a in '00c102b0 00c107a0 00c107d0 00c107e0 00c10800 01211343 0121134b'.split(): out+=[(a,)+V('CValidateKeyedItems')+('00c10790',),(a,)+V('CValidateHashedItems')+('00c107c0',)]
out+=[('00c10820',)+V('CCollectFreeMatchesA')+('00c10150',),('00c10840',)+V('CCollectFreeMatchesB')+('00c10190',),('00c10860',)+V('CCollectAllItems')+('00c10720',)]
def w(n,h,L): open(I+'/'+n,'w').write('\t'.join(h.split())+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w(K+'.tsv','address family kind side route target_spelling owner_rows flags',[(a,'NE4','self','self','hand_port',lf[a][1],a,'') for a in own])
w('HAND.tsv','owner old new target',out)
desc={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace') if '\t' in l}
KN={'?$PKCTRKeyedList@UCItem@@K$1??_9@$B3AE@@':'PKCTRKeyedList<CItem,unsigned long,&CItem::GetHash>','?$PKCTRKeyedList@UCItem@@K$1??_9@$BA@AE@@':'PKCTRKeyedList<CItem,unsigned long,&CItem::GetKey>','?$PKCTRList@UCItem@@@@':'PKCTRList<CItem>','?$PKCTRItemAdapter@UCItem@@@@':'PKCTRItemAdapter<CItem>'}
def cm(a):
    s=lf[a][1]; m=re.match(r'\?(\?_G|\?0|\?1|\w+@)(.*)$',s); r=m[2]
    c=next((v for k,v in KN.items() if r.startswith(k)),None) or r.split('@')[0]; b=c.split('<')[0]
    return c,{'?0':b,'?1':'~'+b,'?_G':"`scalar deleting destructor'"}.get(m[1]) or m[1][:-1]
A=[a for a in own if lf[a][0]!=lf[a][1]]     # rows whose own name changes
SL={'IsEqual':0,'IsLess':1,'IsKeyEqual':2,'IsKeyLess':3,'MorphToArray':5,'MorphToTree':6,'Find':7,'Remove':8,'Add':9,'GetFirst':10,'GetLast':11,'GetItemByIndex':12,'ForEach':13,'Reserve':14,'GetCount':15,'TransferAllFrom':16,'FindByKey':17}
HELP={'00c0a610':'stores table 0x012B1B78; the list sorted by CItem::GetHash, the second list of the dispatcher','00c10400':'collects the items of the second list and runs a CItemAction on each','00c0a5c0':'stores table 0x012B1C40; the list sorted by CItem::GetKey, the first list of the dispatcher','00c09f30':'called by the deleting destructor in slot 4 of table 0x012B1C40','00c0a450':'slot 4 of table 0x012B1C40',
 '00c09b70':'called by the deleting destructor in slot 4 of table 0x012B1B78','00c09dc0':'slot 4 of table 0x012B1B78; the list sorted by CItem::GetHash','00c098c0':'called by the deleting destructor in slot 4 of table 0x012B1D98','00c0a4f0':'slot 4 of table 0x012B1D98',
 '00c09b60':'called by the deleting destructor in slot 4 of table 0x012B1D50','00c0a4b0':'slot 4 of table 0x012B1D50','00c098b0':'called by the deleting destructor 0x00C09E00','00c09e00':'slot 4 of table 0x012B1BC0','00c09de0':'stores table 0x012B1BC0; asserts in PKCTRList.h',
 '00c0a0f0':'called by the deleting destructor 0x00C0A140','00c0a120':'hands the visited item to the visitor','00c0a140':'deleting destructor of the adapter ForEach builds','00c0a6d0':'builds the two item lists; the class CItem::Attach and Detach take','00c10320':'detaches the items from this object and destroys its two lists',
 '00c104f0':'called by 0x00C08940 with the bank it also hands to CSoundEventManager::ReleaseBank; frees the items whose table uses it','00c1ec70':'takes the entries of the bank CItemDispatcher::ReleaseBank hands on out of the item\'s table and answers their number','00c1ecf0':'searches the entries of the item\'s table','00c1ee00':'stores the dispatcher and the item, then CItemDispatcher::RunAllItems runs it',
 '00c10150':'visitor of CItemDispatcher::ReleaseBank','00c10190':'visitor of CItemDispatcher::ReleaseBank','00c10720':'visitor of CItemDispatcher::RunAllItems','00c10790':'visitor of CItemDispatcher::ValidateAllItems','00c107c0':'visitor of CItemDispatcher::ValidateAllItems'}
def why(a):
    if a in HELP: return HELP[a]
    c,m=cm(a)
    if '00c1f690'<=a<='00c1fc40': return ('slot 0 of its table: the getter CItemKeyList 0x012B1C40 sorts by, through the vcall thunk of slot 0' if m=='GetKey' else 'slot 1 of its table: the getter CItemList 0x012B1B78 sorts by, through the vcall thunk of slot 1')
    k=SL[m]; return 'slot %d of table %s'%(k,'0x012B1BC0 and of the four lists over it' if c=='PKCTRList<CItem>' else '0x012B1B78 and 0x012B1D98' if 'GetHash' in c else '0x012B1C40 and 0x012B1D50')
w('DESCRIPTIVE.tsv','action address symbol basis note',[('replace' if a in desc else 'add',a,lf[a][1],'style','libpk, no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '+why(a)+('; was:'+desc[a] if a in desc else '')) for a in sorted(set(A)|{'00c0a610','00c10400'})])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%cm(a),'descriptive (libpk, no PDB or RTTI): '+why(a)) for a in sorted(A)])
man={l[:8]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in A}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,)+cm(a)+(man[a][0],man[a][1]) for a in sorted(A) if cm(a)!=(man[a][1],man[a][0])])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',mod[a],cm(a)[0]) for a in sorted(A) if mod[a]!=cm(a)[0]]+[(a,'CompilerFlags','-','/O2 /Oy /W3 /EHsc') for a in('00c09dc0','00c0a450','00c098c0','00c0a4f0','00c09b60','00c0a4b0')]+[('00c0a450','PassPattern','CLandscapeBackgroundPatch_00c0a450_TEST PASS','00c0a450_TEST PASS')])
w('HOME_CHANGE.tsv','address from to rule',[(a,'NODUPLICATES','ANY','inline function of a shared header with a harness home; coordinator 2026-12-23, home_change.py MAY list') for a in('00c09b70','00c09f30','00c0a5c0','00c0a610')])
st={l.split('\t')[0]:l.split('\t')[3] for l in open(os.environ['ST'],errors='replace') if l.count('\t')>3}
mv=[(a,st.get(a,'-'),'agree_descriptive') for a in sorted(set(A)|{'00c0a610','00c10400'})]+[(f,st.get(f,'-'),'agree_std') for f in FUN if FUN[f] in set(A)|{'00c0a610','00c10400'}]
w('EXPECTED_MOVES.tsv','address from to',sorted(x for x in mv if x[1] not in('-',x[2])))
print(len(own),'rows',len(out),'hand lines',len(mv),'moves; no status:',[x[0] for x in mv if x[1]=='-'])
