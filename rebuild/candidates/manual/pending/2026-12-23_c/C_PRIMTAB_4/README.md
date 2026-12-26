# C_PRIMTAB_4: shader constant layouts, primitive managers and stripifiers write whole class tables, 25 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

25 rows. 9 functions take another name; the others keep theirs and only call by better names. Shared headers: 11 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PRIMTAB_4.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00B29720 | `CEngineLayerRenderer::CEngineLayerRenderer(void *, void *, void *)` | `CEngineLayerRenderer::CEngineLayerRenderer(EEngineRenderLayer, ERenderRenderLayerFlags, unsigned long)` | FableWin.pdb, Ego_d.pdb |
| 0x00B29760 | `void * CEngineLayerRenderer_scalar_deleting_destructor(CEngineLayerRenderer *, int, uns...` | `void * CEngineLayerRenderer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00B3EB90 | `CShaderLayoutOwner_00b3eb90::~CShaderLayoutOwner_00b3eb90(void)` | `CEngineVSConstantLayoutRepeatedMesh::~CEngineVSConstantLayoutRepeatedMesh(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00BC67B0 | `void * CEnginePrimitiveGroupManager_scalar_deleting_destructor(CEnginePrimitiveGroupMan...` | `void * CEnginePrimitiveGroupManager::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDAF80 | `CShaderConstantRange::CShaderConstantRange(long, long)` | `CShaderConstantRange::CShaderConstantRange(long, unsigned long)` | FableWin.pdb, Ego_d.pdb |
| 0x00BDB060 | `void * CEngineVSConstantLayoutParticles_scalar_deleting_destructor(CEngineVSConstantLay...` | `void * CEngineVSConstantLayoutParticles::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDB220 | `void * CEngineVSConstantLayoutRepeatedMesh::ScalarDeletingDestructor(unsigned int)` | `void * CEngineVSConstantLayoutRepeatedMesh::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDB310 | `void * CEngineVSConstantLayoutLightsBones::ScalarDeletingDestructor(unsigned int)` | `void * CEngineVSConstantLayoutLightsBones::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00BDB5A0 | `void * CEngineVSConstantLayoutLights::ScalarDeletingDestructor(unsigned int)` | `void * CEngineVSConstantLayoutLights::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0098D710 | `CVertexShaderConstantLayout::~CVertexShaderConstantLayout(void)` | 0x00B3EB90, 0x00BDB060, 0x00BDB310, 0x00BDB5A0 |
| 0x00B29780 | `CEngineLayerRenderer::~CEngineLayerRenderer(void)` | 0x00B29760 |
| 0x00B38590 | `CEnginePrimitiveManagerOcclusionBase::~CEnginePrimitiveManagerOcclusionBase(void)` | 0x00BC67B0 |
| 0x00B59710 | `CEngineComponent::CEngineComponent(void)` | 0x00B59B60 |
| 0x00BDBB70 | `CEngineVSConstantLayoutBasic::CEngineVSConstantLayoutBasic(void)` | 0x00BDB080, 0x00BDB400 |

**Not a plain rename.** The layouts, the managers and the stripifiers had one slot in the small local classes where Fable.exe has two to thirteen, and the deleting destructors were hand-written functions with a made-up name. A call through a missing slot would read the bytes behind the table. The kit has 25 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122F84C | `CSurface` | 1 | - | - | 1 | 0 | 0x00B5BB00 |
| 0x0129A030 | `CShaderBase` | 3 | - | - | 3 | 0 | 0x00B5BB00 |
| 0x0129A04C | `CShaderConstantRange` | 1 | 1, 2 | 0, 1 | 1 | 0 | 12 rows |
| 0x0129A054 | `CPixelShader` | 3 | - | - | 3 | 0 | 0x00B5BB00 |
| 0x0129B3D0 | `CVertexShader` | 3 | - | - | 3 | 0 | 0x00B5BB00 |
| 0x012A0F04 | `CEngineLayerRenderer` | 2 | 1 | 0, 1 | 2 | 0 | 0x00B29720 0x00B29760 0x00B29780 |
| 0x012A2588 | `CEngineLocalDetailGenerator` | 13 | 1 | 1 | 13 | 0 | 0x00B59B60 |
| 0x012A25CC | `CEngineScreenEffectColourFilter` | 13 | 1 | 0 | 13 | 0 | 0x00B5BB00 |
| 0x012A3310 | `CTriangleStripifierBase` | 2 | 1 | 0 | 2 | 0 | 0x00B7A880 0x00B7A8B0 0x00B7ADD0 0x00B7AE00 |
| 0x012A331C | `CTriangleStripifier2` | 2 | 1 | 0 | 2 | 0 | 0x00B7A880 0x00B7A8B0 0x00B7ADD0 0x00B7AE00 |
| 0x012A65D4 | `CEnginePrimitiveChangerManager` | 13 | 1 | 0 | 13 | 0 | 0x00BC5570 0x00BC5E10 |
| 0x012A66AC | `CEnginePrimitiveGroupManager` | 13 | 1 | 1 | 13 | 0 | 0x00BC61F0 0x00BC67B0 |
| 0x012A7CC8 | `CEngineVSConstantLayoutParticles` | 2 | 1 | 1 | 2 | 0 | 0x00BDAFF0 0x00BDB060 |
| 0x012A7CE4 | `CEngineVSConstantLayoutRepeatedMesh` | 2 | 1 | 1 | 2 | 0 | 0x00B3EB90 0x00BDB080 0x00BDB220 |
| 0x012A7D04 | `CEngineVSConstantLayoutLightsBones` | 2 | 1 | 1 | 2 | 0 | 0x00BDB260 0x00BDB310 |
| 0x012A7D24 | `CEngineVSConstantLayoutLights` | 2 | 1 | 1 | 2 | 0 | 0x00BDB400 0x00BDB5A0 |

**Renamed homes.** 8 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00BDB060 | `?CEngineVSConstantLayoutParticles_scalar_deleting_destructor@@YIPAXPAUCEngineVSConstantLayoutParticles@@HI@Z` | `??_GCEngineVSConstantLayoutParticles@@UAEPAXI@Z` |
| 0x00BDB220 | `?ScalarDeletingDestructor@CEngineVSConstantLayoutRepeatedMesh@@QAEPAXI@Z` | `??_GCEngineVSConstantLayoutRepeatedMesh@@UAEPAXI@Z` |
| 0x00BDB310 | `?ScalarDeletingDestructor@CEngineVSConstantLayoutLightsBones@@QAEPAXI@Z` | `??_GCEngineVSConstantLayoutLightsBones@@UAEPAXI@Z` |
| 0x00BDB5A0 | `?ScalarDeletingDestructor@CEngineVSConstantLayoutLights@@QAEPAXI@Z` | `??_GCEngineVSConstantLayoutLights@@UAEPAXI@Z` |
| 0x00B3EB90 | `??1CShaderLayoutOwner_00b3eb90@@QAE@XZ` | `??1CEngineVSConstantLayoutRepeatedMesh@@UAE@XZ` |
| 0x00BC67B0 | `?CEnginePrimitiveGroupManager_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveGroupManager@@HI@Z` | `??_GCEnginePrimitiveGroupManager@@UAEPAXI@Z` |
| 0x00B29760 | `?CEngineLayerRenderer_scalar_deleting_destructor@@YIPAXPAVCEngineLayerRenderer@@HI@Z` | `??_GCEngineLayerRenderer@@UAEPAXI@Z` |
| 0x00B29720 | `??0CEngineLayerRenderer@@QAE@PAX00@Z` | `??0CEngineLayerRenderer@@QAE@W4EEngineRenderLayer@@W4ERenderRenderLayerFlags@@K@Z` |

**Deleting destructors.** 6 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x00B29760 0x00BC67B0 0x00BDB060 0x00BDB220 0x00BDB310 0x00BDB5A0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00987D50 | CShaderConstantRange | none |
| 0x00B29720 | CBaseClassNonCopyable CEngineLayerRenderer CEngineLayerRendererBase CRenderItemVector | none |
| 0x00B29760 | CEngineLayerRenderer | none |
| 0x00B29780 | CBaseClassNonCopyable CEngineLayerRenderer | none |
| 0x00B3EB90 | CLayoutBase CLayoutEntry CShaderLayoutOwner_00b3eb90 | none |
| 0x00B59B60 | CEngineBaseGenerator CEngineLocalDetailGenerator CRetailArray CRuntimeFadeDistanceModiferTableEntry | none |
| 0x00B5BB00 | CEngineScreenEffectColourFilter | none |
| 0x00B7A880 | CBaseClassNonCopyable CTriangleStripifierBase | none |
| 0x00B7ADD0 | CBaseClassNonCopyable CTriangleStripifier2 | none |
| 0x00BC5570 | CCharString CEnginePrimitiveChangerManager CEnginePrimitiveManager | none |
| 0x00BC61F0 | CEnginePrimitiveGroupManager CEnginePrimitiveManagerOcclusionBase | none |
| 0x00BC67B0 | CEnginePrimitiveGroupManager | none |
| 0x00BDAF80 | CShaderConstantRange CShaderConstantRangeBase | none |
| 0x00BDAFF0 | CEngineVSConstantLayoutLights CEngineVSConstantLayoutParticles CShaderConstantRange | none |
| 0x00BDB060 | CEngineVSConstantLayoutParticles | none |
| 0x00BDB080 | CEngineVSConstantLayoutRepeatedMesh CShaderConstantRange CVertexShaderConstantLayout | none |
| 0x00BDB220 | CEngineVSConstantLayoutRepeatedMesh | none |
| 0x00BDB260 | CEngineVSConstantLayoutLights CEngineVSConstantLayoutLightsBones CShaderConstantRange | none |
| 0x00BDB310 | CEngineVSConstantLayoutLightsBones | none |
| 0x00BDB400 | CEngineVSConstantLayoutLights CShaderConstantRange CVertexShaderConstantLayout | none |
| 0x00BDB5A0 | CEngineVSConstantLayoutLights | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CEngineLocalDetailGenerator.h | FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_MEMBERS | the destructor, the overrides of slots 1 and 3 and the members that the constructor sets, with the names of both PDBs; no layout change | 0x00B59B60 |
| engine/CEnginePrimitiveChangerManager.h | FABLE_RETAIL_CENGINEPRIMITIVECHANGERMANAGER_IMPLICIT_DTOR | the destructor is left to the compiler, as the type records of the PDBs have it | 0x00BC5570 |
| engine/CEnginePrimitiveGroupManager.h | FABLE_RETAIL_CENGINEPRIMITIVEGROUPMANAGER_IMPLICIT_DTOR | the destructor is left to the compiler, as the type records of the PDBs have it | 0x00BC61F0 |
| engine/CEnginePrimitiveManagerOcclusionBase.h | FABLE_RETAIL_CENGINEPRIMITIVEMANAGEROCCLUSIONBASE_IMPLICIT_DTOR | the destructor is left to the compiler, as the type records of the PDBs have it | none by itself: another switch or header sets it |
| engine/CEngineVSConstantLayoutBasic.h | FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES | the class on the direct base that its type descriptor in Fable.exe names, with the destructor left to the compiler | 0x00BDAFF0 0x00BDB080 0x00BDB260 0x00BDB400 |
| engine/CEngineVSConstantLayoutLights.h | FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES | the class on the direct base that its type descriptor in Fable.exe names, with the destructor left to the compiler | 0x00BDAFF0 0x00BDB080 0x00BDB260 0x00BDB400 |
| engine/CEngineVSConstantLayoutLightsBones.h | FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES | the class on the direct base that its type descriptor in Fable.exe names, with the destructor left to the compiler | 0x00BDAFF0 0x00BDB080 0x00BDB260 0x00BDB400 |
| engine/CEngineVSConstantLayoutParticles.h | FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES | the class on the direct base that its type descriptor in Fable.exe names, with the destructor left to the compiler | 0x00BDAFF0 0x00BDB080 0x00BDB260 0x00BDB400 |
| engine/CEngineVSConstantLayoutRepeatedMesh.h | FABLE_RETAIL_CENGINEVSCONSTANTLAYOUT_BASES | the class on the direct base that its type descriptor in Fable.exe names, with the destructor left to the compiler | 0x00BDAFF0 0x00BDB080 0x00BDB260 0x00BDB400 |
| engine/CShaderConstantRange.h | FABLE_RETAIL_CSHADERCONSTANTRANGE_CTORS_INLINE | both constructors with their bodies in the class, and the implicit assignment; the layouts expand them | 0x00987D50 0x00BDAF80 0x00BDAFF0 0x00BDB080 0x00BDB260 0x00BDB400 |
| engine/CVertexShaderConstantLayout.h | FABLE_RETAIL_CVERTEXSHADERCONSTANTLAYOUT_SETTERS_INLINE | the bodies of the setters that the derived constructors expand | 0x00BDAFF0 0x00BDB080 0x00BDB260 0x00BDB400 |

**The class of the layouts.** 0x00B3EB90 was the destructor of a made-up class `CShaderLayoutOwner_00b3eb90`. It is `~CEngineVSConstantLayoutRepeatedMesh`: the deleting destructor in slot 0 of table 0x012A7CE4, 0x00BDB220, calls it. The layouts have the bases of their type descriptors: Particles and LightsBones stand on Lights, RepeatedMesh and Lights on Basic.

**Constructors of `CShaderConstantRange`.** 0x00987D50 and 0x00BDAF80 are functions of the class body. FableWin.pdb has the first in engine_vs_layout_repeated_mesh.obj and the second in engine_vs_layout_particles.obj, Fable.exe has them expanded in the constructors of the layouts. The first stands in 0x00BDB080 (from 0x00BDB094) and in 0x0098D490 (from 0x0098D49E, once per member). The second has four users in four object files: 0x00BDAFF0 (constants 0x26 and 0x3A), 0x00BDB080 (temporaries at 0x00BDB10B with 0x33 and 0x10, at 0x00BDB13D with 0x43 and 0x10, at 0x00BDB16F with 0x13 and 0x10), 0x00BDB260 (0x26 and 0x36) and 0x00BDB400 (0xF and 3). 0x00BDAF80 wrote the table 0x0129A04C with a second slot that Fable.exe does not have; it had a made-up base and members `m_first` and `m_count` in place of `Offset` and `Count`.

**A constructor that Ego_r.pdb does not have.** The name of the constructor 0x00B29720 of `CEngineLayerRenderer` stands in FableWin.pdb and in Ego_d.pdb, in the same spelling. Nothing in Fable.exe calls it: `CEngine::Initialise` 0x00B26360 stores the class table 0x012A0F04 34 times with the constructor expanded, first at 0x00B26A51; the only other places are the constructor itself and the destructor 0x00B29780. engine/CEngineLayerRenderer.h has its body in the class already. FableWin.pdb has it in Engine.obj, the object file of `CEngine::Initialise`, with `operator<<` and the destructor, while the written functions of the class (`Render`, `AddComponent`) stand in Engine_Layer_Renderer.obj; that proves that it is written in the class. This proof of the object file rests on one PDB, FableWin.pdb. The row is no thin row of 0x00B26360, because the object of 0x00B26360 has two unused copies that differ from Fable.exe, `CDefinitionManager::GetDef<CEngineDef>` (home 0x00430096) and `CDefinitionManager::GetDef<CEnvironmentDef>` (home 0x00451354); they stand there at HEAD and are open work. The row uses that body, and one small helper of ours makes the compiler write the copy. At HEAD the row had a made-up form with three `void*` parameters.

**The destructor of the layer renderer.** The deleting destructor 0x00B29760 calls the destructor 0x00B29780. In the file of the destructor the compiler expanded it (54 bytes, Fable.exe has 30), so that copy would differ from the home. The destructor stands under `auto_inline(off)` there, and the copy is equal.

**0x00B7A880 and 0x00B7ADD0, the default constructors of `CTriangleStripifierBase` and `CTriangleStripifier2`.** Ego_r.pdb and FableWin.pdb mark both as made by the compiler. `CEngineWaterRenderer::BuildConstantBuffers` 0x00B6EDF0 makes a `CTriangleStripifier2` and has the constructor expanded (0x00B6F668 to 0x00B6F680); its object writes both functions and both class tables. FableWin.pdb has the two constructors in Engine_Landscape_Background_Patch.obj, the object of another user. The two rows are thin rows of the file of 0x00B6EDF0, which does not change. At HEAD they were written out as strong functions on local classes, beside the copies in the object of 0x00B6EDF0.

**Rows that join without a change of their own.** They are landed thin rows; their compiled text changes because the file that they include changes. Their own text, names and tests stay.

| Row | Joined through the text of |
|---|---|
| 0x0098C390 | 0x00987D50 |
| 0x00B7A8B0 | 0x00B7A880 |
| 0x00B7AE00 | 0x00B7ADD0 |
| 0x00BC5E10 | 0x00BC5570 |

**Tests.** No test changes. Every row's test was run with the new text and passes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00B29720, 0x00B29780, 0x00B59B60, 0x00B5BB00, 0x00B7A880, 0x00B7A8B0, 0x00B7ADD0, 0x00B7AE00, 0x00BC5570, 0x00BC5E10, 0x00BC61F0, 0x00BDAF80, 0x00BDAFF0, 0x00BDB080, 0x00BDB260, 0x00BDB400.
- Slot names against the homes: all 140 slots of the 16 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 25 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0098D710: 0x00BDBF20; 0x00B38590: 0x00BEDA90.
The class tables of the particle components CPSCAttractor 0x012A04AC, CPSCLight 0x012A0624, CPSCSpline 0x012A0934 and CPSCSplineBase 0x012A0B14 (rows 0x00B18020, 0x00B1A640, 0x00B1B350, 0x00B21530) and of CCompositeSurfaceCache 0x012A116C (0x00B2C400, 0x00B2EE00) are still short; they follow in a kit of their own.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 25.
- Behaviour tests (`logs/kit_tests.log`): 25 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 25 rows pass, 0 stop.
- Call targets (step 4c): C_PRIMTAB_4: 103 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PRIMTAB_4: 25 rows read, 1 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 25 row objects, 0 clashes; 19 new self names, 26 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 2: both are the call of the deleting destructor 0x00BDB220 to 0x00B3EB90 under its new name, in the objects of 0x00B3EB90 and 0x00BDB080; the kit itself gives the home that name.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PRIMTAB_4 renamed homes 16 call sites 4, groups to look at 2: 0x00B33B50 calls the constructors 0x00BC5570 and 0x00BC61F0 and has no census entry. Its HEAD text was compiled and calls both by the names that the kit has
- Local classes (`local_models.py`): 21 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 222 names, 0 wrong.
- Header text (`hdreq.py`): 11 edited headers, 625 including rows; the text after the preprocessor changes in 0 rows outside the kit.
- The rows built are the rows claimed: 25 (21 with new text, 4 that join).
- The objects of 0x00B7A8B0 and 0x00B7AE00, which reach 0x00B6EDF0 through two files, were read: both constructors and both deleting destructors are equal to Fable.exe.
- Members against the PDBs: one class with names left out, `CEngineLocalDetailGenerator`: Fable.exe has 12 bytes at +0x18 where Ego_r.pdb has 0x40 bytes of members (`DisplacementTable` to `OldCameraPos`); the header leaves them unnamed.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 12 homes, 0x00987D50, 0x00B29720, 0x00B29760, 0x00B3EB90, 0x00B7A880, 0x00B7ADD0, 0x00BC67B0, 0x00BDAF80, 0x00BDB060, 0x00BDB220, 0x00BDB310, 0x00BDB5A0, go from strong to pick-any: 6 deleting destructors, 6 with the reason in HOME_CHANGE.tsv (0x00987D50, 0x00B29720, 0x00B3EB90, 0x00B7A880, 0x00B7ADD0, 0x00BDAF80).
- Full gate, all steps, on this stage: GATES_PASS on 51fde49450 (`logs/land_check.log`).

## Landing

- Queue subject: land: shader constant layouts, primitive managers and stripifiers write whole class tables, 25 rows
- Body: The constructors and deleting destructors of the vertex shader constant layouts, two primitive managers, the layer renderer, the local detail generator and the triangle stripifiers stand on the shared headers, and the class tables they write have all slots of Fable.exe.
