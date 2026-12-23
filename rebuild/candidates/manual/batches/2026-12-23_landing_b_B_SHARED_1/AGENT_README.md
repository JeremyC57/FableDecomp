# B_SHARED_1: seventy-seven rows, functions that shared a few stand-in names called by their real names

Account B link-first kit (B6; researchers SR30: K3_SHARED, SR29: K_PERITEM, K_CTORDTOR). Built at c62c8087c4. Gated at 02b1acd3ae. The gate ran twice: the first run stopped at step 4 because 0x009E2540 had lost its `// Retail-asm:` line; only that comment and the helper comment beside it were put back. Header edits: two add-only opt-ins and one new header. Four parts.

**Problem.** Fifty-two rows stood under names that many functions share: `Pair::Destroy` (8), `CTCCarryable_OnKill` (16), `OnInitialActivate` (4), `_Forward`, `f`, `Cons_val` and one invented owner class per tree. A linker sees one function with many bodies. Each has its own name now, from FableWin.pdb or Ego_r.pdb, or from STLport and the type its callee proves.

# Part 1: shared stand-in names (52 rows)

**Maps.** `_Rb_tree::clear`, `map::clear`, `~_Rb_tree` and `~map`:

| Map | clear() of tree, of map | ~_Rb_tree, ~map |
|---|---|---|
| CBankFileManager::Banks, <CCharString, CBankInfo> | 0x009AABE0, 0x009AB640 | (kit B_BANKTREES_1) |
| CDefinitionManager, <unsigned long, CDefPointer<CDefClassBase> > | 0x009B4D20 | (kit B_BANKTREES_1) |
| CConsole::KeyBindingMap, <char, CCharString> | 0x009EEF90, 0x009EF2E0 | |
| CConsole::RegisteredConsoleInputs, <CCharString, CCountedPointer<CConsoleInputBase> > | 0x009EFA10, 0x009EFDB0 | |
| <long, CNavigatorAStar::CAStarState> | 0x00A21B20, 0x00A22060 | 0x00A22130, 0x00A223A0 |
| <CWideString, CChecksumCacheFile::CEntry> | | 0x00A61460, 0x00A61770 |
| <unsigned long, QuadricOptimiserInternals::CContractionReference> | 0x00AD5E90, 0x00AD6560 | |
| <EEngineRenderLayer, CEngineSceneRenderStats> | 0x00B964C0, 0x00B96A10 | |
| <long, CCountedPointer<CEngineSceneMap> > | 0x00B97940 | (Left) |
| <long, map of the line above> | 0x00B98590 | 0x00B98800, 0x00B98890 |
| <unsigned long, CArray<C3DVector> > | 0x00BD8CC0 | 0x00BD9010, 0x00BD90C0 |

**Other rows.**

| Row | Name now |
|---|---|
| 0x009B8990, 0x009B8AB0 | `CVectorMap<unsigned long, long>::Sort`, `Update` |
| 0x009B94F0, 0x009B9510 | the same of <unsigned long, CDefinitionManager::CDefClassInfo> |
| 0x009E7EC0, 0x009E7EE0 | the same of <CCharString, CSymbolMap::CSymbolInfo> |
| 0x00AEA8E0, 0x00AEA900 | the same of <long, CCountedPointer<NParticleEngine::CParticleEmitter> > |
| 0x0098C8A0, 0x009A9010, 0x00AEC550 | `~pair` of <const pair<CCharString, CCharString>, CInitialisedValue<unsigned long, 0> >, <const CCharString, CCharString>, <CCharString, CRegisteredPSCInfo> |
| 0x009AA470, 0x00AEC8A0 | `std::_Destroy` of the second and the third pair |
| 0x009AA570, 0x00A48650 | `std::_Construct` of the second pair and of CLipSyncPhoneme |
| 0x009E62E0 | `std::__uninitialized_fill_n` over pair<CCharString, CSymbolMap::CSymbolInfo> |
| 0x009C5BE0, 0x009F0080, 0x009F00F0 | `~CFileInfo` (CFileInstaller), `~CSectionDesc`, `~CDebugInfo` (CCodeSectionManager) |
| 0x00A857B0 | the deleting destructor of CNavQuadTree::CNavigationLayer |
| 0x00AACD00, 0x00AACD80 | `~_List_base`, `~list` of CCountedPointer<CSoundEmitterLH::CActiveSound> |
| 0x00AC4410, 0x00AFE900 | `vector<C3DVertexBlend2>::insert`, `vector<CArray<long> >::insert` |
| 0x00B84200, 0x00B982B0 | `vector::resize` over CCountedPointer<CEngineSimulationBase> and <CEngineSceneGrid> |
| 0x00923CB0 | `CTCKrakenTentacle::IsReadyToRise() const` (it reads TickToRise +0x34), not CTCShotDefinitionBase::IsToDie |
| 0x009E2540 | `GFGetCycleCount()`, the function of engine/GFGetCycleCount.h |

