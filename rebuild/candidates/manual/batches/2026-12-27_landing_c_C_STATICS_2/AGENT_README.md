# C_STATICS_2: eight static variables and their containers under their original names, 58 rows

Account C link-first kit, from a draft of A (E4_STATICS_2) with twenty-three more rows. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

58 rows. 29 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 1 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_STATICS_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0050DF80 | `std::_Rb_tree_iterator<char, std::_Nonconst_traits<char>> & std::_Rb_tree_iterator<char...` | `std::_Rb_tree_iterator<signed char, std::_Nonconst_traits<signed char>> & std::_Rb_tree_iterator<signed char, std::_Nonconst_traits<signed char>>::operator--(void)` | no PDB (another library there); STLport 4.6, type from the set in 0x004FE7F0 |
| 0x00510DA0 | `void CTreeOwner_00510da0::FreeTree_CTreeOwner_00510da0(SNode *)` | `void std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>>::_M_erase(std::_Rb_tree_node<signed char> *)` | no PDB (another library there); STLport 4.6, type from the set in 0x004FE7F0 |
| 0x00512AA0 | `void clear_00512aa0(CTCCarryable *)` | `void std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>>::clear(void)` | no PDB (another library there); STLport 4.6, type from the set in 0x004FE7F0 |
| 0x00513880 | `std::_Rb_tree_iterator<char, std::_Nonconst_traits<char>> std::_Rb_tree<char, char, std...` | `std::_Rb_tree_iterator<signed char, std::_Nonconst_traits<signed char>> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>>::_...` | no PDB (another library there); STLport 4.6, type from the set in 0x004FE7F0 |
| 0x00514620 | `CRetailTree_erase00510da0::~CRetailTree_erase00510da0(void)` | `std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>>::~_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::les...` | no PDB (another library there); STLport 4.6, type from the set in 0x004FE7F0 |
| 0x00514B50 | `std::pair<std::_Rb_tree_iterator<char, std::_Nonconst_traits<char>>, bool> std::_Rb_tre...` | `std::pair<std::_Rb_tree_iterator<signed char, std::_Nonconst_traits<signed char>>, bool> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less...` | no PDB (another library there); STLport 4.6, type from the set in 0x004FE7F0 |
| 0x005159E0 | `CRetailTree_erase00510da0::~CRetailTree_erase00510da0(void)` | `std::set<signed char, std::less<signed char>>::~set<signed char, std::less<signed char>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0077F510 | `CSymbolMap * GetDoorTypeSymbolMap(void)` | `CSymbolMap const & `anonymous namespace'::GetDoorTypeSymbolMap(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0090B750 | `void dtor_0090b750(TreeList *)` | `std::_List_base<LHNetworkLib::LSocketServer *>::~_List_base<LHNetworkLib::LSocketServer *>(void)` | no PDB (another library there); STLport 4.6, type from the variable `ListOfSocketContainers` |
| 0x00999E50 | `void CTreeOwner_00999e50::FreeTree_CTreeOwner_00999e50(SNode *)` | `void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>>::_M_erase(std::_Rb_tree_node<char> *)` | no PDB (another library there); STLport 4.6, type from the variable `DebugReadOnlyDrives` |
| 0x00999F50 | `void clear_00999f50(CTCCarryable *)` | `void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>>::clear(void)` | no PDB (another library there); STLport 4.6, type from the variable `DebugReadOnlyDrives` |
| 0x00999F90 | `std::_Rb_tree_base_node0x14_00999f90::_Rb_tree_base_node0x14_00999f90(CRetailAllocator)` | `std::_Rb_tree_base<char>::_Rb_tree_base<char>(std::allocator<char> const &)` | no PDB (another library there); STLport 4.6, type from the variable `DebugReadOnlyDrives` |
| 0x00999FE0 | `std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnprovenKeyOfValue_00999...` | `std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>>::_Rb_tree<char, char, std::_Identity<char>, std::less<char>>(std::less<char> const & const &)` | no PDB (another library there); STLport 4.6, type from the variable `DebugReadOnlyDrives` |
| 0x0099A020 | `CRetailTree_erase00999e50::~CRetailTree_erase00999e50(void)` | `std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>>::~_Rb_tree<char, char, std::_Identity<char>, std::less<char>>(void)` | no PDB (another library there); STLport 4.6, type from the variable `DebugReadOnlyDrives` |
| 0x0099A0B0 | `CUnprovenContainer_00999e50::CUnprovenContainer_00999e50(void)` | `std::set<char, std::less<char>>::set<char, std::less<char>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0099A0F0 | `CRetailTree_erase00999e50::~CRetailTree_erase00999e50(void)` | `std::set<char, std::less<char>>::~set<char, std::less<char>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0099A140 | `std::_Rb_tree_node<CUnprovenValue_00999e50> * std::_Rb_tree<CUnprovenKey_00999e50, CUnp...` | `std::_Rb_tree_node<char> * std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>>::_M_copy(std::_Rb_tree_node<char> *, std::_Rb_tree_node<char> *)` | no PDB (another library there); STLport 4.6, type from the variable `DebugReadOnlyDrives` |
| 0x0099A1F0 | `std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnprovenKeyOfValue_00999...` | `std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>> & std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>>::operator=(std::_Rb_tree<char, char...` | no PDB (another library there); STLport 4.6, type from the variable `DebugReadOnlyDrives` |
| 0x009D8460 | `void CTreeOwner_009d8460::FreeTree_CTreeOwner_009d8460(SNode *)` | `void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo>>, std::less<long>>:...` | no PDB (another library there); STLport 4.6, type from the variable `ProfilingInfo` |
| 0x009D84A0 | `void clear_009d84a0(CTCCarryable *)` | `void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo>>, std::less<long>>:...` | no PDB (another library there); STLport 4.6, type from the variable `ProfilingInfo` |
| 0x009D84E0 | `CRetailTree_erase009d8460::~CRetailTree_erase009d8460(void)` | `std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo>>, std::less<long>>::~_Rb...` | no PDB (another library there); STLport 4.6, type from the variable `ProfilingInfo` |
| 0x009D8530 | `CUnprovenContainer_009d8460::CUnprovenContainer_009d8460(void)` | `std::map<long, NProfileTimer::CProfilingInfo, std::less<long>>::map<long, NProfileTimer::CProfilingInfo, std::less<long>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x009D8570 | `CRetailTree_erase009d8460::~CRetailTree_erase009d8460(void)` | `std::map<long, NProfileTimer::CProfilingInfo, std::less<long>>::~map<long, NProfileTimer::CProfilingInfo, std::less<long>>(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00A47EF0 | `void dtor_00a47ef0(TreeList *)` | `std::_List_base<std::vector<CSteeringAgent const *> *>::~_List_base<std::vector<CSteeringAgent const *> *>(void)` | no PDB (another library there); STLport 4.6, type from the variable `AgentLists` |
| 0x01228DD0 | `void GlobalMethodTailThunk_01228dd0(void)` | `_$E2` | the compiler's number; Ego_r.pdb, FableWin.pdb and Ego_d.pdb name the exit destructor of the variable |
| 0x01229B20 | `void GlobalMethodTailThunk_01229b20(void)` | `_$E2` | the compiler's number; Ego_r.pdb, FableWin.pdb and Ego_d.pdb name the exit destructor of the variable |
| 0x0122A230 | `void GlobalMethodTailThunk_0122a230(void)` | `_$E2` | the compiler's number; Ego_r.pdb, FableWin.pdb and Ego_d.pdb name the exit destructor of the variable |
| 0x0122A820 | `void GlobalMethodTailThunk_0122a820(void)` | `_$E2` | the compiler's number; Ego_r.pdb, FableWin.pdb and Ego_d.pdb name the exit destructor of the variable |
| 0x0122AAA0 | `void GlobalMethodTailThunk_0122aaa0(void)` | `_$E2` | the compiler's number; Ego_r.pdb, FableWin.pdb and Ego_d.pdb name the exit destructor of the variable |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004D1D50 | `CCRCSymbolMap::~CCRCSymbolMap(void)` | 0x01228DD0 |
| 0x0077F510 | `CSymbolMap const & `anonymous namespace'::GetDoorTypeSymbolMap(void)` | 0x0077F650 |
| 0x007E8FE0 | `void std::_Rb_tree<CThing *, std::pair<CThing *const, float>, std::_Select1st<std::pair<CThing *const, float>>, std::...` | 0x01229E80 |
| 0x0098D710 | `CVertexShaderConstantLayout::~CVertexShaderConstantLayout(void)` | 0x0122A820 |
| 0x009E5200 | `CSymbolMap::CSymbolMap(void)` | 0x0121EF30 |
| 0x00A38500 | `CCRCSymbolMap::CCRCSymbolMap(void)` | 0x0121A630 |
| 0x013B8A54 | `CCRCSymbolMap `anonymous namespace'::AttitudeSymbols` | 0x004CDB10, 0x004CE1B0, 0x004CE550, 0x0121A630, 0x01228DD0 |
| 0x013BADB0 | `bool `CSymbolMap const & __fastcall `anonymous namespace'::GetDoorTypeSymbolMap(void)'::`2'::s_loaded` | 0x0077F510 |
| 0x013BADB4 | `CSymbolMap `anonymous namespace'::DoorTypeSymbolMap` | 0x0077F510, 0x0121EF30, 0x01229B20 |
| 0x013BAF00 | `std::map<CThing *, float, std::less<CThing *>> CTCAvoidRegionExit::DistMap` | 0x007E9250, 0x0121F430, 0x01229E80 |
| 0x013BAF04 | `std::map<CThing *, float, std::less<CThing *>> CTCAvoidRegionExit::DistMap` | 0x0121F430, 0x01229E80 |
| 0x013BB664 | `std::list<LHNetworkLib::LSocketServer *> LHNetworkLib::LSocketServer::ListOfSocketContainers` | 0x0090AA40, 0x0090AEC0, 0x0090B160, 0x01221840, 0x0122A230 |
| 0x013BCA04 | `std::set<char, std::less<char>> CAFile::DebugReadOnlyDrives` | 0x01223D40, 0x0122A4F0 |
| 0x013BCA08 | `std::set<char, std::less<char>> CAFile::DebugReadOnlyDrives` | 0x01223D40, 0x0122A4F0 |
| 0x013CA86C | `std::map<long, NProfileTimer::CProfilingInfo, std::less<long>> NProfileTimer::ProfilingInfo` | 0x012240C0, 0x0122A7C0 |
| 0x013CA870 | `std::map<long, NProfileTimer::CProfilingInfo, std::less<long>> NProfileTimer::ProfilingInfo` | 0x012240C0, 0x0122A7C0 |
| 0x013CA8A8 | `_GVertexShaderConstantLayoutEmpty` | 0x01224140, 0x0122A820 |
| 0x013D2834 | `std::list<std::vector<CSteeringAgent const *> *> CNavigatorExternalInterface::AgentLists` | 0x006CD890, 0x006CDD50, 0x006CE670, 0x00A47D10, 0x00A47D80, 0x01224320, 0x0122AAA0 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x01221840 _static_init -> LHNetworkLib::LSocketServer, 0x0122A230 _global -> LHNetworkLib::LSocketServer, 0x01224320 _static_init -> CNavigatorExternalInterface, 0x0122AAA0 _global -> CNavigatorExternalInterface, 0x0121F430 _static_init -> CTCAvoidRegionExit, 0x01229E80 _unattributed -> CTCAvoidRegionExit, 0x01223D40 _static_init -> CAFile, 0x0122A4F0 _unattributed -> CAFile, 0x012240C0 _static_init -> NProfileTimer, 0x0122A7C0 _unattributed -> NProfileTimer, 0x0121EF30 _static_init -> _global, 0x0121A630 _static_init -> _global, 0x01224140 StaticInitialization -> _global, 0x00999E50 _unattributed -> std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>, 0x00999F50 _global -> std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>, 0x00999F90 std::_Rb_tree_base<node0x14_00999f90> -> std::_Rb_tree_base<char, std::allocator<char>>, 0x00999FE0 std::_Rb_tree<CUnprovenKey_00999e50,CUnprovenValue_00999e50,CUnprovenKeyOfValue_00999e50,std::less<CUnprovenKey_00999e50>,std::allocator<CUnprovenValue_00999e50> > -> std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>, 0x0099A020 CRetailTree_erase00999e50 -> std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>, 0x0099A0B0 CUnprovenContainer_00999e50 -> std::set<char, std::less<char>, std::allocator<char>>, 0x0099A0F0 CRetailTree_erase00999e50 -> std::set<char, std::less<char>, std::allocator<char>>, 0x0099A140 std::_Rb_tree -> std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>, 0x0099A1F0 std::_Rb_tree -> std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>, 0x009D8460 _unattributed -> std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo>>, std::less<long>, std::allocator<std::pair<long const, NProfileTimer::CProfilingInfo>>>, 0x009D84A0 _global -> std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo>>, std::less<long>, std::allocator<std::pair<long const, NProfileTimer::CProfilingInfo>>>, 0x009D84E0 CRetailTree_erase009d8460 -> std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NProfileTimer::CProfilingInfo>>, std::less<long>, std::allocator<std::pair<long const, NProfileTimer::CProfilingInfo>>>, 0x0090B750 _global -> std::_List_base<LHNetworkLib::LSocketServer*, std::allocator<LHNetworkLib::LSocketServer*>>, 0x00A47EF0 _global -> std::_List_base<std::vector<CSteeringAgent const*, std::allocator<CSteeringAgent const*>>*, std::allocator<std::vector<CSteeringAgent const*, std::allocator<CSteeringAgent const*>>*>>, 0x0050DF80 std::_Rb_tree_iterator<char, std::_Nonconst_traits<char>> -> std::_Rb_tree_iterator<signed char, std::_Nonconst_traits<signed char>>, 0x00510DA0 _unattributed -> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char>>, 0x00512AA0 _global -> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char>>, 0x00513880 std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>> -> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char>>, 0x00514620 CRetailTree_erase00510da0 -> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char>>, 0x00514B50 std::_Rb_tree<char,char,std::_Identity<char>,std::less<char>,std::allocator<char>> -> std::_Rb_tree<signed char, signed char, std::_Identity<signed char>, std::less<signed char>, std::allocator<signed char>>, 0x005159E0 CRetailTree_erase00510da0 -> std::set<signed char, std::less<signed char>, std::allocator<signed char>>, 0x009D8530 CUnprovenContainer_009d8460 -> std::map<long, NProfileTimer::CProfilingInfo, std::less<long>, std::allocator<std::pair<long const, NProfileTimer::CProfilingInfo>>>, 0x009D8570 CRetailTree_erase009d8460 -> std::map<long, NProfileTimer::CProfilingInfo, std::less<long>, std::allocator<std::pair<long const, NProfileTimer::CProfilingInfo>>>.

**Not a plain rename.** Eight static variables had made-up names and types (`g_tree_013bca04`, `g_CStatic_009e5200_013badb4`, `CUnprovenGlobal_013CA8A8`), often a different one in each row that uses the variable. The STLport functions that build and destroy them had names of made-up tree and list classes. Two more were named, but not as in the PDBs: `ListOfSocketContainers` and `AgentLists` were public. The kit has 58 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01241D74 | `CNavigatorExternalInterface` | 25 | 25 | 0, 1 | 25 | 0, 1 | 0x006CD7B0 0x006CD890 0x006CDD50 0x006CE670 0x006CE710 |
| 0x0129B9B0 | `CVertexShaderConstantLayoutEmpty` | 2 | 2 | 0 | 2 | 0 | 0x009E1690 0x009E1850 0x01224140 0x0122A820 |
The table of `CNavigatorExternalInterface` in 0x006CD890 and the two rows that include it is as at HEAD: 25 slots, all named, but the copy of its deleting destructor in these objects (31 bytes) is not the one of 0x004DF532. The kit does not touch it.

**Renamed homes.** 29 homes change their name. 6 of the new names are in the PDBs. Not in this spelling in a PDB: 0x0050DF80 0x00510DA0 0x00512AA0 0x00513880 0x00514620 0x00514B50 0x0090B750 0x00999E50 0x00999F50 0x00999F90 0x00999FE0 0x0099A020 0x0099A140 0x0099A1F0 0x009D8460 0x009D84A0 0x009D84E0 0x00A47EF0 0x01228DD0 0x01229B20 0x0122A230 0x0122A820 0x0122AAA0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x0090B750 | `?dtor_0090b750@@YIXPAUTreeList@@@Z` | `??1?$_List_base@PAVLSocketServer@LHNetworkLib@@V?$allocator@PAVLSocketServer@LHNetworkLib@@@std@@@std@@QAE@XZ` |
| 0x00999E50 | `?FreeTree_CTreeOwner_00999e50@CTreeOwner_00999e50@@QAEXPAUSNode@@@Z` | `?_M_erase@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEXPAU?$_Rb_tree_node@D@2@@Z` |
| 0x00999F50 | `?clear_00999f50@@YIXPAVCTCCarryable@@@Z` | `?clear@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAEXXZ` |
| 0x00999F90 | `??0_Rb_tree_base_node0x14_00999f90@std@@QAE@UCRetailAllocator@@@Z` | `??0?$_Rb_tree_base@DV?$allocator@D@std@@@std@@QAE@ABV?$allocator@D@1@@Z` |
| 0x00999FE0 | `??0?$_Rb_tree@UCUnprovenKey_00999e50@@UCUnprovenValue_00999e50@@UCUnprovenKeyOfValue_00999e50@@U?$less@UCUnprovenKey_00999e50@@@std@@V?$allocator@UCUnprovenValue_00999e50@@@5@@std@@QAE@ABU?$less@UCUnprovenKey_00999e50@@@1@ABV?$allocator@UCUnprovenValue_00999e50@@@1@@Z` | `??0?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAE@ABU?$less@D@1@ABV?$allocator@D@1@@Z` |
| 0x0099A020 | `??1CRetailTree_erase00999e50@@QAE@XZ` | `??1?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAE@XZ` |
| 0x0099A0B0 | `??0CUnprovenContainer_00999e50@@QAE@XZ` | `??0?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@QAE@XZ` |
| 0x0099A0F0 | `??1CRetailTree_erase00999e50@@QAE@XZ` | `??1?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@QAE@XZ` |
| 0x0099A140 | `?_M_copy@?$_Rb_tree@UCUnprovenKey_00999e50@@UCUnprovenValue_00999e50@@UCUnprovenKeyOfValue_00999e50@@U?$less@UCUnprovenKey_00999e50@@@std@@V?$allocator@UCUnprovenValue_00999e50@@@5@@std@@AAEPAU?$_Rb_tree_node@UCUnprovenValue_00999e50@@@2@PAU32@0@Z` | `?_M_copy@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEPAU?$_Rb_tree_node@D@2@PAU32@0@Z` |
| 0x0099A1F0 | `??4?$_Rb_tree@UCUnprovenKey_00999e50@@UCUnprovenValue_00999e50@@UCUnprovenKeyOfValue_00999e50@@U?$less@UCUnprovenKey_00999e50@@@std@@V?$allocator@UCUnprovenValue_00999e50@@@5@@std@@QAEAAV01@ABV01@@Z` | `??4?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAEAAV01@ABV01@@Z` |
| 0x009D8460 | `?FreeTree_CTreeOwner_009d8460@CTreeOwner_009d8460@@QAEXPAUSNode@@@Z` | `?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@U?$_Select1st@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@Z` |
| 0x009D84A0 | `?clear_009d84a0@@YIXPAVCTCCarryable@@@Z` | `?clear@?$_Rb_tree@JU?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@U?$_Select1st@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@std@@QAEXXZ` |
| 0x009D84E0 | `??1CRetailTree_erase009d8460@@QAE@XZ` | `??1?$_Rb_tree@JU?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@U?$_Select1st@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@std@@QAE@XZ` |
| 0x00A47EF0 | `?dtor_00a47ef0@@YIXPAUTreeList@@@Z` | `??1?$_List_base@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@QAE@XZ` |
| 0x01228DD0 | `?GlobalMethodTailThunk_01228dd0@@YIXXZ` | `_$E2` |
| 0x01229B20 | `?GlobalMethodTailThunk_01229b20@@YIXXZ` | `_$E2` |
| 0x0122A230 | `?GlobalMethodTailThunk_0122a230@@YIXXZ` | `_$E2` |
| 0x0122A820 | `?GlobalMethodTailThunk_0122a820@@YIXXZ` | `_$E2` |
| 0x0122AAA0 | `?GlobalMethodTailThunk_0122aaa0@@YIXXZ` | `_$E2` |
| 0x0077F510 | `?GetDoorTypeSymbolMap@@YIPAVCSymbolMap@@XZ` | `?GetDoorTypeSymbolMap@?A0xe24fd242@@YIABVCSymbolMap@@XZ` |
| 0x0050DF80 | `??F?$_Rb_tree_iterator@DU?$_Nonconst_traits@D@std@@@std@@QAEAAU01@XZ` | `??F?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@std@@QAEAAU01@XZ` |
| 0x00510DA0 | `?FreeTree_CTreeOwner_00510da0@CTreeOwner_00510da0@@QAEXPAUSNode@@@Z` | `?_M_erase@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@AAEXPAU?$_Rb_tree_node@C@2@@Z` |
| 0x00512AA0 | `?clear_00512aa0@@YIXPAVCTCCarryable@@@Z` | `?clear@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@QAEXXZ` |
| 0x00513880 | `?_M_insert@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAE?AU?$_Rb_tree_iterator@DU?$_Nonconst_traits@D@std@@@2@PAU_Rb_tree_node_base@2@0ABD0@Z` | `?_M_insert@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@AAE?AU?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@2@PAU_Rb_tree_node_base@2@0ABC0@Z` |
| 0x00514620 | `??1CRetailTree_erase00510da0@@QAE@XZ` | `??1?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@QAE@XZ` |
| 0x00514B50 | `?insert_unique@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@DU?$_Nonconst_traits@D@std@@@std@@_N@2@ABD@Z` | `?insert_unique@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@std@@_N@2@ABC@Z` |
| 0x005159E0 | `??1CRetailTree_erase00510da0@@QAE@XZ` | `??1?$set@CU?$less@C@std@@V?$allocator@C@2@@std@@QAE@XZ` |
| 0x009D8530 | `??0CUnprovenContainer_009d8460@@QAE@XZ` | `??0?$map@JVCProfilingInfo@NProfileTimer@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@4@@std@@QAE@XZ` |
| 0x009D8570 | `??1CRetailTree_erase009d8460@@QAE@XZ` | `??1?$map@JVCProfilingInfo@NProfileTimer@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@4@@std@@QAE@XZ` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x004D1D50 | `?Invoke_004d1d50@AutoTinyThunkTarget@@QAEXXZ` | `??1CCRCSymbolMap@@UAE@XZ` | 0x01228DD0 |
| 0x0050DF80 | `??F?$_Rb_tree_iterator@DU?$_Nonconst_traits@D@std@@@std@@QAEAAU01@XZ` | `??F?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@std@@QAEAAU01@XZ` | 0x00514B50 |
| 0x00510DA0 | `?Detach_00510da0@CTCCarryable@@QAEXI@Z` | `?_M_erase@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@AAEXPAU?$_Rb_tree_node@C@2@@Z` | 0x00512AA0 |
| 0x00510DA0 | `?Erase@CRetailTree_erase00510da0@@QAEXPAUnode@1@@Z` | `?_M_erase@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@AAEXPAU?$_Rb_tree_node@C@2@@Z` | 0x00514620 |
| 0x00510DA0 | `?_M_erase@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEXPAU?$_Rb_tree_node@D@2@@Z` | `?_M_erase@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@AAEXPAU?$_Rb_tree_node@C@2@@Z` | 0x004FE7F0 |
| 0x00513880 | `?_M_insert@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAE?AU?$_Rb_tree_iterator@DU?$_Nonconst_traits@D@std@@@2@PAU_Rb_tree_node_base@2@0ABD0@Z` | `?_M_insert@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@AAE?AU?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@2@PAU_Rb_tree_node_base@2@0ABC0@Z` | 0x00514B50 |
| 0x00514B50 | `?insert_unique@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@DU?$_Nonconst_traits@D@std@@@std@@_N@2@ABD@Z` | `?insert_unique@?$_Rb_tree@CCU?$_Identity@C@std@@U?$less@C@2@V?$allocator@C@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@CU?$_Nonconst_traits@C@std@@@std@@_N@2@ABC@Z` | 0x004FE7F0 |
| 0x0077F510 | `?GetDoorTypeSymbolMap@@YIPAVCSymbolMap@@XZ` | `?GetDoorTypeSymbolMap@?A0xe24fd242@@YIABVCSymbolMap@@XZ` | 0x0077F650 |
| 0x007E8FE0 | `?Erase_007e8fe0@CRetailTree@@QAEXPAUSNode@@@Z` | `?_M_erase@?$_Rb_tree@PAVCThing@@U?$pair@QAVCThing@@M@std@@U?$_Select1st@U?$pair@QAVCThing@@M@std@@@3@U?$less@PAVCThing@@@3@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@QAVCThing@@M@std@@@2@@Z` | 0x01229E80 |
| 0x0090B750 | `?Invoke_0090b750@AutoTinyThunkTarget@@QAEXXZ` | `??1?$_List_base@PAVLSocketServer@LHNetworkLib@@V?$allocator@PAVLSocketServer@LHNetworkLib@@@std@@@std@@QAE@XZ` | 0x0122A230 |
| 0x0098D710 | `?Invoke_0098d710@AutoTinyThunkTarget@@QAEXXZ` | `??1CVertexShaderConstantLayout@@UAE@XZ` | 0x0122A820 |
| 0x00999E50 | `?Detach_00999e50@CTCCarryable@@QAEXI@Z` | `?_M_erase@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEXPAU?$_Rb_tree_node@D@2@@Z` | 0x00999F50 |
| 0x00999E50 | `?Erase@CRetailTree_erase00999e50@@QAEXPAUnode@1@@Z` | `?_M_erase@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEXPAU?$_Rb_tree_node@D@2@@Z` | 0x0099A020 0x0099A0F0 |
| 0x00999E50 | `?Erase_00999e50@CRetailTree@@QAEXPAUSNode@@@Z` | `?_M_erase@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEXPAU?$_Rb_tree_node@D@2@@Z` | 0x0122A4F0 |
| 0x00999E50 | `?_M_erase@?$_Rb_tree@UCUnprovenKey_00999e50@@UCUnprovenValue_00999e50@@UCUnprovenKeyOfValue_00999e50@@U?$less@UCUnprovenKey_00999e50@@@std@@V?$allocator@UCUnprovenValue_00999e50@@@5@@std@@AAEXPAU?$_Rb_tree_node@UCUnprovenValue_00999e50@@@2@@Z` | `?_M_erase@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEXPAU?$_Rb_tree_node@D@2@@Z` | 0x0099A1F0 |
| 0x0099A140 | `?_M_copy@?$_Rb_tree@UCUnprovenKey_00999e50@@UCUnprovenValue_00999e50@@UCUnprovenKeyOfValue_00999e50@@U?$less@UCUnprovenKey_00999e50@@@std@@V?$allocator@UCUnprovenValue_00999e50@@@5@@std@@AAEPAU?$_Rb_tree_node@UCUnprovenValue_00999e50@@@2@PAU32@0@Z` | `?_M_copy@?$_Rb_tree@DDU?$_Identity@D@std@@U?$less@D@2@V?$allocator@D@2@@std@@AAEPAU?$_Rb_tree_node@D@2@PAU32@0@Z` | 0x0099A1F0 |
| 0x009D8460 | `?Detach_009d8460@CTCCarryable@@QAEXI@Z` | `?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@U?$_Select1st@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@Z` | 0x009D84A0 |
| 0x009D8460 | `?Erase@CRetailTree_erase009d8460@@QAEXPAUnode@1@@Z` | `?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@U?$_Select1st@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@Z` | 0x009D84E0 0x009D8570 |
| 0x009D8460 | `?Erase_009d8460@CRetailTree@@QAEXPAUSNode@@@Z` | `?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@U?$_Select1st@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@2@@Z` | 0x0122A7C0 |
| 0x009E5200 | `??0CStatic_009e5200@@QAE@XZ` | `??0CSymbolMap@@QAE@XZ` | 0x0121EF30 |
| 0x00A38500 | `??0CStatic_00a38500@@QAE@XZ` | `??0CCRCSymbolMap@@QAE@XZ` | 0x0121A630 |
| 0x00A47EF0 | `?Invoke_00a47ef0@AutoTinyThunkTarget@@QAEXXZ` | `??1?$_List_base@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@QAE@XZ` | 0x0122AAA0 |
| 0x013B8A54 | `?g_AutoTinyThunkObject_013b8a54@@3UAutoTinyThunkTarget@@A` | `?AttitudeSymbols@?A0xd72a006d@@3VCCRCSymbolMap@@A` | 0x01228DD0 |
| 0x013B8A54 | `?g_CStatic_00a38500_013b8a54@@3UCStatic_00a38500@@A` | `?AttitudeSymbols@?A0xd72a006d@@3VCCRCSymbolMap@@A` | 0x0121A630 |
| 0x013B8A54 | `?g_MiscDefTypesSymbolMap@@3VCCRCSymbolMap@@A` | `?AttitudeSymbols@?A0xd72a006d@@3VCCRCSymbolMap@@A` | 0x004CDB10 0x004CE1B0 0x004CE550 |
| 0x013BADB0 | `?s_loaded@?1??GetDoorTypeSymbolMap@@YIPAVCSymbolMap@@XZ@4_NA` | `?s_loaded@?1??GetDoorTypeSymbolMap@?A0xe24fd242@@YIABVCSymbolMap@@XZ@4_NA` | 0x0077F510 |
| 0x013BADB4 | `?g_AutoTinyThunkObject_013badb4@@3UAutoTinyThunkTarget@@A` | `?DoorTypeSymbolMap@?A0xe24fd242@@3VCSymbolMap@@A` | 0x01229B20 |
| 0x013BADB4 | `?g_CStatic_009e5200_013badb4@@3UCStatic_009e5200@@A` | `?DoorTypeSymbolMap@?A0xe24fd242@@3VCSymbolMap@@A` | 0x0121EF30 |
| 0x013BADB4 | `?g_DoorTypeSymbolMap@@3VCSymbolMap@@A` | `?DoorTypeSymbolMap@?A0xe24fd242@@3VCSymbolMap@@A` | 0x0077F510 |
| 0x013BAF00 | `?DistMap@CTCAvoidRegionExit@@2UCDistMap@@A` | `?DistMap@CTCAvoidRegionExit@@0V?$map@PAVCThing@@MU?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@A` | 0x007E9250 |
| 0x013BAF00 | `?g_tree_013baf00@@3UCRetailTree_node0x18@@A` | `?DistMap@CTCAvoidRegionExit@@0V?$map@PAVCThing@@MU?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@A` | 0x0121F430 |
| 0x013BAF00 | `_g_Cleanup_LTextTreeWalker_0_01229e80` | `?DistMap@CTCAvoidRegionExit@@0V?$map@PAVCThing@@MU?$less@PAVCThing@@@std@@V?$allocator@U?$pair@QAVCThing@@M@std@@@3@@std@@A` | 0x01229E80 |
| 0x013BB664 | `?ListOfSocketContainers@LSocketServer@LHNetworkLib@@2V?$list@PAVLSocketServer@LHNetworkLib@@V?$allocator@PAVLSocketServer@LHNetworkLib@@@std@@@std@@A` | `?ListOfSocketContainers@LSocketServer@LHNetworkLib@@0V?$list@PAVLSocketServer@LHNetworkLib@@V?$allocator@PAVLSocketServer@LHNetworkLib@@@std@@@std@@A` | 0x0090AA40 0x0090AEC0 0x0090B160 |
| 0x013BB664 | `?g_AutoTinyThunkObject_013bb664@@3UAutoTinyThunkTarget@@A` | `?ListOfSocketContainers@LSocketServer@LHNetworkLib@@0V?$list@PAVLSocketServer@LHNetworkLib@@V?$allocator@PAVLSocketServer@LHNetworkLib@@@std@@@std@@A` | 0x0122A230 |
| 0x013BB664 | `?g_list_013bb664@@3UCRetailList_node0xc@@A` | `?ListOfSocketContainers@LSocketServer@LHNetworkLib@@0V?$list@PAVLSocketServer@LHNetworkLib@@V?$allocator@PAVLSocketServer@LHNetworkLib@@@std@@@std@@A` | 0x01221840 |
| 0x013BCA04 | `?g_tree_013bca04@@3UCRetailTree_node0x14@@A` | `?DebugReadOnlyDrives@CAFile@@0V?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@A` | 0x01223D40 |
| 0x013BCA04 | `_g_Cleanup_LTextTreeWalker_5_0122a4f0` | `?DebugReadOnlyDrives@CAFile@@0V?$set@DU?$less@D@std@@V?$allocator@D@2@@std@@A` | 0x0122A4F0 |
| 0x013CA86C | `?g_tree_013ca86c@@3UCRetailTree_node0x28@@A` | `?ProfilingInfo@NProfileTimer@@3V?$map@JVCProfilingInfo@NProfileTimer@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@4@@std@@A` | 0x012240C0 |
| 0x013CA86C | `_g_Cleanup_LTextTreeWalker_6_0122a7c0` | `?ProfilingInfo@NProfileTimer@@3V?$map@JVCProfilingInfo@NProfileTimer@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCProfilingInfo@NProfileTimer@@@std@@@4@@std@@A` | 0x0122A7C0 |
| 0x013CA8A8 | `?CUnprovenGlobal_013CA8A8@@3VCVertexShaderConstantLayoutEmpty@@A` | `_GVertexShaderConstantLayoutEmpty` | 0x01224140 |
| 0x013CA8A8 | `?g_AutoTinyThunkObject_013ca8a8@@3UAutoTinyThunkTarget@@A` | `_GVertexShaderConstantLayoutEmpty` | 0x0122A820 |
| 0x013D2834 | `?AgentLists@CNavigatorExternalInterface@@2UCAgentLists_Retail@@A` | `?AgentLists@CNavigatorExternalInterface@@1V?$list@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@A` | 0x01224320 |
| 0x013D2834 | `?AgentLists@CNavigatorExternalInterface@@2V?$list@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@A` | `?AgentLists@CNavigatorExternalInterface@@1V?$list@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@A` | 0x006CD890 0x006CDD50 0x006CE670 0x00A47D10 0x00A47D80 |
| 0x013D2834 | `?g_AutoTinyThunkObject_013d2834@@3UAutoTinyThunkTarget@@A` | `?AgentLists@CNavigatorExternalInterface@@1V?$list@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@V?$allocator@PAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@@2@@std@@A` | 0x0122AAA0 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00510DA0 | CTreeOwner_00510da0 SNode | none |
| 0x00512AA0 | CTCCarryable CTCCarryableNode | none |
| 0x00514620 | CRetailTree_erase00510da0 node | none |
| 0x005159E0 | CRetailTree_erase00510da0 node | none |
| 0x0077F510 | CSymbolMap | CWideString |
| 0x0077F650 | CSymbolMap | CCharString CPersistContext CTCHeroCentreDoorMarker |
| 0x007E9250 | CDistMap CDistMapIterator CTCAvoidRegionExit SDistNode SRbNodeBase | none |
| 0x0090B750 | TreeList TreeNode | none |
| 0x00999E50 | CTreeOwner_00999e50 SNode | none |
| 0x00999F50 | CTCCarryable CTCCarryableNode | none |
| 0x00999F90 | CRetailAllocator _Rb_tree_base_node0x14_00999f90 | none |
| 0x00999FE0 | CUnprovenKeyOfValue_00999e50 CUnprovenKey_00999e50 CUnprovenValue_00999e50 _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator bidirectional_iterator_tag binary_function forward_iterator_tag input_iterator_tag iterator_traits less pair | none |
| 0x0099A020 | CRetailTree_erase00999e50 node | none |
| 0x0099A0B0 | CUnprovenContainer_00999e50 CUnprovenKeyOfValue_00999e50 CUnprovenKey_00999e50 CUnprovenValue_00999e50 _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator bidirectional_iterator_tag binary_function forward_iterator_tag input_iterator_tag iterator_traits less pair | none |
| 0x0099A0F0 | CRetailTree_erase00999e50 node | none |
| 0x0099A140 | CUnprovenKeyOfValue_00999e50 CUnprovenKey_00999e50 CUnprovenValue_00999e50 _Identity _Rb_tree _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy allocator less | none |
| 0x0099A1F0 | CUnprovenKeyOfValue_00999e50 CUnprovenKey_00999e50 CUnprovenValue_00999e50 _Identity _Rb_tree _Rb_tree_node _Rb_tree_node_base _Select1st allocator less map pair | none |
| 0x009D8460 | CCharString CTreeOwner_009d8460 SNode | none |
| 0x009D84A0 | CTCCarryable CTCCarryableNode | none |
| 0x009D84E0 | CRetailTree_erase009d8460 node | none |
| 0x009D8530 | CUnprovenContainer_009d8460 CUnprovenKeyOfValue_009d8460 CUnprovenKey_009d8460 CUnprovenValue_009d8460 _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator bidirectional_iterator_tag binary_function forward_iterator_tag input_iterator_tag iterator_traits less pair | none |
| 0x009D8570 | CRetailTree_erase009d8460 node | none |
| 0x00A47D80 | CNavigatorExternalInterface _List_base _List_iterator _List_iterator_base _List_node _List_node_base _STLP_alloc_proxy _Vector_base allocator list vector | none |
| 0x00A47EF0 | TreeList TreeNode | none |
| 0x0121A630 | CStatic_00a38500 | none |
| 0x0121EF30 | CStatic_009e5200 | none |
| 0x0121F430 | CRetailTree_node0x18 node | none |
| 0x01221840 | CRetailList_node0xc node | none |
| 0x01223D40 | CRetailTree_node0x14 node | none |
| 0x012240C0 | CRetailTree_node0x28 node | none |
| 0x01224320 | CAgentLists_Retail CNavigatorExternalInterface node | none |
| 0x01228DD0 | AutoTinyThunkTarget | none |
| 0x01229B20 | AutoTinyThunkTarget | none |
| 0x01229E80 | CRetailTree SNode | none |
| 0x0122A230 | AutoTinyThunkTarget | none |
| 0x0122A4F0 | CRetailTree SNode | none |
| 0x0122A7C0 | CRetailTree SNode | none |
| 0x0122A820 | AutoTinyThunkTarget | none |
| 0x0122AAA0 | AutoTinyThunkTarget | none |

**New headers** (one class each):

- engine/NProfileTimer_CProfilingInfo.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAFile.h | FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES | declares the private static `DebugReadOnlyDrives`, a `std::set<char>` (all three PDBs) | 0x01223D40 |
| engine/CCRCSymbolMap.h | FABLE_RETAIL_CCRCSYMBOLMAP_CTOR | declares the constructor and the destructor, both out of line (0x00A38500, 0x004D1D50) | 0x0121A630 |

**The eight variables.** Each name stands in Ego_r.pdb, FableWin.pdb and Ego_d.pdb; the raw files were read for this, not a list made from them.

| Address | Variable | Access | Defined in | Exit destructor |
|---|---|---|---|---|
| 0x013BB664 | `LHNetworkLib::LSocketServer::ListOfSocketContainers` | private | 0x01221840 | 0x0122A230 |
| 0x013D2834 | `CNavigatorExternalInterface::AgentLists` | protected | 0x01224320 | 0x0122AAA0 |
| 0x013BAF00 | `CTCAvoidRegionExit::DistMap` | private | 0x0121F430 | 0x01229E80 |
| 0x013BCA04 | `CAFile::DebugReadOnlyDrives` | private | 0x01223D40 | 0x0122A4F0 |
| 0x013CA86C | `NProfileTimer::ProfilingInfo` | - | 0x012240C0 | 0x0122A7C0 |
| 0x013BADB4 | `DoorTypeSymbolMap`, unnamed namespace | - | 0x0121EF30 | 0x01229B20 |
| 0x013B8A54 | `AttitudeSymbols`, unnamed namespace | - | 0x0121A630 | 0x01228DD0 |
| 0x013CA8A8 | `GVertexShaderConstantLayoutEmpty` | - | 0x01224140 | 0x0122A820 |

An exit destructor has no text of its own: it includes the file that defines the variable, and the compiler writes both functions from that definition. `GVertexShaderConstantLayoutEmpty` is static: the PDBs name it only inside the names of its initializer and its exit destructor, and the rows bind it as `_GVertexShaderConstantLayoutEmpty`, the symbol the compiler gives a static variable. The tracker calls it agree_unverified for that reason. The symbols `_$E1` and `_$E2` are the compiler's numbers within one file (SELF_MULTI_OK.tsv).

**The constructor `CVertexShaderConstantLayoutEmpty` (0x009E1690).** The initializer 0x01224140 holds it expanded, and the object of its file has a copy of the function too, so the home has to be pick-any. The class records of Ego_r.pdb and FableWin.pdb say that it was written, not made by the compiler. It was written in the class: in lib_render_manager_2d.obj of FableWin.pdb, a debug build, number 165 is the initializer, its first user, 166 is the constructor, 167 `PeekName`, 168 the deleting destructor and 169 the destructor. A constructor written outside the class stands before every initializer there (both forms were compiled with VC7.1 for this, by A). It also fits that Fable.exe has it among the template instances of the object and expanded in 0x01224140, which alone would not be enough. FableWin.pdb and Ego_d.pdb have it as a separate function, Ego_r.pdb does not. The row includes the file of 0x01224140 now (HOME_CHANGE.tsv).

**STLport functions.** Sixteen functions of `std::set<char>`, `std::map<long, NProfileTimer::CProfilingInfo>` and the two lists come from the shared stlport/ headers. Five names of this kit stand in FableWin.pdb and Ego_d.pdb: the constructor and the destructor of the set (0x0099A0B0, 0x0099A0F0) and of the map (0x009D8530, 0x009D8570), and `~set<signed char>` (0x005159E0). The others are in no PDB, because those builds use another library; they follow from the type of the variable, which the PDBs do give. 0x009D8530 and 0x009D8570 had made-up names and local models of the whole tree; without them the kit would have left 0x009D8570 with its made-up name as the only one, and the tracker would have counted that as an agreement. 0x0099A020 (`~_Rb_tree`) and 0x0099A0F0 (`~set`) have the same bytes; each stands next to the constructor of its class.

**The set in 0x004FE7F0 is a `std::set<signed char>` (eight rows).** HEAD called it a `std::set<char>`, and so gave 0x00510DA0 the name `_M_erase` of the `char` tree. That name belongs to 0x00999E50, which the `std::set<char>` CAFile::DebugReadOnlyDrives uses. The local set of CWorldMap::GetSoundThemesUsedInCurrentRegion takes `CGameMapCell::SoundTheme`, a signed char in Ego_r.pdb. The row now reads it through `CGameMapCell::GetSoundTheme` (`?GetSoundTheme@CGameMapCell@@QBECXZ` in FableWin.pdb and Ego_d.pdb), which returns it by value; with the bare member the code is not the one of Fable.exe. All three PDBs have `std::set<signed char>`. A draft of account B (B_BANKTREES_1) came to the same result.

| Address | Function | Why this one |
|---|---|---|
| 0x00514B50 | `_Rb_tree<signed char>::insert_unique` | called by 0x004FE7F0 |
| 0x00513880 | `_Rb_tree<signed char>::_M_insert` | called by 0x00514B50 |
| 0x0050DF80 | `_Rb_tree_iterator<signed char>::operator--` | called by 0x00514B50 only |
| 0x00510DA0 | `_Rb_tree<signed char>::_M_erase` | called by 0x004FE7F0 |
| 0x00512AA0 | `_Rb_tree<signed char>::clear` | calls 0x00510DA0 |
| 0x00514620 | `~_Rb_tree<signed char>` | calls 0x00510DA0; 0x005145E0 in front of it returns with `ret 8`, the tree's constructor with two arguments |
| 0x005159E0 | `~set<signed char>` | calls 0x00510DA0; 0x005159A0 in front of it returns with a plain `ret`, the constructor of the set |

0x00514620 and 0x005159E0 have the same bytes and had one made-up class name; no function calls them. The constructors in front tell them apart, as in the proven family of `std::set<char>`: 0x00999FE0 (`ret 8`) before 0x0099A020, and 0x0099A0B0 (`ret`) before 0x0099A0F0.

**`LSocketServer` in four rows.** 0x0090AA40, 0x0090AEC0 and 0x0090B160 bound the list under the public name. Their local classes now have the access of the PDB class records: all data private, the functions public. The initializer 0x01221840 declares the class as well, with this one static; that is new in its file, where HEAD had a global list of a made-up type. The class has no shared header, so all four rows keep a view of their own; one header for them is open work.

**`GetDoorTypeSymbolMap` (0x0077F510).** The PDBs have it in an unnamed namespace, and it returns `const CSymbolMap&`; at HEAD it was a global function that returned a pointer. Its only caller, 0x0077F650, declares it the same way now. Both rows use engine/CSymbolMap.h in place of a local class.

**The digits of the unnamed namespace.** VC7.1 makes the eight digits in `?A0x........` from the path of the compiled file, so each object has its own and no text can give them all the same. The kit follows EXTRA_RULES.md (2026-11-20 and 2026-12-25): head, table and binding lines carry one set of digits, the objects are compared with the digits left out, and LEAFEQ.tsv and EXPECTED_MOVES.tsv have the form without digits. Fable.exe itself has five such strings in its class names and none of these namespaces, so the digits are those of the PDBs.

| Address | Name in heads, tables and bindings | Digits in the objects |
|---|---|---|
| 0x013BADB4 | `?DoorTypeSymbolMap@?A0xe24fd242@...` | 0x0121EF30 28aa26f3, 0x0077F510 bafd6f50 |
| 0x0077F510 | `?GetDoorTypeSymbolMap@?A0xe24fd242@...` | 0x0077F510 bafd6f50, 0x0077F650 c03d4ca0 |
| 0x013B8A54 | `?AttitudeSymbols@?A0xd72a006d@...` | 0x0121A630 20608439, 0x004CDB10 e2f5fd3a, 0x004CE1B0 3c1aee76, 0x004CE550 5e2237b5 |

**The old names are gone.** `g_CStatic_009e5200_013badb4` and `g_list_013bb664` were searched in the sources, headers, tests, manifest and tables. The kit replaces every line that has one, with two exceptions that are no kit files: `rebuild/oracles/data_vas.tsv`, which the landing makes again from the bindings, and `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/einit_proc/p3_pool.tsv` (lines 99 and 132), a list of work from an earlier round.

**Six rows refer to a static map or set and to its size member at +4.** The variable has one name and one address; the reference to +4 is the same symbol with an addend. The builder takes the first line it finds for a name, so for three rows it would have bound the name to the address of the member. The kit keeps only the line of the variable itself.

| Row | Variable | Bound at | Member | First line before |
|---|---|---|---|---|
| 0x0121F430 | `CTCAvoidRegionExit::DistMap` | 0x013BAF00 | 0x013BAF04 | right |
| 0x01229E80 | `CTCAvoidRegionExit::DistMap` | 0x013BAF00 | 0x013BAF04 | the member |
| 0x01223D40 | `CAFile::DebugReadOnlyDrives` | 0x013BCA04 | 0x013BCA08 | right |
| 0x0122A4F0 | `CAFile::DebugReadOnlyDrives` | 0x013BCA04 | 0x013BCA08 | the member |
| 0x012240C0 | `NProfileTimer::ProfilingInfo` | 0x013CA86C | 0x013CA870 | right |
| 0x0122A7C0 | `NProfileTimer::ProfilingInfo` | 0x013CA86C | 0x013CA870 | the member |

**0x006CC1E0 stays out.** It names `AgentLists` only in a comment; its object does not refer to 0x013D2834.

**Tests.** The tests of 0x0077F510 and 0x0077F650 have the new signature and names. No other test changes. Every row's test was run with the new text and passes.

**Comments.** The heads of the static rows name the three PDBs and the object file there. 0x004CDB10 said that the PDBs have no name for the map; they have `AttitudeSymbols`.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; wrong as at HEAD in 0x006CD7B0, 0x006CD890, 0x006CE710.
- Slot names against the homes: all 258 slots of the 3 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x006CD7B0: `??_GCNavigatorExternalInterface@@UAEPAXI@Z` (home 0x004DF532, 31 bytes)
  - 0x006CD890: `??_GCNavigatorExternalInterface@@UAEPAXI@Z` (home 0x004DF532, 31 bytes)
  - 0x006CE710: `??_GCNavigatorExternalInterface@@UAEPAXI@Z` (home 0x004DF532, 31 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004294E2) in 0x0050DF80, 0x00514B50

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004D1D50: 0x00A399E0.
- Rows outside the kit that still call one of its functions by another name: 0x00A399E0 (`~CCRCSymbolMap`, 0x004D1D50), 0x00B3EB90, 0x00BDB060, 0x00BDB310 and 0x00BDB5A0 (`~CVertexShaderConstantLayout`, 0x0098D710). As at HEAD, 0x0090B450 calls 0x0090B160 as `LSocketServer::Think` without its namespace, and 0x00A1C950 calls 0x00A47D10 as a free function `RemoveAgentFromLists`.
- Three functions without a row refer to a destructor or an operator that the kit names: 0x0090B940 jumps to 0x0090B750, 0x00A47F50 jumps to 0x00A47EF0, and the code at 0x00999968 calls 0x0099A1F0.
- 0x00769270 is left out. Its pair is 16 bytes (long, bool, CCharString, long); a pair with `CProfilingInfo` of the PDBs (16 bytes, a double at the end) is 24. So the type in its name is wrong, and the right one is not known.
- 0x0090AC50 declares `ListOfSocketContainers` as public in a local class. Its object does not refer to the variable, so no name is affected.
- Functions of `std::set<signed char>` without a row: 0x005145E0 (constructor of the tree), 0x005159A0 (constructor of the set) and 0x00515A30, which calls 0x00514B50 at 0x00515A3D (by its form `set::insert`).
- 0x0050DF80 and 0x00514B50: their objects hold an unused copy of `_Rb_global::_M_decrement` that differs from 0x004294E2, as at HEAD.
- 0x004FE7F0 keeps the local classes it has at HEAD; its `CGameMapCell` gains `GetSoundTheme`.
- The loaded flag at 0x013BADB0 keeps the descriptive name `s_loaded`: no PDB lists the local variable.
- `CNavigatorExternalInterface`: the deleting destructor in the objects of 0x006CD890, 0x006CD7B0 and 0x006CE710 differs from 0x004DF532, as at HEAD.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 58.
- Behaviour tests (`logs/kit_tests.log`): 58 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 58 rows pass, 0 stop.
- Call targets (step 4c): C_STATICS_2: 313 references, 0 BAD, 0 BAD VALUE, 7 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 16 funclet rows left out
- Row data (step 4d): C_STATICS_2: 58 rows read, 81 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 58 row objects, 0 clashes; 38 new self names, 64 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_STATICS_2 renamed homes 37 call sites 39 groups to look at 5
- Local classes (`local_models.py`): 51 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 648 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 23 homes, 0x00510DA0, 0x00512AA0, 0x00514620, 0x005159E0, 0x0090B750, 0x00999E50, 0x00999F50, 0x00999F90, 0x0099A020, 0x0099A0B0, 0x0099A0F0, 0x009D8460, 0x009D84A0, 0x009D84E0, 0x009D8530, 0x009D8570, 0x009E1690, 0x00A47EF0, 0x01228DD0, 0x01229B20, 0x0122A230, 0x0122A820, 0x0122AAA0, go from strong to pick-any: 17 members of class templates (0x00510DA0, 0x00512AA0, 0x00514620, 0x005159E0, 0x0090B750, 0x00999E50, 0x00999F50, 0x00999F90, 0x0099A020, 0x0099A0B0, 0x0099A0F0, 0x009D8460, 0x009D84A0, 0x009D84E0, 0x009D8530, 0x009D8570, 0x00A47EF0), 1 with the reason in HOME_CHANGE.tsv (0x009E1690), and 5 exit destructors of static variables that the compiler makes itself (0x01228DD0, 0x01229B20, 0x0122A230, 0x0122A820, 0x0122AAA0): `_$E2` stands in its object as pick-any, where a hand-written function stood at HEAD.
- Full gate, all steps, on this stage: GATES_PASS on abbbc578d1 (`logs/land_check.log`).
- Full gate from the second root path (the kit has names of the unnamed namespace): GATES_PASS on bb2be8f0f3 (`logs/land_check_path1.log`).

## Landing

- Queue subject: land: eight static variables, the functions that build and destroy them and their containers have their original names (58 rows)
- Body: LSocketServer::ListOfSocketContainers, CNavigatorExternalInterface::AgentLists, CTCAvoidRegionExit::DistMap, CAFile::DebugReadOnlyDrives, NProfileTimer::ProfilingInfo, DoorTypeSymbolMap, AttitudeSymbols and GVertexShaderConstantLayoutEmpty had made-up names and types. Now one row defines each variable, its exit destructor includes that file, and every other row of the kit reads it by the same name, with the access letter of the PDBs.
