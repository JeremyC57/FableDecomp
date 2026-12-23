# B_BANKTREES_1: eighty rows, tree, map and set functions, five pair-shaped destructors, five functions of two village tasks, thirteen of mesh groups and vertex data and six of the particle emitter called by their real names

Account B link-first kit (B6; researchers SR28: O2_11A, O2_11B; SR29: K_PAIRDTOR, K_VILLAGETASK, K_VILLAGETASK_2, K_PARTSYS; SR30: K3_SHARED, K3_5). Built at __BASE__. Gated at __GATED__. Header edits: four add-only opt-ins, one opt-in whose member is renamed, and one new header. Five parts.

# Part 1: containers (48 rows)

**Problem.** Nine containers had one invented owner class per function (`CRetailTree_erase009aa7c0`, `CTreeOwner_00999e50`, `clear_009d4070`, `CTCCarryable_OnKill`), and their callers bound others. Now each container has one real type, and `_M_erase`, `clear()`, `~_Rb_tree` and `~map` or `~set` of it have its names, with every caller in the kit.

| Container | Type | Rows |
|---|---|---|
| CBankFileManager::Banks | map<CCharString, CBankInfo> | 0x009AB700, 0x009AC200 |
| CBankFileManager::CreatedRetailBanks | set<CWideString> | 0x009AA880, 0x009AAD20, 0x009AB7C0, 0x009AC3C0 |
| CDefinitionManager's definitions | map<unsigned long, CDefPointer<CDefClassBase> > | 0x009B6010, 0x009B6F80 |
| symbol tree of the bank files | map<CCharString, CArray<unsigned long> > | 0x009D1F90, 0x009D23A0, 0x009D3E80, 0x009D4070, 0x009D40B0, 0x009D41B0, 0x009D4330, 0x009D4380, 0x009D4710 |
| CBankFileAsync's two sets | set<CBankFileAsyncData*> | 0x009D7670, 0x009D7A90, 0x009D7B80, 0x009D7E50 |
| CAFile::DebugReadOnlyDrives 0x013BCA04 | set<char> | 0x00999E50, 0x00999F50, 0x0099A020, 0x0099A0F0, 0x0099A140, 0x0099A1F0 |
| NProfileTimer::ProfilingInfo 0x013CA86C | map<long, CProfilingInfo> | 0x009D8460, 0x009D84A0, 0x009D84E0, 0x009D8570 |
| the two change counters of CShaderStats | map<pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> > | 0x0098D120, 0x0098D320, 0x0098D910, 0x0098DBE0 |
| CEngineScene's maps of scene maps | map<long, CCountedPointer<CEngineSceneMap> > | 0x00B97D90, 0x00B98040 |

- 0x009A7B70 `~CBankFileManager`, 0x009D5A90 `CBankFileAsync::RestartAbortedReads` and 0x009D6490 `~CBankFileAsync` call these names; their own names stay.
- The symbol tree stood as map<CCharString, vector<unsigned long> > in four rows. The element is CArray<unsigned long>, which derives from the vector; no other landed row has the vector spelling.
- 0x0098D120, 0x0098D320, 0x0098D910 and 0x0098DBE0 are include rows of the CShaderStats constructor 0x0098DD10, whose text does not change.
- 0x01223D40 with 0x0122A4F0, and 0x012240C0 with 0x0122A7C0, are the initialiser and exit destructor of the two statics, one file each.

**The set in 0x004FE7F0** (4 rows). CWorldMap::GetSoundThemesUsedInCurrentRegion bound `_M_erase` of set<char> to 0x00510DA0, but that name belongs to 0x00999E50. Its local set is a set<signed char>: FableWin.pdb lists the constructor and the destructor of set<signed char> in world_map.obj, and its CGameMapCell::GetSoundTheme returns a signed char. The row now calls that getter. 0x00514B50 `insert_unique`, 0x00513880 `_M_insert` and 0x0050DF80 `_Rb_tree_iterator::operator--` take the element type signed char: 0x004FE7F0 is the only caller of the first, and the first of the other two.

