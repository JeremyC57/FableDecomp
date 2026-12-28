# C_MAPBRUSH_1: the scripted map brushes of CMap on the shared headers, two of the four getters by their real names, two callers with made-up names get the names of the PDBs, two strong stand-ins go out, 11 rows

Account C link-first kit, from A's list of double definitions. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Four functions, not two** (owner's rule: does the name have more than one function in Fable.exe?). The three PDBs have two overloads of GetScriptedMapBrush and two of PeekScriptedMapBrush. Fable.exe has four bodies in a row, two walks by number with the same bytes and two walks by name with the same bytes:

| Address | Walk | Name at HEAD | Name now | Rests on |
|---|---|---|---|---|
| 0x0081E930 | number | no row | `GetScriptedMapBrush(long)` | the order; no row is added, see the open work |
| 0x0081E960 | name | `CMapBrushList_0081e960::GetScriptedMapBrush` | `CMap::GetScriptedMapBrush(const CCharString &)` | its two calls |
| 0x0081E9C0 | number | `CMap::GetScriptedMapBrush(long)` | `CMap::PeekScriptedMapBrush(long) const` | the order |
| 0x0081E9F0 | name | `CMapBrushList_0081e9f0::GetScriptedMapBrush` | `CMap::PeekScriptedMapBrush(const CCharString &) const` | the order |

- **What the names rest on.** 0x0081E960 is called at 0x00820AD9 in UpdateScriptedMapBrushes and at 0x00820B8D in ApplyScriptedMapBrush. In FableWin.exe and in ego_r.exe those two functions call GetScriptedMapBrush by name. The other three have no call in Fable.exe. In map.obj of FableWin.pdb the order is Get(long), Get(name), Peek(long), Peek(name), and with 0x0081E960 as Get(name) the rest follows. 0x0081E9C0 and 0x0081E9F0 each have a line in DESCRIPTIVE.tsv that says so.
- **One proven name less, and that is right.** 0x0081E9C0 was `agree_pdb` at HEAD under a wrong name, `GetScriptedMapBrush(long)`: a false "proven". 0x0081E9F0 was `standin`. Both become `agree_descriptive`.
- **HEAD's comment in 0x0081E9C0 is taken out.** It took the third body for Get(long), from an order Peek, Peek, Get, Get. Then 0x0081E960 would be Peek(name), and the two calls say that it is Get.
- **The copies that HEAD had, each looked up in Fable.exe:**

| Row | Copy at HEAD | What Fable.exe calls there | Overloads in the PDBs | Verdict |
|---|---|---|---|---|
| 0x00820B80 | `CMap::ApplyScriptedMapBrushUpdate`, a strong stand-in of 18 bytes | 0x008203A0 | none | wrong function; goes |
| 0x00820B80 | `CMap::GetScriptedMapBrush`, a strong stand-in of 20 bytes | 0x0081E960 | by number and by name, by name here | wrong function; goes |
| 0x008203A0 | `CMap::SetEngineThemeAtIncludingExtraCells`, pick-any, public, last argument `long` | nothing, it is expanded | none | the right body under a wrong spelling; now the strong function of row 0x0081EF30 |

- **0x00820B80 is one of two overloads too.** The PDBs have `ApplyScriptedMapBrush(const CCharString &, bool)`, map.cpp 168 to 178, and `ApplyScriptedMapBrush(const CScriptedMapBrush &, bool)`, 182 to 191. The row is the first: it looks the brush up by its name. The second is at 0x00820C50 in Fable.exe, 54 bytes, directly behind the row. It calls 0x00820B80 with the name of the brush when it is laid over time, and 0x008203A0 with 1.0 when not. It has no row.
- **The four callers of 0x00820B80 now all use its real name.** Fable.exe calls it at 0x004FE53B, 0x004FE582, 0x00820C68 and 0x00820CAD. The third is in 0x00820C50, which has no row. 0x004FE582 is in 0x004FE550, `CWorldMap::ApplyScriptedMapBrush(const CScriptedMapBrush &, bool)`: this row has the right name at HEAD already and does not change. The other two change here:

