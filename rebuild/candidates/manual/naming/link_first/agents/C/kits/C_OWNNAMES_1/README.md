# C_OWNNAMES_1: seven deleting destructors, a constructor and a quest function get the names of the PDBs

Account C kit (builder CB3). 19 rows: 9 take a new own name, 10 change with them (callers, constructors whose objects emit a deleting destructor, one include row). Five shared headers get add-only switches, off by default. No compiler flag changes.
Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at d5c26b169f, gated at e6ac49d7db.

## 1. What changes, and why

**Problem.** The functions of the first table were landed under names that no PDB has: a method `ScalarDeletingDestructor` written by hand, a free helper, a class without its namespace or without its template arguments. The class tables of other objects ask for the PDB name and did not find these rows.

**Own names**

| Row | Name at HEAD | Name now | PDB | Where the name stands in Fable.exe |
|---|---|---|---|---|
| 0x00AF2330 | `??0CParticleUpdateParamCallback@@QAE@XZ` | `??0?$CParticleUpdateParamCallback@KK@NParticleEngine@@QAE@XZ` | FableWin, one PDB | stores the class table 0x0129F3E4, type descriptor `.?AV?$CParticleUpdateParamCallback@KK@NParticleEngine@@` |
| 0x00AF2360 | `?ScalarDeletingDestructor@CParticleUpdateParamCallback@@QAEPAXI@Z` | `??_G?$CParticleUpdateParamCallback@KK@NParticleEngine@@UAEPAXI@Z` | FableWin, one PDB | slot 0 of 0x0129F3E4 |
| 0x00B0F3A0 | `?ScalarDeletingDestructor@CRandomAcceleration@@QAEPAXI@Z` | `??_GCRandomAcceleration@NParticleEngine@@UAEPAXI@Z` | Ego_r, FableWin | slot 0 of 0x0129FC08 |
| 0x00B4B6C0 | `?ScalarDeletingDestructor@CEnginePrimitiveManager2DParticleGroup@@QAEPAXI@Z` | `??_GCEnginePrimitiveManager2DParticleGroup@@UAEPAXI@Z` | FableWin, one PDB | slot 0 of 0x012A22D0 |
| 0x00BB1DF0 | `?ScalarDeletingDestructor@CParticleSimulationRenderData@@QAEPAXI@Z` | `??_GCParticleSimulationRenderData@@UAEPAXI@Z` | FableWin, one PDB | slot 0 of 0x012A56B0 |
| 0x00BB6CC0 | `?CEnginePrimitiveManagerWeatherMask_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerWeatherMask@@HI@Z` | `??_GCEnginePrimitiveManagerWeatherMask@@UAEPAXI@Z` | FableWin, one PDB | slot 0 of 0x012A5780 |
| 0x00BBD480 | `?ScalarDeletingDestructor@CEngineSubPrimitiveParticleGroup@@QAEPAXI@Z` | `??_GCEngineSubPrimitiveParticleGroup@@UAEPAXI@Z` | FableWin, one PDB | slot 0 of 0x012A5BB0 |
| 0x00E00660 | `?CEngineSubPrimitiveText_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCQ_TraderConflictGoodScript@NScript@@UAEPAXI@Z` | Ego_d, one PDB | slot 0 of 0x012DEAC8 |
| 0x00DF0B70 | `?PrisonEscape@CQ_SecretPassageScript@@QAEXXZ` | `?PrisonEscape@CQ_SecretPassageScript@NScript@@QAEXXZ` | Ego_r, FableWin | called as before |

**Which unit each deleting destructor stands on.** The compiler writes this function itself, beside the class table, so the row has no text for it.

| Row | Unit |
|---|---|
| 0x00AF2360 | includes the constructor 0x00AF2330 |
| 0x00B0F3A0 | includes the constructor 0x00B0A210 |
| 0x00BB1DF0 | includes the constructor 0x00BB1DB0 |
| 0x00BB6CC0 | includes the constructor 0x00BB6A30 |
| 0x00BBD480 | includes the constructor 0x00BBBDB0 |
| 0x00E00660 | includes the constructor 0x00DFA0B0 |
| 0x00B4B6C0 | own unit: a helper that is not retail's makes one object with the inline constructor of `engine/CEnginePrimitiveManager2DParticleGroup.h` |

0x00B4B6C0 does not include 0x00B4AC10, the constructor that makes the object in retail, because that unit also defines `AddPrimitiveManager` 0x00B4ABB0.

