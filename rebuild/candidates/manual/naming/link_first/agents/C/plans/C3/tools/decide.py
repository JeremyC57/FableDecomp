#!/usr/bin/env python3
"""decide.py: the name that stands per landed address (N), and tmp/decide.tsv for the edit scripts: i, dir (use = a caller's spelling X becomes N; self = the
landed row's own name P becomes N; puse = a further landed row that spells the address P), home, P, X, N.
N defaults to the landed name P. BY_X = the used name of that entry stands. THIRD = neither stands: name and source. OPEN = no name proven."""
import json,re,sys,os,collections
sys.dont_write_bytecode=True
D=os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
F=json.load(open(D+'/tmp/facts3.json')); X=lambda i:F[i]['X']; P0={e['t'][2:]:e['P'] for e in F}
BY_X=dict(zip('9812c0 982550 9825a0 9825c0 9825f0 984a20 984b40 987cf0 988350 989bf0 98b230 98b280 98d870 98de90 98ebc0 991330 994510 9945b0 994870 994a40 994c80 994d20 9950f0 995770 995eb0 995fb0 9964e0 99b070 99b2a0 99bdb0 99e500 99f390 9a0390 9a0ea0 9a6610 9ac7a0 9ac870 9b02e0 9b1ff0 9b77b0 9b7870 9b84c0 9b8520 9b85a0 9b8ca0 9b8ef0 9baa10 9baa70 9be2d0 9be800 9be8f0 9bf160 9bf220 9c3a60 9c7060 9c72b0 9c7d90 9c7eb0 9ca4c0 9cae40 9cb7d0 9cb840 9cc350 9ccb20 9d34e0 9d3750 9d3e80 9d4380 9d5630 9ab2f0 9d2b50 9b71b0 9b4a20 9c6730 9c67d0 9b8070 9b5160 9d3a20'.split(),
 (3,7,8,9,11,12,13,15,18,20,22,23,38,42,47,54,61,63,64,65,66,67,71,73,74,75,76,191,192,208,219,323,328,332,338,355,357,360,364,388,389,400,402,405,408,409,419,421,429,430,431,437,438,446,455,460,464,465,471,477,484,485,494,496,518,520,525,530,543,353,512,387,374,447,448,395,377,522)))