# Part 2: release of the item data (16 rows)

- 0x005C04BF is `CCountedPointer<NInventory::CPerItemData>::ReleaseData()` (FableWin.pdb), not the destructor. The destructor is the 5-byte jump to it at 0x005C077A, which has no row.
- 0x005C0E41, 0x005C12A1, 0x005C1390, 0x005C19A3, 0x005C20D8, 0x005C2118, 0x005C2831, 0x005C2A5C, 0x005C2AA9 and 0x005C2AD8 called it as the destructor. They expand the destructor and call ReleaseData now.
- 0x005BF00B, 0x005C1946, 0x005BEDCB, 0x005C0C24 and 0x005C1ECC ran a 44-byte copy of their own that differs from the home from byte 24 on. The copy is gone. 0x005C1ECC also declares `CItem::operator=` 0x005C0C24 now, whose home is strong.
- The home takes FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, the other rows FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY; both are in the header already.

- **The item vector.** 0x005C2AA9 (`resize(n)`), 0x005C2AD8 (`GFSerialiseVectorBinaryIn`) and 0x005C12A1 (`GFSerialiseVectorBinaryOut`) had a vector template of their own without the allocator argument. They use the shared STLport vector, and the two functions take their streams as CMemoryDataInputStream& and CDataOutputStream&, as both PDBs. 0x005C2831 is `vector<CItem>::_M_fill_insert`, not a member of `CItemVector`; it calls `_M_insert_overflow` 0x005C276C by its name. The traits functions 0x005C19A3 and 0x005C0A98 are called by their PDB names.

# Part 3: interpolator destructor (1 row)

- 0x004C3D30, a constructor of CEnginePrimitiveAnimation, uses the shared interpolator headers: its unused copy of the deleting destructor 0x004C2130 equals the home now.

# Part 4: rows whose copies follow a corrected home (8 rows)

Their names do not change.
- 0x00A38FE0, 0x00A39010, 0x009E5C30 and 0x009E5C60 held copies of `CVectorMap::Sort` and `Update` that differ from the homes in part 1: their local CVectorMap tested Dirty in Sort. Retail tests it in Update. 0x00A38FE0, 0x009E5C30 and 0x009E5C60 use the shared engine/CVectorMap.h now. 0x00A39010 keeps its local model with the test moved: the shared set has no `clear()` its file could use, and the file has a namespace std of its own.
- 0x005BF91A, 0x005BF969, 0x005C08E6 and 0x005C18C6 expanded ReleaseData in the destructor of `CCountedPointer<CPerItemData>`. They set FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY now, so their copies of `??_GCItem` equal 0x005C1390, whose text part 2 corrects.

# All parts

**Names.** By FableWin.pdb or Ego_r.pdb where they have the function; the STLport instances by the shared headers. Twenty-three descriptive_names lines give the reason for each `~_Rb_tree`, `~_List_base`, `~list`, `_Construct` and `clear()` that no PDB lists. Of two equal bodies in one object the lower one is the tree's (or the list base's), the higher one the container's.

