# C_HOMENAME_1: 31 functions get their proven names, three more name what they call, all on the shared headers

Account C kit, made on C's second machine. 34 rows, 34 new tests, no shared header changes. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at c154252ed0, gated at 9cbcf46579.

**On top: what needs reading**

- **0x00693B30 and 0x00693DC0 hold two unused copies each that differ from their homes, all four new:** the two constructors of the tree of `map<long, CCharString>`, homes 0x00450E6E (22 bytes, copy 27) and 0x0045170F (42 bytes, copy 56). The homes are compiled for size. Nothing in the objects refers to the copies, and the homes stand first in link_order.txt. They are the same bytes as in 0x00693C70 (C_ACTTAB_3). DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt name them.
- Cures tried for 0x00693B30 0x00450E6E: the size mode at the end of the file (the own function stays, but the used ??_G of the thing pointer, home 0x004A9710, and two more copies then differ from their homes). Declaring the constructor only is no cure: the own function has it expanded.
- Cures tried for 0x00693B30 0x0045170F: the size mode at the end of the file (the own function stays, but the used ??_G of the thing pointer, home 0x004A9710, and two more copies then differ from their homes). Declaring the constructor only is no cure: the own function has it expanded.
- Cures tried for 0x00693DC0 0x00450E6E: the size mode at the end of the file (the own function has 378 bytes for 299). Declaring the constructor only is no cure: the own function has it expanded.
- Cures tried for 0x00693DC0 0x0045170F: the size mode at the end of the file (the own function has 378 bytes for 299). Declaring the constructor only is no cure: the own function has it expanded.
- **Seven rows change their selection, strong to pick-any** (MAY list of A; HOME_CHANGE.tsv): the operator= of 0x00453815, 0x00453C20, 0x004DFFC3, 0x004E05AD, 0x004E066C, 0x004E0F52 and 0x004E1A26. The class records of both PDBs flag them as compiler-generated and no source line has them. The shared classes declare no operator=; the compiler writes it from their real members, and all seven equal Fable.exe.
- **Six names rest on neighbours and callees alone**, because no caller has a namesake in FableWin.exe: 0x00798D90, 0x008F82E0, 0x0098EBC0, 0x00A0B0A0, 0x00A24A70, 0x00EA4DE0 (section 3).
- **Four functions get quite another name:** 0x00787C1B, 0x007C3070, 0x00A66B10 and 0x006D6810 (section 3).
- **0x00693B30 takes the creature by reference** (all three PDBs); at HEAD it had a pointer. No landed row binds the old spelling: 84 rows bind the reference. The line of 0x008430B0 for the pointer spelling in reloc_bindings.tsv is stale; its object binds the reference.
- **0x009BAE10, the constructor `CPersistContext(CCharString&)`, stands in the file of 0x009BAA10, `Init`** (Option S, include-only row; its name does not change). It expands `Init`, and at HEAD it had a class of its own with an inline `Init` under the old spelling, which loses its address in this kit. `Init` stands first, as in Fable.exe. Both functions are equal (27 and 29 bytes). An include-only row has no line in link_order.txt; the object emits nothing but the two functions, so no definition moves behind a copy.
- **Never-called helpers, marked "Fidelity: scaffolding, not retail":** seven rows assign one object to another in an unnamed namespace, so that the compiler writes its own operator=. 0x00696560 has the destructor of the entry compiled for size, as its home 0x00450BBA is, and instantiates the pointer class.
- **The catalog and the manifest follow:** nine rows of the catalog and twelve of the manifest get the class of the new name (CATALOG_EDITS.tsv, MANIFEST_RELABEL.tsv), so that the tracker does not count a stand-in for them. Among them are 0x00696830, whose object does not change, and 0x007C3070, which had the name `CCreatureActionBase::GetActionSpeedParameter` there too.
- **The kit corrects names, classes and tests; it cures no fault in behaviour.**

## 1. What changes, and why

Each row had classes of its own, made for the one function; now it stands on the shared headers. In the last column: how many of the function's callers in Fable.exe call it under this name in FableWin.exe too (the others have no namesake there; none contradicts), how many neighbours in Fable.exe belong to the same object of FableWin.pdb, and how many callees are the same.

