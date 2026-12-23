# B_CALLERNAMES_5: the camera keys, the danger list, the hero modifier vectors, the texture decals and blends and the AI creature searches take their real names, and three classes write retail's class tables

Account B link-first kit (B7), plans O2_7A (sheets DANGERSTATUS, KEYCAMERA, HDR_OVERFLOW_1, SORTHEAP_MORPHS) O2_7B (sheets MODIFIERENTRY, MESHINFO_OVERFLOW, TREE_DECALMAP, TEXTURELAYER) K1_A (callers of K1_10 to K1_12 and sheet AICREATUREVEC) and K1_15 (hero morphs and blends), and the draft of A's class-table research (part 2, 11 rows). Built with `respell_batch.py prep / build --headers --pk-debt` (hand row edits; `logs/B_CALLERNAMES_5.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the CompilerFlags entry of `CATALOG_EDITS.tsv` (never pushed, dropped after the build). Gated at __GATED__.

**Problem.** Each group binds or defines its functions through a local model, so a link finds no body for the names that the callers use. All groups are on the shared headers now.

| Group | Homes with a new name | Callees that these rows now call by their full names | Other rows |
|---|---|---|---|
| CTCStealth::DangerThings, `std::vector<std::pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus> >` | `std::__copy` 0x00748AF0, `_M_insert_overflow` 0x00749420 | 0x00748A40, 0x00748AA0 | 0x00749280, 0x00749620 |
| CTCCameraPointScriptedSpline::KeyCameras, elements `CTCCameraPointScriptedSpline::CKeyCamera` (was a global `CKeyCamera`) | the constructor 0x0075F180, the copy constructor 0x0075F1F0, `operator=` 0x0075EF00, `std::__copy` 0x0075F130, `_M_insert_overflow` 0x0075F860, `push_back` 0x0075FAA0, `insert` 0x0075FAE0, `std::__copy_backward` 0x0075F0E0, `std::__uninitialized_copy` 0x0075F3E0, `EditUpdateInsert` 0x0075E460 (was `CLipSyncDataBank_0075e460::InsertSample`) | `UpdateSplines` 0x0075DDF0 | 0x0075E4C0 |
| the animation names of CAIStateGroup_ThrowLogsOnFire, `std::vector<const CCharString*>` | `push_back` 0x00916EF0 (was over `long`) | 0x00916D50, and in 0x00917130 also 0x00917050, 0x009170B0, 0x00662A00, 0x00916CE0, 0x00915890, 0x00915B60 | 0x00917130 |
| CAnimSet | | `_M_insert_overflow` 0x00710980 (short), 0x00710F70 (CTransitionBlendAlpha) | 0x0070D2F0 |
| the two morph sorts | | `std::sort_heap` 0x0081C7D0, 0x0086C890 | 0x0081D580, 0x0086D0C0 |
| CTCHeroAttachableAppearanceModifiers::AppearanceModifiers, a vector of `std::vector<CModifierEntry>` | `std::__uninitialized_copy` 0x00709030, `std::__copy` 0x00709090, `_M_allocate_and_copy` 0x007092B0, `std::_Destroy` 0x007094D0, `_M_clear` 0x00709510, `~vector` 0x00709580, `operator=` 0x00709660 | 0x00708830, 0x00708CA0, 0x00709350 | 0x00706E00, 0x00706EC0 |
| `std::vector<NGraphicAppearance::CMeshInfo>` | `GetMeshesUsed` 0x007E1990 and 0x00727C20, by their parameter | `_M_insert_overflow` 0x007091A0 | |
| CTCTextureDecal's map of decals | `_Rb_tree<..>::find` 0x0070A860 | 0x006CB010, 0x005BB346, 0x0070AFE0, 0x0070ADB0 | 0x0070A570; 0x0070B350 (`push_back` of the decals: 0x0070A570 holds its copy, and home and copy call 0x0070B240 by one name now) |
| `std::vector<CCompositeBlendDesc>` | `push_back` 0x006CB010, `operator=` 0x006CADE0 | 0x005BB346, 0x005BAF28, 0x006CAC20, 0x006CAB60 | 0x00728830, 0x0077B860, 0x00BEEDA0, 0x00BEF2B0; 0x0070AAF0 and 0x0070B240 (see Copies) |
| `CVectorMap<std::pair<long, long>, CEngineTextureDecal>` | `Insert` 0x00BEFBC0 (was `CEntryTable_00befbc0::AddEntry`), its vector's `push_back` 0x00BEF9C0 | `_M_insert_overflow` 0x00BEF830 | |
| `std::map<std::pair<long, long>, CEngineTextureMorph>` | `operator[]` 0x00B2F5E0, `_M_create_node` 0x00B2EF70, `_M_lower_bound` 0x00B2E830 (protected, const) | `insert_unique` 0x00B2F240, 0x005BB346 | |
| `std::vector<CBlurredAttitudesDef>` | `_M_fill_insert` 0x0067CC50 | 0x0067C6D0, 0x0067C720, 0x0067C8B0, 0x0067C9F0, 0x0067CA70, 0x0067CB20 | |
| CTCHeroMorph's texture layers | | `_M_insert_overflow` 0x00721060 | 0x00721740 |
| the AI creature searches of CThingSearchTools, with a `std::vector<CThingAICreature*>` | `GetAllLeafThings` 0x006186F0 and 0x00618790, `GetAllThings` 0x0052B270 and 0x0052B300 | `_M_insert_overflow` 0x00515CC0, `PeekTypeList` 0x0049C780, `PeekClassList` 0x0049C770 | 0x008A89D0 |
| script commands of CThingManager | `SetSuspendAllAI` 0x0051F980, `SetAllBossesToBossPhase` 0x0051FA00 (private, as in both PDBs) | the two `GetAllThings` above; both rows are on the shared headers now (0x0051FA00 keeps its CGenericVar) | |
| CGlobalDef's `std::vector<NSpeechGainManager::CDialogueLayerDef>` | `operator=` 0x00466281, `_M_allocate_and_copy` 0x0046656F | `_M_clear` 0x0046638B, `std::__destroy_aux` 0x00450A14, `std::vector<CCharString>::operator=` 0x00432EE9 | 0x00465EB3 |
| constructors over CBaseClassNonCopyable | | 0x0099A2F0 | 0x00415C10 (`CAFile::CAFile`, on the shared engine/CAFile.h; its name stays), 0x005177E0, 0x006B4900, 0x009E2E30, 0x009D58D0, 0x009E3560 |
| functions that nothing calls | `??_G` of `std::pair<float, std::list<C3DVector> >` 0x00850240, `~list<const CThingBuilding*>` 0x00616870, `??_G` of CClassTypeInfo 0x00A37850, `std::map<CCharString, unsigned long>::clear` 0x009D31B0 | the list bases 0x0048CA60, 0x00615420, 0x00A376A0, the tree erase 0x00579435 | |

