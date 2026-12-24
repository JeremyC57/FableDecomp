# C_TREEFILER_1: the engine's tree filer, and the destructors of the sprite and weapon trail managers

Account C kit (builder CB3). 9 rows and 4 shared headers; no compiler flag changes. Built with `respell_batch.py prep / build` (`--model`, `--hand`, `--headers`) at b3a589b264, gated at e5e988fb48.

**1. The homes 0x00BCBEA0 and 0x00BCD7C0 go from strong to pick-any** (`HOME_CHANGE.tsv`). The original compiler wrote these two destructors, and a function that the compiler writes is a pick-any function. The four conditions of `EXTRA_RULES.md` (2026-12-19) hold for both:

- The type records of Ego_r.pdb and of FableWin.pdb both flag the destructor as compiler-generated (attribute 107).
- The bytes in Fable.exe store no class table of the class itself. The three tables that they store belong to a member and to bases of members: 0x012A69DC `CEngineDynamic3DResourceManager<...>`, 0x0129B3D0 `CVertexShader`, 0x0129A030 `CShaderBase`.
- The implicit form gives the bytes (58) and the calls of Fable.exe.
- The name is a PDB name, in FableWin.pdb only (one PDB).

**2. 0x00BF3160 stays a strong function**: both PDBs flag `~CEngineTreeFilerBase` as written by hand.

**3. The name `Uninitialise` for 0x00BF3140 rests on body and order only.** Nothing in Fable.exe calls the function. Its body frees `BaseNode` through `DeleteTree` and clears it. It stands before the destructor 0x00BF3160, which has the same body, and before `Initialise` 0x00BF3180; Ego_r.pdb has the same order: `Uninitialise`, `~CEngineTreeFilerBase`, `Initialise`. The name itself stands in both PDBs, so it takes no line in `descriptive_names.tsv`.

**4. Two constructor rows, 0x00BCA770 and 0x00BCC5F0, are in the kit for the class tables in their objects.** Each had its own copies of the classes `CShaderBase`, `CVertexShader` and `CVertexShaderData`. The class tables that the compiler wrote from them were wrong: `CShaderBase` had two of its three virtual functions, and `CVertexShader` named an override of `GetDebugName` that Fable.exe does not have. A thin row takes over the whole object, so the two deleting destructors would have brought these tables into two new objects, and gate step 6 stops there. The cure: both rows include `engine/CVertexShader.h` with the existing switches `FABLE_RETAIL_CVERTEXSHADER` (the class as Fable.exe has it) and `FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE` (no override of `GetDebugName`), and their own three classes are gone. Both functions keep their bytes and calls, and every class table in the two objects now agrees with Fable.exe.

**5. Eleven more rows stand in `OWNERS.tsv` without an edit**, because they include one of the four headers: 0x00B33B50, 0x00B360D0, 0x00B38D10, 0x00BBE090, 0x00BCA6B0, 0x00BCA8B0, 0x00BCA910, 0x00BCA950, 0x00BCB800, 0x00BCC320, 0x00BCC7C0. The switches are off in them, and their objects are the same as at HEAD.

## 1. What changes, and why

**Problem.** 0x00BF3140 and 0x00BF3160 had generated link-only names (`ReleaseAndFreeBuffer_<address>`), because no evidence for them was known. 0x00BF29E0 had a made-up parameter type. The destructors of the two trail managers had made-up class names, and so had the deleting destructors that call them.

| Row | Name at HEAD | Name now | PDB | Bytes |
|---|---|---|---|---|
| 0x00BF29E0 | `?DeleteTree@CEngineTreeFilerBase@@QAEXPAUSTreeNode_00bf29e0@@@Z` | `?DeleteTree@CEngineTreeFilerBase@@AAEXPAUCNodeHeader@1@@Z` | Ego_r, FableWin | 46 |
| 0x00BF3140 | `?ReleaseAndFreeBuffer_00bf3140@@YIXPAUCActiveFile@@@Z` | `?Uninitialise@CEngineTreeFilerBase@@QAEXXZ` | Ego_r, FableWin | 23 |
| 0x00BF3160 | `?ReleaseAndFreeBuffer_00bf3160@@YIXPAUCActiveFile@@@Z` | `??1CEngineTreeFilerBase@@QAE@XZ` | Ego_r, FableWin | 23 |
| 0x00BCBEA0 | `??1CEnginePrimitiveManagerTrailsBase_00bcbea0@@UAE@XZ` | `??1CEnginePrimitiveManagerSpriteTrails@@UAE@XZ` | FableWin | 58 |
| 0x00BCBE80 | `?CEnginePrimitiveManagerSpriteTrails_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerSpriteTrails@@HI@Z` | `??_GCEnginePrimitiveManagerSpriteTrails@@UAEPAXI@Z` | Ego_r (FableWin has the `??_E` form) | 30 |
| 0x00BCD7C0 | `??1CEnginePrimitiveManagerTrailsBase_00bcd7c0@@UAE@XZ` | `??1CEnginePrimitiveManagerWeaponTrails@@UAE@XZ` | FableWin | 58 |
| 0x00BCD7A0 | `?CEnginePrimitiveManagerWeaponTrails_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerWeaponTrails@@HI@Z` | `??_GCEnginePrimitiveManagerWeaponTrails@@UAEPAXI@Z` | FableWin (Ego_d has the `??_E` form) | 30 |

