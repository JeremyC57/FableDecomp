# C_CTCPHYS_1: class tables of the physics components CTCPhysicsBase, CTCPhysicsStandard, CTCPhysicsLight, CTCPhysicsControlled and CTCPhysicsNavigator

Account C kit, made on C's second machine. 30 rows, 5 headers (4 of `engine/` changed, 1 new). No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at 1e7dee9a42, gated at 4ba6975308.

- **Five class tables are whole and right now:** 0x0125D2C4 `CTCPhysicsBase` (97 functions, before 28), 0x01265F84 `CTCPhysicsStandard` (99, before 1), 0x01265DFC `CTCPhysicsLight` (97, before 1), 0x0126616C `CTCPhysicsControlled` (99, before 1) and 0x01266314 `CTCPhysicsNavigator` (99, before 1), in every row that writes them.
- **The home 0x006B14F0 goes from strong to pick-any** (`HOME_CHANGE.tsv`): it is `~CTCPhysicsBase`, which both PDBs mark as compiler-generated.
- **Names from the tables and their callees:** 0x006AF790 `ResetInterpolation`, 0x006AFBF0 `DrawGetPhysicsDebugInfo`, 0x006B0150 `OnDroppedFromUpdateList`, 0x006B1450 `GetRHSet(float)`, 0x00880800 `HasCollidedWithThingAt`, 0x008803E0 `HasSphereSphereCollidedAt`, 0x00880510 `HasSphereSphereCollidedFromTo`, 0x00723A60 `IsOnAnyStationarySurface`, 0x008E55E0 `UpdateOnSurface`, 0x008E5480 `GetOnSurfaceParameters`, 0x00724FC0 `CTCPhysicsControlled::ResetMovementState`, 0x00725250 `CTCPhysicsControlled::ApplyControlledImpulse`, 0x00726750 `CTCPhysicsNavigator::SetPosition`, 0x00726780 `CTCPhysicsNavigator::ApplyControlledImpulse`, and the deleting destructors 0x006B14D0, 0x00723450, 0x00725EF0 and 0x00727200. No code in Fable.exe calls the four functions of the two last classes directly; each stands in one slot of one table.
- **0x006AF6D0 is `CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase*) const`** (all three PDB name sets), before under a made-up class; its three callers 0x00723630, 0x00725290 and 0x008E55E0 bind that name now.
- **0x00725290 is `CTCPhysicsControlled::UpdateOnSurface`** (Ego_r.pdb and FableWin.pdb), slot 97 of the table 0x0126616C and in no other table. The constructor 0x00724F50 writes that table.
- **Units:** 0x006B14D0 and 0x006B14F0 are thin rows of the constructor 0x006B0730, 0x00723450 of the constructor 0x00723400, 0x00723F90 and 0x00724DE0 of the file of 0x00723FD0, which holds constructor and destructor, 0x00725EF0 of the constructor 0x00724F50 and 0x00727200 of the constructor 0x007266C0. The destructors of `CTCPhysicsControlled` and `CTCPhysicsNavigator` are the compiler's own; their deleting destructors call `~CTCPhysicsStandard` 0x00723F90 by its name now. A thin row's object is the object of its file, so the deleting destructors' objects hold the strong constructor too (Option S).
- **Tests:** 26 tests run the row's own function; 30 mistakes put into the sources were all found. The other four rows (0x008803E0, 0x00880510, 0x00880730, 0x008E5480) change names only and keep a test that is a model.
- **Census (all rows of the repository):** no row outside the kit writes one of the five tables, and none defines `~CTCPhysicsBase` or another function of the kit.
- **Callers:** every call site of every renamed home lies in a row that uses the real name; no caller outside the kit is left.

## 1. What changes, and why

**Problem.** The objects of these rows wrote class tables (`??_7`) that were too short and had placeholder names. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The five classes take their virtual functions from the class records in Ego_r.pdb and FableWin.pdb. In the four changed headers the new text is declarations only and stands behind switches that are off by default: `FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR`, `_SPHERESPHERE` and `_SETTHINGSTANDINGON` in `CTCPhysicsBase.h`, `FABLE_RETAIL_CTCPHYSICSSTANDARD_WHOLE_TABLE` in `CTCPhysicsStandard.h`, `FABLE_RETAIL_CTCPHYSICSCONTROLLED_VTABLE` in `CTCPhysicsControlled.h` and `FABLE_RETAIL_CTCPHYSICSNAVIGATOR_CTOR` in `CTCPhysicsNavigator.h`. `CTCPhysicsLight.h` is new: base class, virtual functions and the one member from both PDBs.

