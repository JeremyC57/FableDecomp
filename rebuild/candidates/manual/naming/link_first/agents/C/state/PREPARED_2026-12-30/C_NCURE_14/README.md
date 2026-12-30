# C_NCURE_14: @@NALL@@ rows on the shared classes and the shared STLport text (particles, engine scene, sound, cutscenes, state groups)

Account C link-first kit, @@NALL@@ rows, small switches in 15 shared headers. No function of these rows changes its bytes. The kit joins two orders: C_NCURE_14 (89 rows) and C_NCURE_15 (45 rows). They share no file.

**On top.**

- **15 shared headers change,** only by switches that are off by default. No layout changes. The list is below.
- **23 copies that the rows use still differ from their homes,** in 17 rows. Every one of them is at HEAD too. HEAD has 192 such copies in 125 rows. The list is below ("Copies that differ"). Open work.
- **57 copies in 27 rows differ and are not used.** They differ the same way at HEAD.
- **27 rows keep the test of HEAD,** which holds a copy or a model of the function and links without the object of the row. In these rows only copies of other functions changed or left the object; the function itself equals Fable.exe, as at HEAD. MODEL_TESTS.tsv lists them. Open work.
- **15 cutscene rows keep local types** (31 lines in the table of local classes: enums, and the class `CIsVariableFalse`) that shared headers have. The shared ones give the same bytes (tried), but a changed source would need a test of the whole cutscene. Later work.
- **0x0121F86F keeps 52 local classes:** state groups of which the row only needs `GetName` and `Alloc`. 31 of them have a shared header, but it lacks one of the two functions or does not compile in this file (each was tried). Later work.
- **Five rows get a helper that is not in Fable.exe,** marked "Fidelity: scaffolding, not retail". HEAD's rows do not have it. Nobody calls it. It makes the compiler write the form of a copy that Fable.exe has. Each was taken out once; the own function stays equal, the copy does not:
  - 0x00AF6550: names `~CComponentInstance` once. Without it the deleting destructor 0x00AF6B90 (a row of this kit) has 40 bytes instead of 81: it calls the destructor instead of expanding it.
  - 0x00BBDAD0: builds one `CEnginePrimitiveHandle`. Without it `Clear` 0x0041BE70 has 40 bytes instead of 57 and the deleting destructor 0x0041C500 has 51 instead of 114. The landed row 0x0041BE50 has a helper of the same kind.
  - 0x00C3D7B0 and 0x00C3F760: an array `new` of the class in a static function that leaves no function in the object. Without it slot 0 of the class table is the scalar deleting destructor (30 bytes) instead of the vector one of Fable.exe (0x00C3D9A0, 84 bytes; 0x00C3F6B0, 87 bytes). The landed row 0x00C3CE50 has a helper of the same kind.
  - 0x00F38990: names two destructors. Without the first the deleting destructor of `CRenderTarget` 0x009FBD00 has 30 bytes instead of 60, without the second the one of `CSurfaceCompositor` 0x00F39D10 has 48 instead of 30.
- **0x00B942A0 (`CEngineScene::RenderSceneAndCheckVisibility`) has a static helper `RenderCellAndCheck`.** HEAD had it as a member of `CEngineSceneGrid`; the class is in all three PDB files, a function of this name in none. FableWin.pdb has no function between the two either: 0x02E1E7E0 calls `RenderCellClippedAndCheckVisibility` itself. Written like that in the row (16 forms tried), 12 of 321 bytes differ at best (0x77 to 0x82, the order of one store and the pushes). So the helper stays, with a descriptive name.
- **Rows with text of their own that steers the compiler and that HEAD does not have.** Each piece was taken out once and the row compiled again. The own function stays equal unless a line says something else:
  - `noinline` on `IsValid` 0x00CD23B9, in size mode: 0x00EB3BA0 (without `noinline` the row has 175 bytes instead of 187; without the size mode the copy differs).
  - `auto_inline(off)` round `~CEntityScriptBase`: 0x00F35B40 (without it the deleting destructor 0x00CDEBF0 has 98 bytes instead of 30).
  - `inline_depth(0)` round one `resize` call: 0x00F3A890 (without it the copy of `TestRedundantBitStrip` differs).
  - Size mode at the end of the file, and one specialized constructor: 0x00D17A80, `CSpawnedFunc<CQ_BountyHuntScript>`, with the text of engine/CSpawnedFunc.h. Without the size mode the deleting destructor of `pair<long, CCharString>` 0x004DA68A has 33 bytes instead of 31. With it, but without the constructor, the deleting destructor of the class 0x00D13110 has 28 bytes instead of 30.
  - One specialized function in size mode: 0x00F2D6E0, `CPersistContext::TransferVector<long>`. The text stands in engine/CPersistContext.h behind a switch. Without it the copy of 0x005815D6 has 188 bytes instead of 135, as at HEAD; with the size mode at the end of the file more than thirty other copies are wrong.
  - Frame pointer left out again behind the row: 0x00CD34C5 (0x004292C0 and 0x004294E2).
  - Speed mode again at the end of the file: 0x0121A7CA and 0x01228ED8 (without it `vector destructor iterator` 0x00401400 has 42 bytes instead of 49).
