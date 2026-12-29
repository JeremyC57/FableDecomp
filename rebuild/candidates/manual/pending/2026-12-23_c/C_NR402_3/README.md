# C_NR402_3: 54 engine rows on the shared classes, with the NEngineInternal pointers under their PDB names

Account C link-first kit, 54 rows, small switches in 15 shared headers. No function of these rows changes its bytes. Drafts of the combined order (lane 1).

**On top.**

- **Five rows came in after the first check:** 0x00B24500 and 0x00BAA870 (they used the old names of the pointers), 0x00B4ABB0 and 0x0122AD60 (they are parts of the file of 0x00B4AC10), 0x00BF5EA0 (its name changes with 0x00BF5FE0).
- **0x00B4AC10 names the constants of its unit.** The row defines seventeen named constants of this file (`ENGINE_2D_NEAR_Z_PLANE`, `ZBUFFER_PARTITION_2D_START` and so on). FableWin.pdb and Ego_r.pdb have all of them. They stand in the order of the PDB, and with them the compares and sums read the places that Fable.exe reads: 0x012A22AC to 0x012A22C4 and 0x0139A3AC to 0x0139A3D0. A plain 0.0 in the code gave the shared zero of the compiler at another place; that was the one difference at HEAD. The debug FableWin.exe compares with a plain zero there, so the name `ZBUFFER_PARTITION_2D_START` in that compare is our reading; the comment in the row says so.
- **0x0122AD60 has the name `_$E22` now, `_$E2` at HEAD.** The compiler numbers these functions in the order of the file, and the named constants come first. The code is the same 17 bytes.
- **0x00B4AC10, 0x00B4B720, 0x00B4ABB0 and 0x0122AD60 are one text.** The three others take in the file of 0x00B4AC10. `CEnginePrimitiveRenderer2D::AddPrimitiveManager` is a strong member there, as in Fable.exe, with no pick-any copy and no `auto_inline`. HEAD had a second text for 0x00B4ABB0 and a stand-in constructor for 0x0122AD60; both are gone.
- **0x00B806E0 `CalculateFadeOut` is not in the kit (open work).** It keeps HEAD's text. The kit would have changed the name of the pointer to the simulation manager and taken out two local classes. A row of a kit gets a line in self_symbols.tsv, and 0x00B806E0 has none at HEAD; with the line, step 6b stops: 0x00B812F0 0x00B814B0 0x00B81640 hold strong copies of this function, because it stands in the same file as theirs. The four rows need one text for that file.
- **Four landed rows outside the kit still use the old name `g_pEngineSimulationManager`:** 0x00B806E0 0x00B812F0 0x00B814B0 0x00B81640. The kit writes the names that the PDBs have for the pointers of `NEngineInternal` (0x01436E10 to 0x01436EAC), for `CRenderStateCaptureBlock::StateManager` 0x013CB508 and for the state tables of `CRenderStateManager`. Open work.
- **Two rows keep a private view of `CRenderStateManager` and a forced-inline helper:** 0x00BAD2E0 (four states: depth writing, alpha blending, alpha test, fog) and 0x00B76BC0 (alpha blending). Fable.exe tests the bookmark mask in the other operand order there (0x00BAD4A0 `test eax,esi`). The shared `SetRenderState` gives the first order, and the row differs. HEAD has the same helpers for all states of these rows.
- **No row of the kit declares a class or enum that a shared header defines** (localdefs.py). The last six rows that did (0x00B24690 0x00B33B50 0x00B40000 0x00BB6B50 0x00BDD2F0 0x00BFD290) read the shared headers now, with declarations behind new switches, and equal Fable.exe. Two classes without a shared header stay; the list is at the end.
- **engine/CEngineLandscapeMap.h is also changed by kit C_NTEXT_10.** 0x00BDD2F0 needs the entry of the palette complete and uses that kit's switch `FABLE_RETAIL_CENGINETEXTUREPALETTE_LOAD`; the header diff holds that kit's lines word for word. The kit that lands second leaves them out (OVERLAP.tsv).
- **21 rows keep a test that does not run the object of the row.** In these rows only names or copies of other functions changed; the function itself equals Fable.exe, as at HEAD. MODEL_TESTS.tsv lists them. Open work.
- **0x00BF5EA0 and 0x00BF5FE0 are `push_back` of `CArray`, not of the vector.** All three PDBs have `CArray<pair<C3DBoundingBox, CWaterPatchMesh*> >::push_back`; FableWin.pdb and Ego_d.pdb have the one for `CWaterPatchMesh*`. The render lists of `CEngineWaterRenderer` are CArrays. Both functions and the caller 0x00BF44A0 equal Fable.exe under these names. 0x00BF5FE0 and 0x00BF44A0 set the switch `FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31`, which forces the body of the vector into the member, as the landed 0x004D18E0 does; without it 0x00BF5FE0 is a jump of 5 bytes. 0x00BF5FE0 is pick-any now, strong at HEAD: it is a member of a class template and stands among the templates of Engine_Landscape_Patch.obj in FableWin.pdb (line in MAY_WANTED.tsv). No row of the kit has a descriptive name now.
- **0x00BF44A0 does not need the flag /d2inlT100.** The order planned it for this row. On the shared classes the row equals Fable.exe with the flags of HEAD, when `CEngineWaterRenderer::AddForegroundWaterPatchToRenderList` (a name of FableWin.pdb and Ego_d.pdb) is forced inline. HEAD had a forced-inline helper, a `noinline`, `auto_inline` and `inline_depth` here; these are gone.
- **Six pairs in the list of step 6b are the same at HEAD:** pick-any copies beside a strong home, the constructor of `CRenderTarget` in 0x00B87680 0x00B89A20, constructor and destructor of `CScopedShadersEnable` in 0x00BAA870 0x00BCB800.
- **Three unused copies outside the kit differ, as at HEAD:** the destructor of `CSurface` in 0x009F37E0 0x009F3DA0 0x009F4590 (38 bytes; the home 0x0041C9B0 has 11 and jumps to `CSurface::Uninitialise`, whose text stands expanded in these copies). Nothing refers to them. The list names them because 0x00B870A0 held this destructor as a strong function at HEAD and holds the usual pick-any copy now, which equals the home. An emulator run on the three copies gives the same result as the home, in 87 cases each (DIFFCOPY_OK.txt).
- **The thunk 0x00B38CC0 names, as at HEAD, the vector deleting destructor `??_E`** of `CEnginePrimitiveRenderer`, and Fable.exe goes to 0x00B38D10, the scalar one `??_G`. The compiler writes this thunk into four rows (0x00B33AE0 0x00B33B50 0x00B38870 0x00B38D10). The kit does not change these texts in this place; three of them have the code of HEAD.
- **Two class tables were not matched by the RTTI check:** the two of `CEnginePrimitiveRenderer` (0x012A1348, 0x012A1380), a class with two bases. retail.sh and step 6 compare them.
- **RESIDUAL_OK.tsv has four lines by hand,** for old names of 0x00B76BC0 that the text search of the gate finds in two landed files: 0x00A044B0 names the old `g_pRenderStateManager` in a comment, and 0x00B7F0F0 names `CEngineWaterRenderer::RenderBackground` in a comment. The objects of both files at HEAD hold none of these names.
- **25 rows set switches of shared headers that hold inline controls,** and HEAD does not set them there (`noinline`, `FABLE_FORCEINLINE`, `auto_inline` or a size mode in the text that the switch opens; read in the header text). Most of them are the switch of a class with such members. The full list is the table "Switches with inline controls". The rows with switches made for inlining only: 0x00B25C00 0x00B2E6C0 0x00B870A0 0x00B89140 0x00B89A20 (capture block; in 0x00B2E6C0 0x00B870A0 0x00B89A20 the switch only shows a plain inline body, so the table does not have it), 0x00B76BC0 0x00BCB800 (render manager helpers), 0x00BB8090 (state setters), 0x00B82330 (vector helpers out of line), 0x00BF44A0 0x00BF5FE0 (`push_back` of the vector expanded). No row gets a new inline control in its own text; 0x00B4AC10 0x00B87680 0x00BB8090 0x00BCFCB0 0x00BCFDE0 0x00BF44A0 lose some or all of theirs.
- **0x00B2E6C0 has one helper that is not in Fable.exe:** the template `DestroyObject`, with one instance. It makes the compiler write the destructor, which the class does not declare. HEAD has a plain function `DestroySurfaceCompositor` for this.
- **0x00B50C60 writes the byte `RenderEnabled` of its base through `_pad_0x08[0]`.** The shared class of `CEngineWeatherRenderer` has the base `CEngineComponent` as plain bytes. The branch with the real base does not have `MaximumWeatherParticlePercentage`, which the row needs too.
- **0x00BB8090 keeps the eight corners as `float corners[8][3]`,** as at HEAD. With `C3DVector` the row differs from Fable.exe: 6 bytes with a list of constructors, 3 bytes with assignments to the members, and with assignments of constructors the function grows to 1,606 bytes. A plain list does not compile (C2552).

