# C_ONE_16: 101 addresses get one name each

Account C kit. 134 rows with a changed text and 14 rows whose file only includes a file of the kit (3 thin rows, 0x00675820 0x007B8090 0x00C0A6B0, and 11 unwind rows of 0x00C094A0). Five shared headers with new text behind switches that are off by default, one new header, engine/CVertexStreamConverter.h. No own function changes a byte. No new row. Lands after C_ONE_11: three of the headers stand on its text.

**On top: open work and what needs reading**

- **OPEN WORK, 112 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. Measured by script (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now. 15 more rows change in names only and keep the old test too. Seven rows have a new test: 0x007A3C80 0x007B7BC0 0x00B2D330 0x00BEF2B0 0x00BEFA20 0x00C094A0 0x00CBF9CF.
- **OPEN WORK, one pick-any home is an ordinary function in retail, strong again when the rows of its file are one unit:** 0x00B93EB0, the private constructor of `CEngineSceneGrid` (engine_scene_grid.cpp 208-211 in FableWin.pdb), goes from ordinary to pick-any (HOME_CHANGE.tsv; MAY list of home_change.py, A). `CEngineSceneMap::ResizeLevels` 0x00B94540 of the same .cpp expands it, so its object holds a copy, IDENTICAL. The one body stands in engine/CEngineSceneMap.h. The constructor is private: behind `FABLE_RETAIL_CENGINESCENEGRID_CTOR_HOME`, set by this row only, the class names a helper of the row as a friend; the helper is scaffolding and never called.
- **OPEN WORK, the type of 0x00A0BB40 and 0x00A0BC90 is not known.** 0x00A0BB40 keeps the name it has at HEAD, `@DeleteIfSet_00a0bb40@4`, and 0x00A0BC90 calls it by that name.
- **Copies without a home: 1,230 in 102 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 546 (no proof of the name); not found: 156; too short to search: 528. 127 of them in 50 rows stand with other bytes in at least one HEAD object as well (last two columns).
- **Copies that differ from their home** (usedcopies.py on the trial objects, on HEAD's tables with the kit's names): used at HEAD 68, now 8, none new.
  - Used, as at HEAD, bytes and relocations of HEAD's object (USED_OK.txt): 0x0053848F and 0x005384DD (`list::push_back` 0x00535710, `_List_base` 0x00535140), 0x0058F9BC (`map::operator[]` 0x0042D5B1, `vector::_M_insert_overflow` 0x00485DBC), 0x007C5080 (deleting destructor of `CIntelligentPointer<CThingCreatureBase>` 0x004D6915), 0x00BEEA00 (`vector<CCompositeBlendDesc>` copy constructor 0x005BB346).
  - Outside the kit, unused, as at HEAD, behind the home in link_order.txt (DIFFCOPY_OK.txt): 0x00D0F640 (home 0x005156D0), 0x007ADE60 (0x007AB8A0), 0x007C5110 (0x007C5080), 0x0088BF30 (0x0088CF20).
- **Homes that go from ordinary to pick-any by a line of HOME_CHANGE.tsv, 10** (0x00A986B0 0x00A98740 0x00B1B4D0 0x00B93EB0 on the MAY list): 0x00B93EB0 (above); written in the class in FableWin.pdb: 0x00A98680 0x00A986B0 0x00A98710 0x00A98740 (lib_3d_primitive_2.hpp 485, 486, 474, 475) and 0x00B1B4D0 (engine_primitive.hpp 639); compiler-generated destructors: 0x007B80B0 0x00A5EB70 0x00A98640 0x00A986D0. Instances of shared templates and deleting destructors need no line.
- **Flags:** 0x00A92740 `C3DPrimitive2::ConvertToVBFormatStatic` loses the two raised inline limits that it has at HEAD (`/d2inlS100 /d2inlT200`) and takes `/O2 /Oy /W3` (CATALOG_EDITS.tsv).
- **New controls, each measured without it; those that made no difference are out:**
  - 0x00722270 and 0x007222B0, `std::__destroy_aux` for `CMeshMorphSetParts` written out with the two destructors expanded: 85 bytes as in the home 0x00722130; 36 bytes without it, because the shared header only declares the destructor of the vector, which the function itself calls.
  - 0x00A92740, three members of `vector<unsigned char>` compiled in size mode (`#pragma optimize`, off again before the function): `erase` 0x00485B18, 30 bytes (58 without), `resize(n, value)` 0x00486189, 53 (85 without), and `resize(n)`, with a frame (`optimize("y", off)`), 24 (25 without). The function itself expands `resize(n)`, as Fable.exe does.
  - 0x00BEE420, `__push_heap` written out with the first key in a local (`KeyLess`), as Fable.exe keeps it in one register: 179 bytes; 185 with the shared body, and 185 with the key read from the value each time.
  - Landed switches of shared headers that a row did not set at HEAD: STLP_DESTROY_DISPATCH_FORCEINLINE in 0x005F9F14 and 0x00722130 (the vector's destructor 35 bytes, 30 without); STLP_DESTROY_AUX_NOINLINE_FASTCALL in 0x00A5D800 0x00A5EB70 0x00A910E0 0x00A98640 (`~CVertexShaderInput` 62, 67 without); STLP_COPY_PTRS_FALSE_NOINLINE and STLP_COPY_FORCEINLINE in 0x00A82AC0 (`__copy_ptrs` 47, 55 without; `__copy` 61, 53 without); STLP_FIND_INPUT_NOINLINE_FORWARDER in 0x00567A40 (does not compile without it); CGRAPHICFRAME_DTOR_FORCEINLINE in 0x00B2D330 (94, 5 without); CCHARSTRING_FORCEINLINE_LESS in 0x00CD2B1C (41, 16 without).
- **28 rows lose inline controls that HEAD has** (`FORCEINLINE`, `noinline`, `auto_inline`, one `optimize`): 0x00567240 0x005F8C1F 0x00660505 0x00660553 0x0066056D 0x006605BB 0x00660FC9 0x0066E5A0 0x006CADE0 0x00749420 0x00783850 0x007A07F0 0x007C5080 0x0081CD00 0x0088CF20 0x009CB1F0 0x00A00460 0x00A5E7F0 0x00A5E9C0 0x00A90FC0 0x00A91180 0x00A91390 0x00A98760 0x00A987B0 0x00AB4450 0x00AB4540 0x00BEF2B0 0x00BEFA20.
- **Local STL text that HEAD has stays in two rows:** 0x005F9495 and 0x005F9633; with the shared headers they compile to 170 bytes for 229 and 170 for 225.
- **The parameter of 0x00A91180 and 0x00A92740 is a reference** (`const CVertexCompressionParams&`), as Ego_r.pdb and FableWin.pdb have it; HEAD's names say pointer.
- **0x0086FD20 joins and loses a helper:** its local `__copy_backward_ptrs` of `pair<EExpressionType, CExpressionSet::CEntry>` had the name that HEAD gives 0x0081A4F0. That address is the instance for `pair<EHeroMorphType, CParticleMorphs::CEntry>`; the row writes the call of `__copy_backward` out now, 311 bytes, equal.
- **0x00BEF2B0 0x00BEFA20 0x00B2D330 0x00CBF9CF** are in the kit because at HEAD their objects hold used copies of 0x005BAF28, 0x006CADE0, 0x00B2EC80 and 0x00CD2B1C that differ from the home. Now they do not.
- **Declarations and casts:** one row declares a class without layout, 3 rows have 5 casts that HEAD's text does not have, 10 rows still define classes of their own that have a shared header (21 classes; they stood there before).
- **54 names stand in DESCRIPTIVE.tsv.**

## What it does

- 101 addresses with more than one name, or with a stand-in, keep one.

## Headers (all new text stands behind switches that are off by default)

| Header | Rows that read it, on any way |
|---|---|
| engine/C3DPrimitive2.h | 194 |
| engine/CShaderResource.h | 44 |
| engine/CThingVillage.h | 27 |
| engine/CEngineSceneMap.h | 7 |
| engine/CVertexShaderInput.h | 2 |
| engine/CVertexStreamConverter.h | new |
