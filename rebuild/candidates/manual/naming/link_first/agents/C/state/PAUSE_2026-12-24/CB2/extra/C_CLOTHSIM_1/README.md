# C_CLOTHSIM_1: the cloth simulation classes come from one unit, and two destructors get their right names

Account C kit (builder CB2), from plan C5, group CLOTH: 14 rows, 6 shared headers (3 of them new), 2 names. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It needs no other open kit.

## 1. What changes, and why

**Problem.** The constructors and destructors of CEngineSimulationBase and of the four cloth simulation classes stood in 14 files, each with class texts of its own. The virtual functions in those texts were made up or missing, so every object had a function table with wrong slots. The destructors with ~CEngineClothSimulationMeshBase inside were written out by hand, and two of them had the name of the wrong class.

**One unit.** Both PDBs have all these functions in Engine_Simulation_Manager.obj. The file of 0x00B81AD0 holds the ones that somebody wrote, on the shared class headers. The compiler makes the others from the class texts. The other 13 rows include that file and have no code of their own (`OPTION_S.tsv`). The owner arguments of the constructors have their real classes: the file includes engine/CEngineInternalPrimitiveStaticMesh.h and engine/CEngineInternalPrimitiveAnimatedMesh.h with existing switches, and neither header changes. Before, 0x00B81EA0, 0x00B81ED0 and 0x00B81F00 had three empty classes of these names.

| Row | Function | Written or made by the compiler |
|---|---|---|
| 0x00B81AD0 | CEngineClothSimulationMeshBase, constructor | written; this file is the unit |
| 0x00B80900 | CEngineSimulationBase, constructor | written |
| 0x00B81E60 | ~CEngineClothSimulationMeshBase | written |
| 0x00B81EA0 | CEngineClothSimulationStaticMesh, constructor | written |
| 0x00B81ED0 | CEngineClothSimulationAnimatedMesh, constructor | written |
| 0x00B81F00 | CEngineClothSimulation2DAnimatedMesh, constructor | written |
| 0x00B84030 | ~CEngineClothSimulationAnimatedMesh | compiler |
| 0x00B80660 | CParticleContext, default constructor | written out in the class, as the rule for default constructors asks; compgen=1 in the PDBs |
| 0x00B806A0, 0x00B829D0, 0x00B84120, 0x00B84170, 0x00B84190, 0x00B841E0 | deleting destructors of CParticleContext, CEngineSimulationBase, MeshBase, StaticMesh, AnimatedMesh, 2DAnimatedMesh | compiler |

The unit needs no compiler flag, no pragma and no inline keyword. Retail expands ~MeshBase in 0x00B84120, 0x00B84190 and 0x00B84030 and calls it in 0x00B84170; the unit does the same.

## 2. Names

| Row | Name before | Name now | PDBs |
|---|---|---|---|
| 0x00B81E60 | ??1CEngineClothSimulationStaticMesh@@UAE@XZ | ??1CEngineClothSimulationMeshBase@@UAE@XZ | Ego_r, FableWin |
| 0x00B84030 | ??1CEngineClothSimulation2DAnimatedMesh@@UAE@XZ | ??1CEngineClothSimulationAnimatedMesh@@UAE@XZ | FableWin (function list), Ego_r (class record) |

**The class records of both PDBs**, on which both names rest:

| Class | Record in Ego_r | Record in FableWin | Direct base | Destructor |
|---|---|---|---|---|
| CEngineClothSimulationMeshBase | 0x58E0E | 0x65D16 | CEngineSimulationBase | `~CEngineClothSimulationMeshBase` attr=7 compgen=0, written |
| CEngineClothSimulationStaticMesh | 0x58EF3 | 0x65DFD | CEngineClothSimulationMeshBase | `~CEngineClothSimulationStaticMesh` attr=107 compgen=1 |
| CEngineClothSimulationAnimatedMesh | 0x58F20 | 0x65E2A | CEngineClothSimulationMeshBase | `~CEngineClothSimulationAnimatedMesh` attr=107 compgen=1 |
| CEngineClothSimulation2DAnimatedMesh | 0x58F46 | 0x65E50 | CEngineClothSimulationAnimatedMesh | `~CEngineClothSimulation2DAnimatedMesh` attr=107 compgen=1 |

The attributes and the bases are the same in both PDBs.

**0x00B81E60.** It stores the table 0x012A3924, whose type descriptor is .?AVCEngineClothSimulationMeshBase@@ and whose slot 0 is the deleting destructor 0x00B84120 of that class. It stands between the constructors of MeshBase and StaticMesh, as a written function does. Its only caller is 0x00B84170, the deleting destructor of StaticMesh: ~StaticMesh does nothing of its own, so the compiler calls the one of the base.