| Address | Name at HEAD | Name now | Rests on |
|---|---|---|---|
| 0x004FE510 | `CMapBrushOwner004fe510::ApplyScriptedMapBrushByName(const CCharString &, long)` | `CWorldMap::ApplyScriptedMapBrush(const CCharString &, bool)` | Ego_r.pdb and FableWin.pdb; directly before the overload 0x004FE550, as in world_map.obj; world_map.cpp 1662 to 1678 has the same calls apart from the debug messages; its one caller 0x0088F480 calls it so in FableWin.exe |
| 0x00820C90 | `CMapBrushApplier_00820c90::ApplyAll()` | `CMap::ApplyAllScriptedMapBrushes()` | Ego_r.pdb and FableWin.pdb; map.cpp 159 to 164 walks the list and calls GetName and ApplyScriptedMapBrush(name, true) |

- **Parameters and locals have the names of FableWin.pdb** where it has them: use_script_time, interpolate, no, theme_def_index, index, oo_max_distance, new_interpolate and others. This changes the parameter names in the accepted text of CMap.h, nothing else in it but the one new declaration.
- **/d2inlT80 on 0x008203A0 and 0x0081EF30.** Fable.exe expands SetEngineThemeAtIncludingExtraCells at its one call in 0x008203A0 and calls it from CMap::CopyPos (0x0081F2F1). HEAD forced it with FABLE_FORCEINLINE. Eight plain spellings of the two bodies leave the call. 80 is the smallest value that expands it, 79 does not. With the flag and without it, 13 of the 14 functions in the object have the same bytes; only 0x008203A0 differs, 997 bytes with it and 904 without. 0x0081EF30 is built from the same file and has the same flag; its own bytes are the same either way.
- **0x0081E9C0 loses /EHsc.** Its neighbours do not have it, and the body is the same without it.

## 1. What changes