CD='VCompareDataOffset@CBankFile@@'
VK,CA='V?$vector@KV?$allocator@K@std@@@std@@','V?$CArray@K@@'
RB='?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@'
THIRD={
'9887b0':('?SetVSMatrixConstantTransposed@CShaderRenderManager@@AAEXJABVCMatrix3x4@@K@Z','Ego_r + FableWin (3x4 overload: the landed body copies 12 floats)'),
'98d9f0':('??1?$CIndexedArray@VCCharString@@@@QAE@XZ','FableWin; the member of CShaderRenderManager whose push_back is the landed 0x0098DB20 ?push_back@?$CIndexedArray@VCCharString@@@@ (Ego_r + FableWin)'),
'98f0e0':('?SetObjectPriority@CThreadedFile@@QAEXKW4EThreadedFilePriority@@@Z','Ego_r + FableWin; loads the static CThreadedFile::Manager 0x013BC870 (Ego_d) and jumps to CThreadedFileManager::SetObjectPriority 0x0098EFF0'),
'98f370':('?WaitForObjectToFinish@CThreadedFile@@QAEXK@Z','Ego_r + FableWin; loads CThreadedFile::Manager 0x013BC870 and jumps to CThreadedFileManager::WaitForObjectToFinish 0x0098F1E0'),
'993f60':('?WritePixelFormat@CDataOutputStream@@QAEXABVCPixelFormat@@@Z','Ego_r + FableWin'),
'996970':('?CopyFrom@CDataOutputStream@@QAEXAAVCDataInputStream@@K@Z','Ego_r + FableWin; body is `in.CopyTo(*this, n)` (call 0x009964E0), only caller CDefStringTable::ReadTable 0x009D4AB0'),
'9aa880':('?_M_erase@?$_Rb_tree@VCWideString@@V1@U?$_Identity@VCWideString@@@std@@U?$less@VCWideString@@@3@V?$allocator@VCWideString@@@3@@std@@AAEXPAU?$_Rb_tree_node@VCWideString@@@2@@Z','STLport 4.6 spelling of set<CWideString>: CBankFileManager::CreatedRetailBanks (+0x38, Ego_r layout), destroyed by ~CBankFileManager 0x009A7B70'),
'9b56f0':('??$__insertion_sort@PAU?$pair@KK@std@@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@0V?$CKeyPairCompareLess@KK@@@Z','STLport; only caller is sort<pair<K,K>> 0x009B85A0'),
'9b69a0':('??$__insertion_sort@PAU?$pair@KJ@std@@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@0V?$CKeyPairCompareLess@KJ@@@Z','STLport; only caller is sort<pair<K,J>> 0x009B8520'),
'9b46b0':(P0['9b5920'],'STLport; its only caller 0x009B56F0 is called by sort<pair<K,K>> 0x009B85A0: the landed names of 0x009B46B0 and 0x009B5920 are swapped'),
'9b5920':(P0['9b46b0'],'STLport; its only caller 0x009B69A0 is called by sort<pair<K,J>> 0x009B8520: the landed names of 0x009B46B0 and 0x009B5920 are swapped'),
'9b6830':(P0['9b5670'].replace('__insertion_sort','__final_insertion_sort'),'STLport; only caller sort<pair<K,CSubDefInfo>> 0x009B84C0, callee __insertion_sort of the same instance 0x009B5670'),
'9b91f0':(P0['9b8f70'].replace('__insertion_sort','__final_insertion_sort'),'STLport; only caller 0x009B9490, callee __insertion_sort<pair<K,CDefClassInfo>> 0x009B8F70'),
'9b9490':(X(408).replace('sort_heap','sort'),'STLport; callee __introsort_loop<pair<K,CDefClassInfo>> 0x009B9320'),
'9b6eb0':('?DeallocateUnusedMemory@?$CArray@PAVCInstantiatedDefInfo@CDefinitionManager@@@@QAEXXZ','Ego_r + FableWin'),
'9be980':('?InitVirtualPixels@CDisplayManager@@AAEXXZ','Ego_r + FableWin'),
'9c7150':('?erase@?$vector@VCBufferChunk@CFileInstaller@@V?$allocator@VCBufferChunk@CFileInstaller@@@std@@@std@@QAEPAVCBufferChunk@CFileInstaller@@PAV34@0@Z','STLport 4.6 spelling with the allocator argument (as the landed 0x009C75A0)'),
'9c76d0':('?DeallocateMemory@?$CArray@VCBufferChunk@CFileInstaller@@@@QAEXXZ','Ego_r + FableWin; only caller CFileInstaller::ClearBuffers 0x009C5110'),
'9c7850':('?resize@?$vector@VCBufferChunk@CFileInstaller@@V?$allocator@VCBufferChunk@CFileInstaller@@@std@@@std@@QAEXI@Z','STLport 4.6 spelling with the allocator argument'),
'9c8250':('??0CTextEntry@NGameText@@QAE@AAV?$CCountedPointer@VCBankFileAsyncData@@@@PBVCDataBankTextEntry@1@@Z','Ego_r + FableWin'),
'9c8470':('?ReadFromDataStream@CGroupEntry@NGameText@@QAEXAAVCDataInputStream@@@Z','Ego_r + FableWin'),
'9ca660':(P0['9ca6c0'].replace('CDataBankGroupEntry','CDataBankTextEntry'),'STLport; same shape as the landed 0x009CA6C0 for the other entry class'),
'9c6d60':(P0['9cabc0'].replace('CDataBankTextEntry@NGameText','CBufferChunk@CFileInstaller'),'STLport template helper, as the landed 0x009CABC0'),
'9caeb0':('?resize@?$vector@PAVCDataBankEntry@NGameText@@V?$allocator@PAVCDataBankEntry@NGameText@@@std@@@std@@QAEXIABQAVCDataBankEntry@NGameText@@@Z','STLport; callee _M_fill_insert of the same instance 0x009CAA30, only caller CDataBank::NotifyBankSize 0x009C82C0'),
'9cbf60':('?ReadData@CBankFile@@IBEXKPAXK@Z','Ego_r + FableWin; SetPosition(offset) then Read(data, size, 0) on the stream at +0x7C; only caller CBankFileAsyncEntry::SetupRead 0x009D5970'),
'9cc300':('?EntrySetUpdate@CBankFile@@QAE_NK_N@Z','Ego_r + FableWin'),
'9cc450':('?GetTotalDataSize@CBankFile@@QBEKXZ','Ego_r + FableWin'),
'9d0630':('?InitBlockOrder@CBankFile@@AAEXXZ','Ego_r + FableWin; fills the block order vector when it is empty; callers FindEmptyBlockOffset 0x009D0EF0 and GetAllocatedBlockSize 0x009D0FC0'),
'9d0ef0':('?FindEmptyBlockOffset@CBankFile@@AAEKK@Z','Ego_r + FableWin'),
'9d0fc0':('?GetAllocatedBlockSize@CBankFile@@AAEKK@Z','Ego_r + FableWin'),
'9d2ed0':('??$__unguarded_partition@PAKK'+CD+'@std@@YIPAKPAK0K'+CD+'@Z','STLport with the PDB comparator CBankFile::CompareDataOffset (class, both PDBs)'),
'9d2fc0':('??$__unguarded_linear_insert@PAKK'+CD+'@std@@YIXPAKK'+CD+'@Z','STLport with the PDB comparator'),
'9d3040':('??$__push_heap@PAKHK'+CD+'@std@@YIXPAKHHK'+CD+'@Z','STLport with the PDB comparator; caller __adjust_heap 0x009D3750'),
'9d3ed0':('??$__final_insertion_sort@PAK'+CD+'@std@@YIXPAK0'+CD+'@Z','STLport with the PDB comparator'),
'9d48c0':('??$__introsort_loop@PAKKH'+CD+'@std@@YIXPAK00H'+CD+'@Z','STLport with the PDB comparator'),
'9d3420':('??4'+RB+'QAEAAV01@ABV01@@Z','STLport; callee _M_copy of the same instance 0x009D2D00'),
'9d40b0':(X(528).replace(VK,CA),'STLport; the map value is CArray<unsigned long> in both PDBs (_Tmap_traits<CCharString,CArray<K>,..>)'),
'9d5230':('?SetNonCached@CBankFileAsync@@QAEX_N@Z','Ego_r + FableWin; the only (bool) member of CBankFileAsync; empty in retail; stands beside CBankFileAsync::OpenFileReadWrite 0x009D5200; six callers are constructors / initialisers of CBankFileAsync classes'),
'9d8640':('?DeleteMicroThread@MicroThread@@YIXPAVMicroThreadInfo@1@@Z','Ego_r + FableWin'),
'9d81e0':('?DisableVTuneCollection@@YIXXZ','descriptive: no PDB name; Ego_d has the flag ?GStartVTuneDisabled@@3_NA; only caller GFMain'),
}
# landed rows outside the entries whose own name repeats a stand-in that the entries settle (dir=self lines under the entry named)
EXTRA=[(372,'9b1b00',''),(380,'9b1aa0',''),(520,'9d3b90','__insertion_sort'),(520,'9d4620','__partial_sort')]
OPEN={'999e50':'tree owner unknown (static map destroyed at exit 0x0122A4F0; node value without destructor)','98d120':'the map value type sits in an unnamed namespace: the landed ~CShaderStats says ?A0x868d9fcc, the used name says ?A0x3b4d561d',
'98e1b0':'empty function called once by CMainGameComponent::Run; no PDB name found','9ac9e0':'empty function (one long) called once by CMainGameComponent::Run on CGameDefinitionManager::Get(); no PDB name with that signature',
'9a6b90':'operator delete on `this`, no direct caller in landed rows','9d8460':'tree owner unknown (static map destroyed at exit 0x0122A7C0; CCharString at node +0x1C)'}
def name(e):
    h=e['t'][2:]
    if h in BY_X: return X(BY_X[h]),'X#%d %s'%(BY_X[h],F[BY_X[h]]['pX'])
    if h in THIRD: return THIRD[h]
    if h in OPEN: return None,OPEN[h]
    return e['P'],'landed '+e['pP']
