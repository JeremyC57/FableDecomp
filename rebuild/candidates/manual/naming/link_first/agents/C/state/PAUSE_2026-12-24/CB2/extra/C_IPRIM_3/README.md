# C_IPRIM_3: factories, constructors and deleting destructors of the internal mesh primitives

Account C kit (builder CB2), from plan C5, group IPRIM, third part: 27 rows, 3 shared headers, 16 names. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It builds on C_IPRIM_1 and C_IPRIM_2, which have landed.

## 1. What changes, and why

**Problem.** The factories create the internal mesh primitives, and each one stores the class's function table. The rows had classes of their own with made-up or missing virtual functions, so the tables pointed at the wrong functions.

**Edit.** The rows use the shared headers now, with the whole class of both PDBs. The tables had WRONGBEFORE wrong slots before (`vtgate2.py` on the objects of BASEHASH), and none now. No new class model is added; the row-local ones are gone.

**Units.** Six rows have code of their own: the factories 0x00BA7820, 0x00B9E8C0, 0x00BAA820, 0x00BD6DF0 and 0x00BD6B90, and the constructor 0x00BACC00. All other rows of the kit, except the four homes below, are thin rows that include one of them.

| Row | Function | Unit |
|---|---|---|
| 0x00BA80F0, 0x00BA8210, 0x00BAA380 | deleting destructors of StaticMesh, StaticMeshFromFile, MorphedStaticMesh | 0x00BA7820 |
| 0x00BA81B0 | deleting destructor of 2DStaticMesh | 0x00B9E8C0 |
| 0x00BAC6E0 | deleting destructor of RepeatedZSprite | 0x00BAA820 |
| 0x00BACD50 | deleting destructor of OcclusionGroup | 0x00BACC00 |
| 0x00BD92E0, 0x00BD9830, 0x00BD9940 | constructors of AnimatedMesh, AnimatedMeshFromFile, MorphedAnimatedMesh | 0x00BD6DF0 |
| 0x00BD94E0, 0x00BD9710 | constructors of 2DAnimatedMesh, 2DMorphedAnimatedMesh | 0x00BD6B90 |
| 0x00BD9250, 0x00BD94C0, 0x00BD9920, 0x00BD9A40 | destructor of AnimatedMesh; deleting destructors of AnimatedMesh, AnimatedMeshFromFile, MorphedAnimatedMesh | through the constructors, 0x00BD6DF0 |
| 0x00BD96F0, 0x00BD9A70 | deleting destructors of 2DAnimatedMesh, 2DMorphedAnimatedMesh | through the constructors, 0x00BD6B90 |

(Every class name starts with CEngineInternalPrimitive.)

Each deleting destructor stands in slot 0 of its class's table and nowhere else in Fable.exe. The calls and table stores of every thin row were compared with Fable.exe.

**Names.** Five constructors: FableWin only (one PDB). Destructor 0x00BD9250: Ego_r and FableWin. Deleting destructors: Ego_d only for StaticMesh, OcclusionGroup, AnimatedMesh, 2DAnimatedMesh, 2DMorphedAnimatedMesh, AnimatedMeshFromFile and MorphedAnimatedMesh; Ego_r only for StaticMeshFromFile and 2DStaticMesh; FableWin only for RepeatedZSprite; Ego_r and FableWin for MorphedStaticMesh. The class names are in both Ego_r and FableWin.

RepeatedZSprite is built with type 0x2B, which is beyond the last value that the PDBs' enum has.