**Rows that change with them**
- 0x00B0A210: its local class of the base gives way to `engine/CBaseClassNonCopyable.h`. The class declares its `operator delete` (0x00AF8620, `__fastcall`) and no destructor line, as retail's class has none: 0x00B0F3A0 calls `~CBaseClassNonCopyable` itself.
- 0x00BBBDB0, 0x00BBBF70, 0x00BE0CD0: the local classes of the base give way to `engine/CEngineSubPrimitiveBase.h`. The constructor 0x00BBBDB0 takes `CEngineInternalPrimitiveBase*` as in FableWin.pdb; the two callers passed a reference. They also set the flags through the header's inline `SetRenderFlags` and `SetAlpha`.
- 0x00BB1DB0: its local classes give way to `engine/CParticleSimulationRenderData.h`. The class has a second virtual function, `IsBusy` 0x00BB1DD0, so the class table 0x012A56B0 has retail's two slots now and not one.
- 0x00BB6A30: the local classes give way to `engine/CEnginePrimitiveManagerWeatherMask.h`.
- 0x00B4AC10 and its include row 0x00B4B720: the manager and the particle group manager without a destructor line. Three switches of the vector's helpers make them calls, as in retail (0x00B384C0, 0x00B38500, 0x00B38930); the unit's copy of `_M_insert_overflow` then equals 0x00B38BB0. `FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_RENDER_PASS23` declares the renderer's destructor 0x00B4AAA0, which retail calls. Two class tables of this object had slots with the function of the base: five of 0x012A22D0 (the manager, also in 0x00B4B6C0) and four of 0x012A2308 (the renderer). The overrides are declared now, and every slot has the function that Fable.exe stores there.
- 0x00DFA0B0, 0x00E00610: no destructor line in the quest class, and `FABLE_RETAIL_CLEVELSCRIPTBASE`, so that the base class is the shared one.

**One block that can be taken out**: 0x00E00660, 0x00DFA0B0 and 0x00E00610. No other row of the kit depends on them.

**Headers.** All switches are off by default; 272 landed rows see them, and the 9 whose preprocessed text changes are all in this kit.
- `engine/CPSCBase.h`, `FABLE_RETAIL_CPARTICLEUPDATEPARAMCALLBACK_CTOR`: the constructor as a declaration.
- `engine/CEnginePrimitiveManager2DParticleGroup.h`, `FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_IMPLICIT_DTOR`: leaves out the destructor lines of the class and of its base.
- the same header, `FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_VIRTUALS`: declares the overrides `CreateInternalPrimitive` 0x00BE1A00, `RenderSubPrimitive` 0x00BE0EB0 and `Render2DPrimitive` 0x00BE0CD0 (Ego_r.pdb, FableWin.pdb). The other two overrides had switches already.
- `engine/CEnginePrimitiveRenderer2D.h`, `FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_CONSOLENAME_DECL`: declares the override `GetConsoleEnableFunctionName` 0x00B4B6F0 (Ego_r.pdb, FableWin.pdb). It is the only override of the class without a declaration: the destructor, `FrameStart`, `FrameEnd`, `Render` and `PeekSceneFilterFlags` have theirs behind switches that this row sets, so with this one line the whole virtual list is declared.
- `engine/CParticleSimulationRenderData.h`, `FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_CTOR`: the constructor as a declaration (FableWin.pdb, one PDB). The class's virtual list (destructor, `IsBusy`) was complete already. The static assert in that part keeps the line number of HEAD.
- `engine/CEnginePrimitiveManagerWeatherMask.h`, `FABLE_RETAIL_CENGINEPRIMITIVEMANAGERWEATHERMASK_IMPLICIT_DTOR`: the same for this class. Its static assert keeps the line number of HEAD (`FABLE_STATIC_ASSERT_AT(15, ...)`), because the type name of the assert holds it.
- Account B's drafts K1_20 and K3_3A were read for the switch names. Both have landed (in B_SUPPORTEDTYPES_1 and B_ATEXIT_1) and hold none of these declarations; the names follow the switch `..._IMPLICIT_DTOR` that `engine/CPSCBase.h` has already.

**Comments.** The nine rows with a new own name and 0x00B0A210 get a `// Leaf:` line with the full name of today. 0x00AF2330 and 0x00B0A210 had a cut-off name there, the others the full old name; none had no line. For 0x00B0A210 that is the landed own name, so only a comment changes.

**COMDAT selection.** 0x00AF2330 (a template member) and the seven deleting destructors become pick-any, which is what the compiler gives them. The constructor 0x00BBBDB0 becomes pick-any too (`HOME_CHANGE.tsv`; the row is on the list in `home_change.py`):
- Fable.exe has it inline. 0x00BBBF70 and 0x00BE0CD0 have the constructor expanded at their first `new` (the calls of the base constructor 0x0099A2F0 at 0x00BBBFA2 and 0x00BE0D11) and call 0x00BBBDB0 at their second (0x00BBC048 and 0x00BE0D8A).
- So both objects hold a copy, and the copies equal the home. At HEAD the home took a pointer, as in the PDB, and the copies a reference, so the two names differed and a link never saw one symbol twice. With the PDB name in the callers it did: a strong home and pick-any copies. The gate's step 7b, the link of the rows' objects, reported it in the first run of this kit.
- The text stands in the class in 0x00BBBDB0 now. A helper that is not retail's, in an anonymous namespace, calls it without expansion (`#pragma inline_depth(0)`), so that the unit holds it. It is never called.

