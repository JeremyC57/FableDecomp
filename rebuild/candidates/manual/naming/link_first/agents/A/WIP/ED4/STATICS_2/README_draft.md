# E4_STATICS_2: land: 35 rows give eight static variables and their containers their original names (E4_STATICS_2)

Built at BASE with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** Eight static variables had made-up names and types (`g_tree_013bca04`, `g_AutoTinyThunkObject_013badb4`, `CUnprovenGlobal_013CA8A8`), and the STLport functions that build and destroy them had names of a made-up tree class.

**Change.** 35 rows:
- 8 initializers and 8 exit destructors: `LSocketServer::ListOfSocketContainers`, `CNavigatorExternalInterface::AgentLists`, `CTCAvoidRegionExit::DistMap`, `CAFile::DebugReadOnlyDrives`, `NProfileTimer::ProfilingInfo`, `DoorTypeSymbolMap`, `AttitudeSymbols`, `GVertexShaderConstantLayoutEmpty`.
- 14 STLport functions of these containers (`std::set<char>`, `std::map<long, NProfileTimer::CProfilingInfo>`, two lists): written from the shared `stlport/` headers by an explicit instantiation.
- 5 rows that read one of the variables under another name.

## Own names
| row | name at HEAD | now |
|---|---|---|
| 0x00999E50 | `public: void CTreeOwner_00999e50::FreeTree_CTreeOwner_00999e50(SNode *)` | `private: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_M_erase(std::_Rb_tr...` |
| 0x00999E50 | `public: void CTreeOwner_00999e50::FreeTree_CTreeOwner_00999e50(SNode *)` | `private: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_M_erase(std::_Rb_tr...` |
| 0x00999F50 | `void clear_00999f50(CTCCarryable *)` | `public: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::clear(void)` |
| 0x00999F90 | `public: std::_Rb_tree_base_node0x14_00999f90::_Rb_tree_base_node0x14_00999f90(CRetailAllocator)` | `public: std::_Rb_tree_base<char, std::allocator<char>>::_Rb_tree_base<char, std::allocator<char>>(std::allocator<char> con...` |
| 0x00999FE0 | `public: std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnprovenKeyOfValue_00999e50, std::less<CUnprovenKey...` | `public: std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_Rb_tree<char, char, std::...` |
| 0x0099A020 | `public: CRetailTree_erase00999e50::~CRetailTree_erase00999e50(void)` | `public: std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::~_Rb_tree<char, char, std:...` |
| 0x0099A0B0 | `public: CUnprovenContainer_00999e50::CUnprovenContainer_00999e50(void)` | `public: std::set<char, std::less<char>, std::allocator<char>>::set<char, std::less<char>, std::allocator<char>>(void)` |
| 0x0099A0F0 | `public: CRetailTree_erase00999e50::~CRetailTree_erase00999e50(void)` | `public: std::set<char, std::less<char>, std::allocator<char>>::~set<char, std::less<char>, std::allocator<char>>(void)` |
| 0x0099A140 | `private: std::_Rb_tree_node<CUnprovenValue_00999e50> * std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnpr...` | `private: std::_Rb_tree_node<char> * std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>...` |
| 0x0099A140 | `private: std::_Rb_tree_node<CUnprovenValue_00999e50> * std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnpr...` | `private: std::_Rb_tree_node<char> * std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>...` |
| 0x0099A1F0 | `public: std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnprovenKeyOfValue_00999e50, std::less<CUnprovenKey...` | `public: std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>> & std::_Rb_tree<char, char,...` |
| 0x009D8460 | `public: void CTreeOwner_009d8460::FreeTree_CTreeOwner_009d8460(SNode *)` | `private: void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long con...` |
| 0x009D8460 | `public: void CTreeOwner_009d8460::FreeTree_CTreeOwner_009d8460(SNode *)` | `private: void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long con...` |
| 0x009D84A0 | `void clear_009d84a0(CTCCarryable *)` | `public: void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long cons...` |
| 0x009D84E0 | `public: CRetailTree_erase009d8460::~CRetailTree_erase009d8460(void)` | `public: std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long const, NP...` |
| 0x0122A230 | `void GlobalMethodTailThunk_0122a230(void)` | `_$E2` |
| 0x0090B750 | `void dtor_0090b750(TreeList *)` | `public: std::_List_base<LHNetworkLib::LSocketServer *, std::allocator<LHNetworkLib::LSocketServer *>>::~_List_base<LHNetwo...` |
| 0x0122AAA0 | `void GlobalMethodTailThunk_0122aaa0(void)` | `_$E2` |
| 0x00A47EF0 | `void dtor_00a47ef0(TreeList *)` | `public: std::_List_base<std::vector<CSteeringAgent const *, std::allocator<CSteeringAgent const *>> *, std::allocator<std:...` |
| 0x01229B20 | `void GlobalMethodTailThunk_01229b20(void)` | `_$E2` |
| 0x01228DD0 | `void GlobalMethodTailThunk_01228dd0(void)` | `_$E2` |
| 0x0122A820 | `void GlobalMethodTailThunk_0122a820(void)` | `_$E2` |

