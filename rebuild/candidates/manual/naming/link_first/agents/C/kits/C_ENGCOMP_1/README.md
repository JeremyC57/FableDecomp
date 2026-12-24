# C_ENGCOMP_1: the class tables of the primitive renderer, its occlusion group manager and the resource manager

Account C kit (builder CB3), from A's comparison of the class tables with Fable.exe after C_TREEFILER_1. 12 rows and 4 shared headers: 0x00B33B50, 0x00B3CB30, 0x00B3EA70 and 0x00BACC50 have text of their own, 8 rows are thin rows. No compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at f47d41dcf3, gated at ff54c40358. No row is joined: `OWNERS.tsv` has the twelve rows only.

**The home 0x00B98B10 goes from strong to pick-any** (`HOME_CHANGE.tsv`). It is the constructor of `CEngineSubPrimitiveBoundingBox`. The programmers wrote it: the PDB does not flag it as compiler-generated. The reason for the change is that it is an inline function of the landed header `engine/CEngineSubPrimitiveBoundingBox.h`, so every object that uses it holds a pick-any copy. FableWin.pdb shows the same: it has the constructor from `Engine_Primitive_Manager_Animated_Meshes.obj`, an object of another class, while `GetParent` of this class stands in `Engine_Primitive_Manager_Occlusion_Base.obj`. Fable.exe calls it at 0x00B9A5BE, 0x00BA12C4, 0x00BAC062 and 0x00BD7373 and expands it elsewhere. Four landed objects outside this kit hold a copy, all four identical: 0x00B9A4A0, 0x00BA1140 and 0x00BD71B0 call theirs, 0x00B9C130 does not. The class tables in the object of 0x00B98B10 had a deleting destructor of 30 bytes where Fable.exe has 28; as a thin row of 0x00B9C130, the class's own deleting destructor, they are right. 0x00B9A4A0 also holds the constructor and was tried first; with it the row's object got a copy of `ClipBoundingBox` 0x00B9C2E0 that is called and differs from Fable.exe, so 0x00B9C130 is the included row.

**1. 0x00BACC50 is written anew on the shared classes.** It had local models of seven classes (among them `CEngineSubPrimitiveBase`, `CEnginePrimitiveOcclusionInfo` and the pointer to it) and was a member of a made-up class `CEnginePrimitiveOcclusionGroupManager_Methods`. It is `CEnginePrimitiveOcclusionGroupManager::RenderPrimitive` now, with the inline `SetupOcclusionInfo` and the constructor of `CEngineSubPrimitiveBoundingBox` from the headers. Same 184 bytes. Two existing switches force two inline functions (`SetupOcclusionInfo`, `CIVCountedPointer::Reset`) into the function, where Fable.exe has them; without either one VC7.1 calls it. 0x00B9A4A0 sets the same two for the same reason.

**2. Four rows come from B's hand-over K_SCANINCL:** 0x00B3E340, 0x00B3E390, 0x00B3E920, 0x00B3EA70. They are the `std::vector` functions behind the constructor 0x00B3CB30. B's plan changed their names only; here 0x00B3EA70 instantiates the four functions from `engine/CTextureManager.h` and the shared STLport header, the other three include its file, and the copies in the object of the constructor 0x00B3CB30 are identical with them. They do not include the constructor's file: its object holds copies of three destructors of `CVertexShaderInput` classes (0x00A5EB70, 0x00A98640, 0x00A986D0) whose homes are strong.

**3. Names in one PDB only, or in none.** 0x00B38870: Ego_r.pdb has `??_G`, FableWin.pdb the `??_E` form of the same destructor. 0x00B3E920: FableWin.pdb. 0x00B3E340, 0x00B3E390, 0x00B3EA70: no PDB has them, because the PDBs' programs were built with another STL; the names are those that the compiler gives to STLport's functions. The other names stand in Ego_r.pdb and in FableWin.pdb.