| Row | Name at HEAD | Name now | Callers, neighbours, callees |
|---|---|---|---|
| 0x00453815 | `??4CBase_00431f10_Derived_00453815@@QAEAAU0@ABU0@@Z` | `??4CCarrySlotDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x00453C20 | `??4CBase_00431f10_Derived_00453c20@@QAEAAU0@ABU0@@Z` | `??4CContextSensitiveItemDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x004DFFC3 | `??4CBase_00431f10_Derived_004dffc3@@QAEAAU0@ABU0@@Z` | `??4CBedDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x004E05AD | `??4CBase_00431f10_Derived_004e05ad@@QAEAAU0@ABU0@@Z` | `??4CExplodingObjectDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x004E066C | `??4CBase_00431f10_Derived_004e066c@@QAEAAU0@ABU0@@Z` | `??4COpinionOfHeroDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x004E0F52 | `??4CBase_00431f10_Derived_004e0f52@@QAEAAU0@ABU0@@Z` | `??4CThingDrainLifeShotDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x004E1A26 | `??4CBase_00431f10_Derived_004e1a26@@QAEAAU0@ABU0@@Z` | `??4CLightningOrbDef@@QAEAAV0@ABV0@@Z` | 1 of 1, 3 of 3, 0 of 0 |
| 0x005B4771 | `?AddClothingMenuEntry@CTCInventoryClothing_Retail@@QAEXJPAUCComponent@@@Z` | `?AddClothingMenuEntry@CTCInventoryClothing@@QAEXW4EClothingSuitPart@@PAVCComponent@NUISystem@@@Z` | 2 of 2, 3 of 3, 0 of 0 |
| 0x00693030 | `(no change)` | `(no change)` | name was right |
| 0x00693B30 | `??0CCreatureActionBase@@QAE@PAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z` | `??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@MMABVCAnimationEntry@@ABVCSoundPair@@JJ@Z` | by reference in all three PDBs |
| 0x00693DC0 | `(no change)` | `(no change)` | name was right |
| 0x00696560 | `?DeleteData@?$CCountedPointer@UCIVRecord_00696560@@@@SIXPAX@Z` | `?DeleteData@?$CCountedPointer@VCAnimationEntry@@@@SIXPAX@Z` | section 3 |
| 0x006D6810 | `?Modify@FableTrain_006d6810@@QAEXJJ@Z` | `?ModifyTrainableStatLevel@CTCHeroExperience@@QAEXW4EHeroTrainableStatType@@J@Z` | 2 of 4, 5 of 5, 0 of 0 |
| 0x00787C1B | `?GetTarget_00787c1b@CClass_00787c1b@@UAEPAVCBaseObject@@XZ` | `?IsOpen@CTCTrapBase@@QBE_NXZ` | 1 of 3, 3 of 3, 1 of 1 |
| 0x00789E60 | `?IsAbleToUseRangedWeapon@CTCHeroRangedAttacksMethods@@QAE_NXZ` | `?IsAbleToUseRangedWeapon@CTCHeroRangedAttacks@@ABE_NXZ` | 1 of 3, 5 of 5, 1 of 2 |
| 0x00798D90 | `?AddNewCustomer@CTCShopKeeper@@QAEXUCIntelligentPointer@@@Z` | `?AddNewCustomer@CTCShopKeeper@@QAEXV?$CIntelligentPointer@VCThingCreatureBase@@@@@Z` | 0 of 2, 2 of 2, 0 of 1 |
| 0x007C3070 | `?GetActionSpeedParameter@CCreatureActionBase@@QAEJXZ` | `?GetSoulEffect@CTCDrainLife@@QBEJXZ` | 1 of 1, 4 of 4, 3 of 3 |
| 0x008F82E0 | `?IsWriteable@LSocket@@QAE_NJ@Z` | `?IsWriteable@LSocket@LHNetworkLib@@AAE_NJ@Z` | 0 of 2, 2 of 2, 0 of 0 |
| 0x008F8440 | `?TryToSendDataFromQueue@LSocket@@QAE_NXZ` | `?TryToSendDataFromQueue@LSocket@LHNetworkLib@@AAE_NXZ` | section 3 |
| 0x0098EBC0 | `?OnFinishObject@CThreadedFileManager@@QAEXPAUCFileObject@@@Z` | `?OnFinishObject@CThreadedFileManager@@AAEXPAVCFileObject@1@@Z` | 0 of 1, 5 of 5, 0 of 0 |
| 0x009BAA10 | `?Init@CPersistContext@@QAEXPAVCCharString@@PAVCDefinitionManager@@@Z` | `?Init@CPersistContext@@QAEXAAVCCharString@@PBVCDefinitionManager@@@Z` | 1 of 3, 2 of 3, 0 of 0 |
| 0x009BAE10 | `(no change)` | `(no change)` | name was right |
| 0x009C7D90 | `?Sizeof@CTextEntry@NGameText@@UBEKXZ` | `?Sizeof@CTextEntry@NGameText@@QBEKXZ` | 1 of 2, 1 of 1, 2 of 2 |
| 0x00A0AB50 | `?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore_Methods@@QAEXPBQAVCTexture@@KKKKK@Z` | `?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore@@QAEXPAPBVCTexture@@KKKKK@Z` | 1 of 1, 4 of 4, 0 of 0 |
| 0x00A0B0A0 | `?SetViewTransform@CRenderManagerCore_Methods@@QAEXABVCMatrix3x4@@@Z` | `?SetViewTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z` | 0 of 1, 5 of 5, 0 of 0 |
| 0x00A0D4F0 | `?AddInputProcess@CInputProcessManager@@QAEXPAUCInputProcessBase@@@Z` | `?AddInputProcess@CInputProcessManager@@IAEXAAVCAInputProcess@@@Z` | 1 of 1, 5 of 5, 0 of 0 |
| 0x00A14E80 | `?IsNavigationMapLoaded@CNavigatorManager_Retail@@QAE_NJ@Z` | `?IsNavigationMapLoaded@CNavigatorManager@@QBE_NJ@Z` | 3 of 4, 3 of 3, 0 of 0 |
| 0x00A24A70 | `?PeekPhysicsMesh@@YIPAXPAUS@@@Z` | `?PeekPhysicsMesh@C3DMeshInfo@@QBEPBVCPhysicsMeshInfo@@XZ` | 0 of 1, 6 of 6, 0 of 0 |
| 0x00A3AB90 | `?SetStreamInput@CCompressorZlib@@QAEXPAXK@Z` | `?SetStreamInput@CCompressorZlib@@QAEXPBXK@Z` | 3 of 4, 4 of 4, 0 of 0 |
| 0x00A3ADD0 | `?InternalCompress@CCompressorZlib_Retail@@QAEKPBXKAAV?$CArray@E@@@Z` | `?InternalCompress@CCompressorZlib@@QAEKPBXKAAV?$CArray@E@@@Z` | 1 of 2, 2 of 4, 2 of 3 |
| 0x00A66B10 | `?M@C00a66b10@@QAEXXZ` | `?EmptyEventStore@CMouse@@IAEXXZ` | 1 of 2, 3 of 5, 0 of 0 |
| 0x00B2FC50 | `?RefreshD3DTransforms@CEngineCamera_Methods@@QAEXXZ` | `?RefreshD3DTransforms@CEngineCamera@@QAEXXZ` | 3 of 9, 3 of 3, 4 of 6 |
| 0x00E50650 | `?GoTalkToBeardyBaldy@CV_BeardyBaldyScript@@QAEXXZ` | `?GoTalkToBeardyBaldy@CV_BeardyBaldyScript@NScript@@QAEXXZ` | 1 of 2, 2 of 2, 4 of 5 |
| 0x00EA4DE0 | `?MakeRandomComment@CLostTraderTrader@@QAEXXZ` | `?MakeRandomComment@CLostTraderTrader@CV_LostTraderScript@NScript@@AAEXXZ` | 0 of 1, 2 of 2, 2 of 2 |