**0x00B84030.** The body is the same as 0x00B81E60, so the name comes from the caller, 0x00B841E0, the deleting destructor of 2DAnimatedMesh (slot 0 of 0x012A39EC).
- In the unit's object, 0x00B841E0 calls ??1CEngineClothSimulationAnimatedMesh@@UAE@XZ. The object has no destructor of 2DAnimatedMesh and none of StaticMesh. Fable.exe has two bodies of this kind too, not four.
- The deleting destructor of AnimatedMesh, 0x00B84190 (slot 0 of 0x012A39C0), has 75 bytes with everything expanded, and calls neither body. The unit gives the same.
- Control: 25 compiles, one of them the kit's own form, the others with other orders of the definitions, other flags and inline pragmas (`logs/control/dtor_forms.tsv`). Wherever the four deleting destructors have retail's form (75 expanded, 30, 75 expanded, 30), the call goes to AnimatedMesh. It goes to ~2DAnimatedMesh only when nothing is expanded at all, and then two of the four have 30 bytes for retail's 75.
- With a written ~2DAnimatedMesh, its deleting destructor has 36 or 75 bytes. Retail has 30.

The control, in full (size of each deleting destructor in bytes, and the destructor that it calls):

| Unit compiled with | MeshBase | StaticMesh | AnimatedMesh | 2DAnimatedMesh |
|---|---|---|---|---|
| **Retail** | 75, expanded | 30, calls 0x00B81E60 | 75, expanded | 30, calls 0x00B84030 |
| as in the kit | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| order 543210 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| order 013452 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| order 012354 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| order 501234 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| order 012543 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| order 012453 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| /Gr | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| /Os | 28, calls ~MeshBase | 28, calls ~MeshBase | 28, calls ~MeshBase | 28, calls ~MeshBase |
| /O1 | 28, calls ~MeshBase | 28, calls ~MeshBase | 28, calls ~MeshBase | 28, calls ~MeshBase |
| /Ob1 | 30, calls ~MeshBase | 30, calls ~MeshBase | 30, calls ~MeshBase | 30, calls ~MeshBase |
| /Ob0 | 30, calls ~MeshBase | 30, calls ~StaticMesh | 30, calls ~AnimatedMesh | 30, calls ~2DAnimatedMesh |
| /Gr /Os | 28, calls ~MeshBase | 28, calls ~MeshBase | 28, calls ~MeshBase | 28, calls ~MeshBase |
| /Oy- | 77, expanded | 33, calls ~MeshBase | 77, expanded | 33, calls ~AnimatedMesh |
| /d2inlT0 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| /d2inlT20 | 30, calls ~MeshBase | 30, calls ~MeshBase | 30, calls ~MeshBase | 30, calls ~MeshBase |
| /d2inlT40 | 30, calls ~MeshBase | 30, calls ~MeshBase | 30, calls ~MeshBase | 30, calls ~MeshBase |
| /d2inlT80 | 75, expanded | 30, calls ~MeshBase | 75, expanded | 30, calls ~AnimatedMesh |
| /d2inlT200 | 134, expanded | 30, calls ~MeshBase | 134, expanded | 30, calls ~AnimatedMesh |
| inline_depth(0) | 30, calls ~MeshBase | 30, calls ~StaticMesh | 30, calls ~AnimatedMesh | 30, calls ~2DAnimatedMesh |
| inline_depth(1) | 51, expanded | 30, calls ~MeshBase | 30, calls ~MeshBase | 30, calls ~AnimatedMesh |
| inline_depth(2) | 51, expanded | 30, calls ~MeshBase | 51, expanded | 30, calls ~AnimatedMesh |
| inline_depth(3) | 71, expanded | 30, calls ~MeshBase | 51, expanded | 30, calls ~AnimatedMesh |
| auto_inline(off) | 30, calls ~MeshBase | 30, calls ~StaticMesh | 30, calls ~AnimatedMesh | 30, calls ~2DAnimatedMesh |
| auto_inline(off) at the end of the file | 51, expanded | 30, calls ~MeshBase | 51, expanded | 30, calls ~AnimatedMesh |

The order numbers stand for: 0 simulation base constructor, 1 mesh base constructor, 2 mesh base destructor, 3 static, 4 animated, 5 2D animated.

