# B_CALLERNAMES_7: the console's parameter lists, the cutscene argument maps, the target points, the thing map's levels and cells, the troll actions and their callers use one name for each function

Account B link-first kit (B7), plans O2_9 and O2_9M (part 1), O2_8 and K1_23 (part 2), built as one kit. Built with `respell_batch.py prep / build` (hand row edits; `logs/B_CALLERNAMES_7.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the CompilerFlags entries of `CATALOG_EDITS.tsv` (never pushed, dropped after the build). Gated at __GATED__.

**Problem.** Each group defines or calls its functions through a model of its own, so a link finds no body for the names that the callers use. All groups are on the shared headers now.

| Group | Homes with a new name, or with the shared body | Callers and other rows of the kit |
|---|---|---|
| `std::vector<NPlayerTargeting::CTargetPoint>` | `__uninitialized_copy` 0x00806C00 and 0x00807980, `__copy` 0x00806E10 and 0x00806EA0 | `erase` 0x00808520, `operator=` 0x008085C0, `_M_insert_overflow` 0x008092D0 |
| `std::vector<CMinimapData>` and its theme list | `__uninitialized_copy` 0x0082CB70, `_M_allocate_and_copy` 0x0082C450 (protected) | 0x0082CD80, 0x0082C980 |
| `CDefClassBase::GetSubDef<CAnimatingObjectDef>` 0x007F9330 | none; its name is right at HEAD | 0x007F90B0 |
| `CDefClassBase::GetSubDef<CTrollBattleDef>` 0x008C78F0 and `<CAreaOfEffectAttackDef>` 0x008C79B0 | none | 0x008C6B20, 0x008C6CE0, 0x008C74F0, 0x0094D680 |
| `CCreatureAction_RockTrollShakeAndExplode` | `Clone` 0x008C7E00 (virtual, const) | one unit (combat_action_troll.obj): 0x008C74F0 with the constructor's body, thin rows 0x008C7BB0 (the constructor) and 0x008C7D30 (unchanged, not a row of the kit) |
| `CThingSearchTools::GetAllTCsInRoughArea<CTCPerceiveThing, ..>` 0x0084BA50 | none | 0x0084A720 |
| `std::list<CThingObject*>` | `remove` 0x0091AD70 | 0x0091B010 |
| `NCameraModes::CPhysicsForceModelBase` | `UpdateScan<const CWorldMap>` 0x008FC430, name unchanged | one unit (cm_sc_physics_force_base.obj): 0x008FADB0 (virtual, as in the PDBs) with the bodies of 0x008FAC30 and 0x008FBB90; those two are thin rows of it. 0x008FC430 keeps its own source and is not in the kit: 0x008FADB0 calls it by its real name now, and the copy in that object names the axis vectors through `UnitSet` (0x013893AC + 0Ch, 18h, 24h), the same addresses |
| `std::vector<NThingMap::CMapwhoLevelInfo>` | `fill` 0x0085D680, `__uninitialized_fill_n` 0x0085D7A0, `__copy_backward` 0x0085D870, `__uninitialized_copy` 0x0085DB50, `_M_insert_overflow` 0x0085E200, `_M_fill_insert` 0x0085E570 | 0x0085D180 |
| `std::vector<std::vector<NThingMap::CThingMapCell> >` | copy constructor 0x0085DE40 and `operator=` 0x0085DFD0 of the element, `__uninitialized_copy` 0x0085E3E0, `uninitialized_fill_n` 0x0085E440, `__copy_backward` 0x0085E4C0, `fill` 0x0085E410, `__copy` 0x0085E470, `_M_fill_insert` 0x0085EBB0 | 0x0085D180 |

**Names.** Both PDBs: 0x008FADB0, 0x008C7E00. One PDB, FableWin.pdb: 0x0091AD70. The STLport helpers have DESCRIPTIVE lines (one source, the element type of their callers): the PDB builds use another STL, so no PDB lists them. The element types are the PDBs': `CThingMap::MapwhoLevelInfo` is a vector of `CMapwhoLevelInfo`, `CThingMap::Cells` a vector of vectors of `CThingMapCell`. At HEAD those rows used `CTextureManagerPoolInfo` and invented 12-byte and 20-byte elements.

**Compiler flags** (`CATALOG_EDITS.tsv`).
- 0x0085D180 gets `/Gr`. FableWin.pdb has `InitMapwhoLevels` and every member of the three vectors in one object, thing_map.obj. In retail those members call STLport's free helpers with the first two arguments in ecx and edx and the callee removes the rest: in 0x0085E6C0 at 0x0085E712 (`push eax ; push edi ; mov edx,edi ; mov ecx,ebx ; call 0x0085DBD0`), 0x0085E748 (`push ecx ; .. mov ecx,ebp ; call 0x0085D6C0`) and 0x0085E761 (`push edx ; mov edx,ebx ; mov ecx,edi ; call 0x0085DC30`); the same in 0x0085EBB0 at 0x0085EC2D, 0x0085EC48, 0x0085EC64 and 0x0085ECA3. Five rows of the unit have `/Gr` at HEAD: 0x0085D6C0, 0x0085DB50, 0x0085DBD0, 0x0085DC30 and 0x0085E6C0. With it, every library copy in the object of 0x0085D180 equals its home; without it, the copies of 0x0085E6C0 and 0x0085EBB0 differ.
- 0x008FADB0 and its thin rows 0x008FAC30 and 0x008FBB90 get `/d2inlT370`, marked `// Inline-budget:` in the source: at 360 VC7.1 leaves `PotentialFieldBufferPoints` a call, from 370 to 400 it expands it as retail does. 0x008FAC30 had `/d2inlT400`, which is in that range; the unit has one flag.

**Headers.** `engine/CConsoleCommandBase.h` gets one opt-in, `FABLE_RETAIL_CCONSOLECOMMANDPARAMETERS_ADDPARAMETERTYPE`: the constructors and `AddParameterType` in the order of the PDBs. `engine/NCameraModes_CPhysicsForceModelBase.h` gets one, `FABLE_RETAIL_CPHYSICSFORCEMODELBASE_POTENTIAL_OUT_OF_CLASS`: `PotentialFieldBufferPoints` is declared only, and its body stands in the unit of 0x008FADB0. Both are off by default; no row outside the kit changes its preprocessed text.

**Units, as in retail.** `AddParameterType` 0x009EBD90 stands with the four constructors in lib_console2.obj of the PDB builds, in retail's order; the constructors hold it expanded. One source, that of 0x009EBB30, defines the five, and 0x009EBB80, 0x009EBC00, 0x009EBCB0 and 0x009EBD90 are thin rows of it. `CConsole::Initialise` 0x009ED190 keeps its own class models of HEAD and pushes the type directly where retail expands the function, so it defines no second copy.

0x008C7BB0 and 0x008FBB90 have no caller in Fable.exe: 0x008C74F0, 0x008FAC30 and 0x008FADB0 hold them expanded, and the PDBs give each home and its users one object file. So the body stands once in the unit of the users, the compiler expands it there, and the home is a thin row of that unit. Both homes stay strong, and the pick-any copies that the users held at HEAD are gone.

**Class tables.** 0x008C7E00 is in the kit for the table 0x0128154C: slot 11 bound a private spelling of `Clone`. The table is right now in 0x008C74F0, 0x008C7BB0 and 0x008C7E00.

## Part 2: console parameter lists, cutscene argument maps and copy helpers (34 rows)

| Group | Homes with a new name, or with the shared body | Callers and other rows of the kit |
|---|---|---|
| `CConsoleCommandParameters` and its `std::vector<EGenericVarType>` (growth insert 0x009EF900, name right at HEAD) | `AddParameterType` 0x009EBD90 | the four constructors 0x009EBB30, 0x009EBB80, 0x009EBC00, 0x009EBCB0, `CConsole::Initialise` 0x009ED190, `CEngineCamera` 0x00B31700 |
| the cutscene maps: `std::map<CCharString, CCharString>::clear` 0x009AACE0 and the cast map's `operator[]` 0x00CD3D2E, `_M_erase` 0x00CD344A, `clear` 0x00CD3699 and `RunCutsceneMacro` 0x00CBFB7D (names right at HEAD) | `CQS_ScytheInfoScript::PlayCutscene` 0x00E2A900, `CV_FishingCompetitionScript::CFishCompOrganiser::PlayCutscene` 0x00E80D60 | the scripts' `PlayCutscene` 0x00D823A0, 0x00E3E720, 0x00EE2DB0 |
| `std::vector<CRandomAppearanceMorph::CBodyPartMesh>` (`__uninitialized_fill_n` 0x0086D8C0, name right at HEAD) | `__uninitialized_copy` 0x0086D870, `_M_insert_overflow` 0x0086E3B0 | `push_back` 0x0086E880, the destructor 0x006755A0 |
| `std::vector<std::pair<C2DVector, unsigned char> >` | `__copy` 0x008001F0, `erase` 0x00800C60 | none |
| `std::vector<CTCSmokeGenerator::CGenerationPos>` | `__copy` 0x00722C90 | `operator=` 0x00722F30 |
| `std::vector<AttackParticleAndEndPoints>` | `__copy` 0x00769C00 | `operator=` 0x0076B320 |
| `std::vector<CCountedPointer<NCameraModes::CSubComponentBase> >` | `__copy` 0x0084F130 | `operator=` 0x0084F740 |
| `std::deque<CCrimeWaitingForBribe>` (`CTCGuard::PendingCrimes`) and its back inserter | `__copy` 0x007B5400, `copy` 0x007B5560, `__copy_aux` 0x007B5530, `_M_push_back_aux_v` 0x007B4F70, `operator=` 0x007B5270, `_M_reallocate_map` 0x007B4980 (protected) | `CTCGuard::OnSerialise` 0x007B3760 |
| `std::__copy<CThing**, back_insert_iterator<..>, int>` 0x007CE1F0 (name right at HEAD) | none | the constructors 0x007CDFE0 (`CTCBurntEffect`), 0x007CF110 (`CTCCreatureTintEffect`), 0x007CEB00 (`CTCElectrocutedEffect`) |

0x00B2AA50 (`~CEngineCamera`) and 0x00B31C70 (its deleting destructor) are thin rows of 0x00B31700 at HEAD. They are rows of the kit because their objects follow its text; their files do not change, and their own functions are equal to HEAD (leafeq).

**Names.** Both PDBs: 0x009EBD90 (after the four constructors in the PDBs, as in retail), 0x00E2A900 (its caller 0x00E2A320 uses the name already), 0x00E80D60 (its callers 0x00E80F10, 0x00E81B40 and 0x00E801A0 use the name already; the catalog had it as `CTCCarryable_Initialize`). One PDB, FableWin.pdb: 0x007B5270. The other STLport helpers have DESCRIPTIVE lines (one source, the element type of their callers): the PDB builds use another STL, so no PDB lists them.

**Copies with a debt line** (`PK_DEBT.tsv`). The five cutscene rows use the shared `std::map` in place of local maps, so each gains one copy of the cast map's `clear`. Nothing refers to the copies. comdat_cmp gives IDENTICAL, in bytes and relocation names, against a landed emitter for each:

- `_Rb_tree<..>::clear` (51 bytes, home 0x00CD3699) in 0x00D823A0, 0x00E3E720, 0x00E80D60 and 0x00EE2DB0: emitter 0x00D32630.
- `map<..>::clear` (5 bytes, a jump to 0x00CD3699) in 0x00E2A900: emitter 0x00CBFB7D.

**Class tables.** 0x007CDFE0 and 0x007CF110 declare the six `CTCBase` overrides that retail's tables 0x0126EFBC and 0x0126F13C hold. 0x007CDFE0 no longer emits `??_7CBaseIntelligentPointer`, which was wrong there at HEAD; 0x00A01C50 emits it right (`VT_GONE.tsv`). 0x007CF110 stores the table 0x0126F13C, so its copy of `??_GCTCCreatureTintEffect` (slot 0, 30 bytes) is booked at 0x007CF390 (`NOHOME_BOOK.tsv`; EQ).

## Both parts

**Home changes, strong -> pick-any (rule 3).** Homes: 0x00806C00, 0x00806EA0, 0x00806E10, 0x00807980, 0x0085D870, 0x0085E3E0, 0x0085E440, 0x0085E4C0, 0x0085E410, 0x0085E470, 0x0086D870, 0x008001F0, 0x00800C60, 0x00722C90, 0x00769C00, 0x007B5530, 0x007B5560, 0x0084F130 (18). All are template functions.

**Copies.** __OUTSIDE__
- 0x0091B010 keeps the 63-byte copy of `GetAllThingsInRoughArea<CThingObject, ..>` (home 0x0091ADB0) it has at HEAD, and calls it. It is no name whose home this kit changes.
Copies that differ from their homes, each as at HEAD (size in bytes):
- 0x009ED190: not called 0x00413480 (30), 0x00413780 (30)
- 0x00D823A0: not called 0x006E7B80 (25), 0x006E7BD0 (46)
- 0x00E2A900: not called 0x006E7B80 (25), 0x006E7BD0 (46)
- 0x00EE2DB0: not called 0x006E7B80 (25), 0x006E7BD0 (46)
- 0x006755A0: not called 0x0086DC50 (92)
- 0x00722F30: called 0x00722C30 (70)
- 0x0076B320: called 0x007698C0 (90); not called 0x00769040 (65)
- 0x007B3760: called 0x007B5030 (132)
- The three called ones are no names whose home this kit changes. 0x007CED40 defines the constructor name of 0x007CEB00 with an empty body, as at HEAD.
- 0x006755A0 held a used differing copy of 0x0086E3B0 (255 bytes against 242) under the name that the home takes now. Its new text makes that copy equal, and those of 0x00673E10 and 0x00675230. The file-local overload it needs is marked "Fidelity: scaffolding, not retail".

**Order.** 0x00CBFB7D is only bound here; its text comes from B_CALLERNAMES_4, which lands first.

**Names that stay split.** 0x013893AC: 0x008FAA80 still binds it as `g_EvasionSampleOffsets`; the shared header and the kit's rows use `UnitSet` (Ego_d has its initializer). 0x007FD4B0, 0x008092D0, 0x0080C460 and 0x0082CD80 have other callers with names of their own, as at HEAD. 0x0076B320: its caller 0x007674A0 binds a vector without the allocator argument, as at HEAD. 0x007B5030: 0x007B3760 calls it by another name, as at HEAD.

**EXPECTED_MOVES (57).**
- split_unknown to agree_std: 0x00675530, 0x007B4980, 0x007CE1F0, 0x0082C450, 0x0084AD60, 0x0085DCA0, 0x0085DFD0, 0x0085EAA0, 0x0086D8C0, 0x009EF900.
- split_unknown to agree_descriptive: 0x00722C90, 0x00769C00, 0x007B5400, 0x008001F0, 0x00806C00, 0x00806E10, 0x00806EA0, 0x00807980, 0x0082CB70, 0x0084F130, 0x0085D7A0, 0x0085D870, 0x0085DB50, 0x0085DE40, 0x0085E200, 0x0085E3E0, 0x0085E410, 0x0085E440, 0x0085E470, 0x0085E4C0, 0x0085E570, 0x0085EBB0, 0x0086D870, 0x0086E3B0, 0x009AACE0.
- split_fixable to agree_pdb: 0x0077E580, 0x007F9330, 0x007FD3D0, 0x0080CBF0, 0x0084BA50, 0x008C78F0, 0x008C79B0, 0x008FC430, 0x0091AD70, 0x0099A3B0, 0x00CBFB7D, 0x00E2A900, 0x00E80D60.
- agree_std to agree_descriptive: 0x007B4F70.
- agree_std to agree_pdb: 0x007B5270.
- agree_unverified to agree_descriptive: 0x007B5530, 0x007B5560, 0x00800C60.
- split_fixable to agree_descriptive: 0x0085D680.
- rtti_identified to agree_pdb: 0x008C7E00.
- agree_unverified to agree_pdb: 0x008FADB0.
- split_unknown to agree_pdb: 0x009EBD90.
Nothing gets worse.

**Tests.** Unchanged. None includes its row.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. In part 2 no row gains a local model of a class; 0x007CF110 keeps its local `CTCCreatureTintEffect` (the shared header declares no constructor), 0x007B3760 its local STLport and `CTCGuard` models, as at HEAD. `CCreatureAction_RockTrollShakeAndExplode` and `CCreatureAction_RockTrollFallToDeath` have no shared header; the rows keep a local declaration, with the members and access of the PDBs, on the shared `CCombatActionBase`. The same holds for `CCreatureAction_AlertAllNearbyToThing` in 0x0084A720. The local `CTextureManagerPoolInfo`, `CTargetPoint` helpers and invented elements are gone.

## Landing

- Queue subject: land: B_CALLERNAMES_7, the console's parameter lists, cutscene argument maps, target points, the thing map's cells, troll actions and copy helpers take their real names, 75 rows
- Body: 75 rows, two add-only opt-ins (engine/CConsoleCommandBase.h, engine/NCameraModes_CPhysicsForceModelBase.h), four catalog flags, five PK_DEBT lines. No order with other kits; two rows of O2_10 (0x007B4F20, 0x007B5030) build on this text of 0x007B3760.