- **Five rows declare a specialization without a body** (`template<> ...;`), so that the compiler calls the function and writes no copy of it. HEAD does not have these lines. Without the line a copy differs: 0x00E621F0 (0x008AD5F0, 284 bytes), 0x00E64210 (0x008AD5F0, 287 bytes, and 0x008ADF90), 0x00EE8870 (0x0042AAB3 and 0x008ADF10), 0x00F2D6E0 (0x0043336A, 104 bytes), 0x00F3A890 (0x0045BC09, 243 bytes).
- **Three rows get a compiler flag that HEAD does not have:** 0x00AFE9B0 /Gr (without it the copies of 0x00440F00, 0x00AFE6F0 and 0x00AFE7C0 differ; the last two are not rows of the kit), 0x00C3D7B0 /EHsc (0x00C3D9A0), 0x00C754A0 /EHsc (0x00C75410).
- **47 rows set shared switches that steer the compiler or give a copy its bytes.** The table "Switches that steer" has every one with what happens without it.
- **One name is not in a PDB:** 0x00CDBDC0, `_M_insert_overflow` of the vector of `CDataMarkerOutput::CElement`. It is protected now, as in STLport; HEAD had it public. DESCRIPTIVE.tsv has the line. The names of the string arrays in 0x0121A7CA and 0x01228ED8 change with the unnamed namespace and are `const` now.
- **Two rows do not write a class table any more that HEAD's object has; neither uses it.** 0x00E6DA80: `CScriptGameResourceObjectBase`; 0x00D2ED20 writes it with the two slots of Fable.exe. 0x00C754A0: `CFloatAllpassSection`; 0x00C74F60 writes it (0x012BF074, one slot, 0x00C75470). VT_GONE.tsv has both.
- **0x00F2D6E0 (`CScriptDef::Transfer`, 23,755 bytes):** its test is HEAD's, which links the object. The controls took every 20th change.
- **Step 6b finds no clash.** An earlier state of the kit had 96: a row wrote a function that a landed file defines too. They are cured in the kit, not listed:
  - **Six rows are thin rows of the file that has their class now:** 0x00F28BA0 of 0x00F26F00, 0x00F34F80 of 0x00F25B00 and 0x00F35780 of 0x00F26DB0 (implicit copy constructors: Ego_r.pdb and FableWin.pdb mark them compiler-generated), 0x00E322F0 of 0x00E2AB60, 0x00BC9B80 of 0x00BCA510, 0x00BC9C30 of 0x00BCA6B0.
  - **Seven rows joined, so that both sides have one text:** 0x00E32310 (thin row of 0x00E2AB60), 0x00C739C0 (of 0x00C73790), 0x0122ADB0 (of 0x00BDF100), 0x00B93F40 (`CEngineScene::RenderScene`, on the shared map and the shared scene map now), 0x00F28BD0, 0x00F34FB0 and 0x00F357B0 (`_M_insert_overflow` of three vectors, on the shared vector text).
  - **Five rows left and keep the text of HEAD:** 0x00AFE6F0, 0x00AFE7C0, 0x00BA48F0, 0x00BA50A0, 0x00F3F960. Later work.
  - **56 pairs stand at HEAD already and stay.** The landed object of the row has the same function beside the same home, so the gate counts them as old debt. The table "Functions that a row and another file define" has each. In 14 of them the row has a plain definition.
- **Packing: ehconf.py ends in a traceback,** because it takes the functions 0x0121A7CA, 0x01228ED8 and 0x0122ADB0 for unwind rows. Its question was answered from the tables: the seven unwind rows have no new name, so none disagrees with its parent.
- **FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED in stlport/fable_containers.h is new:** `_M_insert_overflow` writes the one new element in place and not through a call of `_Construct`. Fable.exe does so at 0x00F28C57 to 0x00F28C87 in 0x00F28BD0. Without it the three rows have 308 bytes instead of 340.
- **0x00BC9C30: two deleting destructors in its object, 0x00B9C110 and 0x00BCA060, are not right, as at HEAD.** The object of its new file 0x00BCA6B0 calls a destructor by a name that has no home; Fable.exe calls 0x0099A300 there. The cure is one switch in 0x00BCA6B0, which is not a row of the kit: later work.
- **0x00C754A0 names `___CxxFrameHandler`** in its exception table, with the target 0x00BFEB34, as Fable.exe.
- **Three destructors stay calls, as at HEAD:** 0x00CACD60 in 0x00CAF230 and its three clean-up rows, 0x00B59730 in 0x00B3ECA0, 0x00C75400 in 0x00C754A0. Written out in these rows they would be second definitions beside the strong home. So the copies of 0x00CAF480 and 0x00B59780 still differ. The cure is a change of the three homes to shared copies: later work, listed in LATER_ROWS.tsv.
- **10 rows keep the text of HEAD** and only get tables or a test: 0x00B3ECA0, 0x00B8EC90, 0x00C3F600, 0x00C3F640, 0x01215020, 0x01215220, 0x012171E0, 0x012171E8, 0x012171F3, 0x0122A20A. The three clean-up rows of 0x00CAF230 include its file.
- **Five rows of the orders are not in the kit:** 0x00BE3110 and 0x00F36A30 landed with C_ONEFILE_3. 0x00B48BE0, 0x00B48CB0 and 0x00B48D80 (`CDynamicObjectHeap`) belong to account A's kit A_HEAP_1.
- **Three deleting destructors were added.** 0x00AF6B90, the deleting destructor of `NParticleEngine::CComponentInstance`. It is a thin row of 0x00AF6550 now, so both have one class text and the ring in the link order is gone. The other two stand in slot 0 of a class table which a row of the kit writes; their landed rows had stand-in names, so the table named a function without a home. Each is a thin row of the constructor now, and Fable.exe holds its address nowhere but in that slot:
  - 0x00BB1760, `??_GCEngineSubPrimitive2DSprite`, of 0x00BACE50 (table 0x012A5438).
  - 0x00F388D0, `??_GCGPUScratchBufferTextureManager`, of 0x00F37520 (table 0x01301CE4).
  0x00F39D10, `??_GCSurfaceCompositor`, slot 0 of table 0x01301CF0 in 0x00F38990, keeps the text and the name of HEAD.
