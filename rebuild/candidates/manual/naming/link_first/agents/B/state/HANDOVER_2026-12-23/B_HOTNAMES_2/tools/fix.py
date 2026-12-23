exec(open('LANEROOT/p9_b6/tools/fixcommon.py').read())
import re
C=open(W2+'../build_candidates.ps1',encoding='utf-8-sig').read()
def mod(a): return re.search(r"Module = '([^']*)'",C[C.index("Address = '%s'"%a):])[1]
S='an STLport template instance (README)'
DP='std::pair<CCharString, C3DDummyObject> *'; CS='CCompareString<C3DDummyObject>'; LS='std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry>>'; IT=f'std::_Rb_tree_iterator<{LS}, ...>'; LB='CMeshBankStateBlock::CLODStateBlock'
oracle([('00a13650','std::vector<CPlane>::reserve'),('00a290e0',IT+'::operator++'),('00a2cfe0',LB+'::~CLODStateBlock'),('00a2daf0',f'std::_Construct<{LS}, {LS}>'),('00a33510','std::vector<C3DGeneratorObject>::erase'),
('00a39460','std::copy<std::pair<unsigned long, long> *, std::pair<unsigned long, long> *>'),('00a49c10','std::__uninitialized_fill_n<CLipSyncPhonemeSample *, unsigned int, CLipSyncPhonemeSample>'),
('00a6f1d0',f'std::__push_heap<{DP}, {CS}>'),('00a6fb40',f'std::__adjust_heap<{DP}, {CS}>'),('00a70280',f'std::__pop_heap<{DP}, {CS}>'),('00a71a40',f'std::sort_heap<{DP}, {CS}>')])
catalog([(a,mod(a),'std',S) for a in ('00a11210','00a2daf0','00a49c10','00a6f1d0','00a6fb40','00a70280','00a71a40')]+[('00a13650',mod('00a13650'),'std::vector<CPlane>',S),('00a290e0',mod('00a290e0'),IT,S),('00a2cfe0',mod('00a2cfe0'),LB,'both PDBs: the class stands in CMeshBankStateBlock (README)')])
descriptive(delete=['00a2cfe0'])
findings2([l.split('\t')[0] for l in open('LANEROOT/p9_b6/k78/HAND.tsv').read().split('\n')[1:] if l],{})
logs('k78/OUTDIFF.txt')
selfleaf(['00a33510','00a38080'])
diffcopy('k78')
P_=rd('PK_DEBT.tsv')
if '00a4aa10\t' not in P_:   # the spelling keeps its table line (00a495f0 still defines it), so the builder does not count the copy as gained and does not book it; step 5 does
    N_='??0CLipSyncFrameData@@QAE@ABV0@@Z'; wr('PK_DEBT.tsv',P_.rstrip('\n')+''.join(f'\n{a}\t{N_}\t00a495f0' for a in ('00a4aa10','00a4aa70'))+'\n')
    T_=rd('T3_ADD.tsv'); l_=[x for x in T_.split('\n') if '00A2CFE0' in x][0].split('\t')
    wr('T3_ADD.tsv',T_.rstrip('\n')+'\n'+'\t'.join([l_[0],'0x00A49C60',l_[2],f"unreferenced pick-any NEQ copy {N_} left by rows 0x00A4AA10 0x00A4AA70, which bind 0x00A49C60 by its own name now (only its own .debug$F / associative sections refer to it), emitted by 2 row(s): 00a4aa10 00a4aa70, comdat_cmp IDENTICAL to landed 0x00A495F0's copy; booked by hand (coordinator ruling 2026-12-18); fix the emitting header text, then drop the debt"])+'\n')