11 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_MAPBRUSH_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x004FE510 | `void CMapBrushOwner004fe510::ApplyScriptedMapBrushByName(CCharString const &, long)` | `void CWorldMap::ApplyScriptedMapBrush(CCharString const &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0081E960 | `CModeBlock * CMapBrushList_0081e960::GetScriptedMapBrush(CCharString const &)` | `CScriptedMapBrush & CMap::GetScriptedMapBrush(CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0081E9C0 | `CScriptedMapBrush & CMap::GetScriptedMapBrush(long)` | `CScriptedMapBrush const & CMap::PeekScriptedMapBrush(long) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0081E9F0 | `CModeBlock * CMapBrushList_0081e9f0::GetScriptedMapBrush(CCharString const &)` | `CScriptedMapBrush const & CMap::PeekScriptedMapBrush(CCharString const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008203A0 | `void CMap::ApplyScriptedMapBrushUpdate(float, CScriptedMapBrush *)` | `void CMap::ApplyScriptedMapBrushUpdate(float, CScriptedMapBrush const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00820C90 | `void CMapBrushApplier_00820c90::ApplyAll(void)` | `void CMap::ApplyAllScriptedMapBrushes(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00820B80 | `void CMap::ApplyScriptedMapBrush(CCharString const &, bool)` | 0x004FE510, 0x00820C90 |
| 0x00824790 | `CMap::CScriptedMapBrushUpdateArea * std::__copy<CMap::CScriptedMapBrushUpdateArea *, CMap::CScriptedMapBrushUpdateAre...` | 0x00820AB0 |
| 0x0082E250 | `CCharString const & CScriptedMapBrush::GetName(void) const` | 0x0081E960, 0x0081E9F0, 0x00820B80, 0x00820C90 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x008203A0 none -> /O2 /Oy /W3 /d2inlT80, 0x0081EF30 none -> /O2 /Oy /W3 /d2inlT80, 0x0081E9C0 /O2 /Oy /W3 /EHsc -> /O2 /Oy /W3.

**Module of the catalog.** 0x0081E960 CMapBrushList_0081e960 -> CMap, 0x0081E9F0 CMapBrushList_0081e9f0 -> CMap, 0x004FE510 CMapBrushOwner004fe510 -> CWorldMap, 0x00820C90 CMapBrushApplier_00820c90 -> CMap.

**Not a plain rename.** ApplyScriptedMapBrushUpdate had two strong definitions, so a linker stops on it; the second, in 0x00820B80, was a stand-in of 18 bytes that lays no brush at all. A stand-in of 20 bytes for GetScriptedMapBrush stood beside it. The kit has 11 rows.

**Renamed homes.** 6 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0081E960 | `?GetScriptedMapBrush@CMapBrushList_0081e960@@QAEPAUCModeBlock@@ABVCCharString@@@Z` | `?GetScriptedMapBrush@CMap@@QAEAAVCScriptedMapBrush@@ABVCCharString@@@Z` |
| 0x0081E9C0 | `?GetScriptedMapBrush@CMap@@QAEAAVCScriptedMapBrush@@J@Z` | `?PeekScriptedMapBrush@CMap@@QBEABVCScriptedMapBrush@@J@Z` |
| 0x0081E9F0 | `?GetScriptedMapBrush@CMapBrushList_0081e9f0@@QAEPAUCModeBlock@@ABVCCharString@@@Z` | `?PeekScriptedMapBrush@CMap@@QBEABVCScriptedMapBrush@@ABVCCharString@@@Z` |
| 0x008203A0 | `?ApplyScriptedMapBrushUpdate@CMap@@QAEXMPAVCScriptedMapBrush@@@Z` | `?ApplyScriptedMapBrushUpdate@CMap@@IAEXMABVCScriptedMapBrush@@@Z` |
| 0x004FE510 | `?ApplyScriptedMapBrushByName@CMapBrushOwner004fe510@@QAEXABVCCharString@@J@Z` | `?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z` |
| 0x00820C90 | `?ApplyAll@CMapBrushApplier_00820c90@@QAEXXZ` | `?ApplyAllScriptedMapBrushes@CMap@@QAEXXZ` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x004FE510 | `?ApplyScriptBrush@CWorldMap_Retail@@QAEXABVCCharString@@J@Z` | `?ApplyScriptedMapBrush@CWorldMap@@QAEXABVCCharString@@_N@Z` | 0x0088F480 |
| 0x0081E960 | `?GetScriptedMapBrush@CMap@@QAEPAVCScriptedMapBrush@@ABVCCharString@@@Z` | `?GetScriptedMapBrush@CMap@@QAEAAVCScriptedMapBrush@@ABVCCharString@@@Z` | 0x00820AB0 |
| 0x008203A0 | `?ApplyScriptedMapBrushUpdate@CMap@@QAEXMPAVCScriptedMapBrush@@@Z` | `?ApplyScriptedMapBrushUpdate@CMap@@IAEXMABVCScriptedMapBrush@@@Z` | 0x00820AB0 |
| 0x00820B80 | `?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@J@Z` | `?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@_N@Z` | 0x004FE510 |
| 0x00820B80 | `?ApplyScriptedMapBrush@CMapBrushApplier_00820c90@@QAEXPAX@Z` | `?ApplyScriptedMapBrush@CMap@@QAEXABVCCharString@@_N@Z` | 0x00820C90 |
| 0x0082E250 | `?GetAnimFilter@CModeBlock_00820c90@@QAEPAXJ@Z` | `?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ` | 0x00820C90 |
| 0x0082E250 | `?GetBrushName@CScriptedMapBrush@@QBEABVCCharString@@XZ` | `?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ` | 0x00820B80 |
| 0x0082E250 | `?GetName@CModeBlock@@QAEAAVCCharString@@XZ` | `?GetName@CScriptedMapBrush@@QBEABVCCharString@@XZ` | 0x0081E960 0x0081E9F0 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004FE510 | CMap CMapBrushOwner004fe510 CRetailNameMap SMapEntry node | none |
| 0x0081E960 | CBasicString CCharString CCharStringData CMapBrushList_0081e960 CModeBlock SBrushNode | none |
| 0x0081E9C0 | CMap CScriptedMapBrush _List_base _List_node _List_node_base _STLP_alloc_proxy allocator iterator list | none |
| 0x0081E9F0 | CBasicString CCharString CCharStringData CMapBrushList_0081e9f0 CModeBlock SBrushNode | none |
| 0x0081EF30 | C2DCoordI CHeightMap CHeightMapCell CHeightMapInit CMap CRetailVector scoped_ptr | none |
| 0x008203A0 | C2DBoxI C2DCoordI C2DVector CHeightMap CHeightMapCell CMap CMapOwner CMapRegionTable CMapUpdateSink CRetailVector CScriptedMapBrush CWorldMap scoped_ptr | none |
| 0x00820AB0 | CCharString CMainGameComponent CMap CScriptedMapBrush CScriptedMapBrushUpdateArea CUpdateAreaVector random_access_iterator_tag | none |
| 0x00820B80 | C2DBoxI CCharString CMainGameComponent CMap CScriptedMapBrush CScriptedMapBrushUpdateArea | none |
| 0x00820C90 | CMapBrushApplier_00820c90 CModeBlock_00820c90 SBankNode_00820c90 | none |
| 0x0088F480 | CEnvironment_Retail CGameScriptInterface COpinionReactionManager_Retail CRegion_Retail CScriptConversationManager_Retail CThingManager_Retail CThing_Retail CWorld CWorldMap_Retail | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CHeightMap.h | FABLE_RETAIL_CHEIGHTMAP_SETSIZEZAT_INLINE | CHeightMap.h: the body of SetSizeZAt, as row 0x00825440 has it at HEAD (height_map.hpp lines 298 to 304) | 0x008203A0 0x00825440 |
| engine/CMap.h | FABLE_RETAIL_CMAP_SCRIPTEDMAPBRUSHES | CMap.h: the four getters, ApplyScriptedMapBrush, ApplyAllScriptedMapBrushes, UpdateScriptedMapBrushes and ApplyScriptedMapBrushUpdate, and the inline constructor of CScriptedMapBrushUpdateArea (map.hpp line 208) | 0x004FE510 0x0081E960 0x0081E9C0 0x0081E9F0 0x008203A0 0x00820AB0 0x00820B80 0x00820C90 |
| engine/CScriptedMapBrush.h | FABLE_RETAIL_CSCRIPTEDMAPBRUSH_GETTERS | CScriptedMapBrush.h: GetGameArea, GetGameHeight and GetTheme, declared, and the inline GetCreationTime | 0x008203A0 0x00820AB0 0x00820B80 |
| engine/CWorldMap.h | FABLE_RETAIL_CWORLDMAP_APPLYSCRIPTEDMAPBRUSH | CWorldMap.h: ApplyScriptedMapBrush(name, use_script_time) 0x004FE510, declared only | 0x004FE510 0x0088F480 |
| engine/CWorldMap.h | FABLE_RETAIL_CWORLDMAP_LOCALAREATOWORLDAREA | CWorldMap.h: ConvertLocalMapAreaToWorldArea 0x004FC560, declared only | 0x008203A0 |

**One file for 0x008203A0 and 0x0081EF30.** FableWin.pdb has both in map.cpp, lines 221 to 283 and 1677 to 1688. The file has them in that order, both strong; 0x0081EF30 is a thin row on it.

**The three things that a whole brush does.** HEAD called slots 10, 12 and 11 of the class table UpdateBrushHeights, UpdateBrushThemes and UpdateBrushBlends. By engine/CMap.h they are ScriptedMapBrushAddThings, ScriptedMapBrushMoveThings and ScriptedMapBrushRemoveThings. The local CMapOwner, CMapRegionTable and CMapUpdateSink are CWorld and CWorldMap.

**The name of the brush is GetName.** 0x0082E250 has that name in its own row. 0x00820B80 called it GetBrushName, 0x0081E960 and 0x0081E9F0 called it CModeBlock::GetName, 0x00820C90 CModeBlock_00820c90::GetAnimFilter.

**GetCreationTime** is in FableWin.pdb (scripted_map_brush.hpp line 59) and not in Ego_r.pdb. Fable.exe reads the member in place, so it has no address.

**0x00825440 keeps its bytes and its kind.** Its body moves into engine/CHeightMap.h, where 0x008203A0 expands it. It was pick-any and stays so.

**Tests.** All eleven rows get a new test. Each links the object of its row and runs the function; what the row calls is a stub that checks its arguments and writes down the order. The test of 0x008203A0 works out every cell of the height map a second time, by the formula in its head comment, and compares the whole map. The getters are called from inside a handler, so that their `throw;` has an exception to give again. 57 controls were run, each with one error in the function or in the header, and the tests failed on every one of them.

**Comments.** The head comments of all eleven rows are written anew, for the names and for the shared headers.

Unwind rows of renamed parents: 0, all in the kit.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 2, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 0 slots of the 0 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 11 compiled rows differs from its home, the landed rows that run with the kit included.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?find@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QBE?AU?$_Rb_tree_iterator@U?$p` (home 0x0042BEF2) in 0x004FE510

## 3. Open work

- **0x0081E930, `CMap::GetScriptedMapBrush(long)`, has no row.** Its 43 bytes are those of 0x0081E9C0. The coordinator has it on the list for the owner.
- **0x00820C50, `CMap::ApplyScriptedMapBrush(const CScriptedMapBrush &, bool)`, has no row either.** It stands in manifest-gaps.tsv behind 0x00820B80.

- **0x0082E280, `CScriptedMapBrush::GetGameArea() const`, still has a made-up name in its own row** (`C_0082e280::M`). 0x008203A0 and 0x00820B80 call it by the name of the PDBs; its own row is not in this kit (three `stand-in` lines of step 4c).

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 11.
- Behaviour tests (`logs/kit_tests.log`): 11 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 11 rows pass, 0 stop.
- Call targets (step 4c): C_MAPBRUSH_1: 60 references, 0 BAD, 0 BAD VALUE, 3 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_MAPBRUSH_1: 11 rows read, 17 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 11 row objects, 0 clashes; 7 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_MAPBRUSH_1 renamed homes 7 call sites 7 groups to look at 0
- Local classes (`local_models.py`): 11 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 113 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on 13d1e2b281 (`logs/land_check.log`).

## Landing

- Queue subject: land: the scripted map brush functions of CMap stand on engine/CMap.h; 0x0081E9C0 and 0x0081E9F0 are the two PeekScriptedMapBrush, and 0x00820B80 calls the real functions; 0x004FE510 and 0x00820C90 have the names of the PDBs (11 rows)
- Body: CMap has four getters for a scripted map brush: Get and Peek, each by number and by name. HEAD had three of them as rows, one of the three under a wrong name and two in made-up classes; they get the names of the PDBs. ApplyScriptedMapBrushUpdate 0x008203A0 and SetEngineThemeAtIncludingExtraCells 0x0081EF30 stand in one file, as in map.cpp; a forced inline in the first goes, the compiler flag /d2inlT80 takes its place. 0x00820B80 defined two stand-in bodies, strong, of 0x0081E960 and 0x008203A0; it calls the real ones now. Its callers 0x004FE510 and 0x00820C90 were functions of made-up classes; they are CWorldMap::ApplyScriptedMapBrush and CMap::ApplyAllScriptedMapBrushes. 0x0088F480 calls the first by its new name. All eleven rows stand on the shared headers in place of local models. Eleven new tests link the object of the row.