## What was wrong

The rows declared classes for themselves: 227 classes and structures in the files of these rows at HEAD, 146 of them under the name of a shared header. 3 are left. Pointers, state tables and callees had made-up names (`CShaderBankStateBlock::Set` for `CEngineWeatherRenderer::SetEffectQuality`, `B_DoReset` for `CEngine::SmartRestoreComponentVideoMemory`, `g_renderStateDefault_01396f9c` for an entry of `CRenderStateManager::D3DPolyShadeModeTable`), so that callers and homes did not meet.

## What to read

- **New names of rows:** 0x00B50C60 `CEngineWeatherRenderer::SetEffectQuality` (was `CShaderBankStateBlock_Set`), 0x00B5A0B0 `CEngineScreenEffectColourFilter::SetEffectQuality`, 0x00B82330 `CEnginePrimitiveSimulationInfo::AddSimulation` with the real pointer type, 0x00B87680 `CEngineScreenEffectDisplacementRenderer::BeginDisplacementRendering`, 0x00B89140 and 0x00B89A20 `CEngineScreenEffectOutlineGlow::FinishOutlineRendering` and `BeginOutlineRendering`, 0x00B9DE90 `CEngineInternalPrimitiveStaticMesh::InitialiseSimulation`, 0x00BFD290 `CEngineWaterBackgroundSubPatch::TesselatePatch` (was `CWaterSubPatchMethods`), 0x00BF5EA0 and 0x00BF5FE0 (see above). All of them stand in at least two PDBs.
- **Cloth simulations:** 0x00B9DE90 0x00BCFCB0 0x00BCFDE0 and 0x00B82330 use `CIVCountedPointer`, `CCountedPointer` and the shared vector.
- **Screen effects:** 0x00B870A0 0x00B87680 0x00B89140 0x00B89A20 stand on the shared render target, surface, viewport and capture block.
- **Render states:** 0x00BB8090 and 0x00BCB800 use the setters of `CRenderStateManager` and `CRenderManager` only.
- **0x00B76BC0:** the body of `SetupBackgroundShaderConstantsAndFog` (home 0x00B7F0F0) stands in the text of the row, as at HEAD, with its two statics (0x01437888, 0x01437898, guard 0x014378A8). As a member that is expanded, the object would hold a second copy beside the strong home, and step 6b counts that as a clash. A comment in the row says so.

