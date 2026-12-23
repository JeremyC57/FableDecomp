"""decide.py: the standing name P of every home of my list, with its basis. -> data/decide.tsv (addr, P, side, basis)
side: USE (P = landed name L), SELF (P = a used name U), THIRD (P = a PDB spelling that neither side has), OPEN."""
import sys; sys.path.insert(0,'.')
from base import *
import third
import bplan as BP
KEYFIX={'00a547c0': '?_M_copy@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@M@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@M@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@M@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@M@std@@@2@PAU32@0@Z', '00a7efe0': '??$__unguarded_insertion_sort_aux@PAU?$pair@_K_N@std@@U12@V?$CKeyPairCompareLess@_K_N@@@std@@YIXPAU?$pair@_K_N@0@00V?$CKeyPairCompareLess@_K_N@@@Z', '00a7f060': '??$__unguarded_insertion_sort_aux@PAU?$pair@_KPAVCANavQuadTreeNode@@@std@@U12@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@std@@YIXPAU?$pair@_KPAVCANavQuadTreeNode@@@0@00V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@Z'}
TWIN={'009f0e30':'?erase@?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@K@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@K@std@@@2@@2@@Z'}
sys.path.insert(1,'pylib')
import fam; FM=fam.F
g=third.g
Z={}
def z(a,s,why='PDB'): Z[a]=(s,why)
z('009e7f00','?TransferOut@?$CPersistTraits@VC2DVector@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAVC2DVector@@@Z')
z('009e8110','?TransferOut@?$CPersistTraits@VCRGBColour@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAVCRGBColour@@@Z')
z('009eb220','?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z')
z('009f4d40','?IsEventInQueue@CInputManager@@IBE_NABVCInputEvent@@@Z')
z('009fc250','?ProcessLoadingQueue@CResourceList@@QAEX_NN@Z')
z('009fc4a0','?SetAsMRU@CResource@@QAEXXZ')
z('009fd910','?NotifyEntryUpdated@CGraphicDataBank@@MAEXKKABV?$CArray@D@@@Z')
z('009fd990','?PrepareDataForInclusion@CGraphicDataBank@@MAEXKABV?$CArray@VCCharString@@@@KV?$CCountedPointer@VCBankStateBlock@@@@AAVCDataOutputStream@@2@Z')
z('009ff8b0','?NotifyBankSize@CGraphicDataBank@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z')
z('00a02170','?EndCritical@CHandleBasedMemoryPool@@AAEXXZ')
z('00a026d0','?GetSizeFromHandle@CHandleBasedMemoryPool@@QAEKJ@Z')   # PDB order GetPointerFromHandle 26B0, GetSizeFromHandle, Lock 26F0; same signature
z('00a028b0','?InternalSetResource@CHandleBasedMemoryPool@@IAEXJPAX@Z')
z('00a032f0','?Allocate@CHandleBasedMemoryPool@@QAE_NAAVCScopedMemoryHandle@@KK@Z')
z('00a23f00','?IsCombinationAnimation@C3DAnimationInfo@@QBE_NXZ')
z('00a39cc0','?Open@CWADFile@@UAEXABVCWideString@@W4FileAccessType@@K@Z')
z('00a3a7f0','?CompressStream@CCompressorZlib@@QAEKPAXK@Z')
z('00a3a8c0','?FinishCompressStream@CCompressorZlib@@QAEKPAXKAA_N@Z')
z('00a4b220','?CheckTermination@CASuspendableProcess@@QAE_NXZ')
z('00a5d4d0','?Initialise@CShaderResource@@AAEXAAVCShaderRenderManager@@@Z')
z('00a63020','??0CVertexShader@@AAE@ABV?$CArray@K@@PBU_D3DVERTEXELEMENT9@@ABVCCharString@@2@Z')
z('00a65690','??1CMemoryAllocatorVariableSize@@UAE@XZ')
z('00a66160','?DeleteChunk@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z')
z('00a661d0','?CreateChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@PAX@Z')
z('00a66760','?EmptyEventStore@CKeyboard@@IAEXXZ')
z('00a669e0','?ProcessMaintainedEventsFromEvent@CKeyboard@@IAEXPBVCInputEvent@@@Z')
z('00a75790','??$IsContaining@VCIsContainingSphere@@@CContainmentVolume@@ABE_NABVCIsContainingSphere@@@Z')
z('00a757f0','??$IsContaining@VCIsContainingPartOfSphere@@@CContainmentVolume@@ABE_NABVCIsContainingPartOfSphere@@@Z')
z('009fc160','?IncrementFrameCounter@CResourceList@@QAEXK@Z','two PDB sets; body adds to +0x2c = CurrentFrame of CResourceList (Ego_r layout)')
z('009f3220','?GetNextValidDimensions@CSurface@@SI?AVC2DExtentsI@@ABV2@ABVCPixelFormat@@@Z','two PDB sets; same signature as the call, twin of CTexture at 00a699d0')
z('009f8c10','?Update@CProfileManager@@QAEXXZ','two PDB sets; object is CSystemManager::ProfileManager +0xF8 (shared header)')
z('00a66750','??3CMemoryAllocatorBase@@SIXPAX@Z','two PDB sets; class operator delete, called from the ??_G of both allocators')
z('00a65e70','?RemoveChunkFromList@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z','two PDB sets; Ego_r order Remove / InsertHead / InsertTail = retail 5E70 / 5EC0 / 5F00')
z('00a65ec0','?InsertChunkAtListHead@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z','two PDB sets; PFirstChunk +0xC1C, PNextChunk +8 (Ego_r layout)')
z('00a65f00','?InsertChunkAtListTail@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z','two PDB sets; PLastChunk +0xC20, PPreviousChunk +0xC (Ego_r layout)')
z('00a77540','?IsActionPoint@CNavQuadTree@@QBE_NABVC2DVector@@@Z')
OPEN={'009f3220':'copy helper; the use reads GetSurfaceExtents(C2DCoordI const&, CPixelFormat const&), no PDB has either name',
 '009f8c10':'placeholder ?M@C009f8c10 v. stand-in CSystemObjectF8::Update; class of the object at +0xF8 unproven',
 '009fc160':'S::AddExperience is a propagated label; the use says CResourceList_009fd0c0::SetScene',
 '00a66750':'operator_delete / FreeSelf / ReleaseAllocator / ReleaseAllocator_00a66750: four guesses, no PDB name',
 '00a65e70':'landed DeleteChunk(SFixedChunk*) collides with DeleteChunk 0x00A66160: one PDB name, two addresses',
 '00a65ec0':'CGuiWindowManager::AddWindow label v. allocator list insert; which class the body belongs to is unproven',
 '00a65f00':'CGuiWindowManager::AddWindowToFront label v. allocator list append; same question',
 '00a47ef0':'generated link-only name; T of _List_base<T>::~_List_base not known',
 '00a61d20':'generated link-only name; the use says CInterfaceList (stand-in); T not known',
 '00a55400':'CMulti_00a555c0 thunk name v. ??_EC3DAnimation2 adjustor thunk: which vtable slot the thunk fills must be read first'}
