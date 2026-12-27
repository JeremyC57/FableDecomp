# C_THINGTAB_2: the creatures write their whole class tables, 19 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

19 rows. 11 functions take another name; the others keep theirs and only call by better names. Shared headers: 5 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_THINGTAB_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0052ABF0 | `void * CThingPlayerCreature::vec_deleting_destructor(unsigned int)` | `void * CThingPlayerCreature::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00661FC0 | `bool CThingCreatureBase::IsIndestructible(void) const` | `bool CThingCreatureBase::IsIndestructible(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006635D0 | `void CThingPlayerCreature::vfunc_69(CCharString const &, long)` | `void CThingCreatureBase::ForceAnim(CCharString const &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00663E90 | `void CThingPlayerCreature::vfunc_68(long, bool)` | `void CThingCreatureBase::ForceAnim(long, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00666090 | `CThingCreatureBase::CThingCreatureBase(long)` | `CThingCreatureBase::CThingCreatureBase(unsigned long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0066A6F0 | `void * CThingCreatureBase::vecDeletingDestructor(unsigned int)` | `void * CThingCreatureBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006A9D10 | `bool CThingPlayerCreature::vfunc_34(CThingHighlightInfo *)` | `bool CThingPlayerCreature::DrawGetThingDisplayInformation(CThingDrawInformation *) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0082FE00 | `void CThingCreature::EndCutFade(void)` | `void CThingAICreature::OnNonKillingLevelUnload(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008337B0 | `void CThingAICreature::vfunc_14(bool)` | `void CThingAICreature::OnSetInLimbo(bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008359C0 | `void * CThingAICreature::ScalarDeletingDestructor(unsigned int)` | `void * CThingAICreature::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00836680 | `void * CThingDeadCreature::ScalarDeletingDestructor(unsigned int)` | `void * CThingDeadCreature::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00449910 | `CPlayer const & CPlayerManager::GetPlayer(long) const` | 0x006A9D10 |
| 0x004C73B0 | `void CThing::operator delete(void *)` | 0x0052ABF0, 0x0066A6F0, 0x008359C0, 0x00836680 |
| 0x006661B0 | `CThingCreatureBase::~CThingCreatureBase(void)` | 0x0066A6F0 |
| 0x006AA230 | `CThingPlayerCreature::~CThingPlayerCreature(void)` | 0x0052ABF0 |
| 0x006D5AB0 | `void CThingAICreature::ForceAIReset(void)` | 0x0082FE00 |
| 0x008320C0 | `CThingAICreature::~CThingAICreature(void)` | 0x008359C0 |
| 0x00835B10 | `CThingDeadCreature::~CThingDeadCreature(void)` | 0x00836680 |
| 0x01238C6C | `const CIntelligentPointer<CThing>::`vftable'` | 0x00666090 |
| 0x0123E7D8 | `const CIntelligentPointer<CThingCreatureBase>::`vftable'` | 0x00666090 |
| 0x0123E7E0 | `const CIntelligentPointer<CThingAICreature>::`vftable'` | 0x00831F80 |
| 0x01244344 | `const CIntelligentPointer<CThingBuilding>::`vftable'` | 0x00830360, 0x00831F80 |
| 0x0125AAEC | `const CIntelligentPointer<CThingCreatureBase const>::`vftable'` | 0x00835C20 |

**Not a plain rename.** The class tables of `CThingCreatureBase` (0x0125AC0C, 90 slots), `CThingAICreature` (0x0127293C, 93), `CThingPlayerCreature` (0x012457FC, 93) and `CThingDeadCreature` (0x01272B04, 71) had one slot in the objects of these rows. Four deleting destructors and six functions in the tables had made-up names or the wrong access. A call through a missing slot would read the bytes behind the table. The kit has 19 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | 1, 2 | 0, 2 | 1 | 0 | 0x00666090 0x00835C20 |
| 0x0123E7D8 | `CIntelligentPointer<CThingCreatureBase>` | 1 | 2 | 2 | 1 | 0 | 0x00666090 |
| 0x0123E7E0 | `CIntelligentPointer<CThingAICreature>` | 1 | - | - | 1 | 0 | 0x00831F80 |
| 0x01244344 | `CIntelligentPointer<CThingBuilding>` | 1 | 2 | 2 | 1 | 0 | 0x00830360 0x00831F80 |
| 0x01244F7C | `CThingGameObject` | 71 | 1 | 1 | 71 | 0 | 0x00666090 0x00835C20 |
| 0x012457FC | `CThingPlayerCreature` | 93 | 1 | 1 | 93 | 0 | 0x0052AB20 0x0052ABF0 0x006AA230 |
| 0x0125AAEC | `CIntelligentPointer<const CThingCreatureBase>` | 1 | - | - | 1 | 0 | 0x00835C20 |
| 0x0125AC0C | `CThingCreatureBase` | 90 | 1 | 1 | 90 | 0 | 0x00666090 0x006661B0 0x0066A6F0 |
| 0x0127293C | `CThingAICreature` | 93 | 1 | 1 | 93 | 0 | 0x00831F80 0x008320C0 0x008359C0 |
| 0x01272B04 | `CThingDeadCreature` | 71 | 1 | 1 | 71 | 0 | 0x00835B10 0x00835C20 0x00836680 |

**Renamed homes.** 11 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00666090 | `??0CThingCreatureBase@@QAE@J@Z` | `??0CThingCreatureBase@@QAE@K@Z` |
| 0x00661FC0 | `?IsIndestructible@CThingCreatureBase@@QBE_NXZ` | `?IsIndestructible@CThingCreatureBase@@UBE_NXZ` |
| 0x006635D0 | `?vfunc_69@CThingPlayerCreature@@UAEXABVCCharString@@J@Z` | `?ForceAnim@CThingCreatureBase@@UAEXABVCCharString@@_N@Z` |
| 0x00663E90 | `?vfunc_68@CThingPlayerCreature@@QAEXJ_N@Z` | `?ForceAnim@CThingCreatureBase@@UAEXJ_N@Z` |
| 0x008337B0 | `?vfunc_14@CThingAICreature@@QAEX_N@Z` | `?OnSetInLimbo@CThingAICreature@@MAEX_N@Z` |
| 0x0082FE00 | `?EndCutFade@CThingCreature@@QAEXXZ` | `?OnNonKillingLevelUnload@CThingAICreature@@UAEXXZ` |
| 0x006A9D10 | `?vfunc_34@CThingPlayerCreature@@QAE_NPAUCThingHighlightInfo@@@Z` | `?DrawGetThingDisplayInformation@CThingPlayerCreature@@UBE_NPAVCThingDrawInformation@@@Z` |
| 0x0066A6F0 | `?vecDeletingDestructor@CThingCreatureBase@@QAEPAXI@Z` | `??_GCThingCreatureBase@@UAEPAXI@Z` |
| 0x008359C0 | `?ScalarDeletingDestructor@CThingAICreature@@QAEPAXI@Z` | `??_GCThingAICreature@@UAEPAXI@Z` |
| 0x0052ABF0 | `?vec_deleting_destructor@CThingPlayerCreature@@QAEPAXI@Z` | `??_GCThingPlayerCreature@@UAEPAXI@Z` |
| 0x00836680 | `?ScalarDeletingDestructor@CThingDeadCreature@@QAEPAXI@Z` | `??_GCThingDeadCreature@@UAEPAXI@Z` |

**Deleting destructors.** 4 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x0052ABF0 0x0066A6F0 0x008359C0 0x00836680. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0052AB20 | CDefPointer CThingCreatureBase CThingPlayerCreature _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less map pair | none |
| 0x0052ABF0 | CThingPlayerCreature | none |
| 0x00661FC0 | CThingCreatureBase CThingCreatureDef | none |
| 0x006635D0 | CAnimationEntry CCharString CThingCreatureBase CThingPlayerCreature | none |
| 0x00663E90 | CAnimInit CAnimSet CAnimateThing CBlendPair CShortVector CTCAnimationComplex CThingPlayerCreature | none |
| 0x00666090 | CActionList CActionPointer CAllocProxy CCreatureDefPointer CCreaturePointer CInteractionPointer CPrimitiveHandleVector CReorienterPointer CThingCreatureBase CThingGameObject CThingPhysical CThingPointer SActionListNode | none |
| 0x006661B0 | CEnginePrimitiveHandle CThingBodyReorienter CThingCreatureBase CThingGameObject _List_base _List_node _List_node_base _STLP_alloc_proxy _Vector_base allocator list scoped_ptr vector | none |
| 0x0066A6F0 | CThingCreatureBase | none |
| 0x006A9D10 | CDefPointeeBase CDefPointer CInitBaseClass CPlayer CPlayerDef CPlayerManager CRGBColour CThing CThingHighlightInfo CThingPhysical CThingPlayerCreature | none |
| 0x006AA230 | CCombatManager CDefPointeeBase CDefPointer CThingCreatureBase CThingPlayerCreature _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less map pair | none |
| 0x0082FE00 | CThingCreature | none |
| 0x00830360 | CBuildingPointer CCharString CThingAICreature CThingAICreatureInit CThingCreatureBase CThingCreatureDef | none |
| 0x00831F80 | CAICreaturePointer CBuildingPointer CCharString CEnginePrimitiveHandle CHandleList CSuspenderSet CThingAICreature CThingCreatureBase SHandleListNode SSuspenderNode _Rb_tree_node_base | none |
| 0x008320C0 | CCharString CThingAICreature CThingCreatureBase _Identity _List_base _List_node _List_node_base _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy allocator less list set | none |
| 0x008337B0 | CTCSoundPlayer CTCSummonSpell CThing CThingAICreature CThingCreatureBase | none |
| 0x008359C0 | CThingAICreature | none |
| 0x00835B10 | CThingBodyReorienter CThingDeadCreature CThingGameObject scoped_ptr | none |
| 0x00835C20 | CAnimFilterPointer CCreaturePointer CReorienterPointer CThingDeadCreature CThingGameObject CThingPhysical | none |
| 0x00836680 | CThingDeadCreature | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CCombatManager.h | FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERDESTROYEDCOMBATANT | the declaration of `DeregisterDestroyedCombatant` 0x006ED9E0 | 0x006AA230 |
| engine/CThingAICreature.h | FABLE_RETAIL_CTHINGAICREATURE_CONSTRUCT | the declaration of `ConstructFromParams` 0x00830360 | 0x00830360 |
| engine/CThingAICreature.h | FABLE_RETAIL_CTHINGAICREATURE_OVERRIDES | the virtual functions of `CThingAICreature` with their slots, the destructor among them | 0x0082FE00 0x00830360 0x00831F80 0x008320C0 0x008337B0 |
| engine/CThingAICreature.h | FABLE_RETAIL_CTHINGAICREATURE_TYPED_MEMBERS | the members at +0x160 to +0x1C7 with the types of the PDBs, same offsets and size | 0x0082FE00 0x00830360 0x00831F80 0x008320C0 0x008337B0 |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_CTOR | the declaration of the constructor 0x00666090 | 12 rows |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES | the virtual functions of `CThingCreatureBase` with their slots, the destructor among them | 13 rows |
| engine/CThingCreatureBase.h | FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS | the two lists of debug graphics and `BodyReorienter` with the types of the PDBs, same offsets and size | 11 rows |
| engine/CThingDeadCreature.h | FABLE_RETAIL_CTHINGDEADCREATURE_BODYREORIENTER | `BodyReorienter` with the type of the PDBs, same offset and size | 0x00835B10 0x00835C20 |
| engine/CThingDeadCreature.h | FABLE_RETAIL_CTHINGDEADCREATURE_CTOR_DECL | the declaration of the constructor 0x00835C20 | 0x00835B10 0x00835C20 |
| engine/CThingDeadCreature.h | FABLE_RETAIL_CTHINGDEADCREATURE_OVERRIDES | the virtual functions of `CThingDeadCreature` with their slots, the destructor among them | 0x00835B10 0x00835C20 |
| engine/CThingPlayerCreature.h | FABLE_RETAIL_CTHINGPLAYERCREATURE_OVERRIDES | the virtual functions of `CThingPlayerCreature` with their slots, the destructor among them | 0x0052AB20 0x006A9D10 0x006AA230 |

**Fifteen rows change from local classes to the shared headers (not a plain rename).** The constructors 0x00666090, 0x00831F80, 0x0052AB20 and 0x00835C20, the destructors 0x006661B0, 0x008320C0, 0x006AA230 and 0x00835B10, the six functions named below and 0x00830360 `CThingAICreature::ConstructFromParams` had their own copies of the thing, pointer, list, map and definition classes. They use engine/CThing.h, engine/CThingCreatureBase.h and the header of the class now.

**The members have their types.** Both PDBs give the types of the members that were opaque bytes in the headers: the two lists of debug graphics and the body reorienter of `CThingCreatureBase`, and `RelationshipsInit` to `MaxFlyingSpeed` of `CThingAICreature`. The offsets are the ones that the constructors and destructors read in Fable.exe.

**The constructors and destructors are written functions in both PDBs**, public, and are declared. `CThingCreatureBase` takes an `unsigned long`; its row and the calls in 0x00831F80 and 0x0052AB20 had `long`.

**Six functions of the tables take the names of the PDBs.** All six stand at the slot of the name in Fable.exe, and FableWin.exe has the same steps.

| Row | Slot | Name at HEAD | Name now |
|---|---|---|---|
| 0x00661FC0 | 67 | `IsIndestructible`, not virtual | `CThingCreatureBase::IsIndestructible() const`, virtual |
| 0x00663E90 | 68 | `CThingPlayerCreature::vfunc_68` | `CThingCreatureBase::ForceAnim(long, bool)` |
| 0x006635D0 | 69 | `CThingPlayerCreature::vfunc_69` | `CThingCreatureBase::ForceAnim(const CCharString&, bool)` |
| 0x008337B0 | 14 | `CThingAICreature::vfunc_14` | `CThingAICreature::OnSetInLimbo(bool)`, protected |
| 0x0082FE00 | 42 | `CThingCreature::EndCutFade` | `CThingAICreature::OnNonKillingLevelUnload()` |
| 0x006A9D10 | 34 | `CThingPlayerCreature::vfunc_34` | `CThingPlayerCreature::DrawGetThingDisplayInformation(CThingDrawInformation*) const` |

No landed row outside the kit defines or calls one of the old names.

**Slots 34 and 42 are proved in Fable.exe, not by the PDBs.** The class records of `CThing` in Ego_r.pdb and FableWin.pdb put `DrawGetThingDisplayInformation` at +0x90 and `OnNonKillingLevelUnload` at +0xB0, two slots later than Fable.exe (+0x88 and +0xA8). In Fable.exe the table of `CThingCreatureBase` holds `CThing::OnNonKillingLevelUnload` 0x004CD280 at +0xA8, and the table of `CThingAICreature` holds 0x0082FE00 in the same place. The table of `CThingBuilding`, which starts at 0x0124509C, has its landed `DrawGetThingDisplayInformation` 0x0082D1D0 at +0x88; the table of `CThingPlayerCreature` holds 0x006A9D10 there, and that function fills the same members of `CThingDrawInformation`. Slot 14 (`OnSetInLimbo`, +0x38) is the same in both PDBs and in Fable.exe.

**The two `ForceAnim`.** 0x00663E90 has the `long`: it loads the first argument at 0x00663ED8 and compares it with the index of the main animation at 0x00663EDC. 0x006635D0 has the `const CCharString&`: it passes the first argument at 0x006635D7 to `GetAnimFromName` 0x00662A00 and hands the index from there to slot 68 (+0x110) at 0x006635EB.

**The deleting destructors** 0x0066A6F0, 0x008359C0, 0x0052ABF0 and 0x00836680 (slot 0) are thin rows of the destructors now.

**0x00830360** writes the table of `CIntelligentPointer<CThingBuilding>` (0x01244344), which has one slot. The local pointer class had two.

**Shared headers.** engine/CThingCreatureBase.h is also changed by C_AISTATE_6 and C_ACTION_12; this kit is built on their texts.

**Tables that go (VT_GONE.tsv).** At HEAD 0x00666090 and 0x00835C20 wrote the tables of two made-up local classes, `CCreaturePointer` and `CThingPointer`. The kit does not write them any more; 0x00666090 writes the tables of `CIntelligentPointer<CThingCreatureBase>` and `CIntelligentPointer<CThing>` instead, under their names in the PDBs.

**Pure virtual slots.** The slots of `CThingCreatureBase` that hold `__purecall` 0x00BFEA08 in Fable.exe hold it in the kit's objects too. `__purecall` is a function of the compiler's library and has no row; it is not counted among the named slots below.

**Tests.** No test changes. The test of every row was run with the new text and passes.

**Comments.** The rows that change have new head comments; in seven rows (0x00666090, 0x006661B0, 0x006AA230, 0x00831F80, 0x008320C0, 0x00835B10, 0x00835C20) the lines that spoke of a local model or of a header without the virtual functions now name the shared headers. The objects before and after that edit are the same in every section.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0052AB20, 0x00666090, 0x006661B0, 0x006AA230, 0x00830360, 0x00831F80, 0x008320C0, 0x00835B10, 0x00835C20.
- Slot names against the homes: all 1190 slots of the 10 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00449910: 0x00449D20, 0x0083C690; 0x01238C6C: 61 rows; 0x0123E7D8: 38 rows; 0x0123E7E0: 0x00933280, 0x0094D480, 0x00960F80, 0x009683A0, 0x00968BC0, 0x00968E00; 0x01244344: 0x009432C0, 0x0094C7E0, 0x0094C850, 0x0094D020, 0x00967650; 0x0125AAEC: 0x00669230.
0x0094D020 `CAIStateGroup_GameMaster::Update` still holds the table 0x01244344 with two slots, as at HEAD. It needs the headers of the AI state groups.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 19.
- Behaviour tests (`logs/kit_tests.log`): 19 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 19 rows pass, 0 stop.
- Call targets (step 4c): C_THINGTAB_2: 115 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_THINGTAB_2: 19 rows read, 2 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 19 row objects, 0 clashes; 16 new self names, 4 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_THINGTAB_2 renamed homes 16 call sites 10 groups to look at 0
- Local classes (`local_models.py`): 19 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 400 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 4 homes, 0x0052ABF0, 0x0066A6F0, 0x008359C0, 0x00836680, go from strong to pick-any: 4 deleting destructors.
- Full gate, all steps, on this stage: GATES_PASS on a1e602174a (`logs/land_check.log`).

## Landing

- Queue subject: land: the creatures write their whole class tables, 19 rows
- Body: The constructors and destructors of CThingCreatureBase, CThingAICreature, CThingPlayerCreature and CThingDeadCreature had local copies of the thing classes, so their objects wrote class tables of one slot where Fable.exe has 71 to 93. They stand on the shared headers now, and every slot has the name of the PDBs.
