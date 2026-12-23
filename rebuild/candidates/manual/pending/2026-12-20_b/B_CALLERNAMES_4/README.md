# B_CALLERNAMES_4: thing searches, the building and log book maps, five small members and the functions that the interface manager calls take their real names, and their callers bind them

Account B link-first kit (B7), plans K1_11 (sheets THINGSEARCH_LISTS, HDR_SEARCH, THINGSEARCH_00617780), K1_12 (sheets PLACEMENT_1, HDR_COUNTED) and K1_10 (sheets HDR_MAPINDEX_3, LISTDISPATCH_2, TREE_BUILDING, HEROLOGBOOK_TREE, HEROLOG_CLONE, HEROLOGBOOK, TREE_BOUNDS), K1_H (part 4), built as one kit. Built with `respell_batch.py prep / build --headers --pk-debt` (hand row edits; `logs/B_CALLERNAMES_4.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 5484e4f7bf. Gated at f502ccfd5f.

**Problem, part 1: searches of `CThingSearchTools`.** Nine homes were members of the invented class `CThingSearchToolsMethods`, not const, over local list classes (`CResultList`, `CThingList`). Callers bind the real instances, so a link finds no body for them.

| Home | Name now |
|---|---|
| 0x004A9DA0 | `GetPBestThing<CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion>, CThingCompare_Nearest, CThing>` |
| 0x004A9E50 | the same with `CFilter_Bind3` and `CThingFilter_IsRegionEntranceActive` |
| 0x004ACD70 | `GetAllThings<CThing, std::list<CThing*>, CThingFilter_HasTC>` |
| 0x004ACF90 | `GetAllThings<CThingAICreature, std::list<CThingAICreature*>, CThingFilter_HasTC>` |
| 0x00516830 | `GetAllLeafThings<CThingAICreature, std::list<const CThingPhysical*>, CFilter_Bind2<CThingFilter_IsInQuestOrNullQuest, CThingFilter_OverlappingArea> >` |
| 0x006156E0 | `GetPFirstLeafThing<CThingFilter_HasTC, CThingMarker>` |
| 0x00615750 | `GetPFirstThing<CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InMap>, CThing>` |
| 0x00617B20 | `GetAllThings<CThingCreatureBase, std::list<const CThingCreatureBase*>, std::const_mem_fun_ref_t<bool, CThingCreatureBase> >` |
| 0x008AC5D0 | `GetAllThings<CThingDeadCreature, std::list<CThing*>, CThingFilter_None>` |

Callers and holders of copies: 0x006C5E90, 0x005FB4B0, 0x004A3740, 0x00603000, 0x00894EC0, 0x006992A0, 0x005064C0, 0x005FBEA0, 0x005FBFA0. All use the shared search templates; their copies of these names equal the homes.

**Problem, part 2: five small members.**

| Home | At HEAD | Name now | Other rows |
|---|---|---|---|
| 0x0042DAE0 | `CDefClassInit` with a `__cdecl` function pointer | the pointer is `__fastcall`, as in FableWin.pdb | 0x004EE23F |
| 0x0053C7EF | `erase` of a `std::vector<unsigned char>` | `std::vector<bool>::erase(bool*)` | 0x0053B321 |
| 0x00443540 | `Catch_0047e8cc` | `CCountedPointer<NPlayerGui::CDrawCombatMultiplier>::DeleteData` | 0x00444130 |
| 0x00614A10 | `_M_find` as a plain member | `_Rb_tree<long, long, ..>::_M_find<long>`, a member template | 0x0065914B, 0x0065CB6B |
| 0x005157F0 | `_Rb_tree_T_node0x14_005157f0` | `std::set<long>::set()` | 0x0065B400, 0x005AD305 |


**Problem, part 3: map trees.**

| Container | Homes | Other rows |
|---|---|---|
| `std::map<CThingBuilding*, std::list<CThingAICreature*> >` | `operator[]` 0x0051BF90, the element's copy constructor 0x00517590 and deleting destructor 0x00516F10, the iterator's `++` 0x0050F850 and `--` 0x0050E0B0, the tree's `erase(iterator)` 0x00519560 and the map's 0x0051A2F0 | 0x0051B1E0, 0x0051AAC0, 0x00515E50, 0x00502E90, 0x005029A0, 0x005003E0 (`AddToWorkBuildingList`, spelled with the full allocator arguments as in the PDBs) |
| `std::map<CHeroLogBook::CHeroLogBookEntry::ECategory, std::vector<CHeroLogBookEntry> >` | `operator[]` 0x0047CB50, `_M_insert` 0x0047C500, `_M_clone_node` 0x00619950 | 0x0047A9F0 |
| `std::vector<CHeroLogBook::CQuestDesc>` | `push_back` 0x0047CDE0, `_M_insert_overflow` 0x0047CCD0, `std::__destroy_aux` 0x0047C800 | |
| `std::map<unsigned __int64, std::pair<CCharString, CWideString> >` | `operator[]` 0x0052B8B0, was `CNPCNameMap::operator[]` | 0x00521A90, 0x005253F0 |
| `std::map<CCharString, CTCHeroStats::MirroredCriminalStatus>` | `operator[]` 0x005812DF | 0x0057D990, 0x0057D9FD, 0x0057DAF5, 0x0057DC22 |
| `std::map<long, long>` | none; 0x006E79E0 binds `operator[]` 0x005B30BB by its name | 0x006E79E0 |
| `std::list<CClass*>` | `_M_insert_dispatch` 0x00A37800, `operator=` 0x00A37940 | 0x00A37B50 |
| `std::list<CIntelligentPointer<CThingAICreature> >` | `_M_insert_dispatch` 0x00517130 | |

**The two `erase(iterator)` of this map.** 0x0051A2F0 had the tree's name at HEAD; it is `std::map<..>::erase(iterator)`, and 0x00519560 is `_Rb_tree<..>::erase(iterator)`. STLport's map member forwards to the tree's. When 0x005003E0 is compiled on the shared header with the erase body visible, VC7.1 calls the map's member and emits both bodies, the tree's inlined into the map's; the row matches. In retail only 0x0051A2F0 has callers (0x0050045B, 0x0050050B) and nothing refers to 0x00519560. The landed pairs 0x007921C0 / 0x00792640 and 0x00797760 / 0x00797A60 have the same shape and order.

0x005003E0 and 0x005029A0 are file functions of the unit of 0x00502E90, which calls them. At HEAD that row defined both a second time, strong (LNK2005 in a link). It only declares them now and still matches, so each has one definition, in its own row; 0x005003E0 is on the shared headers without a model of its own. 0x00502E90 keeps its own bodies of 0x00502B00 and 0x004FF750 as at HEAD (it does not match without them). Its copy of `GetSubDef<CShopDef>` 0x005130A0 is old debt of HEAD, equal to the home; with a declaration alone the row does not match (13643 against 13622 bytes). 0x004FB310, a landed include row of 0x00502E90, is not in the kit: its text stays, its object changes with its parent's.

Four homes keep their names and are explicit instances of the shared headers now, because the kit's rows hold copies of them that call the callee by its real name: 0x0047C290 and 0x0047C2E0 (copies in 0x0047CCD0; callee 0x0047BA50), 0x00617A00 and 0x00617A90 (copies in 0x00603000; callee 0x0049C780). The copies are IDENTICAL to the homes.

**Problem, part 4: `NUISystem::CManager::Action` 0x0041E6D3, the scripted map brushes and the activation triggers (10 rows).** The rows defined or called these functions through models of their own, so a link finds no body for the names that the callers use.

| Function | Was | Callers in the kit |
|---|---|---|
| 0x00401490 `GFStringsAreEqual(const unsigned short*, const unsigned short*)` | `CEngineMap_PeekWaterHasType` | `NUISystem::CManager::Action` 0x0041E6D3 |
| 0x0042B144 `CDefinitionManager::GetDef<CDefClassBase>` | `GetDef_0042b144` | 0x0041E6D3 |
| 0x0041C830 `std::_Rb_tree_base_iterator::operator!=` | `CP::NotEqual` | 0x0041E6D3 |
| 0x00437A30 `CPlayerGui::FlashQuickAccessDPadIcon(EXboxControllerButton, bool)` | name right at HEAD | 0x0041E6D3 called it with a `long` |
| 0x00519230 `std::map<CCharString, long>::operator[]` | the same without the allocator argument | 0x004FF900 |
| 0x004FF900 `CWorldMap::RegisterScriptedMapBrush(long, const CScriptedMapBrush&)` | a free function | `CMap::CreateScriptedMapBrush` 0x00820F80 |
| 0x0082E250 `CScriptedMapBrush::GetName() const` | `C_0082e250::M` | 0x004FF900 |
| 0x007F7810 `CTCActivationReceptorBase::AddTrigger(CTCActivationTrigger&)` | `CPointerListOwner_007f7810::AddRecordItem` | `CTCActivationTrigger::OnInitialActivate` 0x0077B1C0 |

**0x0041E6D3** needs about 30 seconds to compile; no step of the builder or the gate has a limit per compile. Its copies of 0x0042B144, 0x0042AF3C, 0x0042B040, 0x0041C830 and 0x00401490 equal their homes now. It includes `fable_string.h` under `optimize("t")`, so that its copy of `GFStringsAreEqual` equals 0x00401490.

**Names.** One PDB, FableWin.pdb: 0x0042B144, 0x00519230, 0x0042DAE0, 0x00443540, 0x005157F0, 0x00A37940, 0x00516F10. Both PDBs: 0x004FF900, 0x0082E250, 0x007F7810, 0x00437A30, 0x00401490 (they mangle `wchar_t` as `_W`, the lane as `G`: a DESCRIPTIVE line, as for the landed 0x00540320), the nine searches, 0x0047CB50, 0x0051BF90, 0x0052B8B0, 0x005812DF, 0x005003E0, 0x0047CDE0. The others have DESCRIPTIVE lines (one source, the callers' binding): the PDB builds use another STL, so no PDB lists STLport's inner helpers.

**Form.** The homes are explicit instances of the shared headers' bodies with landed opt-ins. 0x005AD305, 0x0065B400, 0x0053B321, 0x00619950 use `extern template` where the instance has its own row, so they hold no copy of it.

**Headers.** Three opt-ins, off by default, declarations only: `engine/CScriptedMapBrush.h` (`FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETNAME`), `engine/CWorldMap.h` (`FABLE_RETAIL_CWORLDMAP_REGISTERSCRIPTEDMAPBRUSH`), `engine/CTCActivationReceptorBase.h` (`FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ADDTRIGGER`). No row outside the kit changes its preprocessed text.

**Home changes, strong -> pick-any (rule 3).** Homes: 0x0042DAE0, 0x00443540, 0x005157F0, 0x0052B8B0, 0x0050F850, 0x0050E0B0, 0x00619950, 0x00516F10, 0x00519560, 0x0047C800, 0x00401490, 0x0042B144, 0x0041C830 (13).
0x00401490 is the inline `GFStringsAreEqual` of fable_string.h and 0x0042DAE0 the inline constructor of engine/CDefClassInit.h; both had bodies of their own at HEAD, strong, while 0x0041E6D3 and 0x004EE23F, 0x0042F5A9 and 0x0044C72B hold copies from the headers (LNK2005). 0x0042F5A9 and 0x0044C72B keep their 27-byte copy (26 at home) of the constructor, as at HEAD; nothing refers to it.

**Homes that are no templates (3, `HOME_CHANGE.tsv`), with places where Fable.exe has them inline.** The other ten are template functions, members of class templates or a deleting destructor.
- 0x00401490 `GFStringsAreEqual`, the null-string arm of `CWideString::operator==(const wchar_t*)` (FableWin.pdb). Retail calls it at 0x00424EC2 and 0x0042625B. In line it is the bare compare with the empty text 0x0122D70C: `push 0x122D70C ; push 0x122D70C ; call wcscmp ; add esp,8 ; test eax,eax ; je` at 0x004092B8 in 0x004091C0, `push 0x122D70C ; push 0x122EFDC ; call wcscmp ; test eax,eax` at 0x00417B3E in 0x00417A58, and at 0x00490C37 in 0x00490BE0.
- 0x0042DAE0 `CDefClassInit::CDefClassInit`: in 0x0042F5A9, `lea eax,[ebp-8] ; push eax ; lea ecx,[ebp-10h] ; call 0x0099EC30` (the copy of the name) at 0x0042F60E and `mov dword ptr [ebp-0Ch],0x433080` (the function pointer) at 0x0042F620: the record stands at [ebp-10h].
- 0x0041C830 `std::_Rb_tree_base_iterator::operator!=`: in 0x0064A639, `mov eax,[ebp-10h] ; cmp eax,[edi+934h] ; je` at 0x0064A81C, the test `it != end()` after `_M_find` 0x0042B467.

**Rows that only lose differing copies (3).** Each held a copy of a home of this kit that differs from it and that its own code calls. Their own functions stay equal to retail.
- 0x00CBFB7D: `extern template` for `std::map<CCharString, long>::operator[]` (0x00519230), which it calls out of line, and stlport/fable_map.h read under `optimize("t")`, so that its copy of `operator!=` equals 0x0041C830.
- 0x0050A650: the shared CThing, CThingFilter_OverlappingArea and CThingFilter_HasTC in place of the row's own models, and the search bodies' landed opt-ins. Five copies equal their homes now: 0x00516830, 0x005163B0, 0x00516530, 0x005166B0 and 0x00518850.
- 0x00821A80: `CDefinitionManager::GetDef<CDefClassBase>` (0x0042B144) by a row specialization, marked "Fidelity: scaffolding, not retail". The five conditions of A's rule: (1) it is inline, so pick-any; (2) its body is the shared header's template body token for token with T = CDefClassBase and the same callees; (3) comdat_cmp: IDENTICAL to 0x0042B144 (98 bytes; the plain instance has 108); (4) it is marked, with the forms that fail: an `extern template` line and a declared specialization of this member template end VC7.1 with C1001, the shared header has no size body for this class, and without the visible body the row does not match (2680 bytes against 2648); (5) this paragraph names it. No other row needs it, so it is no header opt-in. The home 0x0042B144 is landed under its real name by this kit.

**Copy with a debt line** (`PK_DEBT.tsv`). Nothing refers to it; comdat_cmp calls it IDENTICAL to the landed emitter's, bytes and relocation names.
- 0x0065B400: `~set<long>` (home 0x004AC8A0, 66 bytes; the copy has 5), from the shared std::set. Emitter 0x0065B598.

Two existing opt-ins cure copies of 0x00502E90: `FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32`, with which its `??_G` of CIntelligentPointer<CThingAICreature> equals 0x004D6931 (28 bytes; 30 at HEAD), and `FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY`, with which its unused copies of `CDefPointer<CDefClassBase>::Release` and its destructor equal 0x00485033 and 0x0048550C (27 bytes at HEAD).

**Copies.** Step 6b compares 640 landed copies outside the kit: 555 are IDENTICAL to their homes; 85 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).
These copies differ from the retail body of their home, all pick-any, at HEAD under the same names and byte for byte HEAD's own (home address and size of the copy); none is a name whose home this kit changes:
- 0x004A3740: called 0x004AD520 (64), 0x004AC0F0 (95), 0x00440D70 (95); not called 0x00A01C50 (30), 0x004A9760 (15), 0x0043F9B0 (15), 0x004AA610 (35), 0x00440260 (35), 0x005943A2 (112)
- 0x006992A0: not called 0x004C3090 (133), 0x005943A2 (112)
- 0x005064C0: not called 0x00485FF3 (50)
- 0x0065B400: not called 0x004D6931 (31)
- 0x0053B321: called 0x00428928 (28), 0x00535FE4 (103), 0x0042D191 (21), 0x0053C7B9 (34), 0x0053CC38 (51), 0x0042A1B6 (48), 0x0053C7D9 (24), 0x0053CB7F (31), 0x0053CD05 (54); not called 0x0041C780 (14)
- 0x0065CB6B: called 0x00514230 (35), 0x0040F020 (64); not called 0x004118C0 (12), 0x0041C820 (19)
- 0x005AD305: called 0x004294E2 (61), 0x004365B0 (64), 0x0040F020 (64), 0x004A9CB0 (48), 0x00512DA0 (134), 0x00514230 (35), 0x004AC140 (23); not called 0x00405C10 (8), 0x004118C0 (12), 0x0041C820 (19), 0x0050E190 (17), 0x004AC8A0 (5)
- 0x004EE23F: called 0x004E1B5D (52)
- 0x005812DF: called 0x0042AAB3 (43); not called 0x0042A990 (40), 0x0041C820 (19)
- 0x0057D9FD: called 0x0040F020 (64)
- 0x0057DAF5: called 0x0040F020 (64)
- 0x0057DC22: called 0x0057A2D0 (18), 0x0040F020 (64), 0x00410DE0 (34); not called 0x004118C0 (12)
- 0x0047A9F0: called 0x0099B510 (65); not called 0x0099B4D0 (59)
- 0x005253F0: not called 0x004046B0 (5), 0x00485CF1 (56)
- 0x00603000: called 0x00429E29 (99), 0x00429C6F (103), 0x00429CFB (62), 0x0042B467 (83), 0x0042CB08 (202), 0x0042CEE3 (180), 0x0042D2C6 (518), 0x006182F0 (306), 0x0042D5B1 (137); not called 0x004291DE (53), 0x0042AAB3 (17), 0x004294E2 (64), 0x004292C0 (54), 0x00429C53 (53), 0x0042AA96 (30), 0x0042BDF0 (46), 0x0042BEF2 (21), 0x0042D4D3 (31)
- 0x0041E6D3: called 0x0041C7C0 (18), 0x0041C850 (32), 0x0041BB30 (44), 0x0041BD80 (21), 0x0040F020 (61), 0x0042AF9E (159), 0x0042B1A6 (159), 0x0042B677 (46), 0x0042B636 (46), 0x0041C030 (62), 0x0042B707 (46), 0x0042B467 (73), 0x0042B4C3 (76), 0x0042D5B1 (87), 0x0053FD00 (20); not called 0x0041C7A0 (7), 0x0041C7B0 (8), 0x004118C0 (8), 0x0041C9C0 (34), 0x0041BB00 (28), 0x0042AAB3 (16), 0x0041BC90 (5)
- 0x00519230: not called 0x0042AAB3 (43)
- 0x0050A650: called 0x00517CB0 (222), 0x00517BA0 (257), 0x005185F0 (748), 0x00518900 (748), 0x00518340 (778)
- 0x00821A80: not called 0x0099A300 (5), 0x00485FF3 (50)
- 0x00CBFB7D: called 0x004038C0 (34), 0x00401400 (42), 0x004115A0 (20), 0x004BAA30 (20), 0x007ADAF0 (41), 0x007E70E0 (44), 0x00429950 (58), 0x008AC2A0 (50), 0x0042A990 (37), 0x007E72A0 (26), 0x007E74D0 (25), 0x004AA220 (17), 0x008AA8E0 (38), 0x00905330 (39), 0x0040F020 (61), 0x00CD2B86 (73), 0x007ACC90 (73), 0x00414EA0 (28), 0x008AB1E0 (23), 0x00433530 (181), 0x00CD2A71 (95), 0x0042B467 (73), 0x009AB5D0 (73), 0x008ACA50 (38), 0x008ABD10 (33), 0x0044BFF0 (56), 0x0049B760 (39), 0x00410DE0 (31), 0x008AC970 (38), 0x007ADB30 (20), 0x007ADB50 (23), 0x008AC9D0 (57), 0x008AD5F0 (187), 0x004408A0 (142), 0x00CBF9DE (209), 0x00CBFACA (168), 0x00515700 (20), 0x00CD3D2E (119), 0x008ADF90 (56), 0x008AD5C0 (11), 0x00568850 (49), 0x007ADD10 (25), 0x008ADF10 (100), 0x00CD3A16 (103), 0x009EF360 (20), 0x00CD36DF (183), 0x0066E370 (190), 0x0066E630 (55), 0x00CD3228 (57), 0x00CD3DCD (183); not called 0x006E70A0 (34), 0x004133A0 (28), 0x007E7520 (28), 0x0042AAB3 (16), 0x00CD3699 (5), 0x004118C0 (8), 0x007ADD50 (5)
- 0x00517130 holds the `??_G` of `CIntelligentPointer<CThingAICreature>` with retail's 28 bytes (0x004D6931) by a landed opt-in; at HEAD it had 30. `NOHOME_BOOK.tsv` books the copy: slot 0 of the class table 0x0123E7E0, which the row stores.

**Names that stay open or split.**
- 0x00513B60, `_M_insert_dispatch` for the lists of 4-byte elements: the kit's rows bind it by the element of their list, `CThingAICreature*`, but the row keeps `std::list<long>`, its name at HEAD. Nine landed rows (0x005785B3, 0x005786B5, 0x00579CDE, 0x00579E1B, 0x00579E4E, 0x00579F3E, 0x00579F5F, 0x00579FD8, 0x0057A060) hold copies under that name. Six of them equal 0x005794C3, whose callers 0x0057979B and 0x00706C53 work on lists of numbers: that is the home for `std::list<long>`, today under a stand-in name. The two get their names together, in a kit of their own.
- 0x0049C9B0 (`CWorld::SetGuildSealRecallPos`) can only be a thin row of 0x004A3740 after this kit has landed.
- 0x0043E1C0 (`~CCountedPointer<CDrawQuestInfo::CQuestInfoElement>`): 0x0064A3ED holds this destructor (speed code) and `push_back` 0x00656197 (size code) as copies; no optimize setting gives both.
- 0x006AE830: 0x006AC140 would bring a pick-any copy of 0x006691C0, whose home is strong.
- 0x0082E250: 0x0081E960, 0x0081E9F0, 0x00820C90 and 0x00820B80 bind names of their own, as at HEAD. 0x0047547D: 0x00475453. 0x00436AC0: 0x006AEE40, 0x00799FB0 and 0x008E60D0.
- 0x005C04BF: a kit of its own.
- Through rows outside the kit, as at HEAD: 0x0042A34E, 0x0047BA50, 0x00528610, 0x0057FE4A, 0x0058117E, 0x0049C770, 0x0049C780, 0x005FD1D0, 0x00618550, 0x00405BA0, 0x0065914B, 0x00A37940.

**EXPECTED_MOVES (47).**
- split_unknown to agree_descriptive: 0x00401490, 0x0041C830, 0x0047C500, 0x0047C800, 0x0050E0B0, 0x0050F850, 0x00517130, 0x00517590, 0x0053C7EF, 0x00614A10, 0x00A37800.
- split_fixable to agree_pdb: 0x0042B144, 0x0042DAE0, 0x00437A30, 0x00443540, 0x0047BB90, 0x0047CB50, 0x004A9DA0, 0x004A9E50, 0x004ACD70, 0x004ACF90, 0x005003E0, 0x00516830, 0x00519230, 0x0051BF90, 0x0052B8B0, 0x005812DF, 0x005B30BB, 0x006156E0, 0x00615750, 0x00617B20, 0x008AC5D0.
- split_unknown to agree_std: 0x0047C8C0, 0x004AB4F0, 0x00513420, 0x00516AF0, 0x0051A2F0, 0x0051B1E0, 0x0052A2D0, 0x00A37720.
- agree_std to agree_descriptive: 0x0047CCD0.
- agree_std to agree_pdb: 0x0047CDE0.
- split_unknown to agree_pdb: 0x004FF900, 0x007F7810.
- generated_linkonly to agree_pdb: 0x00516F10.
- standin to agree_descriptive: 0x00519560.
- agree_unverified to agree_descriptive: 0x00619950.
Nothing gets worse.

**Tests.** Unchanged. None includes its row.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: 606 models in 22 rows, 606 at HEAD and 0 new. 

## Landing

- Queue subject: land: B_CALLERNAMES_4, the thing searches, the building and log book maps, small members and functions of the interface manager take their real names, 80 rows
- Body: 80 rows, three add-only opt-ins (engine/CScriptedMapBrush.h, engine/CWorldMap.h, engine/CTCActivationReceptorBase.h), no catalog flag. No order with other kits.