- **Names inside the functions:** 0x00693030 and 0x00693DC0 call 0x00696830 as `CCountedPointer<CAnimationEntry>::Reset`; 0x00693B30 names the counter 0x013BA8B4 `CCreatureActionBase::StaticCurrentActionID` and its two pointer tables with the template classes; 0x00787C1B calls 0x0048DA30 as `CFadeInFadeOutBase::IsOpen`; 0x00789E60 calls 0x0073A6E0 as `CTCCreatureModeManager::GetCurrentMode`; 0x005B4771, 0x008F8440, 0x0098EBC0 and 0x00A3ADD0 call the members of the real STLport containers.

## 2. Evidence

- **Before the build, on 469fd311c9 (with C_ANIMENTRY_1):** own functions equal in 34 of 34 rows; 7 class tables, 223 slots, every one right by name; calls and data targets of 70 functions compared with their homes: 0 wrong. One callee has a wrong name at its home (0x0040F390, section 5). Strong-definition check 0 clashes; 0 new local class models.
- **localmodel.py** (types, std helpers and operators that a row writes itself although a shared header has them): 0 hits in 34 rows. 0x008F82E0 writes the two types of winsock, `timeval` and `fd_set`; no shared header has them, and HEAD's row has them too.
- **0x007C3070 loses the `__declspec(noinline)` switch it had at HEAD** (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE). Plain, without a flag, the function is equal (112 bytes), and its copy of `GetSubDef<CSpecialEffectsDef>` equals the home 0x00669580 (182 bytes). Without the body of `GetSubDef` in sight it is not equal (124 bytes).
- **No row gets a new `__declspec(noinline)` switch.** Read in the preprocessed text of all 34 rows: five now see `CVectorMap::LowerBound`, whose noinline body engine/CVectorMap.h has without any switch.
- **Used copies that differ** (uc_count.py): 0 in total, 0 of them new; the same on the built objects. homes.py over the 34 objects: only the four unused copies above differ from every home.
- **LEAFHOME_COPIES.tsv** (used copies of landed rows that differ from their homes, 659): none of the 34 rows stands there, as row or as home.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 34 of 34 missing none | names with another letter 0. The used copies are the same as above.
- **On the built objects,** no function, table or data refers to any of the four unused copies (logs/control/unreferenced.txt), and they have the bytes of the copies that were run.
- **The unused copies were run against their homes** from Fable.exe with account B's `emu_valid.py --mut` (logs/control/), on the objects of both rows: 90 runs the same for each, all blocks run (1 of 1), mistakes found 2 of 2 and 4 of 4.
- **Tests.** Each row has a new test that runs the row's own function from the row's object; none links without it. They check every call in its order, every byte that is written and every byte that must stay. 0x00696560 and 0x0098EBC0 delete a block: the test's delete notes the turn and reads nothing afterwards, so no test asks anything of freed memory. No test outside the kit takes in one of its files (testinc.py: 0).
- **Control:** 392 errors, one at a time, in the 34 own functions: jumps turned round, members and numbers moved. The tests notice 383. The other nine change nothing: six only matter when the bit of a component is set and the component is missing (0x00789E60), one is the first of two stores to the action number (0x00693DC0), one compares the answer -1 of `select`, which the next comparison refuses as well (0x008F82E0), and one is another true value (0x0098EBC0).