**Records.** `CATALOG_EDITS.tsv`: the class of 0x00AF2330, 0x00DF0B70 and 0x00E00660. `ORACLE_EDITS.tsv`: the candidate list's name of 0x00AF2330 and 0x00DF0B70. `DESCRIPTIVE.tsv`: the line of 0x00AF2330 goes.

## 2. Evidence

- Slots and type descriptors were read from Fable.exe. Callees of each deleting destructor: `~CBaseClassNonCopyable` 0x0099A300 and `operator delete` 0x00BFE9BC in 0x00AF2360, 0x00B4B6C0, 0x00BB1DF0 and 0x00BB6CC0; with the class's own `operator delete` in 0x00B0F3A0 (0x00AF8620) and 0x00BBD480 (0x00BEB550).
- `pdb_sig_check.py` on `HAND.tsv`: 0 names with another PDB signature.
- The rows' own functions: bytes equal to Fable.exe in all 19.
- Checks before the gate, with the kit applied at 4e5db82f95: pre-check PASS; step 4: 23 of 23 rows; step 4c: 176 references, 0 BAD, 3 stand-in names as at HEAD; step 4d: 19 rows, 0 differ; step 6b: exit code 0, 0 clashes, 2 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 18 OK, 1 BETTER. Behaviour tests, `logs/kit_tests.log`: 19 rows, 0 not PASS.

**Other landed objects with a copy under one of the new names.** 8 objects hold one already, for 6 of the names. Each copy equals the row (`comdat_cmp`, gate step 6b). The other names stand in no other landed object.

| Row | New name | Objects with the same function |
|---|---|---|
| 0x00AF2330 | `??0?$CParticleUpdateParamCallback@KK@NParticleEngine@@QAE@XZ` | 0x00AF2620, 0x00AF2AF0 |
| 0x00AF2360 | `??_G?$CParticleUpdateParamCallback@KK@NParticleEngine@@UAEPAXI@Z` | 0x00AF2620, 0x00AF2AF0 |
| 0x00B4B6C0 | `??_GCEnginePrimitiveManager2DParticleGroup@@UAEPAXI@Z` | 0x00B4AC10, 0x00B4B720 |
| 0x00BB1DF0 | `??_GCParticleSimulationRenderData@@UAEPAXI@Z` | 0x00BB6520 |
| 0x00BBD480 | `??_GCEngineSubPrimitiveParticleGroup@@UAEPAXI@Z` | 0x00BBBF70, 0x00BE0CD0 |
| 0x00E00660 | `??_GCQ_TraderConflictGoodScript@NScript@@UAEPAXI@Z` | 0x00E00610 |

## 3. Counts by list entry

- Tracker: 13 predicted moves: `agree_descriptive` to `agree_pdb` 0x00AF2330; `agree_unverified` to `agree_pdb` 0x00AF2360 0x00B0F3A0; `rtti_conflict` to `agree_pdb` 0x0129F3E4; `rtti_identified` to `agree_pdb` 0x00B4B6C0 0x00BB1DF0 0x00BB6CC0 0x00BBD480; `split_fixable` to `agree_pdb` 0x00AF8620 0x00BBBDB0 0x00CBD510 0x00DF0B70; `standin` to `agree_pdb` 0x00E00660 (`EXPECTED_MOVES.tsv`).

## 4. Not checked, and left out

- 0x00CDB360 and 0x00CDB3C0 (`CCrateTeamManager`) were planned here. They landed with C_CRATETEAM_1, because 0x00DCC040 holds inline copies of both.
- 0x004016B0 (`CDiskFileWin32_scalar_deleting_destructor`) was planned here and has left the kit; 0x00BB1DB0 came in, so the count is 19 as before. Twelve landed objects hold a copy of `??_GCDiskFileWin32@@UAEPAXI@Z` that differs from 0x004016B0, each in slot 0 of its class table: 00416953 0047F58B 00597228 00598463 0099AD80 0099ADC0 0099AE00 009CE8D0 009D1090 009D1160 009F5BD0 009F6FC0. This is open work: the name lands together with their cure in the coming kit C_DISKFILE_1.
- 0x00B8B600 is in account C's kit C_BILLBOARD_1.
- Open: the objects of 0x009A3460 and 0x00401630 hold a copy of `??0CAFile@@QAE@XZ` of 12 bytes; the home 0x00415C10 has 18. Nothing in either object refers to it. No row of this kit includes that unit.
- The order of functions in a linked image.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 3 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 2 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 1.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 1: 0x00DF0B70 | none |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 1: 0x00DF0B70 | 0x00DF0B70 |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00DF0B70 | 0x00DF0B70 |

## Landing
- Queue subject: `land: seven deleting destructors, a constructor and a quest function get their PDB names (C_OWNNAMES_1)`
- Body: `These functions were landed under names that no PDB has, so the class tables of other objects did not find them. They take the names of FableWin.pdb, Ego_r.pdb and Ego_d.pdb. The deleting destructors come from the compiler now, beside the class table, as in retail. Local classes in the constructors give way to the shared headers. 19 rows, add-only switches in five headers.`
