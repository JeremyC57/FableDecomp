"""CATALOG_EDITS, MANIFEST_RELABEL, LABELS, DESCRIPTIVE of k_l2"""
import re
B='LANEROOT/p9_b4/'; W=B+'w2/'; cat=open(W+'rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
def fld(a,f):
    i=cat.index("Address = '%s'"%a); b=cat[i:cat.index('}',i)]; m=re.search(f+r" = '([^']*)'",b); return m[1] if m else '-'
man={l.split('\t')[0]:l.split('\t') for l in open(W+'rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace')}
F={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(B+'k10/flags.tsv')}; ce=[];mr=[];la=[]
N={'00a65e70': ('CMemoryAllocatorFixedSize', 'RemoveChunkFromList', 'Ego_r.pdb and FableWin.pdb'), '00a65ec0': ('CMemoryAllocatorFixedSize', 'InsertChunkAtListHead', 'Ego_r.pdb and FableWin.pdb'), '00a65f00': ('CMemoryAllocatorFixedSize', 'InsertChunkAtListTail', 'Ego_r.pdb and FableWin.pdb'), '00567a40': ('std', 'find<std::_List_iterator<CTCHeroOnlineScoreboard::CClanMember>, CWideString>', 'STLport 4.6 (_algo.c); called by 0x00563920 over list<CClanMember>, calls __find 0x00567240'), '0043e1c0': ('CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>', '~CCountedPointer', 'the body of ~CCountedPointer in engine/CCountedPointer.h with ReleaseData expanded; its callers 0x0064A3ED and 0x00655EEA destroy a value'), '00f37d30': ('std', '__copy_backward_ptrs<CGPUScratchBufferTextureManager::CResourceEntry *, CGPUScratchBufferTextureManager::CResourceEntry *>', 'STLport 4.6: the function takes two iterator types')}
for a in open(B+'k_l2/rows.txt').read().split():
    if a in N:
        mod,n,ev=N[a]
        if fld(a,'Module')!=mod: ce.append((a,'Module',fld(a,'Module'),mod))
        if (man[a][1],man[a][2])!=(n,mod): mr.append((a,mod,n,man[a][1],man[a][2])); la.append((a,mod+'::'+n,ev))
    of=fld(a,'CompilerFlags'); nf=F.get(a) or (of if of!='-' else '/O2 /Oy /W3')
    if (of if of!='-' else '/O2 /Oy /W3')!=nf: ce.append((a,'CompilerFlags',of,nf))
def w(f,h,X): open(B+'k_l2/'+f,'w').write(h+'\n'+''.join('\t'.join(x)+'\n' for x in X)); print(f,len(X))
w('CATALOG_EDITS.tsv','address\tfield\told\tnew',sorted(ce)); w('MANIFEST_RELABEL.tsv','address\tmodule\tname\tmanifest_name_now\tmanifest_module_now',mr); w('LABELS.tsv','address\tname\tevidence',la)