## 1. Problem and change

**Problem.** A class table in an object names the functions that the program calls through it. Three tables named the empty functions of the base class where Fable.exe has functions of the class itself:

| Object | Class table | Slots that were wrong |
|---|---|---|
| 0x00B33B50, 0x00B38D10 | 0x012A1348 `CEnginePrimitiveRenderer`, the part of `CEngineComponent` | 1, 2, 3, 4, 9 named `CEngineComponent`'s functions; slot 0 has a home with a made-up name |
| 0x00B33B50, 0x00B38D10 | 0x012A1308 `CEnginePrimitiveOcclusionGroupManager` | 5 named the base class's 0x00B4A450; slots 0 and 7 have homes with made-up names |
| 0x00B3CB30 | 0x012A1B3C `CEngineResourceManager` | 2, 4, 7, 11, 12 named `CEngineComponent`'s functions |

A program linked from these objects would call none of `FrameStart`, `FrameEnd`, `LoadNewScene` and `Render` of the renderer, so it would draw nothing.

**Change.** The classes declare the functions that they override:

| Slot | Address | Function |
|---|---|---|
| 0x012A1348, 0 | 0x00B38CC0 | `` `vector deleting destructor' `adjustor{616}' `` of `CEnginePrimitiveRenderer` |
| 0x012A1348, 1 | 0x00B32660 | `CEnginePrimitiveRenderer::FrameStart` |
| 0x012A1348, 2 | 0x00B32820 | `CEnginePrimitiveRenderer::FrameEnd` |
| 0x012A1348, 3 | 0x00B328C0 | `CEnginePrimitiveRenderer::LoadNewScene` |
| 0x012A1348, 4 | 0x00B33010 | `CEnginePrimitiveRenderer::Render` |
| 0x012A1348, 9 | 0x00B38C90 | `CEnginePrimitiveRenderer::GetConsoleEnableFunctionName` |
| 0x012A1308, 0 | 0x00B38870 | the deleting destructor of `CEnginePrimitiveOcclusionGroupManager` |
| 0x012A1308, 5 | 0x00B38860 | `CEnginePrimitiveOcclusionGroupManager::RenderSubPrimitive` |
| 0x012A1308, 7 | 0x00BACC50 | `CEnginePrimitiveOcclusionGroupManager::RenderPrimitive` |
| 0x012A1B3C, 2 | 0x00B3EC90 | `CEngineResourceManager::FrameEnd` |
| 0x012A1B3C, 4 | 0x00B3B7C0 | `CEngineResourceManager::Render` |
| 0x012A1B3C, 7 | 0x00B3B180 | `CEngineResourceManager::WorldFrameUpdate` |
| 0x012A1B3C, 11 | 0x00B3AFE0 | `CEngineResourceManager::OnReleaseDefaultPoolResources` |
| 0x012A1B3C, 12 | 0x00B3AFF0 | `CEngineResourceManager::OnRestoreDefaultPoolResources` |

**Shared headers.** Every switch is off by default; with it off, every including row compiles the text it had.

| Header | New switch | What it does | Set by |
|---|---|---|---|
| `engine/CEnginePrimitiveRenderer.h` | `FABLE_RETAIL_VT_CENGINEPRIMITIVERENDERER` | declares the five functions above and the destructor 0x00B33520. The class's sixth entry in this table, slot 0, comes from the destructor. All its other slots are inherited, in Fable.exe too | 0x00B33B50 |
| `engine/CEnginePrimitiveOcclusionGroupManager.h` | `FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_IMPLICIT_DTOR` | leaves out the bare declaration of the destructor. Fable.exe has no such function: the deleting destructor 0x00B38870 calls the base class's 0x00B38590 | 0x00B33B50 |
| `engine/CEngineSubPrimitiveBoundingBox.h` | `FABLE_RETAIL_CENGINESUBPRIMITIVEBOUNDINGBOX_IMPLICIT_DTOR` | the same: 0x00B9C130 calls `~CBaseClassNonCopyable` 0x0099A300 | 0x00BACC50 |
| `engine/CEngineInternalPrimitiveOcclusionGroup.h` | `FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONGROUP_MANAGER_FRIEND` | the manager may count `FramesRendered` (+0x60). Fable.exe does so in place (0x00BACCBA), and neither PDB has a function for it | 0x00BACC50 |