- **engine/CEngineSubPrimitive2DSprite.h does not declare the destructor any more when FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS is set,** as engine/CEngineSubPrimitiveSprite.h does already. The switch is old and off by default. In Fable.exe the deleting destructor 0x00BB1760 calls the destructor of the root base, 0x0099A300, so the class has none of its own; with the declaration it called a destructor that has no home.
- **Correction for account A's name table:** `~CDeferredCommand` belongs to 0x00CAF480, not to 0x01217210.

## What was wrong

The rows declared classes for themselves that a shared header has: 499 classes, structures and enums in 86 rows, most of them a private copy of the STLport vector, list or tree. 120 in 24 rows are left. 36 of these have no shared header at all; the others stand in the table of local classes. In 118 rows copies of other functions that the row uses did not have the bytes of Fable.exe. These 169 copies are right now, or they left the object because the row only calls them.

## What to read

- **`NParticleEngine::CComponentInstance` 0x00AF6550 and 0x00AF6B90:** one file, one class text from engine/CComponentInstance.h.
- **`CGPUScratchBufferTextureManager` 0x00F36F40, 0x00F37520, 0x00F386D0:** no local class is left. The two nested records `CResourcePage` and `CScratchPool`, the destructor and `FreeResourceEntry` stand in the shared header behind one switch.
- **`CScorpionHome::Main` 0x00D67270 and 0x00D643A0, `MakeNPCComment` 0x00DE3F90:** the script classes, `CScriptThing` and `CCountedPointer` come from the shared headers.
- **`CEngineScene` 0x00B94060, 0x00B942A0, 0x00B943F0:** scene, map, cells and render statistics come from the shared headers. `RenderPrimitiveList` and `RenderPrimitiveListToShadowBuffer` are private, as in the PDBs.
- **Particles:** 0x00AF90C0 and 0x00B00DB0 use engine/CParticleSystem.h, 0x00BBC130 the particle group headers, 0x00B21A50 engine/CPSCSplineBase.h.
- **0x00BBDAD0 `list<CEnginePrimitiveHandle>::_M_fill_insert`:** the list is the shared one now. The body stands in stlport/fable_containers.h behind a switch, and the row instantiates it.
- **0x00BC9B80 `CEngineTreeFilerBase::FindID`:** an inline member of engine/CEngineTreeFiler.h. The file of 0x00BCA510 calls it and holds the copy.
- **0x00C3D7B0 `~CCodaListener`:** the class table has one slot, as in Fable.exe.
- **0x00F28BA0 `CHeroSoulsWaveDef`:** `Transfer`, `Copy` and `GetSizeofClass` stand in the class table.

## Shared headers

| header | switch | rows that set it |
|---|---|---|
| engine/CComponentInstance.h | FABLE_RETAIL_CCOMPONENTINSTANCE_CTOR_DECL | 0x00AF6550 |
| engine/CEngineInternalPrimitiveBase.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_RENDERLIST | 0x00B943F0 |
| engine/CEngineInternalPrimitiveBase.h | FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST | 0x00B93660 |
| engine/CEnginePrimitiveManagerParticleSpriteTrailGroup.h | FABLE_RETAIL_SPRITETRAILGROUP_RENDER_SINGLE_DECL | 0x00BBC130 |
| engine/CEngineScene.h | FABLE_RETAIL_CENGINESCENE_RENDERSTATS | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 |
| engine/CEngineSceneGridCell.h | FABLE_RETAIL_CENGINESCENEGRIDCELL_PARENT_CTOR | 0x00B935C0 |
| engine/CEngineSceneMap.h | FABLE_RETAIL_CENGINESCENEMAP_SCENE_RENDER | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 |
| engine/CEngineSceneRenderStats.h | FABLE_RETAIL_CENGINESCENERENDERSTATS_CTOR | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0 |
| engine/CEngineSubPrimitive2DSprite.h | FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS | 0x00BACE50 0x00BBC130 |
| engine/CGPUScratchBufferTextureManager.h | FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_PAGES | 0x00F36F40 0x00F37520 0x00F386D0 |
| engine/CPersistContext.h | FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_LONG_SIZE | 0x00F2D6E0 |
| engine/CQ_GuildTrainingWoodsDepartureScript.h | FABLE_RETAIL_CQ_GUILDTRAININGWOODSDEPARTURESCRIPT_SCORPIONHOME | 0x00D643A0 |
| engine/CQ_GuildTrainingWoodsMeleeScript.h | FABLE_RETAIL_CQ_GUILDTRAININGWOODSMELEESCRIPT_SCORPIONHOME | 0x00D67270 |
| stlport/fable_containers.h | FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED | 0x00F28BD0 0x00F34FB0 0x00F357B0 |
| stlport/fable_containers.h | FABLE_RETAIL_STLP_LIST_FILL_INSERT | 0x00BBDAD0 |

In engine/CEngineInternalPrimitiveBase.h the older switch FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLEARPRIMITIVELIST works now also when the class is declared through _CLASS (0x00B93660 needs that). The only other row that sets it, 0x00B4AAA0, does not use that branch.

## Tests

