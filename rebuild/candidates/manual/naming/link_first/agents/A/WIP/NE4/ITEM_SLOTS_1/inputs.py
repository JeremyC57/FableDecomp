"""inputs.py : (worktree root, clean) the kit's hand files from spec.py, edit.py and leaves.txt"""
import os,re,sys
I=os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0,I); from spec import C,R; import edit
K='NE3_ITEM_SLOTS_1'; D={c[0]:c for c in C}; old={l.split()[0]:l.split()[1] for l in open(I+'/leaves.txt')}; new={a:edit.leaf(*R[a]) for a in R}; A=sorted(R)
ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); mod={a:re.search(r"Address = '%s'\s+Module = '([^']*)'"%a,ps)[1] for a in A}; man={l.split('\t')[0]:l.split('\t')[1:3] for l in open('rebuild/manifest/functions.tsv',errors='replace')}
desc={l.split('\t')[0] for l in open('rebuild/oracles/descriptive_names.tsv',errors='replace')}
def w(n,h,L): open(I+'/'+n,'w').write('\t'.join(h)+'\n'+''.join('\t'.join(x)+'\n' for x in L))
does={0:'answers the address of the key at +4; read as the const overload, slot 1 has the same body',1:'answers the address of the key at +4; read as the plain overload, slot 0 has the same body',2:'answers the name the item keeps at +0x18; overrides CItem::GetName',3:'calls Validate of the table GetTable answers',5:'answers the table member at +8'}
def why(a):
    c,s=R[a]; k=D[c][4]; d=does.get(s) or (('answers the kind of key, %d'%k) if s==4 else ('%s the item %s the dispatcher\'s %s'%(('adds','to') if s==6 else ('takes','out of'))+(('own list' if k==1 else 'name-hash index at +0x10'),)) if 0 else None)
    if d is None: d="%s the item %s the dispatcher's %s"%(('adds','to')+(('own list' if k==1 else 'name-hash index at +0x10'),) if s==6 else ('takes','out of')+(('own list' if k==1 else 'name-hash index at +0x10'),))
    return 'slot %d of vtable 0x%08X: %s'%(s,D[c][1],d)
SR='libpk, no PDB or RTTI; not in the name lists of Ego_r, FableWin and Ego_d, class name not in Fable.exe as text (NE4 2026-12-23); '
w(K+'.tsv','address family kind side route target_spelling owner_rows flags'.split(),[(a,'NE4','self','self','hand_port',new[a],a,'') for a in A])
w('HAND.tsv','owner old new target'.split(),[(a,old[a],new[a],a) for a in A])
w('DESCRIPTIVE.tsv','action address symbol basis note'.split(),[('replace' if a in desc else 'add',a,new[a],'style',SR+why(a)+'; class named after its key kind and its table class '+D[R[a][0]][3]+('; was:'+old[a] if a in desc else '')) for a in A])
w('LABELS.tsv','address name evidence'.split(),[(a,R[a][0]+'::'+edit.SIG[R[a][1]][1],'descriptive (libpk, no PDB or RTTI): '+why(a)) for a in A])
w('MANIFEST_RELABEL.tsv','address module name manifest_name_now manifest_module_now'.split(),[(a,R[a][0],edit.SIG[R[a][1]][1],man[a][0],man[a][1]) for a in A])
w('CATALOG_EDITS.tsv','address field old new'.split(),[(a,'Module',mod[a],R[a][0]) for a in A])
w('EXPECTED_MOVES.tsv','address from to'.split(),[(a,'generated_linkonly' if a in desc else 'standin','agree_descriptive') for a in A])
print(len(A),'rows;',sum(a in desc for a in A),'replace a generated name')