## Shared headers

14 of the 15 headers get declarations or getters behind switches that are off by default; no layout changes. The switch in engine/CEngineWaterRenderer.h gives the first parameter of `AddForegroundWaterPatchToRenderList` its form in FableWin.pdb and Ego_d.pdb (`CWaterPatchMesh * const`); without it the old line stays. engine/CEngineInternalPrimitiveWeatherMask.h makes the manager a friend of the primitive for 0x00BB6B50, because no PDB has a reader for its members. engine/CEnginePrimitiveManagerSprites.h has no new switch: it leaves out its include of engine/EEnginePrimitiveType.h when engine/CEnginePrimitiveEnums.h, which holds the same enum, was read before. 1,550 landed rows read these headers; with the switches off the text that the compiler sees is the same for all of them.

| header | switch | rows that set it |
|---|---|---|
| engine/CEngine.h | FABLE_RETAIL_CENGINE_SMARTRESTORECOMPONENTVIDEOMEMORY | 0x00B24500 0x00B24690 0x00B25D00 |
| engine/CEngine.h | FABLE_RETAIL_CENGINE_GETNEXTLOWERQUALITYSETTING | 0x00B24500 |
| engine/CEngineInternalPrimitiveWeatherMask.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEWEATHERMASK_FRIEND | 0x00BB6B50 |
| engine/CEngineLandscapeMap.h | FABLE_RETAIL_CENGINETEXTUREPALETTE_LOAD | 0x00BDD2F0 |
| engine/CEngineLandscapeMap.h | FABLE_RETAIL_CENGINELANDSCAPEMAP_CTOR | 0x00BDD2F0 |
| engine/CEngineLocalDetailGenerator.h | FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_UPDATELOADINGDISTANCE | 0x00B24690 |
| engine/CEnginePrimitiveManagerText.h | FABLE_RETAIL_CENGINEPRIMITIVEMANAGERTEXT_CTOR | 0x00B33B50 |
| engine/CEnginePrimitiveSimulationInfo.h | FABLE_RETAIL_CENGINEPRIMITIVESIMULATIONINFO_ADDSIMULATION | 0x00B82330 0x00B9DE90 0x00BCFCB0 0x00BCFDE0 |
| engine/CEngineResourceManager.h | FABLE_RETAIL_CENGINERESOURCEMANAGER_RESIZEHIRESTEXTUREMEMORY | 0x00B24690 |
| engine/CEngineScene.h | FABLE_RETAIL_CENGINESCENE_CTOR | 0x00B33B50 |
| engine/CEngineScreenEffectDisplacementRenderer.h | FABLE_RETAIL_CENGINESCREENEFFECTDISPLACEMENTRENDERER_BEGINDISPLACEMENTRENDERING | 0x00B87680 |
| engine/CEngineSimulationManager.h | FABLE_RETAIL_CENGINESIMULATIONMANAGER_ADDSIMULATIONINFO | 0x00B9DE90 0x00BCFCB0 0x00BCFDE0 |
| engine/CEngineSimulationManager.h | FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETWINDVECTORNOISE | 0x00B80AD0 |
| engine/CEngineSimulationManager.h | FABLE_RETAIL_CENGINESIMULATIONMANAGER_GETMAXIMUM | 0x00B806C0 0x00B806D0 |
| engine/CEngineWaterRenderer.h | FABLE_RETAIL_CENGINEWATERRENDERER_ADDFOREGROUNDWATERPATCH | 0x00BF44A0 |
| engine/CEngineWeatherRenderer.h | FABLE_RETAIL_CENGINEWEATHERRENDERER_SETEFFECTQUALITY | 0x00B24690 0x00B50C60 |
| engine/CEngineWorldMap.h | FABLE_RETAIL_CENGINEWORLDMAP_CLOSESTATICMAPFILE | 0x00B40000 |
| engine/CTesselationData.h | FABLE_RETAIL_CTESSELATIONDATA_POLYCOUNT_ACCESSORS | 0x00BFD290 |