- 106 rows have a test of their own that links the object of the row and runs its function; without the object the test does not link. 0x00F2D6E0 keeps HEAD's test, which does the same. 27 rows keep HEAD's test (named on top).
- **Control.** 6,217 objects with one changed instruction each in the function of the row: the tests failed on 5,375 and passed on 842. Every row has changed objects that fail.
- The changed objects that pass are listed in controls.tsv. They are sorted by the kind of the instruction; they were not proven one by one.

## Proof

- **Bytes.** All @@NALL@@ rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Readers of the changed headers.** 37,097 rows that reach one of the 15 headers were compared with the old and the new headers, source and test: 0 differ.
- **Against Fable.exe alone.** The object of every row was compared with Fable.exe itself, not with an older object of ours: exe.py says 134 of 134 rows equal (all bytes, all targets), retail.sh 134 of 134 (exception tables, strings and unwind blocks too).
- **Copies that the rows use.** No used copy that was right at HEAD is wrong now, and no new one differs. 23 known ones are left (see below).
- **Copies outside the kit (step 6b).** @@STEP6B@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Call targets (step 4c).** @@CALLT@@
- **Things (ROWDATA).** @@ROWD@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Functions that a row and another file define

Step 6b names 56 pairs, all as at HEAD. "In the row" says how the object of the row has the function; the other file defines it plainly. Where the row has a pick-any copy, a build of all files keeps the plain definition.

| function | home | kit rows | in the row |
|---|---|---|---|
| `CSurface::GetWidth` | 0x00415BD0 | 0x00B665E0 | pick-any copy |
| `CScopedShadersEnable (constructor)` | 0x009D8AD0 | 0x00B2D330 0x00B4A700 | pick-any copy |
| `~CScopedShadersEnable` | 0x009D8B40 | 0x00B2D330 0x00B4A700 | pick-any copy |
| `CRenderTarget (constructor)` | 0x009F9CD0 | 0x00B665E0 0x00F38990 | pick-any copy |
| `NParticleEngine::CParticle::ClearAll` | 0x00AF7B00 | 0x00AF5090 | pick-any copy |
| `NParticleEngine::CParticleSystem::ScaleParticleDimensions` | 0x00AF8F80 | 0x00AF90C0 0x00B00DB0 | pick-any copy |
| `CEngineSurfaceCompositionManager::GetDimensionsAndAdjustMipmapLevel` | 0x00B2AEF0 | 0x00B2D330 | plain definition |
| `CEngineSurfaceCompositionManager::RenderToTexture` | 0x00B2B180 | 0x00B2D330 | plain definition |
| `CEnginePrimitiveAttachmentManager::IsVisible` | 0x00B38ED0 | 0x00B39FB0 | plain definition |
| `CEngineInternalAttachedPrimitive::GetParentWorldSpaceBoundingSphereAnimatedMesh` | 0x00B395E0 | 0x00B39FB0 | plain definition |
| `CEngineCameraDesc (constructor)` | 0x00B4AF50 | 0x00B4A700 0x00B665E0 | pick-any copy |
| `CEngineTreeFilerBase::FindNode` | 0x00BC9B30 | 0x00BC9B80 | pick-any copy |
| `~CSalSwBuffer` | 0x00C3E4C0 | 0x00C3F600 0x00C3F640 0x00C3F760 0x01215220 | pick-any copy |
| `CFloatDiffuser (constructor)` | 0x00C75410 | 0x00C754A0 | pick-any copy |
| `dipole_hypot` | 0x00C94310 | 0x00C94490 | plain definition |
| `round_hypot` | 0x00C943F0 | 0x00C94490 | plain definition |
| `CBaseDispatch::GetTypeInfo` | 0x00CACD90 | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 | plain definition |
| `CDeferredCommand::QueryInterface` | 0x00CAF430 | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 | pick-any copy |
| `~CDeferredCommand` | 0x00CAF480 | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 | pick-any copy |
| `CScriptDataBase (constructor)` | 0x00CD4500 | 0x00CD4AC0 0x00CD4B20 0x00CD4B80 | pick-any copy |
| `CEmptyData (constructor)` | 0x00CD4660 | 0x00CD4AC0 | pick-any copy |
| `Cjoss_test_scriptsData (constructor)` | 0x00CD46A0 | 0x00CD4B20 | pick-any copy |
| `CDanyalTestScriptsData (constructor)` | 0x00CD46E0 | 0x00CD4B80 | pick-any copy |
| `NScript::CV_BodyGuardScript::CBodyGuard::GetGoldCost` | 0x00E5FC70 | 0x00E621F0 | pick-any copy |
| `CScriptDef (constructor)` | 0x00F28F90 | 0x00F2D6E0 | plain definition |
| `CCountedPointer<CRenderTarget>::DeleteData` | 0x00F38920 | 0x00F38990 | pick-any copy |
| `CRangeCompressor::CalcMemoryNeededBitCompressed` | 0x00F3A270 | 0x00F3A890 | plain definition |
| `CRangeCompressor::TestRangeBias` | 0x00F3A5D0 | 0x00F3A890 | plain definition |
| `CRangeCompressor::TestRedundantBitStrip` | 0x00F3A710 | 0x00F3A890 | plain definition |
| `~CDeferredCommand` | 0x01217210 | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 | pick-any copy |
| `~CDeferredCommand` | 0x01217218 | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 | pick-any copy |

The cure is one shared text (inline in the header) or a declaration in the row; not tried.

## Copies that differ

All of them differ at HEAD too.

Used by the row, or by a class table that the row writes (accepted as open work; none is new):