## 3. Names that need a word

| Row | Name | Neighbours in Fable.exe, with their number in the object of FableWin.pdb |
|---|---|---|
| 0x00798D90 | `CTCShopKeeper::AddNewCustomer`, number 19 of tc_shopkeeper.obj | behind 0x00798D80 `GetCustomer` (11), before 0x00798DD0 `HasBeenCustomer` (20) and 0x00798E10 `EmptyCustomerList` (21). It writes the thing of a pointer passed by value into the next of three places |
| 0x008F82E0 | `LSocket::IsWriteable`, 21 of LHSocket.obj | behind 0x008F8210 `IsReadable` (20), before 0x008F8370 `CheckReadSize` (31). It asks `select` with the socket in the set for writing |
| 0x0098EBC0 | `CThreadedFileManager::OnFinishObject`, 69 of lib_threaded_file.obj | behind 0x0098EB20 `RemoveObject` (58), before 0x0098ECD0 `ProcessObjects` (61). It calls `OnFileReadCompletion` of the callback and sets FILE_LOADING_STATUS_FINISHED |
| 0x00A0B0A0 | `CRenderManagerCore::SetViewTransform`, 9 of lib_render_manager_core.obj | behind the destructor 0x00A0B060 (6), before the two `SetWorldTransform` 0x00A0B140 (10) and 0x00A0B1E0 (11). It calls `SetTransform` with D3DTS_VIEW |
| 0x00A24A70 | `C3DMeshInfo::PeekPhysicsMesh`, 127 of lib_mesh_data_bank.obj | behind 0x00A249A0 `RemoveLOD` (125), before 0x00A24A80 `BeginLoadingStats` (132). It returns the entry of the bank at the member PhysicsMeshIndex |
| 0x00EA4DE0 | `CLostTraderTrader::MakeRandomComment`, 5175 of register_scripts.obj | behind 0x00EA4BB0 `TraderYellAtHero` (5174), before 0x00EA4FF0 `CLostTraderBrother::Alloc` (5176). It chooses between six texts TEXT_QST_042_LOSTTRADER_... |