**Names.** Both PDBs: 0x0075F1F0, 0x0075FAA0, 0x0075E460, 0x00709660, 0x007E1990, 0x00727C20, 0x00466281, 0x006CB010, 0x006CADE0, 0x00B2F5E0, 0x0051F980, 0x0051FA00, 0x006186F0, 0x00618790, 0x0052B270, 0x0052B300. One PDB, FableWin.pdb: 0x0075EF00, 0x0075F180, 0x00709580, 0x00616870, 0x00A37850, 0x00BEFBC0. The others have DESCRIPTIVE lines (one source, the callers' binding): the PDB builds use another STL, so no PDB lists STLport's inner helpers. 0x009D31B0 stands for a map or a multimap (CBankFile has both, with equal bytes); its line says so. 0x0070A860 takes the form `find(const long&)` of the tree, which 39 landed instances have; one caller only used `map::find`.

**Compiler flag.** 0x006CADE0 had `/Gr` in the catalog and matches with the default flags now (`CATALOG_EDITS.tsv`).

**Headers.** Six opt-ins, add-only, off by default, no layout change:
- engine/CTCCameraPointScriptedSpline.h: `FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS` declares the two constructors and `operator=` of CKeyCamera; `FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_EDITUPDATEINSERT` declares `EditUpdateInsert`.
- engine/CTCHeroAttachableAppearanceModifiers.h: `FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_ENTRY_ACCESS` makes the nested CModifierEntry nameable for the explicit instances of the vector helpers. A second opt-in, `FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HANDLEMESSAGE`, declares the override of slot 27 for 0x00705FE0.
- engine/NGraphicAppearance_CMeshInfo.h: `FABLE_RETAIL_CMESHINFO_CTOR` gives CMeshInfo its constructor (FableWin.pdb), which retail expands.
- engine/CTCTextureDecal.h: `FABLE_RETAIL_CTCTEXTUREDECAL_PEEKENGINEDECALS` declares `PeekEngineDecals` (both PDBs).
- engine/CEngineTextureDecal_STLHelpers.h: `FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_NOINLINE` keeps the shared copy constructor of `std::vector<CCompositeBlendDesc>` a call with its body in view (0x00B2F5E0, 0x00BEEDA0, 0x00BEF2B0).

## Part 2: class tables of C3DAnimation2, CEnginePrimitiveRenderer and CEngineSubPrimitiveRenderer

**Problem.** Five constructor and destructor rows model the second base of their class with only a destructor, or list the virtual functions in alphabetical order. So the class tables they emit differ from retail's. The three destructor thunks used invented classes (`CMulti_…`, `CFirstBase`, `CSecondBase`); a thin row on the landed parent would have repeated the wrong table.

| Table | Retail | At HEAD | Now |
|---|---|---|---|
| `C3DAnimation2`, base `C3DAnimationStats` | 0x0129D548, 7 slots | 0x00A4EEC0: slots 2 to 6 in alphabetical order; 0x00A4EE10: one slot | retail's order in both rows |
| `C3DAnimation2`, base `CMovableResource` | 0x0129D534, 4 slots | 0x00A4EE10: one slot | all slots |
| `CEnginePrimitiveRenderer`, base `CEngineComponent` | 0x012A1348, 13 slots | 0x00B33520: one slot; 0x00B33B50: slots of the overrides named as the base class's | all slots; engine/CEngineComponent.h in 0x00B33520 |
| `CEngineSubPrimitiveRenderer`, base `CEngineComponent` | 0x012A3A28, 13 slots | 0x00B84390: one slot | all slots; engine/CEngineComponent.h |

| Row | Now |
|---|---|
| 0x00A4EEC0, 0x00A4EE10 | destructor and constructor of `C3DAnimation2`: the virtual functions stand in retail's order |
| 0x00B33B50, 0x00B33520 | constructor and destructor of `CEnginePrimitiveRenderer` |
| 0x00B84390 | destructor of `CEngineSubPrimitiveRenderer` |
| 0x00A555C0, 0x00B38D10, 0x00B866A0 | the deleting destructors, names unchanged: thin rows of 0x00A4EEC0, 0x00B33520 and 0x00B84390. 0x00A555C0 and 0x00B866A0 had a two-line class of their own; 0x00B38D10 stood on the constructor |
| 0x00A55400 | `C3DAnimation2`, vector deleting destructor, adjustor{44} (was `CMulti_00a555c0::Override_00a555c0`): thin row of 0x00A4EEC0 |
| 0x00B38CC0 | `CEnginePrimitiveRenderer`, the same, adjustor{616} (was `CMulti_00b38d10::Override_00b38d10`): thin row of 0x00B33520 |
| 0x00B86510 | `CEngineSubPrimitiveRenderer`, the same, adjustor{4} (was `CMulti_00b866a0::Override_00b866a0`): thin row of 0x00B84390 |

**Evidence.** Tables: read slot by slot in Fable.exe; the functions and their order from the virtual function records of Ego_r.pdb and FableWin.pdb. Thunks: slot 0 of the second table of each class holds the thunk's address, and its bytes subtract the offset of that base and jump to the deleting destructor. Ego_d has the thunks of the two renderers under these names; its thunk of `C3DAnimation2` has another offset, because the debug layout is larger. Retail's offset is 44.

**Headers of part 2.** Both add-only.
- engine/CEnginePrimitiveRenderer.h, `FABLE_RETAIL_CENGINEPRIMITIVERENDERER_VIRTUAL_MODEL`: `FrameStart`, `FrameEnd`, `GetConsoleEnableFunctionName` and the destructor. Off by default; only 0x00B33B50 sets it.
- engine/CEngineSubPrimitiveRenderer.h: the destructor is declared inside the landed opt-in `FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_CTOR`. Two landed rows outside the kit set that opt-in. 0x00B84290 compiles to the same object. 0x00B84470 (the constructor) has the same code and no longer writes a second, differing body of the destructor 0x00B84390; it refers to the home instead.

**Class tables of part 2.** 0x00706E00 declares the virtual functions of `CTCHeroAttachableAppearanceModifiers` and `CAGraphicAppearanceComponent` as FableWin.pdb has them, on the shared `engine/CTCBase.h`: its three tables have all slots (28, 5 and 5 instead of 1 each), with the functions retail stores there. Slot 27 is `HandleMessage` 0x00705FE0, at HEAD a free function with an invented name on a local class; it is the class's virtual member now, on the shared header (both PDBs), and its test has two cases more. Slot 0 is the deleting destructor 0x00709970, at HEAD under the stand-in name `ScalarDeletingDestructor`: it is a thin row of 0x00706E00 now, as `??_GCTCHeroAttachableAppearanceModifiers` (Ego_r.pdb and FableWin.pdb). In the other nine rows every table is right in every slot. 0x00B33B50 also emits `CEnginePrimitiveOcclusionGroupManager` 0x012A1308 (slots 2, 5 and 7), `CPixelShader` 0x0129A054 and `CShaderBase` 0x0129A030 (slot 1 each) with names other than the homes'; these three stay word for word as at HEAD. The invented tables of the three thunks are gone.

## Both parts

**Home changes, strong -> pick-any (rule 3).** Homes: 0x00748AF0, 0x0075F130, 0x0075FAA0, 0x00916EF0, 0x00709030, 0x00709090, 0x00709510, 0x00709580, 0x00850240, 0x00616870, 0x00A37850, 0x009D31B0, 0x0067CC50, 0x00BEF9C0, 0x00BEFBC0, 0x00B2EF70, 0x00415C10, 0x00709970 (18).

**Against the plans.**

| Rows | Plan | Here |
|---|---|---|
| 0x0051F980, 0x0051FA00 | respelled local models, public | the shared headers and the PDBs' private spelling; their copies of 0x0052B270 and 0x0052B300 are IDENTICAL to the homes |
| 0x005177E0, 0x009D58D0 | local classes with a declared destructor | engine/CMemoryFile.h, and the inline destructor of 0x009D6FA0, so that the `??_G` copies of 0x004120C0 and 0x009D6FA0 are the homes' bodies |
| 0x006B4900 | a one-slot table (two slots at HEAD) | the local class declares all six slots by their PDB names, as engine/CEnvironment.h does; the table is OK now |
| 0x00A0BAC0 | bind 0x0099A2F0 | not in the kit: its class table (CSoundBankLH, twelve slots) stays wrong because the homes of three slots have invented names, so 0x0099A2F0 stays split |
| 0x009F9A50 | `std::map<long, CCharString>::clear` | not in the kit: its unused copy of the tree's clear() (51 bytes) differs from the home 0x00453607 (41), and no landed row emits the same copy; 0x00451B4B stays split |

**Copies.** __OUTSIDE__
- 0x0070B240 keeps its own vector model and its name. Its used copies of 0x0070AA50 (60 bytes) and 0x0070AAF0 (56) differ from the homes as at HEAD, with the same bytes; only the name that they call is the right one now. With the shared decal vector both copies equal the homes, but then the compiler expands 0x005BB346 in the row, which retail calls; no spelling found gives both. The kit does not change the names or the kind of the two homes; 0x0070AAF0 keeps its name for the same reason.
- 0x005BB346 still has differing copies under its right name in 0x006CA8C0, 0x006CB390, 0x006CB470, 0x0070AEA0 and 0x00BEEA00, as at HEAD; these rows are not in the kit.
- 0x00B2EF70 gains one copy that nothing refers to: the copy constructor of CEngineTextureMorph (home 0x005BB9FA, 35 bytes). PK_DEBT.tsv names the landed emitter 0x00B2F060 (IDENTICAL). 0x00B2F5E0 holds the same copy at HEAD.
- 0x005177E0 (`CMemoryFile::CMemoryFile`) calls the base constructor 0x0099A2F0 directly and never 0x00415C10; written on the shared classes its object holds a copy of `CAFile::CAFile`, equal to the home 0x00415C10. At HEAD that home is written in a file of its own (strong); it is the inline constructor of the shared header now, because FableWin.pdb and Ego_d.pdb both take it from main_game_component.obj, which has nothing to do with the class. These object files are the evidence (`HOME_CHANGE.tsv`); no inline place exists: the whole program stores CAFile's table 0x0122ECCC only once, in the home itself.
- 0x009D31B0 and 0x005177E0 each gain one copy that nothing refers to: the tree's clear() (home 0x005795C3, a size copy) and ~CAFile (0x0099A300). PK_DEBT.tsv names the landed emitters 0x009CE180 (comdat_cmp: IDENTICAL, all 51 bytes and the one relocation name are the same) and 0x00412020 (IDENTICAL, all 5 bytes and the one relocation name).
These copies differ from the retail body of their home and stand at HEAD under the same names (home address and size of the copy); none is a name whose home this kit changes:
- 0x0075E4C0: called 0x00410620 (216), 0x004859AD (208), 0x00410BE0 (216), 0x004109A0 (188), 0x00433530 (280); not called 0x004292C0 (54), 0x00485B44 (52)
- 0x0070A570: not called 0x004292C0 (54)
- 0x00466281: not called 0x00405C10 (8)
- 0x009E2E30: called 0x009E2960 (8), 0x009E2970 (8), 0x009B0E90 (8); not called 0x009E27E0 (55), 0x009E29C0 (53)
- 0x009E3560: not called 0x009E27E0 (55), 0x009E29C0 (53), 0x009E2960 (8), 0x009E2970 (8), 0x009B0E90 (8)
- 0x00A4EE10: 0x00A51180 (8); 0x00B33B50: 0x00B38BB0 (254). Outside the kit, 0x00B84470 loses its own copy of 0x00B84390.

**Class tables of part 1.** Eleven rows emit class tables. Each table is right in every slot, or its result is word for word HEAD's, or it got better (0x006B4900). 0x006B4900 stores the table 0x0125D53C, so its copy of `??_GCEnvironment` (slot 0, 30 bytes) is booked at 0x006B7360 (`NOHOME_BOOK.tsv`; EQ); that row is landed under a private name.

**Left.** 0x0086DA30, the introsort loop in a namespace of its own, calls 0x0086D0C0 by a private name, as at HEAD. 0x00432EE9, 0x0049C770, 0x0049C780, 0x00579435 and 0x009D58D0 have other callers with names of their own, which do not belong to these groups. The home 0x00915890 defines its function through a local list type and stays split. 0x006CADE0 is still bound by private names in 0x00BEE420, 0x00BEE4E0 and 0x00BEE7B0; 0x0070B240 is split through 0x0070B350.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged. None includes its row.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 0x00A4EEC0 and 0x00A4EE10 keep the local models of `C3DAnimation2`, `C3DAnimationStats` and `CMovableResource` they have at HEAD, now with every virtual function; 0x00A4EE10 takes `CBaseObject` and `C3DVector` from the shared headers. 0x00B33520 and 0x00B84390 lose their local `CEngineComponent`. CModifierEntry and CModifierGraphic in 0x00706E00 are nested classes of the owner that the row models at HEAD already. 0x00705FE0 models `NTCMessages::CMessageBase` with its two virtual functions (Ego_r.pdb and FableWin.pdb): no shared header has the class, and 0x0072E560 models it the same way.

## Landing

- Queue subject: land: B_CALLERNAMES_5, camera keys, danger list, hero modifiers, decals and creature searches take their real names, and three classes have retail's tables, 82 rows
- Body: 82 rows, seven header files with add-only edits, one catalog flag, three PK_DEBT lines. After B_CALLERNAMES_4: its 0x00603000 holds copies of the searches 0x006186F0 and 0x00618790.