## Per line
| row | name at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x00999F50 | `public: void CTCCarryable::Detach_00999e50(unsigned int)` | `private: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_M_erase(std::_Rb_tr...` | 0x00999E50 |
| 0x0099A020 | `public: void CRetailTree_erase00999e50::Erase(CRetailTree_erase00999e50::node *)` | `private: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_M_erase(std::_Rb_tr...` | 0x00999E50 |
| 0x0099A0F0 | `public: void CRetailTree_erase00999e50::Erase(CRetailTree_erase00999e50::node *)` | `private: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_M_erase(std::_Rb_tr...` | 0x00999E50 |
| 0x0099A1F0 | `private: void std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnprovenKeyOfValue_00999e50, std::less<CUnpro...` | `private: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_M_erase(std::_Rb_tr...` | 0x00999E50 |
| 0x0099A1F0 | `private: std::_Rb_tree_node<CUnprovenValue_00999e50> * std::_Rb_tree<CUnprovenKey_00999e50, CUnprovenValue_00999e50, CUnpr...` | `private: std::_Rb_tree_node<char> * std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>...` | 0x0099A140 |
| 0x009D84A0 | `public: void CTCCarryable::Detach_009d8460(unsigned int)` | `private: void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long con...` | 0x009D8460 |
| 0x009D84E0 | `public: void CRetailTree_erase009d8460::Erase(CRetailTree_erase009d8460::node *)` | `private: void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long con...` | 0x009D8460 |
| 0x01221840 | `CRetailList_node0xc g_list_013bb664` | `public: static std::list<LHNetworkLib::LSocketServer *, std::allocator<LHNetworkLib::LSocketServer *>> LHNetworkLib::LSock...` | 0x013BB664 |
| 0x0122A230 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013bb664` | `public: static std::list<LHNetworkLib::LSocketServer *, std::allocator<LHNetworkLib::LSocketServer *>> LHNetworkLib::LSock...` | 0x013BB664 |
| 0x0122A230 | `public: void AutoTinyThunkTarget::Invoke_0090b750(void)` | `public: std::_List_base<LHNetworkLib::LSocketServer *, std::allocator<LHNetworkLib::LSocketServer *>>::~_List_base<LHNetwo...` | 0x0090B750 |
| 0x01224320 | `public: static CAgentLists_Retail CNavigatorExternalInterface::AgentLists` | `public: static std::list<std::vector<CSteeringAgent const *, std::allocator<CSteeringAgent const *>> *, std::allocator<std...` | 0x013D2834 |
| 0x0122AAA0 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013d2834` | `public: static std::list<std::vector<CSteeringAgent const *, std::allocator<CSteeringAgent const *>> *, std::allocator<std...` | 0x013D2834 |
| 0x0122AAA0 | `public: void AutoTinyThunkTarget::Invoke_00a47ef0(void)` | `public: std::_List_base<std::vector<CSteeringAgent const *, std::allocator<CSteeringAgent const *>> *, std::allocator<std:...` | 0x00A47EF0 |
| 0x0121F430 | `CRetailTree_node0x18 g_tree_013baf00` | `private: static std::map<CThing *, float, std::less<CThing *>, std::allocator<std::pair<CThing *const, float>>> CTCAvoidRe...` | 0x013BAF00 |
| 0x01229E80 | `_g_Cleanup_LTextTreeWalker_0_01229e80` | `private: static std::map<CThing *, float, std::less<CThing *>, std::allocator<std::pair<CThing *const, float>>> CTCAvoidRe...` | 0x013BAF00 |
| 0x01229E80 | `public: void CRetailTree::Erase_007e8fe0(SNode *)` | `private: void std::_Rb_tree<CThing *, std::pair<CThing *const, float>, std::_Select1st<std::pair<CThing *const, float>>, s...` | 0x007E8FE0 |
| 0x01223D40 | `CRetailTree_node0x14 g_tree_013bca04` | `private: static std::set<char, std::less<char>, std::allocator<char>> CAFile::DebugReadOnlyDrives` | 0x013BCA04 |
| 0x0122A4F0 | `_g_Cleanup_LTextTreeWalker_5_0122a4f0` | `private: static std::set<char, std::less<char>, std::allocator<char>> CAFile::DebugReadOnlyDrives` | 0x013BCA04 |
| 0x0122A4F0 | `public: void CRetailTree::Erase_00999e50(SNode *)` | `private: void std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char>>::_M_erase(std::_Rb_tr...` | 0x00999E50 |
| 0x012240C0 | `CRetailTree_node0x28 g_tree_013ca86c` | `std::map<long, NProfileTimer::CProfilingInfo, std::less<long>, std::allocator<std::pair<long const, NProfileTimer::CProfil...` | 0x013CA86C |
| 0x0122A7C0 | `_g_Cleanup_LTextTreeWalker_6_0122a7c0` | `std::map<long, NProfileTimer::CProfilingInfo, std::less<long>, std::allocator<std::pair<long const, NProfileTimer::CProfil...` | 0x013CA86C |
| 0x0122A7C0 | `public: void CRetailTree::Erase_009d8460(SNode *)` | `private: void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<std::pair<long con...` | 0x009D8460 |
| 0x0121EF30 | `CStatic_009e5200 g_CStatic_009e5200_013badb4` | `CSymbolMap DoorTypeSymbolMap` | 0x013BADB4 |
| 0x0121EF30 | `public: CStatic_009e5200::CStatic_009e5200(void)` | `public: CSymbolMap::CSymbolMap(void)` | 0x009E5200 |
| 0x01229B20 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013badb4` | `CSymbolMap DoorTypeSymbolMap` | 0x013BADB4 |
| 0x0121A630 | `CStatic_00a38500 g_CStatic_00a38500_013b8a54` | `CCRCSymbolMap (anonymous)::AttitudeSymbols` | 0x013B8A54 |
| 0x0121A630 | `public: CStatic_00a38500::CStatic_00a38500(void)` | `public: CCRCSymbolMap::CCRCSymbolMap(void)` | 0x00A38500 |
| 0x01228DD0 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013b8a54` | `CCRCSymbolMap (anonymous)::AttitudeSymbols` | 0x013B8A54 |
| 0x01228DD0 | `public: void AutoTinyThunkTarget::Invoke_004d1d50(void)` | `public: virtual CCRCSymbolMap::~CCRCSymbolMap(void)` | 0x004D1D50 |
| 0x004CDB10 | `CCRCSymbolMap g_MiscDefTypesSymbolMap` | `CCRCSymbolMap (anonymous)::AttitudeSymbols` | 0x013B8A54 |
| 0x0077F510 | `CSymbolMap g_DoorTypeSymbolMap` | `CSymbolMap DoorTypeSymbolMap` | 0x013BADB4 |
| 0x007E9250 | `public: static CDistMap CTCAvoidRegionExit::DistMap` | `private: static std::map<CThing *, float, std::less<CThing *>, std::allocator<std::pair<CThing *const, float>>> CTCAvoidRe...` | 0x013BAF00 |
| 0x004CE1B0 | `CCRCSymbolMap g_MiscDefTypesSymbolMap` | `CCRCSymbolMap (anonymous)::AttitudeSymbols` | 0x013B8A54 |
| 0x004CE550 | `CCRCSymbolMap g_MiscDefTypesSymbolMap` | `CCRCSymbolMap (anonymous)::AttitudeSymbols` | 0x013B8A54 |
| 0x01224140 | `CVertexShaderConstantLayoutEmpty CUnprovenGlobal_013CA8A8` | `_GVertexShaderConstantLayoutEmpty` | 0x013CA8A8 |
| 0x0122A820 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013ca8a8` | `_GVertexShaderConstantLayoutEmpty` | 0x013CA8A8 |
| 0x0122A820 | `public: void AutoTinyThunkTarget::Invoke_0098d710(void)` | `public: virtual CVertexShaderConstantLayout::~CVertexShaderConstantLayout(void)` | 0x0098D710 |

## Per address: which rows still have another name after this kit?
Read from the object symbols of all landed rows, for every other spelling in the tables. "C" = claimed by or planned by C.

| address | name | rows that still have another name |
|---|---|---|
| 0x004D1D50 | `virtual CCRCSymbolMap::~CCRCSymbolMap(void)` | 0x00A399E0 (C) |
| 0x0098D710 | `virtual CVertexShaderConstantLayout::~CVertexShaderConstantLayout(void)` | 0x00B3EB90 0x00BDB060 0x00BDB5A0 0x00BDB310 (C) |
| 0x009D8460 | `void std::_Rb_tree<long, std::pair<long const, NProfileTimer::CProfilingInfo>, std::_Select1st<st...` | 0x009D8570 (C) |
| 0x013D2834 | `std::list<std::vector<CSteeringAgent const *, std::allocator<CSteeringAgent const *>> *, std::all...` | 0x006CE670 0x006CDD50 (C) |

The other addresses of the table have no other name left.

**Shared headers.** `CAFile.h`: new switch `FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES` (private static). `CCRCSymbolMap.h`: new switch `FABLE_RETAIL_CCRCSYMBOLMAP_CTOR` (constructor and destructor, out of line). Without the switches nothing changes. The claim of `CAFile.h` stays with C.

**Two functions with the same bytes.** 0x0099A020 is `~_Rb_tree`, 0x0099A0F0 is `~set`: each stands next to the constructor of its class.

**New local classes.** `NProfileTimer::CProfilingInfo` (4 rows; Ego_r.pdb: 16 bytes) and `LHNetworkLib::LSocketServer` (0x01221840, only the static member): no shared header has them.

## Left out
- 0x006CDD50 and 0x006CE670 (C) use `AgentLists` with their own list types.
- 0x00769270: its pair is 16 bytes (long, bool, CCharString, long); a pair with the PDB's `CProfilingInfo` (16 bytes, a double at the end) is 24. So the type in its name is wrong, and the right one is not known.

## Landing
- Queue subject: `land: 35 rows give eight static variables and their containers their original names (E4_STATICS_2)`
- Body: `The rows define or read each static variable by the name and type of the PDBs; the STLport functions of these containers have their real names. No function byte changes.`