### Switches with inline controls

New in the row against HEAD; `FABLE_RETAIL_` is left out in front.

| row | switches |
|---|---|
| 0x00B23F00 | CENGINEWATERRENDERER |
| 0x00B24690 | CCHARSTRING CENGINERESOURCEMANAGER CENGINEWATERRENDERER CSURFACE |
| 0x00B25C00 | CRENDERSTATECAPTUREBLOCK_INLINE |
| 0x00B40000 | CCHARSTRING CENGINEWATERRENDERER CENGINEWORLDMAP CWIDESTRING DEF_CLASS_BASE STATICBLOCKS_TEXTURE_HELPERS |
| 0x00B50C60 | DEF_CLASS_BASE |
| 0x00B5A0B0 | DEF_CLASS_BASE |
| 0x00B76BC0 | CENGINEWATERRENDERER CRENDERMANAGERCORE CRENDERMANAGERCORE_FORCEINLINE_HELPERS CVERTEXSHADER STLP_VECTOR_RESIZE_VALUE_DECL_ONLY |
| 0x00B80940 | C3DVECTOR CENGINECAMERA_CLIPSPHERE CENGINECAMERA_POSITION |
| 0x00B82330 | STLP_DESTROY_AUX_NOINLINE_FASTCALL STLP_FILL_FASTCALL STLP_FILL_NOINLINE STLP_PASS22_COPY_BACKWARD_FASTCALL STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_UNINITIALIZED_FILL_N_NOINLINE STLP_UNINIT_FILL_N_WRAPPER_EXPANSION_PASS27 STLP_VECTOR STLP_VECTOR_RESIZE_OUTOFLINE FABLE_STLP_OUTOFLINE_UNINIT_COPY FABLE_STLP_OUTOFLINE_UNINIT_FILL_N |
| 0x00B870A0 | CSURFACE CSURFACE_COPYFROMMEMORY |
| 0x00B87680 | CRENDERMANAGERCORE CRENDERSTATEMANAGER_COLOURWRITE4 CSURFACE CSURFACE_COPYFROMMEMORY |
| 0x00B89140 | CRENDERSTATECAPTUREBLOCK_INLINE CSURFACE CSURFACE_COPYFROMMEMORY |
| 0x00B89A20 | CRENDERMANAGERCORE CSURFACE CSURFACE_COPYFROMMEMORY |
| 0x00B8FD40 | CENGINEINTERNALPRIMITIVEBASE_ATTACHED DEF_CLASS_BASE |
| 0x00B9DE90 | CCOUNTEDPOINTER_CALLED_CTOR CENGINEINTERNALPRIMITIVEBASE_ATTACHED CENGINEINTERNALPRIMITIVEOCCLUSIONBASE CENGINEINTERNALPRIMITIVESTATICMESH CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_CONVERT CIVCOUNTEDPOINTER_RESET_ADOPT DEF_CLASS_BASE |
| 0x00BAD2E0 | C3DVECTOR CARRAY CENGINEINTERNALPRIMITIVEBASE_ATTACHED CENGINEINTERNALPRIMITIVEPARTICLEGROUP CENGINELIGHTINGMANAGER CENGINEPRIMITIVEMANAGERPARTICLESPRITEGROUP CENGINEPRIMITIVERENDERUTIL CENGINERESOURCEMANAGER CIVCOUNTEDPOINTER CRENDERMANAGERCORE CRESOURCELIST CRGBFLOATCOLOUR DEF_CLASS_BASE STATICBLOCKS_TEXTURE_HELPERS STLP_LIST |
| 0x00BB8090 | C3DVECTOR CARRAY CRENDERMANAGERCORE CRENDERSTATEMANAGER_DISPLACEMENT_INLINE CRENDERSTATEMANAGER_OUTLINE_INLINE CRENDERSTATEMANAGER_STENCIL_INLINE CVERTEXSHADER |
| 0x00BCB800 | C3DVECTOR CARRAY CENGINEINTERNALPRIMITIVEBASE_ATTACHED CENGINERESOURCEMANAGER CGRAPHICDATABANK_PEEKGRAPHIC CGRAPHICFRAME CGRAPHICFRAME_DTOR_FORCEINLINE CGRAPHICFRAME_GETTEXTURE CIVCOUNTEDPOINTER CMATRIX3X4 CRENDERMANAGERCORE CRENDERMANAGERCORE_FORCEINLINE_HELPERS CRESOURCELIST DEF_CLASS_BASE STATICBLOCKS_TEXTURE_HELPERS |
| 0x00BCFCB0 | CCOUNTEDPOINTER_CALLED_CTOR CIVCOUNTEDPOINTER_RESET_ADOPT |
| 0x00BCFDE0 | CCOUNTEDPOINTER_CALLED_CTOR CIVCOUNTEDPOINTER CIVCOUNTEDPOINTER_CONVERT CIVCOUNTEDPOINTER_RESET_ADOPT |
| 0x00BDD2F0 | CENGINEMAP_PEEK DEF_CLASS_BASE STATICBLOCKS_TEXTURE_HELPERS |
| 0x00BF44A0 | CENGINEWATERRENDERER PASS22_WATER_PATCH_LOAD STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 |
| 0x00BF5EA0 | STLP_VECTOR_OVERFLOW_DECL_ONLY |
| 0x00BF5FE0 | KRAKEN_PUSH_BACK_PASS31 STLP_VECTOR STLP_VECTOR_OVERFLOW_DECL_ONLY |
| 0x00BFD290 | CENGINEWATERRENDERER PASS22_WATER_PATCH_LOAD |