**The three tree filer rows** are member functions on `engine/CEngineTreeFiler.h` now, in place of free functions over a class of their own.

**0x00BCBE80 and 0x00BCD7A0 are thin rows now.** Each includes its class's constructor row (0x00BCA770 and 0x00BCC5F0), whose object holds the compiler's deleting destructor together with the class table. The two constructor rows change only as point 4 on top says.

**0x00BCBEA0 and 0x00BCD7C0** come from the class's own header. Their members are expanded in place, as in Fable.exe: the vertex buffer pool with its tree filer, and the vertex shader. Two helper functions in an anonymous namespace make VC7.1 write the implicit destructor:

- `ExpandOne`, compiled first, makes the compiler write the destructor with the members' destructors expanded.
- `DestroyOne`, compiled without inlining, needs the destructor as a function of its own.
- With the second helper alone, the members' destructors stay calls, and the bytes differ from Fable.exe. Both helpers are scaffolding, not retail, are never called, and say so in their comment.

**Four shared headers get one switch each, off by default.** With the switch off, every including row compiles the text it had.

| Header | Switch | What it does | Used by |
|---|---|---|---|
| `engine/CEngineTreeFiler.h` | `FABLE_RETAIL_CENGINETREEFILER_UNINITIALISE` | declares the destructor, `Uninitialise` and the private `DeleteTree` of the base class (both PDBs) | the three tree filer rows, 0x00BCBEA0, 0x00BCD7C0 |
| `engine/CEngineVertexBufferPool.h` | `FABLE_RETAIL_CENGINEVERTEXBUFFERPOOL_DTOR` | gives the pool's base class its empty destructor (FableWin.pdb; written by hand in both PDBs' flags), which Fable.exe has expanded | 0x00BCBEA0, 0x00BCD7C0 |
| `engine/CEnginePrimitiveManagerSpriteTrails.h` | `FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSPRITETRAILS_IMPLICIT_DTOR` | leaves the destructor to the compiler | 0x00BCBEA0 |
| `engine/CEnginePrimitiveManagerWeaponTrails.h` | `FABLE_RETAIL_CENGINEPRIMITIVEMANAGERWEAPONTRAILS_IMPLICIT_DTOR` | leaves the destructor to the compiler | 0x00BCD7C0 |

**Effect, measured on the objects before and after** (every section except debug data):

- The eleven rows of point 5: no difference.
- 0x00BF29E0, 0x00BF3140, 0x00BF3160: one function each, same bytes, new name.
- 0x00BCBE80, 0x00BCD7A0: their old function leaves; they hold what the constructor's object holds.
- 0x00BCA770, 0x00BCC5F0: the class tables of `CShaderBase` (12 bytes in place of 8) and `CVertexShader` are those of Fable.exe. The copies of `~CShaderBase`, its deleting destructor and `CVertexShader::operator=` keep their bytes and take the access and return type of the shared header. `CVertexShaderData` has its real functions `AddReference`, `CountReferences` and `Release`.
- 0x00BCBEA0, 0x00BCD7C0: the destructor has the same bytes and its new name. The two shader tables have 12 bytes in place of 4, the table of the buffer manager has its template name, and the two helper functions come in.

**Records.** `RENAME.tsv`, `SELF_SYMBOLS.tsv` and the binding lines of the callers: the new names. `DESCRIPTIVE.tsv` removes the lines of 0x00BF3140 and 0x00BF3160 from `descriptive_names.tsv`: both names are PDB names now. `CATALOG_EDITS.tsv` and `ORACLE_EDITS.tsv` give four rows (0x00BCBEA0, 0x00BCD7C0, 0x00BF3140, 0x00BF3160) their real class in the catalog and in the candidate list, where a made-up class stood.

**Comments.** The seven renamed rows have a `// Leaf:` comment with the new name.

## 2. Evidence