The functions of `CEngineResourceManager` and `RenderSubPrimitive` stood in the headers under switches that the rows did not set: `FABLE_RETAIL_VT_CENGINERESOURCEMANAGER` and `FABLE_RETAIL_CENGINEPRIMITIVEOCCLUSIONGROUPMANAGER_RTTI_DECLS`. 0x00B33B50 also sets the existing `FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE`: slot 1 of the table of `CPixelShader` in its object is `CShaderBase::GetDebugName` 0x00987CF0 with it, as in Fable.exe. 0x00B3CB30 also sets the existing `FABLE_RETAIL_VT_CMESHDATABANK`, which declares the destructor 0x00A27350 of `CMeshDataBank`: the object held an unused copy of it with 5 bytes, where the function has 886. The copy leaves.

**Copies that other code calls.** The objects held copies of five functions with other bytes than Fable.exe:

| Object | Function | Copy before | Fable.exe | Now | Cure |
|---|---|---|---|---|---|
| 0x00B33B50, 0x00B38D10 | destructor 0x00B33520 of `CEnginePrimitiveRenderer` | 1,381 bytes | 1,469 | no copy; the deleting destructor calls 0x00B33520 | the destructor is declared |
| 0x00B33B50, 0x00B38D10 | `_M_insert_overflow` 0x00B38BB0 of the vector of managers | 254 | 218 | equal | the three STLport helpers 0x00B384C0, 0x00B38500 and 0x00B38930 stay functions of their own (existing switches) |
| 0x00B3CB30 | `vector<CTextureManagerPoolInfo>::vector(unsigned int)` 0x00B3E920 | 95 | 94 | equal | the helpers 0x00B3E340 and 0x00B3E390 stay functions of their own (four existing switches) |
| 0x00B3CB30 | `_M_insert_overflow` 0x00B3EA70 of the same vector | 247 | 232 | equal | the same |
| 0x00BACC50 | deleting destructor 0x00B9C130 of `CEngineSubPrimitiveBoundingBox` | 30 | 28 | equal | the shared class with its implicit destructor and its own `operator delete` |

**Thin rows (8).** The source of each is one `#include` of the file named in the last column; the function is the copy that the compiler writes there.

| Row | Name at HEAD | Name now | Included row |
|---|---|---|---|
| 0x00B38870 | `?CEnginePrimitiveOcclusionGroupManager_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveOcclusionGroupManager@@HI@Z` | `??_GCEnginePrimitiveOcclusionGroupManager@@UAEPAXI@Z` | 0x00B33B50 |
| 0x00B38CC0 | `?Override_00b38d10@CMulti_00b38d10@@WCGI@AEXXZ` | `??_ECEnginePrimitiveRenderer@@WCGI@AEPAXI@Z` | 0x00B33B50 |
| 0x00B38D10 | unchanged, no edit; its object changes with 0x00B33B50 | `??_GCEnginePrimitiveRenderer@@UAEPAXI@Z` | 0x00B33B50 |
| 0x00B3E340 | `??$__uninitialized_copy@PAVCTextureManagerPoolInfo@@PAV1@@std@@YIPAVCTextureManagerPoolInfo@@PAV1@00ABU__false_type@@@Z` | the same with `U__false_type@0@` (`std::__false_type`) | 0x00B3EA70 |
| 0x00B3E390 | `??$__uninitialized_fill_n@PAVCTextureManagerPoolInfo@@IV1@@std@@YIPAVCTextureManagerPoolInfo@@PAV1@IABV1@ABU__false_type@@@Z` | the same with `U__false_type@0@` | 0x00B3EA70 |
| 0x00B3E920 | `??0?$vector@VCTextureManagerPoolInfo@@V?$allocator@VCTextureManagerPoolInfo@@@std@@@std@@QAE@I@Z` | unchanged | 0x00B3EA70 |
| 0x00B33AE0 | unchanged | `?AddPrimitiveManager@CEnginePrimitiveRenderer@@AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z` | 0x00B33B50 |
| 0x00B98B10 | unchanged | `??0CEngineSubPrimitiveBoundingBox@@QAE@PAVCEngineInternalPrimitiveOcclusionBase@@@Z` | 0x00B9C130 |