## Tests

- 33 rows have a test that links the object of the row and runs its function; the callees stand in the test and write down their calls. 21 keep the test of before (named on top).
- 2,930 objects with one changed instruction each in the function of the row: the tests failed on 2,345 and passed on 585. Every one of the 33 rows has changed objects that fail. 467 of the 585 that pass are in 0x00BAA870: its test is the one of HEAD with one pointer respelled, and it sees 141 of 608 changes there. controls.tsv lists the changes that no test sees, with the reason by kind.
- The four functions that set render states check the value, the bookmark, the saved entry and the update list of every state, for states that are unsaved, saved already and equal already.

## Checks

- The object of every row was compared with Fable.exe itself: exe.py says 54 of 54 rows equal (all bytes, all targets), retail.sh 54 of 54 (exception tables, strings and unwind blocks too).
- Copies of other functions: none of the rows uses a copy that differs from its home. No row holds a new strong definition of a foreign function.
- Class tables: 15 tables in the objects, all slots as in Fable.exe.
- **Tables.** 16 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Selection change (step 7d).** 1 homes, 0x00BF5FE0, go from strong to pick-any. 1 are members of class templates (0x00BF5FE0): the language rule makes them pick-any. No other home changes.
- **Four rows staged by hand (step 7d).** 0x00B76BC0, 0x00BAD2E0, 0x00BB8090 and 0x00BCB800 named one element of a state table (such as 0x01396DD0) and now name the table with an offset (`D3DTextureUVModeTable` 0x01396DC8 + 8); the builder has no rule for a name and an offset that change together, so handown.py staged them (DATA_ADDEND.tsv, six lines), and gate step 7d (leafeq --data-addend) proves that all other bytes are equal and that each of the 11 places still means the same address.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests on the built kit.** 54 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 1430 references read, 0 to a wrong address or value; 1 names without a home.
- **Things (ROWDATA).** 54 rows read, 151 constants, strings and tables compared, 0 differ.
- **Copies outside the kit (step 6b).** 0 clashes. 23 names are new in the kit; 56 other objects define one of them, 53 copies are identical, 3 are listed as different: the three unused copies of the destructor of `CSurface` named on top (DIFFCOPY_OK.txt, logs/control/emu_0041c9b0.txt). Six pairs are as at HEAD, named on top.
- **Local models.** local_models.py: 46 sources, 1 new model: `CRenderManagerCoreView` in 0x00B76BC0, the private view named on top. No shared header declares it.
- **Names closed.** EXPECTED_MOVES.tsv has 43 lines. 38 addresses have their name: 32 end as agree_pdb, 2 as agree_std, 4 as agree_unverified (0x0139A3BC 0x0139A3C0 0x0139A3C4 0x0139A3D0, constants of 0x00B4AC10 whose names both PDBs have among the symbols of the file, which the tracker does not read). 5 addresses have no name of their own any more: they are elements of the state tables, and the rows name the table with an offset now.
- **NONAME lines** (calls to a name without a home, in the objects of the rows): none.
- **LEFT.tsv.** No line: the build proved all 54 rows that have a HEAD object.
- **Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 31d0010989; stage sha c252c46968d1a2334c6ea167496776ef8dc756df.