- **0x00BF3160**: Fable.exe calls it from 0x00BCBEAD (in 0x00BCBEA0), 0x00BCD7CD (in 0x00BCD7C0), 0x00BC9D70, 0x00BCA139 (in 0x00BCA130) and 0x00BCA6A9 (in 0x00BCA6A0); the last three functions have no row. 0x00BCBEA0 passes `this` + 0x24. Ego_r.pdb has the pool at +0x14 there and in the pool `ResourceMappingTree` at +0x10, a `CEngineTreeFiler<CListHeader>` on this base class. 0x00BC9D70 only jumps to it and stands beside 0x00BC9D60, which only calls the base's constructor 0x00BF2880.
- **0x00BCBEA0**: its only caller is 0x00BCBE80, slot 0 of the class table 0x012A6A10 with the RTTI name `CEnginePrimitiveManagerSpriteTrails`.
- **0x00BCD7C0**: its only caller is 0x00BCD7A0, slot 0 of the class table 0x012A6AEC with the RTTI name `CEnginePrimitiveManagerWeaponTrails`.
- **0x00BF29E0**: calls itself, and is called by the two functions above it in the table and by `Initialise` 0x00BF3180, whose row had this PDB name already.
- **Bytes and calls**: every function of the kit equals Fable.exe at its address, call targets included.
- Checks before the gate, with the kit applied at 767bd1c9fe: pre-check PASS; step 4: 22 of 22 rows; step 4c: 636 references, 0 BAD, 6 stand-in names as at HEAD; step 4d: 20 rows, 0 differ; step 6b: exit code 0, 0 clashes, 13 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Class tables, gate step 6: 18 OK, 2 BETTER. Behaviour tests, `logs/kit_tests.log`: 20 rows, 0 not PASS.

## 3. Counts by list entry

- The kit closes 1 line of the list of names without a landed function: the call of 0x00BCBEA0 in a copy in the object of 0x00BCA770.

## 4. Not checked, and left out

- 0x00BC9D60 needs no edit and is not in the kit.
- 0x00BC9D70, 0x00BCA130 and 0x00BCA6A0 have no row; none is added here.
- **`CShaderBase`**: the two constructor rows spell the destructor and the deleting destructor of this class `UAE` (public), as `engine/CShaderBase.h` and the landed function 0x00987D10 do. Ego_r.pdb, FableWin.pdb and Ego_d.pdb have them protected (`MAE`). The kit keeps one name for the address; the header and the landed name are open work.
- The order of functions in a linked image was not looked at.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

4 in 3 rows, open work. The bytes of the copy equal Fable.exe; the name it calls is defined by no landed row. Two more at HEAD, in 0x00BCA770 and 0x00BCC5F0, are settled: 0x00BCBEA0 and 0x00BCD7C0 take the names that they call.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x00B33B50 | `??_GCEnginePrimitiveOcclusionGroupManager@@UAEPAXI@Z` | `??1CEnginePrimitiveOcclusionGroupManager@@UAE@XZ` | 0x00B38590 `??1CEnginePrimitiveManagerOcclusionBase@@UAE@XZ` | yes |
| 0x00B38D10 | `??_GCEnginePrimitiveOcclusionGroupManager@@UAEPAXI@Z` | `??1CEnginePrimitiveOcclusionGroupManager@@UAE@XZ` | 0x00B38590 `??1CEnginePrimitiveManagerOcclusionBase@@UAE@XZ` | yes |
| 0x00BCA6B0 | `??_GCEngineSubPrimitiveBase@@UAEPAXI@Z` | `??1CEngineSubPrimitiveBase@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` | yes |
| 0x00BCA6B0 | `??_GCEngineSubPrimitiveSpriteTrail@@UAEPAXI@Z` | `??1CEngineSubPrimitiveSpriteTrail@@UAE@XZ` | 0x0099A300 `??1CBaseClassNonCopyable@@MAE@XZ` | yes |

## Copies that differ from their landed function at HEAD already

The kit changes none of these 4 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 4 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CEnginePrimitiveRenderer@@UAE@XZ` | 0x00B33520 | 2: 0x00B33B50 0x00B38D10 | 0x00B33B50 0x00B38D10 |
| `?_M_insert_overflow@?$vector@V?$CCountedPointer@VCEnginePrimitiveManager@@@@V?$allocator@V?$CCountedPointer@VCEnginePrimitiveManager@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCEnginePrimitiveManager@@@@ABV3@ABU__false_type@2@I_N@Z` | 0x00B38BB0 | 2: 0x00B33B50 0x00B38D10 | 0x00B33B50 0x00B38D10 |

## Landing
- Queue subject: `land: the engine's tree filer and the trail managers' destructors under their PDB names (C_TREEFILER_1)`
- Body: `The tree filer's destructor and Uninitialise had generated names, and the destructors of the sprite and weapon trail managers had made-up class names. Callers, class tables and both PDBs name them. The two deleting destructors include their constructors now, and the constructors use the shared shader class, which gives them the class tables of Fable.exe. The homes 0x00BCBEA0 0x00BCD7C0 go from strong to pick-any, because the original compiler wrote them. No function changes a byte.`
