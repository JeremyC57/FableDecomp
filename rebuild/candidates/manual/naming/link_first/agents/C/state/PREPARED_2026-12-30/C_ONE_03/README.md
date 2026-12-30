# C_ONE_03: 150 addresses get one name each

Account C kit. 181 rows (and 3 thin rows whose text does not change: 0x00AC1E90 includes 0x00AC0AB0; 0x00AF0880 and 0x00AF08D0 include 0x00AEE560), 7 new or respelled tests, 16 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name. Texts and tables are made at cd413dec0d and measured there and at 3716148568; built at BUILTSHA, gated at GATEDSHA.

**On top: open work and what needs reading**

- **OPEN WORK, 40 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function.
- **134 rows change in names only** and keep the old test too (reason "names only"). Seven rows have a test that links their object: 0x00A2E900 0x00A2E910 0x00A2E960 0x00A2E970 0x00A3B1A0 0x00AA79C0 0x00AC1F30.
- **Copies without a home: 318 in 36 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 150 (no proof of the name); not found: 30; too short to search: 138.
- **Ten copies differ from another variant of the same name in other landed objects** (`CIVCountedPointeeBase::Release` 0x009FE550 0x00A6B000; `C3DVector` copy constructor 0x00A46680; `std::__copy_trivial` 0x00A5E6A0 0x00A792E0 0x00BAC320 0x00BAC990; `std::max<unsigned int>` 0x00ABCC20 0x00AC4150; `CCPPointerInfo` constructor 0x00B95A30). Each is the variant that the most HEAD objects have. No other variant was tried.
- **0x00B393D0:** HEAD loads an empty literal where Fable.exe has `CCharString::NullChar` (0x0129AAF4); cured.
- **0x00A42AF0** had a catalog name of another class (`C3DMeshLODInfo::Sizeof`, whose copies are 0x00A244E0 and 0x00A2B1C0). It is `CLipSyncDataBankEntry::CData::Sizeof` (Ego_r 0x00B54660, FableWin 0x03110460).
- **0x00AF40B0 stays an ordinary function** (particle_system.cpp 282-291 in FableWin.pdb). 0x00AEE560 (particle_emitter.cpp) wrote it out as `inline`; it now only declares it, with the same bytes.
- **0x00A42AF0 and 0x00A43DF0 are one file:** `CData::Sizeof` is ordinary (lib_lipsync_data_bank.cpp 425-430), and `GFContainerSizeof` of the same source file expands it. The definition stands in 0x00A43DF0; 0x00A42AF0 includes that file. The catalog gives /Gr to 0x00A43DF0 only; both objects define the same names and both are equal to Fable.exe.
- **0x009FC150 joined, 0x009FC430 includes its file:** both are ordinary functions of lib_resource_bank.obj, and the compiler expands the first in the second. As two texts, 0x009FC430 would hold a copy that clashes with the ordinary home.
- **Three rows respell nothing** and are on the builder's `--model` list: 0x009FC150 (now also holds the text of 0x009FC430), 0x00A43DF0 (now holds the text of 0x00A42AF0) and 0x00AEE560 (loses its copy of 0x00AF40B0). Their own functions are proven unchanged by leafeq.py.
- **Inline control, 0x00B919C0:** forceinline on `C3DBoundingBox::ExpandToUnion` (engine/C3DBoundingBox.h, switch `FABLE_RETAIL_C3DBOUNDINGBOX_EXPANDTOUNION_FORCED_ONE`, this row only). Fable.exe expands both calls. The plain inline member leaves them as calls (497 bytes instead of 732), also with /Ob2, `auto_inline(on)` or `inline_depth(255)`.
- **Declarations without layout and casts:** 16 rows declare 16 classes without layout (instead of a stand-in that stood at HEAD); 10 rows have 14 casts that HEAD's text does not have. 105 rows still define classes of their own that have a shared header (182 pairs); they stood there before, none is new.
- **15 of the 56 names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller; all 15 are template instances whose types follow from their users. The coordinator read all 15 and accepted them.
- **0x00A10800** calls 0x00BFEA30 as `__alloca_probe`; the choice between the two library names of that address belongs to C_ONE_16.

## What it does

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
| engine/C3DAnimationManager.h | 201 |
| engine/CEngineMap.h | 89 |
| engine/CNavQuadTree.h | 53 |
| engine/C3DAnimationSequenceData.h | 45 |
| engine/CPSCSplineBase.h | 35 |
| engine/CLocalDetailCacheMap.h | 35 |
| engine/CEngineSubPrimitiveRenderer.h | 31 |
| engine/CLipSyncDataBankEntry.h | 28 |
| engine/C3DMeshFileMaterialChunk.h | 7 |
| engine/CProfileManager.h | 2 |

## Evidence, on trial objects (not the built ones)

- Against Fable.exe alone: 181 of 181 rows EQUAL (`retail.sh`); `exe.py` 181 of 181 equal, 0 other targets; section alignment as in Fable.exe: 181.
- Tests: 181 pass, 174 of them alone and 7 with the row's object.
- Pre-check on an own tree at 3716148568 (tables, census, tracker, no link): PASS. The tracker moves are the 148 of EXPECTED_ADD.tsv, each to an agreed name; 0 addresses gain a name outside the list.
- Reader of gate step 6b on the trial objects of 184 rows (181 and the 3 thin rows): 0 clashes; 44 landed rows hold a copy of a new own name, all pick-any and identical.
- Header proof at 3716148568 (engine/CLipSyncDataBankEntry.h changed once more afterwards; its 28 rows were proven again: 0 differ): the 4,557 rows that read the 16 headers (or engine/CAnimateThing.h, which left the kit afterwards) by source or by test: 0 preprocessed texts differ, source and test. A control with one added member in CProfileManager.h was found.
- New `#pragma` lines without an `_MSC_VER` block: 0 (`msvcguard.py`).

## Not checked

- The build, the links, the gate itself, and errors put into the objects.