## Landing

- Queue subject: land: engine rows (water, weather, cloth, screen effects) on the shared classes, engine pointers under their PDB names
- Body: 54 rows. The rows use the shared classes instead of private ones, and the pointers of NEngineInternal have the names of the PDBs. Ten rows get the function names of the PDBs. 33 rows have a test that runs the code of the row.
- For later: 0x00B81180 and 0x00B81230 call 0x00B80940 as `CEngineSimulationBase::CalculateRunState` with another type, as before. The row keeps its name `CEngineClothSimulationMeshBase::CalculateRunState`, which two PDBs have.
- For A: the old name `g_pEngineSimulationManager` stays bound, because 0x00B806E0 0x00B812F0 0x00B814B0 0x00B81640 use it. `g_pGlowRenderer_01436e34`, `g_pRadialBlurRenderer_01436e30` and `g_pEngineBillboardGenerator` have no user left. DESCRIPTIVE.tsv takes out the descriptive lines of `g_pEngineBillboardGenerator` and of 0x00BF5EA0 and gives the guard 0x014377FC its new number (`$S21`, was `$S1`). 0x0122AD60 changes its symbol from `_$E2` to `_$E22`. ORACLE_EDITS.tsv has one line for 0x00BA7CF0, which is no row of the kit: only its name in the catalog was old. self_symbols.tsv names it as the constructor of `CCountedPointer<CEngineSimulationBase>`, and the three rows that call it say so too.