# unproven on both sides, but the used name is the better one (a real std:: / PDB-class spelling against a stand-in or a propagated label)
N2={'009e3580':'?resize@?$vector@PAVCVertexBufferWin32@@V?$allocator@PAVCVertexBufferWin32@@@std@@@std@@QAEXIABQAVCVertexBufferWin32@@@Z',
 '00a5e6a0':'?resize@?$vector@PAVCShaderBase@@V?$allocator@PAVCShaderBase@@@std@@@std@@QAEXIABQAVCShaderBase@@@Z',
 '00a17480':'?insert@?$list@VCNavQuadTreeMap@@V?$allocator@VCNavQuadTreeMap@@@std@@@std@@QAE?AU?$_List_iterator@VCNavQuadTreeMap@@U?$_Nonconst_traits@VCNavQuadTreeMap@@@std@@@2@U32@@Z',
 '00a47ef0':'??1?$_List_base@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@QAE@XZ',
 '00a61d20':'??1?$_List_base@UCPendingQuery@CBusyResourceManager@@V?$allocator@UCPendingQuery@CBusyResourceManager@@@std@@@std@@QAE@XZ',
 '009e72c0':'?reserve@?$vector@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$allocator@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@2@@std@@QAEXI@Z',
 '009e7ab0':'?push_back@?$vector@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@V?$allocator@U?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@2@@Z',
 '00a34df0':'?resize@?$vector@VC3DGeneratorObject@@V?$allocator@VC3DGeneratorObject@@@std@@@std@@QAEXI@Z',
 '00a16960':'??0CNavQuadTreeMap@@QAE@ABV0@@Z',
 '009f0e30':'', '00a54b50':'', '00a46460':'', '00a5fda0':'','009e6480':'','00a7fe70':''}   # '' = the landed name stays