**Compiler-generated destructors.** 0x0098C8A0, 0x009A9010, 0x009C5BE0, 0x009F0080, 0x009F00F0 and 0x00AEC550. The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py` prints `~CFileInfo`, `~CSectionDesc`, `~CDebugInfo`, `~pair<CCharString const ,CCharString>`, `~pair<CCharString,NParticleEngine::CRegisteredPSCInfo>` and `~pair<std::pair<CCharString,CCharString> const ,...CInitialisedValue<unsigned long,0> >`, each `void () [COMPGEN]`, in Ego_r.pdb and FableWin.pdb.
2. Retail bytes: each destroys its two strings, the last by a jump, and stores no class table (the types have none).
3. Match: each row grades RELOCATION_MATCH or MATCH.
4. Name: the PDB spelling.

**Home changes.** Strong to pick-any. Homes: 0x005C2831, 0x0098C8A0, 0x009A9010, 0x009AA470, 0x009AA570, 0x009AABE0, 0x009AB640, 0x009B4D20, 0x009B8990, 0x009B8AB0, 0x009B94F0, 0x009B9510, 0x009C5BE0, 0x009E2540, 0x009E62E0, 0x009E7EC0, 0x009E7EE0, 0x009EEF90, 0x009EF2E0, 0x009EFA10, 0x009EFDB0, 0x009F0080, 0x009F00F0, 0x00A21B20, 0x00A22060, 0x00A22130, 0x00A223A0, 0x00A48650, 0x00A61460, 0x00A61770, 0x00A857B0, 0x00AACD00, 0x00AACD80, 0x00AC4410, 0x00AD5E90, 0x00AD6560, 0x00AEA8E0, 0x00AEA900, 0x00AEC550, 0x00AEC8A0, 0x00AFE900, 0x00B84200, 0x00B964C0, 0x00B96A10, 0x00B97940, 0x00B982B0, 0x00B98590, 0x00B98800, 0x00B98890, 0x00BD8CC0, 0x00BD9010, 0x00BD90C0. All are template instances, members of class templates or 0x00A857B0, the compiler's deleting destructor, but four, which Fable.exe has inline in these places:
- 0x009E2540, `GFGetCycleCount` of engine/GFGetCycleCount.h: 0x009E1C77 (in 0x009E1C70), 0x009E24D9 (in 0x009E24B0), 0x00A9EB9D and 0x00A9F06A (in 0x00A9EB90).
- 0x009C5BE0, `~CFileInfo`: 0x009C6647 to 0x009C6651, the delete in 0x009C6640.
- 0x009F0080, `~CSectionDesc`: 0x009F0CB5 to 0x009F0CBF (map erase, 0x009F0C90) and 0x009F0D61 to 0x009F0D6B (`_M_erase`, 0x009F0D40).
- 0x009F00F0, `~CDebugInfo`: 0x009F0221 to 0x009F022E, the end of the function that returns a CDebugInfo by value.

**Copies.** Used differing copies in the kit rows: fourteen at HEAD, nine now. Gone are the five copies of ReleaseData 0x005C04BF. The nine left stand at HEAD unchanged and belong to names the kit does not touch: 0x00440590 in 0x005BEDCB, 0x005C19A3 and 0x005C2118, 0x004428F0 in 0x005C19A3 and 0x005C2118, 0x00410DE0 and 0x004365B0 in 0x005BEDCB, 0x005C18E3 in 0x005C1946, 0x005C0DF0 in 0x005C2831. Outside the kit every landed copy of a name the kit gives equals its home (OUTDIFF.txt).

**Test.** 0x00AACD80 has a new test on a real list, and the test of 0x005C2118 defines ReleaseData. The other 75 are unchanged. All 77 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Headers.** Two headers get one add-only opt-in each, off by default, that no row outside the kit sets:
- engine/CCodeSectionManager.h: FABLE_RETAIL_CCODESECTIONMANAGER_DEBUGINFO, the record CDebugInfo; set by 0x009F00F0.
- engine/CTCKrakenTentacle.h: FABLE_RETAIL_CTCKRAKENTENTACLE_ISREADYTORISE, one declaration; set by 0x00923CB0.
- New: engine/NParticleEngine_CRegisteredPSCInfo.h, the 12-byte record of Ego_r.pdb.

**Local models.** 0x0098C8A0 declares CInitialisedValue in an anonymous namespace, as FableWin.pdb has it. 0x009F0080 and 0x009F00F0 have one emit helper each (EmitSectionDesc, EmitDebugInfo), marked as scaffolding. 0x005C2831 names the shared STLport vector. These rows keep local classes that have a shared header, as at HEAD: 0x005BF00B, 0x005C08E6, 0x005C0C24, 0x005C1ECC, 0x005C2831 and 0x005C2AA9 (CItem), 0x005C12A1 (CDataOutputStream, CItem, CPersistTraits), 0x005C19A3 (CDataInputStream, CItem, CMemoryDataInputStream), 0x005C2AD8 (CDataInputStream, CItem, CPersistTraits), 0x00923CB0 (CWorld) and 0x00A39010 (CArray, CBaseClassNonCopyable, CCRCSymbolMap, CDiskFileWin32, CVectorMap). Three have fewer than at HEAD: 0x009E5C30 and 0x009E5C60 keep CSymbolMap, 0x00A38FE0 keeps CCRCSymbolMap.

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x0040EAC0 0x00442350 0x00450E92 0x00450EDF 0x00450F50 0x00450FAC 0x00450FF9 0x00451159 0x004511F3 0x004512DA 0x00476212 0x00478DD6 0x0047A1E9 0x00485D30 0x0048D870 0x00493E2C 0x00493FF8 0x004940AC 0x004AA0D0 0x004CFA70 0x004E3526 0x00526E40 0x0052B510 0x005424B0 0x00565440 0x0057F2D1 0x0057F683 0x0057FCDD 0x005924F4 0x00592FD5 0x0059382B 0x005B149F 0x005C2954 0x005E3170 0x005E3920 0x005F9495 0x005F9633 0x00613E30 0x00618990 0x00656D5E 0x00675770 0x00675980 0x0067CA70 0x006821E0 0x006BE770 0x006CACB0 0x006CB170 0x006D37B0 0x0070BB60 0x00720310 0x0076B4D0 0x0076F7D0 0x007A40B0 0x007C31C0 0x007DC580 0x0080D750 0x00818CA0 0x008413D0 0x008503F0 0x00870250 0x00889440 0x008AE380 0x009927F0 0x009B0470 0x009B4430 0x009B54E0 0x009B5DB0 0x009B6EB0 0x009B8070 0x009B8DD0 0x009CAF60 0x009CB4E0 0x009E6C80 0x009E73F0 0x009F6C90 0x00A0E680 0x00A0F040 0x00A1CB40 0x00A35010 0x00A37F40 0x00A6BFC0 0x00A6F610 0x00A6F6F0 0x00A6FF40 0x00A725D0 0x00A72DD0 0x00A81790 0x00A84690 0x00A84940 0x00A94950 0x00ADCE60 0x00AE8C30 0x00AECB60 0x00AF1E90 0x00AF7570 0x00B42E70 0x00B4AAA0 0x00B833F0 0x00B83D30 0x00B8E930 0x00B8F950 0x00C0A140 0x00C0A430 0x00C0F490 0x00C0F560 0x00C0F760 0x00C0F960 0x00C0FB60 0x00C10820 0x00C10840 0x00C243A0 0x00C24450 0x00C24500 0x00C2ABB0 0x00C2B010 0x00C2B0B0 0x00C2B150 0x00C2B200 0x00C2C0A0 0x00C2C150 0x00C2DDC0 0x00C36890 0x00C38040 0x00C451F0 0x00C452A0 0x00C716C0 0x00CBA420 0x00CBB860 0x00CFA340 0x00CFAC40 0x00D005E0.

**Names that stay open.**
- 0x00A3F470, `~pair<pair<CCharString, CCharString>, CSoundAtmosChannelLH*>`, keeps `?Destroy@Pair@@QAEXXZ`. No PDB has this instance, so the owner's first condition for a compiler-generated destructor is not met; that all `~pair` instances of Ego_r.pdb (177) and FableWin.pdb (435) carry the flag does not replace it. The kit takes eight holders away from this name (0x0098C8A0, 0x009A9010, 0x009AA470, 0x009C5BE0, 0x009F0080, 0x009F00F0, 0x00AEC550, 0x00AEC8A0); it stays shared with twenty-one landed rows that define it with bodies of their own (0x00419352, 0x0042BEC0, 0x004A8FB0, 0x004ABC00, 0x004AF240, 0x004B65C0, 0x004B83B0, 0x004FAD50, 0x00525DF0, 0x00564890, 0x00566550, 0x00591F62, 0x006F8FC0, 0x0070D510, 0x0073CF70, 0x0073DEC0, 0x00754B90, 0x007699E0, 0x0078DF30, 0x007936C0, 0x00CB6000).
- 0x00B97D90 and 0x00B98040, `~_Rb_tree` and `~map` of map<long, CCountedPointer<CEngineSceneMap> >, still share `??1CRetailTree_erase00b97580`. The order rule for such twins (RC1) covers this family since 2026-12-23; the two rows come in B_BANKTREES_1.
- The four `std::sort` instances 0x009B8520, 0x009B9490, 0x009E7E40 and 0x00AEA880, the constructor 0x005BEC40, `__copy_backward` 0x005C135E, `fill` 0x005C1121 and `DeallocateUnusedMemory` 0x009E7C70 still stand under stand-in names of their own (`Sort_SElement8_009b8520` and the like, `CItem` without NInventory, `CItem_Assignable`, `SSymbolPair`); the kit rows bind the real ones.
- 0x0065EE66, the constructor of CVillageTaskPatrol, still calls 0x0099A380 as `CVillageTask::CVillageTask`. With the shared header it emits the class table under its real names, which needs 0x0065EEF1 (`CVillageTaskPatrol::IsTaskAvailable`) under its real name too; both come in B_BANKTREES_1.

**Moves.** EXPECTED_MOVES.tsv (74).

## Landing
- Queue subject: `land: 52 functions that shared a few stand-in names take their own and their callers follow, 74 tracker moves`
- Body: `Link-first (account B, B6, kit B_SHARED_1): functions that stood together under names like Pair::Destroy, CTCCarryable_OnKill and OnInitialActivate take their own: clear, ~_Rb_tree and ~map of ten maps, Sort and Update of four CVectorMaps, pair and record destructors, vector insert and resize, CTCKrakenTentacle::IsReadyToRise, GFGetCycleCount. 0x005C04BF is CCountedPointer<CPerItemData>::ReleaseData, not the destructor; its callers follow. Two headers get one add-only opt-in each, and engine/NParticleEngine_CRegisteredPSCInfo.h is new. The item vector functions take the full vector type, and eight more rows follow so that their copies equal the corrected homes.`