## Class tables

| table | class | slots | rows |
|---|---|---|---|
| 0x0122F84C | CSurface | 1 | 0x00B870A0 0x00B87680 0x00B89A20 |
| 0x012354D0 | CIVCountedPointeeBase | 2 | 0x00B8FF00 |
| 0x0129A030 | CShaderBase | 3 | 0x00B33AE0 0x00B33B50 0x00B38870 0x00B38CC0 0x00B38D10 0x00B870A0 |
| 0x0129A054 | CPixelShader | 3 | 0x00B33AE0 0x00B33B50 0x00B38870 0x00B38CC0 0x00B38D10 0x00B870A0 |
| 0x0129B3D0 | CVertexShader | 3 | 0x00B870A0 |
| 0x0129B860 | CMovableResource | 4 | 0x00BDD2F0 0x00BDD640 |
| 0x0129C800 | CRenderTarget | 1 | 0x00B87680 0x00B89A20 |
| 0x012A0F04 | CEngineLayerRenderer | 2 | 0x00B26360 |
| 0x012A1308 | CEnginePrimitiveOcclusionGroupManager | 13 | 0x00B33AE0 0x00B33B50 0x00B38870 0x00B38CC0 0x00B38D10 |
| 0x012A22D0 | CEnginePrimitiveManager2DParticleGroup | 13 | 0x00B4ABB0 0x00B4AC10 0x00B4B720 0x0122AD60 |
| 0x012A2308 | CEnginePrimitiveRenderer2D | 13 | 0x00B4ABB0 0x00B4AC10 0x00B4B720 0x0122AD60 |
| 0x012A3A94 | CEngineScreenEffectDisplacementRenderer | 14 | 0x00B870A0 |
| 0x012A3D60 | CEnginePersistentPrimitiveBase | 5 | 0x00B8FF00 |
| 0x012A3D7C | CEngineInternalPrimitiveBase | 28 | 0x00B8FF00 |
| 0x012A7D6C | CEngineLandscapeMap | 4 | 0x00BDD2F0 0x00BDD640 |

## Local classes that stay

None with a shared header. These have no shared header (localdefs.py): `CEnginePrimitiveManagerAnimatedMeshes` in 0x00B33B50 and `CRenderManagerCoreView`, the private view named on top, in 0x00B76BC0 and 0x00BAD2E0. HEAD has the first one and the view in 0x00BAD2E0 too; in 0x00B76BC0 HEAD has a whole class of its own, `CRenderManagerCore`, in place of the view.