**The global 0x01436E68** is NEngineInternal::GPSimulationManager in the unit (?GPSimulationManager@NEngineInternal@@3PAVCEngineSimulationManager@@A). That name is in one PDB only, Ego_d. The rows 0x00B806C0, 0x00B9DE90 and 0x00B26360 still have other names for it; they are open work.

## 3. Shared headers

- engine/CEngineClothSimulationStaticMesh.h, engine/CEngineClothSimulationAnimatedMesh.h, engine/CEngineClothSimulation2DAnimatedMesh.h (new): the classes with retail's virtual functions in slot order, declared only. Each is behind a switch of its own.
- engine/CParticleContext.h: the empty body of the default constructor, behind FABLE_RETAIL_CPARTICLECONTEXT_CTOR_BODY. Only this unit uses it.
- engine/CEngineSimulationBase.h: the constructor's declaration, behind FABLE_RETAIL_CENGINESIMULATIONBASE_CTOR.
- engine/CEngineSimulationManager.h: GetNextSimStepOffset, behind FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETNEXTSIMSTEPOFFSET. It is a public member in both PDBs. Retail has it expanded at 0x00B80915 and 0x00B81AE5 and has no body of its own for it.

All switches are off by default. 24 landed rows include one of these headers, in the row or in its test. Their preprocessed text is the same with HEAD's headers and with the kit's (`equiv_check.py`, 0 differences). For this the size assert in engine/CParticleContext.h names its old line number (`FABLE_STATIC_ASSERT_AT(21, ...)`), because the new lines above it move it down.

## 4. A home that turns pick-any (HOME_CHANGE.tsv)

0x00B80660, ??0CParticleContext@@QAE@XZ, was an ordinary function. The compiler makes it:

| PDB | Class record | Constructors | Destructor |
|---|---|---|---|
| Ego_r | 0x589CA | `CParticleContext` type=589c2 attr=103 compgen=1; `CParticleContext` type=589c3 attr=103 compgen=1 | `~CParticleContext` attr=107 compgen=1 |
| FableWin | 0x658DF | `CParticleContext` type=658d7 attr=103 compgen=1; `CParticleContext` type=658d8 attr=103 compgen=1 | `~CParticleContext` attr=107 compgen=1 |

(One of the two constructors is the copy constructor.) Our rule lets only destructors and copy constructors stay implicit, so the class in engine/CParticleContext.h has the empty body `CParticleContext() { }`. It is inline and therefore pick-any, as the compiler's own would be. Its 18 bytes are retail's. The address is on the list of `home_change.py`.
- `obj_homes.py`: OWN OBJECT ONLY, engine_simulation_manager.obj in Ego_d and FableWin. The unit is that object.
- `inline_places.py`: MISSING at 0x00B80900 and 0x00B81AD0, "the place lacks 012a38e0". That is the store of CParticleContext's table. It is dead there, because CEngineSimulationBase stores its own table next, and the compiler drops it. Both functions call the base's constructor 0x0099A2F0 themselves.
- Nothing in Fable.exe calls 0x00B80660.

**COMDAT selection.** 0x00B80660 and 0x00B84030 turn pick-any: the first is an inline body of its class, the second is made by the compiler. For 0x00B84030 the rule of 2026-12-19 holds: compgen=1 in both PDBs, it stores no table of its own, the implicit form has retail's bytes, and the class has the PDB spelling and its deleting destructor in slot 0. 0x00B81E60 stays an ordinary function.

## 5. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 14.
- The targets of all calls and table stores were compared with Fable.exe (`4c`, `4d` of the pre-check).
- The tables in these objects had WRONGBEFORE wrong slots before (`vtgate2.py`), and none now.
- Every copy in the unit that has a landed row is identical to it. std::__destroy_aux 0x00B833F0 is one of them. No copy differs.

**Outside copies.** OUTSIDE

## 6. Checks

- Build: 14 rows proven, 0 lines left. Behaviour tests: 14 PASS (`logs/kit_tests.log`). No test file changes; the tests have models of their own.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.
- Not checked: other functions of Engine_Simulation_Manager.obj, for example CalcAndSetRunState and RunSimulation, keep their own files.

## Landing

- Queue subject: land: the cloth simulation classes come from one unit; two destructors get their PDB names
- Body: 14 constructors and destructors of Engine_Simulation_Manager.obj come from one file on the shared class headers, byte-equal, without a flag or a pragma. 0x00B81E60 is ~CEngineClothSimulationMeshBase and 0x00B84030 is ~CEngineClothSimulationAnimatedMesh; both had the name of a derived class. All function tables in these objects are right now.