- **0x00787C1B, `CTCTrapBase::IsOpen`** (was `GetTarget`, a virtual function that returns an object): it reads the member at +0x38, a `CFadeInFadeOutBase`, and returns what its `IsOpen` 0x0048DA30 returns, a bool. Number 29 of tc_trap.obj, behind 0x00787C18 `IsCurrentTrapToCauseKnockdown` (28).
- **0x007C3070, `CTCDrainLife::GetSoulEffect`** (was `CCreatureActionBase::GetActionSpeedParameter`): it reads the class's definition, asks it for its `CSpecialEffectsDef`, and returns the number of the effect named "SOUL_EFFECT". Number 15 of tc_drain_life.obj, between 0x007C3040 `SetAICast` (11) and the constructor 0x007C30E0 (1).
- **0x00A66B10, `CMouse::EmptyEventStore`** (was a one-letter name in a made-up class): it reads nothing, returns nothing, and sets the member NoStoredEvents at +0x3404 to 0. Number 8 of lib_mouse.obj, between 0x00A66B00 `EventScanEnd` (7) and 0x00A66B20 `AddEventToStore` (9).
- **0x006D6810, `CTCHeroExperience::ModifyTrainableStatLevel`** (was a made-up class): it reads the array of levels at +0x24, adds the change to the level of the stat, and returns nothing.
- **0x009C7D90, `CTextEntry::Sizeof`, is not virtual** in the PDBs; at HEAD it was.
- **0x00696560** is the function that 0x00696830, `CCountedPointer<CAnimationEntry>::Reset` (C_ACTTAB_3), stores for the last owner to call: `DeleteData` of the same class. **0x008F8440** calls 0x008F82E0 and is called by 0x008F84A0 `LSocket::Think`; only its namespace and access were missing.

## 4. Counts by list entry

- **31 homes get their proven names**, two of them (0x00693B30, 0x00696560) together with 0x00693030 and 0x00693DC0, which had the right name themselves and an old one for 0x00696830.

## 5. Open work, and not checked

- **0x0040F390** keeps a made-up name; 0x008F8440 calls it as `vector<char>::erase`, and the copy of that function in its object has the same bytes.
- **0x00789AB0** (`bool` in the PDB): so compiled it has 12 bytes for 8. 0x0042E3CE and 0x00AECF90 return a full register where the PDB name says bool, and 0x004FA860 returns `this` where it says void: they need a trial first.
- **For the next kit of names:** 0x0045389E, 0x004E001A and 0x004E1367 (named padding members have to leave three headers first, or the compiler copies them); 0x009FC250, 0x009FC410, 0x00A23B00 and 0x00B2AD90 (one declaration in CResourceList.h); 0x009BE2D0 with its caller 0x009BFB30, and 0x007FC820 with 0x007FC8E0 (the caller has a class of its own and binds the old name); 0x0081E810 (`CHeightMap::AreaChanged` 0x008F5FA0 is not declared); 0x00AED050 (`GetApproximateTotalSplineLength` 0x00AF3EE0 is not declared, and its home lacks the namespace); 0x00643F79 (`UpdateTimer` is not declared).
- The order of functions in a linked image was not checked.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Order pairs: none needed; 0x00450E6E and 0x0045170F stand before 0x00693B30 and 0x00693DC0 in link_order.txt.
- Queue subject: `land: 31 functions get their proven names, on the shared headers (C_HOMENAME_1)`
- Body: `The names stand in the PDBs and are proven by callers, callees and neighbours. Seven of the functions are the operator= that the compiler writes. No own function changes a byte.`