if __name__=='__main__':
    assert P0['9d4380'].replace(VK,CA).replace('U?$_Rb_tree_iterator','U?$_Rb_tree_iterator')==X(530),'CArray spelling check'
    o=open(D+'/tmp/decide.tsv','w'); o.write('i\tdir\thome\tP\tX\tN\n'); seen=set(); c=collections.Counter()
    for e in F:
        N,_=name(e)
        if not N: c['open']+=1; continue
        e['N']=N
        if N!=e['P'] and e['t'] not in seen: seen.add(e['t']); o.write('%d\tself\t%s\t%s\t%s\t%s\n'%(e['i'],e['t'],e['P'],e['X'],N)); c['self']+=1
        if N!=e['X']: o.write('%d\tuse\t%s\t%s\t%s\t%s\n'%(e['i'],e['t'],e['P'],e['X'],N)); c['use']+=1
        else: c['X stands']+=1
    print(c)
    SS={l.split('\t')[0]:l.split('\t')[1] for l in open(os.environ['FABLE_ROOT']+'/rebuild/oracles/self_symbols.tsv')}
    SS['009b1aa0']=SS['009b1b00'].replace('@KJ@','@KK@')   # the landed instance (not in self_symbols.tsv)
    LB=lambda c,t: '??1?$%s@%sV?$allocator@%s@std@@@std@@QAE@XZ'%(c,t,t)   # one unit, equal bytes: lower address ~_List_base, higher ~list (EXTRA_RULES LF21, corrected 2026-12-23)
    for lo,hi,t,i in (('009ab750','009ac2b0','V?$CCountedPointer@VCRetailBank@NBankFileManager@@@@',350),('009be150','009be190','UCSubTitle@@',425),('009c6ec0','009c7020','V?$CCountedPointer@$$CBVCFileInfo@CFileInstaller@@@@',451),('009c7580','009c7760','VCActiveFile@CFileInstaller@@',458),('009d7fa0','009d80e0','V?$CCountedPointer@VCBankFileAsyncData@@@@',559)):
        for a,c,j in ((lo,'_List_base',i),(hi,'list',i+1)): o.write('%d\tself\t%s\t%s\t%s\t%s\n'%(j,a,SS[a],F[j]['X'],LB(c,t)))
    for i,h,f in EXTRA:
        P='00'+h; p=SS.get(P) or SS.get('0x'+P); N={'9b1b00':SS['009b1aa0'],'9b1aa0':SS['009b1b00'],'9d3b90':'??$__insertion_sort@PAK'+CD+'@std@@YIXPAK0'+CD+'@Z','9d4620':'??$__partial_sort@PAKK'+CD+'@std@@YIXPAK000'+CD+'@Z'}[h]
        o.write('%d\tself\t%s\t%s\t%s\t%s\n'%(i,P,p,F[i]['X'],N)); print(P,p)