# Part 2: functions that shared `Pair::Destroy` (8 rows)

| Row | Name now |
|---|---|
| 0x0070D510 | `CAnimateThing::ClearCombinationAnims()`, no destructor: it clears the lists at +0x58 and +0x64. engine/CAnimateThing.h had it as `ClearQueues`, a made-up name |
| 0x0070B8A0 | `std::_List_base<CAnimSet>::clear()`, which it calls twice |
| 0x0073CF70, 0x0073DEC0 | `~CIcicleData` and `std::_Destroy` of NCreatureMode::CModeIceTrollGroundSmashIcicleAssault::CIcicleData |
| 0x0078DF30, 0x007936C0 | `~PerCreatureInfo` of CTCDivineWrath and of CTCUnholyPower |
| 0x004B86B0 | `std::_Destroy` of pair<CCharString, CRuntimeQuestPersistence::CPersistInfo>; it held the name of 0x006FB460 |

0x008DF3A0 calls 0x0070D510 and keeps its name.

# Part 3: CVillageTaskPatrol and CVillageTaskPickCrops (5 rows)

- 0x0065EE66, the constructor, uses engine/CVillageTaskPatrol.h. It calls CBaseObject's constructor 0x0099A380 by its name (it was `CVillageTask::CVillageTask`) and stores the class table 0x01237F1C as that of `CIntelligentPointer<const CThing>`. VT_GONE.tsv names the old table name.
- 0x0065EEF1 is slot 4 of the class table 0x0125A900, `CVillageTaskPatrol::IsTaskAvailable() const`; it was a free function on a local struct. All nine slots are right now.
- Storing the table brings a copy of its slot 0, `??_GCVillageTaskPatrol` (28 bytes), into 0x0065EE66. It equals the landed 0x0065EEA0. That row stands under this name but has no line in self_symbols.tsv, so NOHOME_BOOK.tsv books the copy.
- 0x0065EEFF, the constructor of CVillageTaskPickCrops, uses engine/CVillageTaskPickCrops.h instead of local classes; its name stays. Its class table 0x0125A928 has the right name in every slot now.
- 0x0065EF86 is slot 4 of that table, `CVillageTaskPickCrops::IsTaskAvailable() const`; it was a free function on a local struct.
- 0x00860C00 is slot 8, the virtual `AssignCreatureToTask(const CThing&)`; it was a non-virtual member with a CBaseObject* parameter.
- 0x0065EE66 and 0x0065EEFF end with `#pragma optimize("", on)`, marked as scaffolding: their unused copy of a deleting destructor takes that setting.

# Part 4: mesh groups and vertex data (13 rows)

| Row | Name now |
|---|---|
| 0x00A53650 | `std::vector<C3DAnimationSequenceData::C3DVectorWord>::_M_allocate_and_copy<const C3DVectorWord *>`; its element was C3DTriangle2, which has the same six bytes. Its only caller, `operator=` 0x00A54CB0, has the PDB element |
| 0x00ADB670 | `_M_insert` of the tree of map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo>, the name that 0x00ADB740 binds already; the pair is the struct of the shared header now |
| 0x00ADC120 | `std::__copy<const CVertexGroupBlock *, CVertexGroupBlock *, int>` |
| 0x00AE4EA0, 0x00AE4EE0 | `std::__uninitialized_copy` and `std::__uninitialized_fill_n` of the 12-byte record of 0x00AE6C70 |
| 0x00AE8490 | `CArray<C3DGroup2>::push_back()` (FableWin.pdb); it was `AddDefault` |