0x00B3EA70, which instantiates the four vector functions, was `?_M_insert_overflow@?$vector@VCTextureManagerPoolInfo@@V?$allocator@VCTextureManagerPoolInfo@@@std@@@std@@IAEXPAVCTextureManagerPoolInfo@@ABV3@ABU__false_type@@I_N@Z` and has `U__false_type@2@` now.

0x00BACC50 was `?RenderPrimitive@CEnginePrimitiveOcclusionGroupManager_Methods@@QAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4ELayer@@AAVCEngineSubPrimitiveChain@@@Z` and is `?RenderPrimitive@CEnginePrimitiveOcclusionGroupManager@@UAE?AW4ERendered@@AAVCEngineInternalPrimitiveBase@@W4EEngineRenderLayer@@AAVCEngineSubPrimitiveChain@@@Z`.

**Class tables before and after**, slot by slot and in length against Fable.exe:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x0129A054 `CPixelShader` | 3 | 3 slots, 1 unnamed | right | 0x00B33AE0 0x00B33B50 0x00B38870 0x00B38CC0 0x00B38D10 |
| 0x012A1308 `CEnginePrimitiveOcclusionGroupManager` | 13 | 13 slots, 1 wrong, 2 unnamed | right | 0x00B33AE0 0x00B33B50 0x00B38870 0x00B38CC0 0x00B38D10 |
| 0x012A1348 `CEnginePrimitiveRenderer{for `CEngineComponent'}` | 13 | 13 slots, 5 wrong, 1 unnamed | right | 0x00B33AE0 0x00B33B50 0x00B38870 0x00B38CC0 0x00B38D10 |
| 0x012A1B3C `CEngineResourceManager{for `CEngineComponent'}` | 13 | 13 slots, 5 wrong | right | 0x00B3CB30 |

0x00B33AE0 and the thin rows of 0x00B33B50 that had another object at HEAD hold these tables because they include the constructor's file now. 9 more tables have every slot right, as at HEAD.

**Effect, measured on the objects before and after** (every section except debug data):

- No row's own function changes a byte. Names change in 0x00BACC50, 0x00B38870, 0x00B38CC0, 0x00B3E340, 0x00B3E390 and 0x00B3EA70.
- 0x00B33AE0 and 0x00B98B10 have the objects of 0x00B33B50 and 0x00B9C130 now; their functions are the same bytes and names there.
- 0x00B33B50 (and the four thin rows of it): the table of `CEngineComponent` in `CEnginePrimitiveRenderer` changes in six slots, that of `CEnginePrimitiveOcclusionGroupManager` in two, that of `CPixelShader` in one. The deleting destructor of the occlusion group manager calls the base class's destructor. The copy of 0x00B33520 leaves. The vector's functions that destroy managers get shorter, because they call 0x00B38930 instead of holding it.
- 0x00B3CB30: the table of `CEngineComponent` in `CEngineResourceManager` changes in five slots; the two vector functions and the wrapper of `__uninitialized_fill_n` get the lengths of Fable.exe's form.
- 0x00BACC50: the functions of the local models leave, those of the shared classes come.

