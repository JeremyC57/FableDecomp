# C_CTCPHYS_1: class tables of the physics components CTCPhysicsBase, CTCPhysicsStandard and CTCPhysicsLight

Account C kit, made on C's second machine. 22 rows, 3 headers (2 of `engine/` changed, 1 new). No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at BASESHA, gated at GATEDSHA.

- **Three class tables are whole and right now:** 0x0125D2C4 (97 functions, before 28), 0x01265F84 (99, before 1) and 0x01265DFC (97, before 1), in every row that writes them.
- **The home 0x006B14F0 goes from strong to pick-any** (`HOME_CHANGE.tsv`): it is `~CTCPhysicsBase`, which both PDBs mark as compiler-generated.
- **Names from the tables and their callees:** 0x006AF790 `ResetInterpolation`, 0x006AFBF0 `DrawGetPhysicsDebugInfo`, 0x006B0150 `OnDroppedFromUpdateList`, 0x006B1450 `GetRHSet(float)`, 0x00880800 `HasCollidedWithThingAt`, 0x008803E0 `HasSphereSphereCollidedAt`, 0x00880510 `HasSphereSphereCollidedFromTo`, 0x00723A60 `IsOnAnyStationarySurface`, 0x008E55E0 `UpdateOnSurface`, 0x008E5480 `GetOnSurfaceParameters`, and the deleting destructors 0x006B14D0 and 0x00723450.
- **0x006AF6D0 is `CTCPhysicsBase::SetThingStandingOn(const CTCPhysicsBase*) const`** (all three PDB name sets), before under a made-up class; its three callers 0x00723630, 0x00725290 and 0x008E55E0 bind that name now.
- **0x00725290 is `CTCPhysicsControlled::UpdateOnSurface`** (Ego_r.pdb and FableWin.pdb), slot 97 of the table 0x0126616C and in no other table. No row of this kit writes that table; its constructor 0x00724F50 has a model of the table with one slot and names no function in it.
- **Units:** 0x006B14D0 and 0x006B14F0 are thin rows of the constructor 0x006B0730, 0x00723450 of the constructor 0x00723400, 0x00723F90 and 0x00724DE0 of the file of 0x00723FD0, which holds constructor and destructor.
- **Tests:** 18 tests run the row's own function; 24 mistakes put into the sources were all found. The other four rows (0x008803E0, 0x00880510, 0x00880730, 0x008E5480) change names only and keep a test that is a model.
- **Census (all rows of the repository):** no row outside the kit writes one of the three tables, and none defines `~CTCPhysicsBase` or another function of the kit.
- **Open:** the deleting destructors 0x00725EF0 (`CTCPhysicsControlled`) and 0x00727200 (`CTCPhysicsNavigator`) have landed as free functions and call 0x00723F90 `~CTCPhysicsStandard` under made-up names (`OPEN_CALLERS.tsv`). Both are slot 0 of a derived class, so they are cured with the class and its table in the kit C_CTCPHYS_2. The tables 0x0126616C and 0x01266314 of these two classes are still short in the constructors 0x00724F50 and 0x007266C0.

## 1. What changes, and why

**Problem.** The objects of these rows wrote class tables (`??_7`) that were too short and had placeholder names. VC7.1 marks the table as pick-any: a link may take it in place of the right one, and every object of the class would then run the wrong functions.

**Change.** The three classes take their virtual functions from the class records in Ego_r.pdb and FableWin.pdb. In the two changed headers the new text is declarations only and stands behind switches that are off by default: `FABLE_RETAIL_CTCPHYSICSBASE_IMPLICIT_DTOR`, `_SPHERESPHERE` and `_SETTHINGSTANDINGON` in `CTCPhysicsBase.h`, `FABLE_RETAIL_CTCPHYSICSSTANDARD_WHOLE_TABLE` in `CTCPhysicsStandard.h`. `CTCPhysicsLight.h` is new: base class, virtual functions and the one member from both PDBs.

**Effect, measured on the objects before and after** (every section except debug data)

EFFECTTEXT

**Records.** `LABELS.tsv`, `MANIFEST_RELABEL.tsv`, `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: 0x006AFBF0, 0x006B0150, 0x006B14F0 and 0x00880510. `DESCRIPTIVE.tsv`: one line goes, 0x006AFBF0.

## 2. Evidence

- Slots and lengths were read from Fable.exe by a reader of the builder's and by gate step 6 on the finished objects: STEP6.
- Includers with the switches off: 1,527 rows reach one of the two changed headers. The text after the preprocessor is the same for all of them and their tests.
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE.

## 3. Counts by list entry

- 3 tables of the list closed.
- Tracker: MOVESTEXT

## 4. Not checked, and left out

- The tables 0x0126616C and 0x01266314 (above): kit C_CTCPHYS_2.
- The order of functions in a linked image.

## Landing
- Queue subject: `land: class tables of the physics components (C_CTCPHYS_1)`
- Body: `The class tables in the objects of CTCPhysicsBase, CTCPhysicsStandard and CTCPhysicsLight were too short and had placeholder names. The classes have their virtual functions as both PDBs have them now, the deleting destructors come from the constructor's file, and SetThingStandingOn and its three callers have the real name.`