- The other seven keep their names and bind the homes by them: 0x00ABCC20 and 0x00AC4150 call `_M_insert_overflow` 0x00ABEB40 of vector<C3DVertexBlend2>, 0x00AE37D0 and 0x00AE3920 call `vector<C3DGroup2>::push_back` 0x00AE83D0, and 0x00AE7530, 0x00AE81F0 and 0x00AE83D0 call the copy constructor of vector<C3DVertexBlend2> 0x00AE5D80. 0x00ADC120 calls `vector<unsigned long>::operator=` 0x0045BC09.
- 0x00AE4EA0 and 0x00AE4EE0 are thin rows of the unit 0x00AE6C70, their only caller, whose text does not change (OPTION_S.tsv). The record's class name, CUnprovenRecord_00ae6c70, is that unit's: its element type is not proven.
- 0x00AE3920 declares `vector<C3DVertexBlend2>::operator=` 0x00AE6690 and holds no copy of it any more. 0x00AE3920, 0x00AE7530 and 0x00AE81F0 compile with /Gr (CATALOG_EDITS.tsv).

# Part 5: the particle systems of an emitter (6 rows)

| Row | Name now |
|---|---|
| 0x00AEEF40 | `NParticleEngine::CParticleEmitter::AddParticleSystem(CParticleSystem*)` (Ego_r.pdb, FableWin.pdb); it stood as `CGuiVarTransferStruct::Add` |
| 0x00AF0FA0 | `_M_insert_overflow` of vector<CCountedPointer<CParticleSystem> > |
| 0x00AF0A60 | `std::__uninitialized_copy` of the same element, the copy loop of that growth |
| 0x00AF0AA0 | `std::__uninitialized_fill_n` of the same element |

- The rows had the gui class CGuiVarTransferBase as element. Retail reaches them only from CParticleEmitter functions, on the member ParticleSystems.
- 0x00AEF1F0 `DatabaseSerialise` and 0x00AEFAA0 `ReadBinary` keep their names; one switch makes their copy of the vector growth equal to the home.
- 0x00AF0710 `DeleteData` and 0x00AF0D80 `__destroy_aux` have one name through these rows; their own rows do not change.
- 0x00AF0A60 keeps its own `__false_type` tag; the shared one stands in stlport/fable_containers.h, which the row does not include.

# All parts

**Names.** The statics by Ego_d.pdb (one PDB); FableWin.pdb has the initialiser and exit destructor of both, and Ego_r.pdb and FableWin.pdb the member types. `~map` and `~set` by FableWin.pdb, parts 2 and 3 by Ego_r.pdb and FableWin.pdb. No PDB set lists `~_Rb_tree` or `clear()` of these containers: seventeen descriptive_names lines give the reason of each. Of two equal destructors in one object the lower one is the tree's (the rule of 2026-12-22, with its two counts), and so for the two clear() 0x009D7670 and 0x009D7A90.

**0x00B97D90 and 0x00B98040** (ruling RC1 as amended on 2026-12-23, class table instead of adjacency). The class table of CEngineScene 0x012A3E68 is stored only at 0x00B94A8C (constructor) and 0x00B94B5A (destructor); its slot 0 is the only way to the deleting destructor 0x00B98A10; both twins lie between the constructor and that function. Nothing in the image refers to either twin. Of the ten calls that reach 0x00B97580 only the two in these twins stand in the plain 66-byte body. That the linker kept the functions of one object together is assumed, not proven.