**Effect, measured on the objects before and after** (every section except debug data)

- Seven kinds of sections changed: the five class tables, `EnablePhysics` 0x00723630 (the name of `SetThingStandingOn`) and `HasCollidedWithThingFromTo` 0x00880730 (the name of `HasSphereSphereCollidedAt`).
- 44 kinds came and 37 went: the functions under their real names in place of the old ones, the functions that the whole tables bring with them, and the helpers of the row's own models that are not needed any more. Every copy that is in use and has a home in Fable.exe equals it.
- The bytes of all 30 own functions equal Fable.exe.

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: 0x006AFBF0, 0x006B0150, 0x006B14F0, 0x00880510, 0x00724FC0, 0x00725250 and 0x00726780. `DESCRIPTIVE.tsv`: three lines go, 0x006AFBF0, 0x00724FC0 and 0x00725250.

## 2. Evidence

- Slots and lengths were read from Fable.exe by a reader of the builder's and by gate step 6 on the finished objects: 30 OK.
- Includers with the switches off: 1,527 rows reach one of the four changed headers. The text after the preprocessor is the same for all of them and their tests.
- Checks before the gate, with the kit applied at 1e7dee9a42: pre-check PASS; step 4: 31 of 31 rows; step 4c: 70 references, 0 BAD, 1 stand-in names as at HEAD; step 4d: 30 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 30 rows, 0 not PASS.

## 3. Counts by list entry

- 5 tables of the list closed.
- Tracker: 23 addresses move to agree_pdb: 0x006B0150, 0x006B1450, 0x00726780 and 0x00880800 from standin; 0x006AFBF0, 0x00724FC0 and 0x00725250 from agree_descriptive; 0x006AF6D0, 0x006B14F0 and 0x008803E0 from split_unknown; 0x006AF790, 0x006B0C10 and 0x00723F90 from split_fixable; 0x006B14D0, 0x00723450, 0x00723A60, 0x00725290, 0x00725EF0, 0x00726750, 0x00727200, 0x00880510, 0x008E5480 and 0x008E55E0 from agree_unverified.

## 4. Not checked, and left out

- **One call keeps a stand-in, as at HEAD:** 0x00880730 calls 0x006AFD30 by its real name `IsPhysicsMeshTypeMesh`; the row 0x006AFD30 itself has landed under the made-up name `IsInterruptable`. It stands in none of the five tables and is not in this kit.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

3 in 3 rows, no open work: all three call `~CTCPhysicsBase`, whose home 0x006B14F0 gets this name in this kit. The bytes of the copy equal Fable.exe.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x006B0730 | `??_GCTCPhysicsBase@@UAEPAXI@Z` | `??1CTCPhysicsBase@@UAE@XZ` | 0x006B14F0 `??1CSharedOwner_006b14f0@@QAE@XZ` | yes |
| 0x006B14F0 | `??_GCTCPhysicsBase@@UAEPAXI@Z` | `??1CTCPhysicsBase@@UAE@XZ` | 0x006B14F0 `??1CSharedOwner_006b14f0@@QAE@XZ` | **no** |
| 0x00723400 | `??_GCTCPhysicsLight@@UAEPAXI@Z` | `??1CTCPhysicsBase@@UAE@XZ` | 0x006B14F0 `??1CSharedOwner_006b14f0@@QAE@XZ` | **no** |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: class tables of the physics components (C_CTCPHYS_1)`
- Body: `The class tables in the objects of CTCPhysicsBase, CTCPhysicsStandard, CTCPhysicsLight, CTCPhysicsControlled and CTCPhysicsNavigator were too short and had placeholder names. The classes have their virtual functions as both PDBs have them now, the deleting destructors come from the constructor's file, and SetThingStandingOn and its three callers have the real name.`