**The five constructors carry FABLE_FORCEINLINE.** Retail has them expanded in both factories, and nothing in Fable.exe calls the five addresses. As ordinary functions the compiler calls them. A flag makes the two factories equal, but it spoils other functions of the same objects. Measured by the builder and by the coordinator (bytes; retail's factories have 797 and 603):

| Form of the constructors | 0x00BD6DF0 | 0x00BD6B90 | Other copies in the object |
|---|---|---|---|
| ordinary functions, no flag | 105 | 71 | as with the keyword |
| /d2inlS225, 229 | 580 | 71 | changed |
| /d2inlS230 | 797 | 71 | changed |
| /d2inlS256 | 797 | 333 | changed |
| /d2inlS257, 275 | 797 | 603 | changed |
| /d2inlT50 to T400 (nine values) | 105 | 71 | changed |
| /d2inlT600, 800, 1600, 5000 | 797 | 603 | changed |
| FABLE_FORCEINLINE, no flag | 797 | 603 | none differs from Fable.exe |

"Changed" means for example the deleting destructor of C3DAnimationInterpolator with 102 bytes for 30. With S230 or S257, 31 copies differ from Fable.exe; class tables reach some of them. The keyword is the first form that is right for the whole object. Both factories have an `// Inline-budget:` line.

**Four homes turn pick-any.** The default constructors of C3DPositionInterpolator (0x004C20D0), C3DOrientationInterpolator (0x004C2110), C3DAnimationBlendState (0x004C2DD0) and C3DAnimationInterpolator (0x004C2E20) are inline functions: retail has all four expanded in 0x00BD92E0, and the second also in 0x00B9E8C0. The PDBs have them in tc_graphic_appearance.obj; the expansions belong to engine_primitive_manager_animated_meshes.obj and engine_primitive_manager_static_meshes.obj (`obj_homes.py`: INLINE for all four). The rows of this kit hold copies of them, and the four rows allowed no second copy, so the link would stop. The four rows use the shared headers now. A small function in an unnamed namespace makes each object emit the constructor; a comment says that it is not retail's.

**Compiler-generated destructor.** 0x00BD9250 lands in its implicit form under the rule of 2026-12-19. The four conditions: (1) Ego_r and FableWin both flag it as compiler-made (compgen=1). (2) The body stores no table. (3) The class declares no destructor, and the compiler's own is equal to retail (113 bytes). (4) The name is in the PDBs, and the deleting destructor in slot 0 of the class's table 0x012A79B4 calls it.

**COMDAT selection.** HOME_CHANGE.tsv has nine lines: the five constructors and the four homes (all on the list of `home_change.py`). The deleting destructors turn pick-any, as every one that the compiler makes itself: 0x00BA80F0, 0x00BA81B0, 0x00BA8210, 0x00BAC6E0, 0x00BD94C0, 0x00BD96F0, 0x00BD9920, 0x00BD9A40 and 0x00BD9A70.

**Shared headers.** Three additions, all off by default. The class tables themselves came with C_IPRIM_1.

- engine/C3DPositionInterpolator.h and engine/C3DOrientationInterpolator.h: the empty default constructor in the class (FableWin only).
- engine/CEngineRenderInfoAnimatedMesh.h: the default constructor (FableWin only), which retail has expanded in 0x00BD92E0 (BoneTransforms 0, RenderFrame -1). The size check at the end of the header keeps its number, so the text of the other rows stays the same.

**One line of EXPECTED_MOVES.tsv is mine.** 0x00E00660 goes from "standin" to "agree_unverified". This kit does not change that row. Its function has the made-up name `CEngineSubPrimitiveText_CompositeScalarDeletingDestructor`, which four rows shared; this kit gives the others their real names, so the tracker no longer sees a shared name. The name of 0x00E00660 is still wrong and still counts as open: the function is the deleting destructor of a script class.

## 2. Evidence

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all 27.
- Every table was compared slot by slot with Fable.exe (`vtgate2.py`); every object with a table passes.
- Every new or changed copy of a function that has a landed row was compared with Fable.exe. None differs.

- The text that the compiler sees was compared for all 198 rows that include one of the changed headers without switching an addition on: no row changes.

**Copies that differ from retail before and after.** HEADNEQ

**Outside copies.** The copies of the four constructors in all landed objects were compared with their homes: all are identical (`logs/INTERPOLATOR_COPIES.txt`). OUTSIDE

## 3. Checks

- Build: 27 rows proven, 0 lines left. Behaviour tests: 27 PASS (`logs/kit_tests.log`). No test file changes.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

**Open.** 0x00BD8A10, which 0x00BD9250 calls, has no line in self_symbols.tsv. The call was compared with Fable.exe by its address.

**Changed `// Leaf:` comments.** They follow the names of the kit. Another spelling: 0x00BA81B0, 0x00BD92E0, 0x00BD94E0, 0x00BD9710, 0x00BD9830, 0x00BD9940, 0x00BD9A40, 0x00BD9A70. A new line: 0x004C2E20, 0x00BA80F0, 0x00BA8210, 0x00BAA380, 0x00BAC6E0, 0x00BD94C0, 0x00BD96F0, 0x00BD9920. No `// Flags:` line changes.

## Landing

- Queue subject: land: factories and constructors of the internal mesh primitives store retail's class tables
- Body: 27 rows. Five factories and one constructor use the shared classes with every virtual function of the PDBs, and the constructors and deleting destructors of the mesh primitives are thin rows of them. 16 functions get their PDB names. Four default constructors of the animation interpolators turn pick-any, because retail has them inline. The additions to the shared headers are off by default.