**One function, one definition.** 0x00B33B50 defines `AddPrimitiveManager` as an ordinary function in front of the constructor, as Fable.exe has the two. Its home 0x00B33AE0 was a file of its own, so a link of both would have reported the function twice. 0x00B33AE0 includes the constructor's file now. 0x00B33B50 reads the global 0x01436E84 by its landed name `NEngineInternal::GPPrimitiveTypeInfo`, which 0x00B33AE0 used already; before, it was `g_pEnginePrimitiveTypeInfo`.

**Records.** `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv`: 0x00B38CC0 gets its class, where the catalog said `_unattributed`. `DESCRIPTIVE.tsv`: the line of 0x00B3E390 with its old spelling goes. `LABELS.tsv` and `MANIFEST_RELABEL.tsv`: class and name of 0x00B38CC0; the other rows have theirs already.

**Comments.** The seven rows 0x00B38870, 0x00B38CC0, 0x00B3E340, 0x00B3E390, 0x00B3E920, 0x00B3EA70 and 0x00BACC50 have a new comment block; their `// Leaf:` line has the whole name.

**Tests.** No test changes. The test of 0x00BACC50 keeps its own small model of the function and its helper class; what it checks is the same.

## 2. Evidence

- Classes and slots: the class name in front of each table (RTTI) in Fable.exe, and the retail RTTI placement `ghidra_out/labels_rtti_port.tsv`, which names the functions above at their addresses. The names, access and types stand in Ego_r.pdb and in FableWin.pdb.
- 0x00B38CC0 is `sub ecx,268h ; jmp 0x00B38D10`: the `CEngineComponent` part lies at +0x268 of `CEnginePrimitiveRenderer`. Both PDBs have the thunk with this offset.
- 0x00B38870 has slot 0 of 0x012A1308 as its only place, and calls 0x00B38590 `~CEnginePrimitiveManagerOcclusionBase`.
- `std::__false_type`: the shared STLport header declares the tag in `std`. 344 landed instances of the two helper templates have this spelling; six had the other one, 0x00B3E390 among them.
- Checks before the gate, with the kit applied at e1b1e6835d: pre-check PASS; step 4: 14 of 14 rows; step 4c: 725 references, 0 BAD, 18 stand-in names as at HEAD; step 4d: 12 rows, 0 differ; step 6b: exit code 0, 0 clashes, 3 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 12 OK. Behaviour tests, `logs/kit_tests.log`: 12 rows, 0 not PASS.

## 3. Counts by list entry

- A's comparison of 24 December: the 11 wrong slots and the three slots without a home in the objects of 0x00B33B50, 0x00B38D10 and 0x00B3CB30 are closed. Line 57 of C5's `FOR_OTHERS.tsv` (0x00B38CC0) is closed.
- B's K_SCANINCL: 4 of its 12 rows are done here.

## 4. Not checked, and left out

- 0x00BABF70 calls 0x00B98B10 (at 0x00BAC062) under a made-up name, the constructor of `CEngineSubPrimitiveOcclusionTest`; no PDB has such a class. Another kit corrects that row.
- 0x00B3CB30 still holds its copies of the destructors 0x00A5EB70, 0x00A98640 and 0x00A986D0, whose homes are strong. It is so at HEAD.
- The other includers of the four headers do not set the new switches; their class tables are not looked at here.
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)
None left. The tool compares with the names at HEAD and prints 3 lines; in all of them the called function gets exactly this name in this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: the primitive renderer and the resource manager name their own functions in their class tables (C_ENGCOMP_1)`
- Body: `The class tables in the objects of the two constructors named the empty functions of CEngineComponent, so a linked program would have drawn nothing. The classes declare the functions that they override now. The deleting destructor and the thunk of the renderer, the vector functions of the texture pool list and RenderPrimitive of the occlusion group manager take their real names. No function changes a byte.`
