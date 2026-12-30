# C_ONE_03: 150 addresses get one name each

Account C kit. 181 rows (and 3 thin rows whose text does not change: 0x00AC1E90 includes 0x00AC0AB0; 0x00AF0880 and 0x00AF08D0 include 0x00AEE560), 7 new or respelled tests, 19 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name. Texts and tables are made at cd413dec0d and measured there and at 3716148568; every row compiled again and all checks of the build run at b8784b589c. The gate stands in logs/GATED_AT.txt.

**On top: open work and what needs reading**

- **0x00A3B330 (`CVideoSys::IsFinished`) is proven by its own function** (LEAFEQ.tsv, step 7d of the gate: size, bytes and relocations equal HEAD's, `WaitForState` 0x00A3B0F0 under its proven name) and not by the whole object (step 7c). The reason: HEAD's file defines a second `CVideoSys::Stop`, a copy of the ordinary function 0x00A3B1F0 (lib_avi_player.cpp 310-325); the new text writes its four lines in place, so that copy is gone and the object is smaller. Against Fable.exe: 76 bytes and 3 targets equal. The owner allowed this one row on 30 Dec 2026, after it had been checked.
- **Four more rows take the shared headers** (30 Dec): 0x00A55C00 `COpenCloseHelper` (engine/CTCChest.h; the four flags have their record names Opened, Closed, Opening, Closing), 0x00A547C0 (stlport/fable_map.h, `FABLE_RETAIL_STLP_TREE_MCOPY_BODY`), 0x00B6BBA0 `CLandscapeTheme` (engine/CEngineLandscapeRenderer.h) and 0x00B3B8E0 (`~CEngineResourceManager`: engine/CEngineResourceManager.h with the real member classes instead of 20 local ones). Three new switches, off by default: `FABLE_RETAIL_CENGINERESOURCEMANAGER_UNINITIALISESHADERS` (one declaration), `FABLE_RETAIL_C3DANIMATIONMANAGER_IMPLICIT_DTOR` (the destructor is the compiler's own, as the type records of both PDBs say) and `FABLE_RETAIL_CGPUSCRATCHBUFFERTEXTUREMANAGER_DTOR_DECL` (base class CBaseClassNonCopyable from its type descriptor, and the destructor; same size).
- **Two class names of the kit have no shared header:** 0x00A032F0 `CScopedMemoryHandle` (8 bytes: the pool and the index; engine/C3DPrimitive2.h only declares the name) and 0x00A12840 `CRescaleBy` (the function object of the `for_each` 0x00A13440, one float). Each stands in one file only; `local_models.py` prints them as REVIEW and ends OK.
- **15 rows take their types from the shared headers** instead of local stand-ins that stood in two or more files (`std::vector`, `std::pair`, `random_access_iterator_tag`, `_RTL_CRITICAL_SECTION`, `CSortElement`): 0x009C4120 0x009D6420 (engine/Win32Types.h), 0x009F5540 0x00A3D330 0x00A5D7C0 0x00A77540 0x00AF4EE0 0x00AF7A10 0x00B71FB0 0x00B7AC20 (stlport/fable_containers.h), 0x00A84380 (engine/CVectorMap.h), 0x00B842D0 0x00B84320 0x00B84400 0x00B849F0 (engine/CEngineSubPrimitiveRenderer.h, new switch `FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_RENDERLISTS`: the four private list functions and the element pointer with its type; no layout change). `local_models.py`: OK.
- **OPEN WORK, 46 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function.
- **127 rows change in names only** (this also covers free stand-in functions that became members of their class) and keep the old test too (reason "names only"). Seven rows have a test that links their object: 0x00A2E900 0x00A2E910 0x00A2E960 0x00A2E970 0x00A3B1A0 0x00AA79C0 0x00AC1F30.
- **Copies without a home: 344 in 43 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 158 (no proof of the name); not found: 35; too short to search: 151.
- **Ten copies differ from another variant of the same name in other landed objects** (`CIVCountedPointeeBase::Release` 0x009FE550 0x00A6B000; `C3DVector` copy constructor 0x00A46680; `std::__copy_trivial` 0x00A5E6A0 0x00A792E0 0x00BAC320 0x00BAC990; `std::max<unsigned int>` 0x00ABCC20 0x00AC4150; `CCPPointerInfo` constructor 0x00B95A30). Each is the variant that the most HEAD objects have. No other variant was tried.
- **0x00B393D0:** HEAD loads an empty literal where Fable.exe has `CCharString::NullChar` (0x0129AAF4); cured.
- **0x00A42AF0** had a catalog name of another class (`C3DMeshLODInfo::Sizeof`, whose copies are 0x00A244E0 and 0x00A2B1C0). It is `CLipSyncDataBankEntry::CData::Sizeof` (Ego_r 0x00B54660, FableWin 0x03110460).
- **0x00AF40B0 stays an ordinary function** (particle_system.cpp 282-291 in FableWin.pdb). 0x00AEE560 (particle_emitter.cpp) wrote it out as `inline`; it now only declares it, with the same bytes.
- **0x00A42AF0 and 0x00A43DF0 are one file:** `CData::Sizeof` is ordinary (lib_lipsync_data_bank.cpp 425-430), and `GFContainerSizeof` of the same source file expands it. The definition stands in 0x00A43DF0; 0x00A42AF0 includes that file. The catalog gives /Gr to 0x00A43DF0 only; both objects define the same names and both are equal to Fable.exe.
- **0x009FC150 joined, 0x009FC430 includes its file:** both are ordinary functions of lib_resource_bank.obj, and the compiler expands the first in the second. As two texts, 0x009FC430 would hold a copy that clashes with the ordinary home.
- **Three rows respell nothing** and are on the builder's `--model` list: 0x009FC150 (now also holds the text of 0x009FC430), 0x00A43DF0 (now holds the text of 0x00A42AF0) and 0x00AEE560 (loses its copy of 0x00AF40B0). Their own functions are proven unchanged by leafeq.py.
- **Inline control, 0x00B919C0:** forceinline on `C3DBoundingBox::ExpandToUnion` (engine/C3DBoundingBox.h, switch `FABLE_RETAIL_C3DBOUNDINGBOX_EXPANDTOUNION_FORCED_ONE`, this row only). Fable.exe expands both calls. The plain inline member leaves them as calls (497 bytes instead of 732), also with /Ob2, `auto_inline(on)` or `inline_depth(255)`.
- **Declarations without layout and casts:** 12 rows declare 12 classes without layout (instead of a stand-in that stood at HEAD); 10 rows have 14 casts that HEAD's text does not have. 101 rows still define classes of their own that have a shared header (312 lines of LOCAL_KEPT.tsv); they stood there before, none is new.
- **15 of the 56 names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller; all 15 are template instances whose types follow from their users. The coordinator read all 15 and accepted them.
- **One access letter and one result type follow the PDB now:** `CEnginePrimitive(EEnginePrimitiveType, EEngineInterpolationSet)` is public in FableWin.pdb (0x00AEE560 and its two thin rows held a copy under the protected name; switch `FABLE_RETAIL_CENGINEPRIMITIVE_PUBLIC_CTOR`), and `CVideoSys::Stop` 0x00A3B1F0 returns `bool`.
- **0x00A45260** calls 0x006C3AC0 under the proven name `CCountedPointer<C3DSkeletalMorphTarget>::Reset`, as at HEAD; the landed row 0x006C3AC0 itself still carries `?Reset@CCountedPointer_006c3a70@@QAEXPAX@Z`. That row is not in this kit; its name is cured in C_ONE_16 together with 0x006C3A70. The coordinator accepted this one call as it stands (CALLTGT_OK.txt, one exact line).
- **0x00A10800** calls 0x00BFEA30 as `__alloca_probe`; the choice between the two library names of that address belongs to C_ONE_16.

## What it does

- Homes that go from strong to pick-any because they are now what they are in retail, instances of the shared templates (step 7d: "template"): 0x00A46680 0x00A5E6A0 0x00A7DDA0 0x00A84380 0x00AF2D60 0x00AF7A10 0x00B2EFB0 0x00B6BBA0 0x00B7AC20 0x00B852F0 0x00B95A30 0x00BAC990.
- 150 addresses with more than one name, or with a stand-in, keep one: 46 of kind A, 53 of kind B, 50 of kind D (names1/PLAN.md), 1 data address.
- 0x004189C2 and 0x00402510, planned here, went to C_ONE_15 with 0x013B85F5, 0x013B85F6 and 0x013B8628: they need the globals of that kit. 0x00668A80 went there too (with 0x00665860): three more rows have to change with it.

- Catalog names: 46 modules and 48 names of the oracle table are respelt with their homes, 0x00A23CE0 among them, whose row does not change.

## Headers (new switches `FABLE_RETAIL_.._ONE`, off by default)

| Header | Rows that read it, on any way |
|---|---|
| engine/CResourceList.h | 3,317 |
| engine/CEngineComponent.h | 834 |
| engine/C3DBoundingBox.h | 801 |
| engine/CMatrix4x4.h | 565 |
| engine/CGraphicInfoFrame.h | 404 |
| engine/CBusyResourceManager.h | 228 |
| engine/C3DAnimationManager.h | 265 |
| engine/CEnginePrimitive.h | 224 |
| engine/CEngineMap.h | 89 |
| engine/CNavQuadTree.h | 53 |
| engine/C3DAnimationSequenceData.h | 45 |
| engine/CPSCSplineBase.h | 35 |
| engine/CLocalDetailCacheMap.h | 35 |
| engine/CEngineResourceManager.h | 244 |
| engine/CGPUScratchBufferTextureManager.h | 251 |
| engine/CEngineSubPrimitiveRenderer.h | 31 |
| engine/CLipSyncDataBankEntry.h | 28 |
| engine/C3DMeshFileMaterialChunk.h | 7 |
| engine/CProfileManager.h | 2 |

## Evidence

- Against Fable.exe alone: 181 of 181 rows EQUAL (`retail.sh`); `exe.py` 181 of 181 equal, 0 other targets; section alignment as in Fable.exe: 181.
- Tests: 181 pass, 174 of them alone and 7 with the row's object.
- Pre-check on an own tree at 3716148568 (tables, census, tracker, no link): PASS. The tracker moves are the 148 of EXPECTED_ADD.tsv, each to an agreed name; 0 addresses gain a name outside the list.
- Reader of gate step 6b on the trial objects of 184 rows (181 and the 3 thin rows): 0 clashes; 44 landed rows hold a copy of a new own name, all pick-any and identical.
- Header proof at 3716148568 (engine/CLipSyncDataBankEntry.h changed once more afterwards; its 28 rows were proven again: 0 differ): the 4,557 rows that read the first 16 headers (or engine/CAnimateThing.h, which left the kit afterwards) by source or by test: 0 preprocessed texts differ, source and test. A control with one added member in CProfileManager.h was found. After the last changes to CPSCSplineBase.h, CLocalDetailCacheMap.h, CGraphicInfoFrame.h and C3DAnimationSequenceData.h the 16 headers were proven again on the head with C_NCURE_2: 4,533 rows, 0 differ. CEnginePrimitive.h: 226 rows, 0 differ (its assert keeps the same line number).
- On the built objects at b8784b589c: 187 of 187 texts give their stated grade; 184 of 184 rows EQUAL against Fable.exe, bytes and every target (`exekit.sh`); 184 tests, 0 not PASS; 181 selections measured, 11 changed as listed; 11 objects with class tables, no stop; the calls of 340 functions compared with HEAD's, 1 new difference, the accepted one.
- That run stopped at one thing: 0x00A3B330 held an own copy of `CVideoSys::Stop` beside the ordinary function 0x00A3B1F0. The text now writes these four lines in place and defines no `Stop`; its own function keeps its bytes and targets. This row's file was the only text that changed after the run, until the 15 rows above took the shared headers (30 Dec).
- After the 15 texts, on the objects of that run and the 16 new ones: whole object equal under the names (step 7c) 111 rows, own function equal (step 7d) 73 rows, 0 fail; 184 of 184 rows EQUAL against Fable.exe, bytes and every target; tests 177 alone and 7 with the row's object; 184 selections measured, 11 changed as listed; section alignment 184 of 184.
- engine/CEngineSubPrimitiveRenderer.h with its new switch at 83f2af999e: the 31 rows that read it preprocess to the same text (`equiv_check.py`), 0 differ; no assert changes its line.
- After the four rows of 30 Dec: on the objects of the gate run at 05:48 and the four new ones: 184 of 184 rows EQUAL against Fable.exe, bytes and every target; whole object equal under the names (step 7c) 110 rows, own function equal (step 7d) 74 rows, 0 fail; 184 selections measured, 12 changed as listed; the four tests pass alone; class tables: 0 left the objects, 0 wrong; the rows that read C3DAnimationManager.h, CEngineResourceManager.h or CGPUScratchBufferTextureManager.h preprocess to the same text at e0801852cd, 0 differ; no assert changes its line.
- Step 4b of the gate ahead of the gate (`equiv_check.py`, preprocessed text): 3,884 rows that read a changed header, 0 differ.
- New `#pragma` lines without an `_MSC_VER` block: 0 (`msvcguard.py`).

## Not checked

- Errors put into the objects.

**Gate.** The builder's check (LAND_BUILDER=1: steps 0 to 6b and the tracker) passed on FullDecomp-C 1fcc2ef00c; stage sha 20af79895e89392fc7a666a24a5eba46d1db0cf8.

## Landing

- Old tests that stay (rule of 29 Dec 19:00 for the C_ONE kits): the old test of a row may stay when its own function equals Fable.exe, bytes and every target, at HEAD and now, no flag changes, and every new or changed copy with a home equals Fable.exe there. Each copy without a home must not be called by the row's own function, also not through another copy; its bytes are searched in Fable.exe (found, not found, too short); where HEAD's objects hold the same name with other bytes, the row uses the variant that Fable.exe has, else the variant of HEAD's object of the same row, else that of the most objects. What still differs is named on top with address and symbol. These rows are open work, not evidence and not passed tests.
- Homes that are pick-any now, as instances of the shared templates: the 12 named under "What it does".
- Queue subject: `land: 150 addresses that had several names, or a stand-in, keep one name each (C_ONE_03)`
- Body: `Homes take the names of the PDBs or of the templates that they are, and their callers use the same names. 19 rows take their types from the shared headers instead of local stand-ins. The headers only gain switches that are off by default. No own function changes a byte.`