UPICK={'009ee7b0':0,'009f0e30':None,'009f9b30':0,'00a17480':0}
if __name__=='__main__':
    out=open(ME+'/data/decide.tsv','w'); out.write('addr\tP\tside\tbasis\n'); n=collections.Counter()
    for a,v in g.items():
        L=v[0]; up=[x for x in v if x['pu']!='.']
        if a in FM and a not in('009e6480',): r=(FM[a][2],'USE' if FM[a][2]==L['L'] else 'FAM','STLport name of the family (canon.py), element and comparator from the PDB')
        elif a in OPEN and a not in Z and a not in N2 and L['pl']=='.' and not up: r=('','OPEN',OPEN[a])
        elif L['pl']!='.': r=(L['L'],'USE','landed name in PDB sets '+L['pl'])
        elif N2.get(a)=='' and up and 'iter_swap' in up[0]['U']: r=(L['L'],'USE','STLport swap (sort internals of the family); iter_swap is the PDB build\'s other STL')
        elif up: r=(up[0]['U'],'SELF','used name in PDB sets '+up[0]['pu'])
        elif N2.get(a): r=(N2[a],'THIRD','the PDB sets hold this spelling' if pdb(N2[a]) else 'spelling of its landed STLport siblings on the PDB element type')
        elif a in N2: r=(L['L'],'USE','landed name consistent; the used name is a stand-in too')
        elif a in Z: assert pdb(Z[a][0]),a; r=(Z[a][0],'THIRD','PDB sets %s hold a third spelling of the same member%s'%(pdb(Z[a][0]),'' if Z[a][1]=='PDB' else ': '+Z[a][1]))
        else:
            better=[x for x in v if x['stU']=='d']
            full=[x for x in better if 'V?$allocator@' in x['U'] and re.search(r'\?\$(vector|list|_List_base|_Rb_tree)@',x['U'])]
            nest=[x for x in better if 'CSectionDesc@CCodeSectionManager' in x['U'] and 'CSectionDesc@CCodeSectionManager' not in L['L']]
            if nest: r=(nest[0]['U'],'SELF','CSectionDesc is nested in CCodeSectionManager (PDB); the landed name has it global')
            elif full and 'V?$allocator@' not in L['L'] and re.search(r'\?\$(vector|list|_List_base|_Rb_tree)@',L['L']): r=(full[0]['U'],'SELF','STLport 4.6 containers carry the allocator parameter; the landed name lacks it')
            elif L['stL']=='S' and better: r=(better[0]['U'],'SELF','std/STLport spelling v. stand-in; both unproven')
            elif L['stL']=='S' and [x for x in v if x['stU']=='-']: r=([x for x in v if x['stU']=='-'][0]['U'],'SELF','named spelling v. address stand-in; both unproven')
            elif L['stL']=='-' and better and '@std@@Y' in better[0]['U'] and not '@std@@Y' in L['L']: r=(better[0]['U'],'SELF','std:: algorithm spelling v. row-local copy; both unproven')
            else: r=(L['L'],'USE','landed name consistent, nothing proven against it')
        if a in KEYFIX: r=(KEYFIX[a],'SELF','std::pair / std::less are structs: V?$pair occurs 0 times in Ego_r and FableWin, U?$pair 2993 / 32724'+('; the map is C3DAnimationStats::TimingEvents, multimap<CCharString,float> in Ego_r' if a=='00a547c0' else ''))
        if a in TWIN: r=(TWIN[a],'SELF','byte twin of 009f0c40 in one unit (corrected order rule: lower = _Rb_tree::erase, higher = map::erase); the caller 009f03b0 erases from map<CCharString,unsigned long> ShortNameToHandle')
        if a in BP.SELF and BP.SELF[a][0]!=r[0]: r=(BP.SELF[a][0],'BPLAN','account B renames the held home to this (agents/B/plans/lines/%s.tsv)'%BP.SELF[a][1])
        n[r[1]]+=len(v); out.write('\t'.join((a,)+r)+'\n')
        if '-v' in sys.argv and L['pl']=='.' and not up and r[1] in('SELF',): print(a,r[1],dem([r[0]]).get(r[0],r[0])[:150],'   <<',L['dL'][:90])
    import json
    for a,s in json.load(open(ME+'/data/extra.json')).items(): out.write('%s\t%s\tSELF\tnot an entry: std::pair / less are structs (PDB); needed by the family rows that call it\n'%(a,s))
    print(n, sum(n.values()))