| home | bytes in our object | bytes in Fable.exe | rows |
|---|---|---|---|
| 0x00401400 `vector destructor iterator' | 42 | 49 | 0x0121F86F 0x0122A20A |
| 0x004649A3 vector<unsigned long>::_M_fill_insert | 282 | 264 | 0x00B21A50 |
| 0x00569FE0 CPersistContext::TransferVector<float> | 188 | 180 | 0x00F2D6E0 |
| 0x006E7B80 ~CScriptGameResourceObjectMovieBase | 25 | 66 | 0x00E87030 |
| 0x006E7BD0 deleting destructor of CScriptGameResourceObjectMovieBase | 46 | 87 | 0x00D2ED20 0x00D321C0 0x00E0A820 0x00E137B0 0x00E78100 0x00E87030 0x00E8A2B0 |
| 0x00B59780 deleting destructor of CEngineComponent | 30 | 44 | 0x00B3ECA0 |
| 0x00CAF460 deleting destructor of CDeferredCommand | 30 | 30 | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 |
| 0x00CDF160 deleting destructor of CIsThingAlive | 30 | 45 | 0x00E87030 0x00ED5F50 |
| 0x01217210 ~CDeferredCommand 0x00CAF480 | 117 | 122 | 0x00CAF230 0x012171E0 0x012171E8 0x012171F3 |

The copy of `~CDeferredCommand` is compared with 0x01217210, because a name table gives it that address. Its real home is 0x00CAF480 (named on top).

Not used by the row:

| home | bytes in our object | bytes in Fable.exe | rows |
|---|---|---|---|
| 0x004115A0 CBasicString<char>::operator==(const char*) | 20 | 88 | 0x00E87030 |
| 0x00415DD0 CDefString as a CCharString | 17 | 25 | 0x00E87030 0x00ED0B10 |
| 0x00485D1A vector<long>::clear | 41 | 11 | 0x00AF5090 |
| 0x00485FE8 vector<CCharString>::clear | 13 | 11 | 0x00F2D6E0 |
| 0x00485FF3 vector<long>::push_back | 50 | 49 | 0x00F36F40 |
| 0x0049B760 vector<CCharString>::resize | 40 | 101 | 0x00E54990 |
| 0x006E7B80 ~CScriptGameResourceObjectMovieBase | 25 | 66 | 0x00D2ED20 0x00D321C0 0x00D39330 0x00E0A820 0x00E137B0 0x00E78100 0x00E8A2B0 |
| 0x007E70E0 CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::ReleaseData | 53 | 53 | 0x00D39330 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00D51520 0x00DE6730 0x00E0A820 0x00E137B0 0x00E6BC50 0x00E6DA80 0x00E78100 0x00E87030 0x00E8A2B0 0x00E9A970 0x00E9B240 0x00E9BE60 0x00ED0B10 |
| 0x008AB980 operator= of CScriptThing | 25 | 74 | 0x00D643A0 0x00D67270 |
| 0x008ABD10 operator= of CScriptGameResourceObjectScriptedThingBase | 33 | 80 | 0x00D2ED20 0x00D321C0 |
| 0x00CD3699 clear of the tree from CCharString to CScriptGameResourceObjectScriptedThingBase | 51 | 41 | 0x00D2ED20 0x00D321C0 0x00D39330 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00D51520 0x00DE6730 0x00E0A820 0x00E137B0 0x00E6BC50 0x00E6DA80 0x00E78100 0x00E87030 0x00E8A2B0 0x00E9A970 0x00E9B240 0x00E9BE60 0x00ED0B10 0x00ED5F50 |
| 0x00CD3DA4 vector<CScriptGameResourceObjectScriptedThingBase>::resize | 44 | 41 | 0x00D347B0 |
| 0x00F28F90 constructor of CScriptDef | 1362 | 1388 | 0x00F2D6E0 |

## Local classes that a shared header has

| row | class | result of the try |
|---|---|---|
| 0x00C94490 | vorbis_info_mapping0 | engine/Vorbis.h is C text (a member with the name class): C2332; this row is compiled as C++ |
| 0x00CAF230 | _GUID IUnknown INonDelegatingUnknown CMyBaseObject CUnknown CRITICAL_SECTION CCritSec CAutoLock CRefTime CNode CNodeCache CGenericList tagDISPPARAMS CBaseDispatch CDispParams CAMEvent IReferenceClock IDeferredCommand CDeferredCommand | one group with CBaseList and CCmdQueue: the shared headers bring each other's types a second time (C2011, C2953); the whole DirectShow base group would have to move at once |
| 0x00CAF230 | CBaseList | the shared header's CGenericList and this file's are the same template: C2953; the whole DirectShow base group would have to move at once |
| 0x0121F86F | CAIStateGroup_MinionFindPersonalSpace CAIStateGroup_BanditSitRoundCampfire CAIStateGroup_MinionReactToCorpse CAIStateGroup_ChickenPanic CAIStateGroup_BirdStartled CAIStateGroup_SitForMeal CAIStateGroup_NymphAttack CAIStateGroup_JackOfBladesStage3 CAIStateGroup_VersusRockTroll CAIStateGroup_CreatureSeekEnemyUnderground CAIStateGroup_ScreamerPursueTarget CAIStateGroup_MinionGuardFollowPlayer | the shared class has no GetName and no Alloc, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionGuardReactToPlayerWithWeapon CAIStateGroup_MinionFaceHero CAIStateGroup_MinionPutOutFires CAIStateGroup_MinionMotherProtectFamily CAIStateGroup_NonVillageGuardPatrol CAIStateGroup_VillageTaskSecuritySweep CAIStateGroup_OpenAndCloseShop | the shared header does not compile in this file: C2653 C2065 |
| 0x0121F86F | CAIStateGroup_MinionGuardReactToBodyFoundMessage CAIStateGroup_MinionSitAtWork CAIStateGroup_MinionSitAtHome CAIStateGroup_WorkInWarehouse CAIStateGroup_StayNearFoodHall CAIStateGroup_MinionHawkingFromStall CAIStateGroup_MinionBehaviourPodiumEmoteNeutral | the shared class has no GetName, the only members this row uses |
| 0x0121F86F | CAIStateGroup_MinionSitAtSchool CAIStateGroup_TellStory CAIStateGroup_GameMaster CAIStateGroup_ShopkeeperWatchPlayer | the shared header does not compile in this file: C2118 |
| 0x0121F86F | CAIStateGroup_MinionBehaviourSad | the shared header does not compile in this file: C2146 C2433 C2501 |
| 0x00CAF230 | CCmdQueue | the shared header brings its own _GUID and IDispatch models: C2011, C2061; the whole DirectShow base group would have to move at once |
| 0x00D2ED20 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00E6BC50 0x00E87030 | ETextGroupSelectionMethod | engine/ETextGroupSelectionMethod.h gives the same own bytes and the same copies; HEAD's text stays until a test of the whole cutscene is written |
| 0x00D2ED20 0x00D321C0 0x00D39330 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00D51520 0x00DE6730 0x00E0A820 0x00E137B0 0x00E6BC50 0x00E78100 0x00E87030 0x00E8A2B0 0x00ED5F50 | EScriptAIPriority | engine/EScriptAIPriority.h gives the same own bytes and the same copies; HEAD's text stays until a test of the whole cutscene is written |
| 0x00D2ED20 0x00D4A270 0x00D4EFE0 0x00E87030 | EHeroAbility | engine/EHeroAbility.h gives the same own bytes and the same copies; HEAD's text stays until a test of the whole cutscene is written |
| 0x00D4A270 0x00D4C720 0x00D4EFE0 0x00E87030 0x00ED5F50 | EScriptEntityMoveType | engine/EScriptEntityMoveType.h gives the same own bytes and the same copies; HEAD's text stays until a test of the whole cutscene is written |
| 0x00E87030 | CIsVariableFalse | engine/CIsVariableFalse.h gives the same own bytes and the same copies; HEAD's text stays until a test of the whole cutscene is written |

Local classes without a shared header: 0x00AF28C0: CPSCManager; 0x00AF90C0: CParticleSystemCost; 0x00B00DB0: CParticleSystemCost; 0x00B935C0: CRandomSeed; 0x00C73790: CRegistryKey; 0x00C94490: vorbis_info_psy; 0x00CAF230: VARENUM tagVARIANT ITypeInfo ITypeLib IDispatch CAMMsgEvent COARefTime HINSTANCE__; 0x00E64210: CKickedChicken; 0x0121F86F: CAIStateGroup_MinionReactToAlert CAIStateGroup_MinionCuriosity CAIStateGroup_Guard CAIStateGroup_Wander CAIStateGroup_ChickenWander CAIStateGroup_WanderAroundInitialPos CAIStateGroup_BalverineWander CAIStateGroup_HoverAllAroundTest CAIStateGroup_MinionMotherConsoleChild CAIStateGroup_MinionReactToApology CAIStateGroup_MinionReactToCrimeFromSleep CAIStateGroup_DeedReactionRootFromSleep CAIStateGroup_MinionWalkToMarker CAIStateGroup_Freeze CAIStateGroup_EatAtTavern CAIStateGroup_KrakenAttack CAIStateGroup_KrakenTentacleIdle CAIStateGroup_KrakenTentacleRise CAIStateGroup_KrakenTentacleAttack CAIStateGroup_MinionGuardBribed CAIStateGroup_SkillPractice.

## Switches that steer

What the text of each switch holds: I = `noinline` or `FABLE_FORCEINLINE`, M = an `optimize` pragma, S = a comment that calls the text scaffolding, B = none of these, but the switch shows or hides the body of a function. The last column says what the row is without the switch; "copies" names the homes of the copies that then differ from Fable.exe, with the length of the wrong copy where it was measured.

| switch | text | rows: without it |
|---|---|---|
| FABLE_RETAIL_C3DVECTOR | I | 0x00B00DB0: row 1177 bytes as well, but other bytes |
| FABLE_RETAIL_CARENAROUNDDEF_IMPLICIT_DTOR | B | 0x00F34FB0: the bytes are the same, but the copy of the deleting destructor calls ~CArenaRoundDef instead of expanding it |
| FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22 | B | 0x00F36F40: row 233 bytes as well, but other bytes (DIFF at 52) |
| FABLE_RETAIL_CBASICSTRING_LESS_BODY | I | 0x00AF28C0: row 73 bytes as well, but other bytes; copies 0x00AF3000 (92 bytes)<br>0x00CB66E0: row 169 bytes instead of 193 |
| FABLE_RETAIL_CCHARSTRING | I | 0x00AF28C0: row 69 bytes instead of 73; copies 0x00AF3000 (97 bytes)<br>0x00CB66E0: row 143 bytes instead of 193 |
| FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS | I | 0x00D347B0: copies 0x0042AAB3 (16 bytes) |
| FABLE_RETAIL_CCHARSTRING_LESS_INLINE | I | 0x00AF28C0: row 59 bytes instead of 73; copies 0x00AF3000 (77 bytes)<br>0x00CB66E0: row 94 bytes instead of 193<br>0x00D347B0: copies 0x0042AAB3 (16 bytes), 0x008ADF10 (101 bytes) |
| FABLE_RETAIL_CCODALISTENER_LIFETIME | B | 0x00C3D7B0: copies 0x00C3CE50 |
| FABLE_RETAIL_CCODAOBJECTBASE_ARRAY_NEW | B | 0x00C3D7B0: the bytes are the same, but the vector deleting destructor frees the array with the global operator delete instead of CodaFree 0x00C3C370 |
| FABLE_RETAIL_CCODAOBJECT_CTOR | B | 0x00C3D7B0: copies 0x00C3CE50, 0x00C4CF20, 0x00C3C840 |
| FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY | B | 0x00D643A0: row 1087 bytes instead of 1090<br>0x00D67270: row 1272 bytes instead of 1224 |
| FABLE_RETAIL_CENGINECAMERA_CLIPSPHERE | I | 0x00B39FB0: row 291 bytes instead of 284; copies 0x00B38ED0 (119 bytes) |
| FABLE_RETAIL_CENGINEPRIMITIVEHANDLE | I | 0x00B935C0 0x00BBDAD0: copies 0x0041C4A0, 0x0041C500<br>0x00B93660: row 85 bytes instead of 118; copies 0x0041C4A0, 0x0041C500 |
| FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE | I | 0x00AF5090: row 582 bytes instead of 657; copies 0x00440260 (53 bytes), 0x00440D70 (105 bytes) |
| FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR | I | 0x00AF5090: row 657 bytes as well, but other bytes (DIFF at 24a); copies 0x0041C4A0 (60 bytes), 0x0041C500 (81 bytes)<br>0x00B935C0 0x00BBDAD0: copies 0x0041C4A0, 0x0041C500<br>0x00B93660: row 85 bytes instead of 118; copies 0x0041C4A0, 0x0041C500 |
| FABLE_RETAIL_CENGINESCENERENDERSTATS_CTOR | B | 0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0: copies 0x00B97B60 |
| FABLE_RETAIL_CGRAPHICFRAME_DTOR_FORCEINLINE | I | 0x00B2D330: copies 0x00B2EC80 (115 bytes), 0x00B2ED60 (30 bytes) |
| FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR | B | 0x00F357B0: the bytes are the same, but the copy of the deleting destructor calls ~CHeroSoulsRoundDef instead of expanding it |
| FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_COPY | B | 0x00F28BD0: row 314 bytes instead of 340 |
| FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR | B | 0x00F28BD0: the bytes are the same, but the copy of the deleting destructor calls ~CHeroSoulsWaveDef instead of expanding it |
| FABLE_RETAIL_CIVCOUNTEDPOINTER | B | 0x00B935C0: copies 0x0041C4A0, 0x0041C500, 0x0041BE70<br>0x00B93660: row 109 bytes instead of 118; copies 0x0041C4A0, 0x0041C500, 0x0041BE70<br>0x00BBDAD0: row 72 bytes instead of 79; copies 0x0043F450, 0x0041C4A0, 0x0041C500, 0x0041BE70 |
| FABLE_RETAIL_CPARTICLEEMITTER | S | 0x00AE9450: the row does not compile |
| FABLE_RETAIL_CPARTICLESYSTEM | I | 0x00AF90C0 0x00B00DB0: the row does not compile |
| FABLE_RETAIL_CPARTICLESYSTEM_SCALEPARTICLEDIMENSIONS_FLOAT_INLINE | B | 0x00AF90C0: row 588 bytes as well, but other bytes<br>0x00B00DB0: row 1177 bytes as well, but other bytes |
| FABLE_RETAIL_CPARTICLE_PARENT_INLINE_PASS33 | I | 0x00AF5090: row 526 bytes instead of 657 |
| FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_LONG_SIZE | M | 0x00F2D6E0: copies 0x005815D6 (188 bytes) |
| FABLE_RETAIL_CRENDERSTATECAPTUREBLOCK_INLINE_DTOR | B | 0x00F38990: copies 0x00B2E6C0 (68 bytes) |
| FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR | B | 0x00D643A0: row 988 bytes instead of 1090<br>0x00D67270: row 1113 bytes instead of 1224 |
| FABLE_RETAIL_CSCRIPTTHING_INLINE_EQUAL | B | 0x00DE3F90: row 1261 bytes instead of 1263 |
| FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE | B | 0x00DEBEF0: row 1455 bytes instead of 1471<br>0x00E0C4C0: row 1188 bytes instead of 1197<br>0x00F09CD0: row 1926 bytes instead of 1942<br>0x00F0EF60: row 1816 bytes instead of 1823 |
| FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 | I M | 0x00B21A50: copies 0x00464ACE |
| FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE | I | 0x00AEA6F0: the row does not compile |
| FABLE_RETAIL_HANGING_TIMER_INLINES_PASS30 | B | 0x00F0EF60: row 1795 bytes instead of 1823 |
| FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS | B | 0x00BBC130: the bytes are the same, but the deleting destructor of the class does not call the destructor that Fable.exe calls |
| FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 | I | 0x00B21A50: copies 0x00464ACE |
| FABLE_RETAIL_SOUND_ATMOS_MEDIAN_OUTOFLINE | I | 0x00CB66E0: the bytes are the same, but the function comes out as __cdecl instead of __fastcall, so it has another name |
| FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED | I | 0x00BEF2B0: row 142 bytes instead of 156 |
| FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_OWNERS_PASS26 | I M S | 0x00BEF2B0 0x00BEFA20: copies 0x005BAA6B (56 bytes), 0x005BB346 (87 bytes) |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL | B | 0x00F28BD0 0x00F34FB0 0x00F357B0: row 434 bytes instead of 340 |
| FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL | B | 0x00F28BD0 0x00F34FB0 0x00F357B0: row 434 bytes instead of 340 |
| FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE | I | 0x00AFE980: copies 0x00AFE7C0 (318 bytes)<br>0x00F3FB60: copies 0x00F3F960 (318 bytes) |
| FABLE_RETAIL_STLP_FILL_NOINLINE | I | 0x00AFE980: copies 0x00AFE7C0 (309 bytes)<br>0x00F3FB60: copies 0x00F3F960 (309 bytes) |
| FABLE_RETAIL_STLP_INTROSORT_LOOP | I | 0x00CB66E0: the row does not compile |
| FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY | M S | 0x00D347B0: copies 0x0042AAB3 (43 bytes) |
| FABLE_RETAIL_STLP_MAP | B | 0x00B93F40 0x00B94060: row 289 bytes instead of 285<br>0x00B942A0: row 341 bytes instead of 321<br>0x00B943F0: row 338 bytes instead of 330 |
| FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY | B | 0x00B93F40: the bytes are the same, but the insert functions of the map that the row calls are not written into the object<br>0x00B94060 0x00B942A0 0x00B943F0: the bytes are the same, but the object calls an insert_unique that has no home, and the test does not link |
| FABLE_RETAIL_STLP_OVERFLOW_ONE_EXPANDED | B | 0x00F28BD0 0x00F34FB0 0x00F357B0: row 308 bytes instead of 340 |
| FABLE_RETAIL_STLP_PASS22_FLARE_ABI | I | 0x00B8F950: copies 0x00B8F840 (258 bytes) |
| FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD | I | 0x00AFE980: copies 0x00AFE7C0 (316 bytes)<br>0x00F3FB60: copies 0x00F3F960 (316 bytes) |
| FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY | M S | 0x00B2F240 0x00B975E0 0x00B985D0 0x00BD8DC0: copies 0x004294E2 (64 bytes)<br>0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0: copies 0x004294E2 |
| FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | M S | 0x00B2F240 0x00B975E0 0x00B985D0 0x00BD8DC0: copies 0x004292C0 (54 bytes)<br>0x00B93F40 0x00B94060 0x00B942A0 0x00B943F0: copies 0x004292C0 |
| FABLE_RETAIL_STLP_SORT_INTERNALS | I | 0x00BEF2B0: the row does not compile |
| FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33 | I | 0x00F09CD0: row 1702 bytes instead of 1942<br>0x00F0EF60: row 1672 bytes instead of 1823 |
| FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE | B | 0x00D347B0: copies 0x008ADF10 (134 bytes) |
| FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY | B | 0x00B93F40: the bytes are the same, but the insert functions of the map that the row calls are not written into the object<br>0x00B94060 0x00B942A0 0x00B943F0: the bytes are the same, but the object calls an insert_unique that has no home, and the test does not link |
| FABLE_RETAIL_STLP_VECTOR_ASSIGN | B | 0x00AF5090: copies 0x00AF72D0 (74 bytes) |
| FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY | B | 0x00F28BD0: copies 0x00F26FB0<br>0x00F34FB0: copies 0x00F25BB0<br>0x00F357B0: copies 0x00F26E60 |
| FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE | I | 0x00F09CD0: row 1132 bytes instead of 1942 |
| FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE | B | 0x00F33D90: copies 0x00F33E50 (77 bytes) |
| FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27 | I | 0x00B21A50 0x00F3A890: the row does not compile |
| FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS | M | 0x00B21A50: copies 0x0046496F, 0x00464931<br>0x00F3A890: copies 0x00464931 (87 bytes), 0x0046496F (58 bytes) |
| FABLE_STLP_OUTOFLINE_UNINIT_COPY | I | 0x00AEA6F0: copies 0x00AEA440 (250 bytes)<br>0x00AF6920: the bytes are the same, but the function comes out as __cdecl instead of __fastcall, so it has another name<br>0x00AFE980: copies 0x00AFE6F0 (213 bytes), 0x00AFE7C0 (312 bytes)<br>0x00CDBDC0: row 239 bytes instead of 229<br>0x00F3FB60: copies 0x00F3F890 (213 bytes), 0x00F3F960 (312 bytes) |
| FABLE_STLP_OUTOFLINE_UNINIT_FILL_N | I | 0x00AEA6F0: copies 0x00AEA440 (243 bytes)<br>0x00AF6980: the bytes are the same, but the function comes out as __cdecl instead of __fastcall, so it has another name<br>0x00AFE980: copies 0x00AFE6F0 (206 bytes), 0x00AFE7C0 (309 bytes)<br>0x00CDBDC0: row 232 bytes instead of 229<br>0x00F3FB60: copies 0x00F3F890 (206 bytes), 0x00F3F960 (309 bytes) |

## Landing

- Queue subject: land: particles, engine scene, sound and cutscene rows use the shared classes and the shared STLport text
- Body: @@NALL@@ rows. The rows use the shared classes and the shared vector, list and tree instead of private copies. 15 shared headers get declarations and a few small bodies behind switches. 106 rows get a new test that runs the code of the row.