**Compiler-generated destructors.** 0x0073CF70, 0x0078DF30 and 0x007936C0. The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py` prints `~CIcicleData` and both `~PerCreatureInfo` as `void () [COMPGEN]` in Ego_r.pdb and FableWin.pdb.
2. Retail bytes: each destroys its two pointers, the second first, the first by a jump, and stores no class table (the types have none).
3. Match: each row grades RELOCATION_MATCH.
4. Name: the PDB spelling.

**Home changes.** Strong to pick-any. Homes: 0x0070B8A0, 0x0073CF70, 0x0073DEC0, 0x0078DF30, 0x007936C0, 0x00B97D90, 0x00B98040, 0x0098D120, 0x0098D320, 0x0098D910, 0x0098DBE0, 0x00999E50, 0x00999F50, 0x0099A020, 0x0099A0F0, 0x009AA880, 0x009AAD20, 0x009AB700, 0x009AB7C0, 0x009AC200, 0x009AC3C0, 0x009B6010, 0x009B6F80, 0x009D3E80, 0x009D4070, 0x009D4330, 0x009D4710, 0x009D7670, 0x009D7A90, 0x009D7B80, 0x009D7E50, 0x009D8460, 0x009D84A0, 0x009D84E0, 0x009D8570, 0x00ADC120, 0x00AE4EE0, 0x00AE8490. All are template instances of the shared STLport headers or compiler-generated destructors. 0x0122A4F0 and 0x0122A7C0 are static functions of their files, as the compiler makes them.
Three of the homes are neither templates nor members of one (HOME_CHANGE.tsv); they are the compiler-generated destructors named above (flag in the class's own record, four conditions), and Fable.exe has each inline:
- 0x0073CF70: 0x0073D773 to 0x0073D77D in the deleting destructor 0x0073D770 and 0x0073DEC3 to 0x0073DECE in `_Destroy` 0x0073DEC0.
- 0x0078DF30: 0x0078DF54 to 0x0078DF5F, the destructor of the map's pair at 0x0078DF50.
- 0x007936C0: 0x007936E4 to 0x007936EF, the destructor of the map's pair at 0x007936E0.

**Copies.** Used differing copies in the rows of parts 1 to 3: four at HEAD, one now. Gone are 0x00429950 in 0x009D4380 and the exit destructors in 0x01223D40 and 0x012240C0. The one left, 0x0042AAB3 (`less<CCharString>::operator()`) in 0x009D4380, stands as at HEAD (43 bytes) and its home is not turned by the kit: open work, not cured. Cure tried: `extern template` gives DIFFER(665v668). 0x009D40B0 holds an unused copy of the same 43 bytes, as the shared header has it. In part 4, 0x00AE3920 had six used differing copies and keeps one, 0x00553E60 (`map<unsigned long, unsigned long>::operator[]`, 115 bytes), as at HEAD; it behaves as the home does (RS4/COVERAGE.tsv.gz: 79 runs, every block run in both). Fable.exe does not hold this copy, so it counts as open work; the kit changes neither the home's name nor its kind. Cures tried: with the insert bodies of the home's own file (FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY) the copy equals the home, but the row then reaches differing copies of 0x004313E9 and 0x00431363, whose homes are built for size; `extern template` for operator[] gives DIFFER(270v270); `extern template` for those two, or FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY, brings the 115-byte copy back. Five rows of part 4 hold an unused copy under the old name of a callee (`CArray<C3DGroup2>::push_back(const C3DGroup2&)`, 5 bytes, in 0x00AE37D0 and 0x00AE3920; the copy constructor of CArray<C3DVertexBlend2>, 19 bytes, in 0x00AE3920, 0x00AE7530, 0x00AE81F0 and 0x00AE83D0); that name has no address once the kit has landed. Outside the kit every landed copy of a name the kit gives equals its home, with two exceptions that stand at HEAD (OUTDIFF.txt): 0x00AE81F0 and 0x00AE83D0 in 0x00AE7EF0 and 0x00AE7FA0 (unused).

**Test.** Seventy-nine are unchanged. 0x00AEEF40 and 0x00AF0FA0 have new tests. All pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Headers.** Five headers change, each inside an opt-in that no row outside the kit sets:
- fable_retail_banks.h: FABLE_RETAIL_CBANKFILEMANAGER_DTOR declares the virtual destructor of CBankFileManager; set by 0x009A7B70.
- engine/CAFile.h: FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES declares the private static set; set by 0x01223D40.
- engine/CAnimateThing.h: FABLE_RETAIL_CANIMATETHING_CLEARQUEUES becomes FABLE_RETAIL_CANIMATETHING_CLEARCOMBINATIONANIMS and declares ClearCombinationAnims; set by 0x0070D510 and 0x008DF3A0. Only 0x008DF3A0 set the old one.
- engine/C3DGroup2.h: FABLE_RETAIL_C3DGROUP2_DEFAULT_CTOR declares the default constructor 0x00AC40C0; set by 0x00AE8490.
- engine/CParticleEmitter.h: FABLE_RETAIL_CPARTICLEEMITTER_ADDPARTICLESYSTEM declares AddParticleSystem; set by 0x00AEEF40.
- New: engine/NProfileTimer_CProfilingInfo.h, the 16-byte record of both PDBs.

**Local models.** The kit adds none. Three rows keep local classes that have a shared header, as at HEAD: 0x009D5A90 (CBankFileAsync, CBankFileAsyncData, CCriticalSectionLock, CThreadedFileObjectDesc) and 0x009D6490 (CBankFile, CBankFileAsync, CBankFileAsyncData, CCriticalSectionLock), and 0x004FE7F0 (C2DCoordI, CGameMap, CGameMapCell, CMap, CRegion, CWorldMap; its CGameMapCell gains GetSoundTheme).

**Debt.** Four PK_DEBT.tsv lines, all for copies that nothing refers to and that a landed row holds with the same bytes: 0x00AE7530, 0x00AE81F0 and 0x00AE83D0 hold the implicit copy constructor of CArray<C3DVertexBlend2> (19 bytes, as 0x00AE7480; compared at 0x00AE5D80, the vector's copy constructor that it calls), and 0x009D40B0 holds `less<CCharString>::operator()` (43 bytes, as 0x00A2DEF0; at HEAD it held another 43-byte copy).

**Census.** The residual-text census was run for rows without a cache entry at HEAD: @C@.

**Left.** Rows outside the kit still bind other names for these functions:
- 0x00510DA0, `_M_erase` of the set<signed char>: its own row, 0x00514620 and 0x00512AA0 keep invented owner classes.
- 0x009A7B70: 0x009AC870 and 0x0122A6A0. 0x009D6490: 0x00AF1600 and 0x00B43320.
- 0x009B40F0: 0x009B02E0. 0x009AAE50 (list clear): 0x009AB750 and 0x009AC2B0.
- 0x0042A34E (`_Rebalance_for_erase`): 0x0042ADB6, 0x004C36C0, 0x00519560, 0x0052D940, 0x0056A980, 0x00694020 and 0x00783240.
- 0x0070B8A0: 0x0070B8F0, 0x0070B910, 0x0070B930, 0x0070B990, 0x0070B9B0, 0x0070B9E0, 0x0070BA00 and 0x0070EC30.
- 0x0099A380, 0x00A01C10 and 0x01237F1C have callers outside the kit under other names.
- 0x00860750, 0x00860560 and 0x00860E20, `AssignCreatureToTask` of three more village tasks, still stand as non-virtual members with a CBaseObject* parameter.

**Moves.** EXPECTED_MOVES.tsv (@M@).

## Landing
- Queue subject: `land: 80 rows name tree, map and set functions, pair-shaped destructors, functions of two village tasks, of mesh groups and of the particle emitter, @M@ tracker moves`
- Body: `Link-first (account B, B6, kit B_BANKTREES_1): nine containers take their real types, so that _M_erase, clear, ~_Rb_tree and ~map or ~set have one name each and their callers use it: the bank file manager, the definition manager, the bank file symbols, CBankFileAsync, CAFile::DebugReadOnlyDrives, NProfileTimer::ProfilingInfo, CShaderStats and the scene maps. Seven functions that shared Pair::Destroy or a neighbour's name take their own, 0x0070D510 is CAnimateThing::ClearCombinationAnims, and the constructors of CVillageTaskPatrol and CVillageTaskPickCrops store their real class tables. The mesh group and vertex data functions and the particle emitter's AddParticleSystem with its vector take their real names. fable_retail_banks.h and engine/CAFile.h get one add-only opt-in each, engine/C3DGroup2.h and engine/CParticleEmitter.h one each, engine/CAnimateThing.h renames one; engine/NProfileTimer_CProfilingInfo.h is new.`
