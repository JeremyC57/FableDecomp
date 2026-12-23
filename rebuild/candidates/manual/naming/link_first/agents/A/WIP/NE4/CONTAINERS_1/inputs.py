"""inputs.py : (worktree root, clean, NE3_MORPHABLE_1 landed) the kit's hand files from pairs.txt, rows_own.txt and the .leaf files"""
import os,re
I=os.path.dirname(os.path.abspath(__file__)); K='NE3_CONTAINERS_1'; F=os.environ['L']+'/fa/'
own=open(I+'/rows_own.txt').read().split(); lf={a:open(F+a+'.leaf').read().split() for a in own}
FUN={'012120d8':'00c194f0','012120e0':'00c194f0','01214276':'00c32ba0','01214288':'00c32bf0','01214290':'00c32bf0','01211f22':'00c17be0','01211f2a':'00c17be0','01211f35':'00c17be0'}
T={lf[a][1]:a for a in own}; T.update({'?ResizeAllocation@PKCTRArray@@QAEXK@Z':'00c32950','??1PKCContainer_00c17b70@@UAE@XZ':'00c17ad0','??_7PKCTRRedblackTree@@6B@':'012b2f0c','??_7PKCTRAllocator@@6B@':'012b2f60','??_7PKCTRArray@@6B@':'012b4e80','??_7PKCContainer_00c17b70@@6B@':'012b2db0','?g_pfnAssertHook@@3P6IXPBD@ZA':'0143bb2c'})
P={}
for l in open(I+'/pairs.txt'):
    q=l.rstrip('\n').split('\t')
    if len(q)==4 and (q[2],q[3]) not in P.setdefault(q[0],[]): P[q[0]].append((q[2],q[3]))
out=[(a,lf[a][0],lf[a][1],a) for a in own if lf[a][0]!=lf[a][1]]
for a in own: out+=[(a,o,n,T.get(n,'-')) for o,n in P.get(a,[])]
out+=[('00c18c00',n,n,T[n]) for n in('?RotateLeft@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z','?RotateRight@PKCTRRedblackTree@@QAEXPAUPKCTRRedblackNode@@@Z')]   # its unit gains InsertFixup: marker lines, so the builder compares the function and not the whole object
for f,p in sorted(FUN.items()): out+=[(f,o,n,'-') for o,n in ([tuple(lf[p])] if lf[p][0]!=lf[p][1] else [])+P[p]]
def w(n,h,L): open(I+'/'+n,'w').write('\t'.join(h.split())+'\n'+''.join('\t'.join(x)+'\n' for x in L))
w(K+'.tsv','address family kind side route target_spelling owner_rows flags',[(a,'NE4','self','self','hand_port',lf[a][1],a,'') for a in own])
w('HAND.tsv','owner old new target',out)
desc={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace') if '\t' in l}
def cm(a):
    s=lf[a][1]
    if s.startswith('??0'): c=s[3:].split('@')[0]; return c,c
    if s.startswith('??1'): c=s[3:].split('@')[0]; return c,'~'+c
    if s.startswith('??_G'): return s[4:].split('@')[0],"`scalar deleting destructor'"
    m,c=s[1:].split('@')[:2]; return c,m
SLOT={'00c18a40':0,'00c18a50':1,'00c18a60':3,'00c18a70':4,'00c19080':7,'00c19010':8,'00c190f0':9,'00c19130':10,'00c19150':11,'00c19180':12,'00c19110':13,'00c32130':0,'00c32140':1,'00c32150':2,'00c32b80':4,'00c325e0':10,'00c32f10':14}
HELP={'00c18a80':'left rotation of the tree','00c18ad0':'right rotation of the tree','00c18b20':'restores the red-black properties after Add 0x00C18E20','00c18d50':'the walk in order of ForEach 0x00C19110','00c18d90':'the search by index of GetItemByIndex 0x00C190F0','00c18df0':'the count of GetCount 0x00C19130','00c194f0':'stores table 0x012B2F0C and logs as .\\PKCTRRedblackTree.cpp','00c32ba0':'stores table 0x012B4E80 and calls slot 4 of it','00c32bf0':'stores table 0x012B4E80 and logs as .\\PKCTRArray.cpp','00c17be0':'slot 3 of table 0x012B2DEC, logs as .\\PKCTRMorphable.cpp'}
def why(a): return HELP.get(a) or 'slot %d of table 0x%s; the name of that slot in the container interface'%(SLOT[a],'012B2F0C' if a<'00c2' else '012B4E80')
A=[a for a in own if a!='00c18c00']
w('DESCRIPTIVE.tsv','action address symbol basis note',[('replace' if a in desc else 'add',a,lf[a][1],'style','libpk, no PDB or RTTI; class named after its source file, not in the name lists of Ego_r, FableWin and Ego_d (NE4 2026-12-23); '+why(a)+('; was:'+desc[a] if a in desc else '')) for a in sorted(A)])
w('LABELS.tsv','address name evidence',[(a,'%s::%s'%cm(a),'descriptive (libpk, no PDB or RTTI): '+why(a)) for a in sorted(A) if a!='00c17be0'])
man={l.split('\t')[0]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace') if l[:8] in A}; ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now',[(a,)+cm(a)+(man[a][0],man[a][1]) for a in sorted(A) if cm(a)!=(man[a][1],man[a][0])])
w('CATALOG_EDITS.tsv','address field old new',[(a,'Module',mod[a],cm(a)[0]) for a in sorted(A) if mod[a]!=cm(a)[0]]+[('00c32f10','CompilerFlags','-','/O2 /Oy /W3 /EHsc'),('00c32b80','PassPattern','PROFILE_CAPTURE_OK','PASS_00c32b80')])
st={l.split('\t')[0]:l.split('\t')[3] for l in open('rebuild/candidates/manual/naming/status/NAMES.tsv',errors='replace') if l.count('\t')>3}
mv=[(a,'generated_linkonly' if desc.get(a) and re.search('_'+a,desc[a]) else st[a],'agree_descriptive') for a in A]+[(t,st[t],'agree_descriptive') for t in('012b2f0c','012b4e80','012b2db0')]
mv+=[(f,st[f],'agree_std') for f in FUN]
w('EXPECTED_MOVES.tsv','address from to',sorted(mv))
print(len(own),'rows',len(out),'hand lines',len(mv),'moves')
