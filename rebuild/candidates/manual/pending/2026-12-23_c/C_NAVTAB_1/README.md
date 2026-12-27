# C_NAVTAB_1: the navigation classes write their whole class tables, 24 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

24 rows. 7 functions take another name; the others keep theirs and only call by better names. Shared headers: 1 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NAVTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00497850 | `void CAProgressDisplay_InitialiseTextures(int, int)` | `void CAProgressDisplay::InitialiseTextures(bool, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00497860 | `void CAProgressDisplay_SetToDisplayText(int)` | `void CAProgressDisplay::SetToDisplayText(bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0049B460 | `bool CProgressDisplay::IsActive(void) const` | `bool CProgressDisplay::IsActive(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DF3D4 | `float CObstacleNavigatorExternalInterface_GetTerrainHeightAt(void *)` | `float CObstacleNavigatorExternalInterface::GetTerrainHeightAt(C3DVector const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DF46E | `float CObstacleNavigatorExternalInterface_PeekNavigatorMaxSpeed(void *)` | `float CObstacleNavigatorExternalInterface::PeekNavigatorMaxSpeed(C3DVector const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DF47F | `int CObstacleNavigatorExternalInterface_GetPNavigatorObstacles(void)` | `std::vector<CSteeringAgent const *> * CObstacleNavigatorExternalInterface::GetPNavigatorObstacles(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A772D0 | `CNavNavigableLeafNode::CNavNavigableLeafNode(C2DVector const &, unsigned char, unsigned...` | `CNavNavigableLeafNode::CNavNavigableLeafNode(C2DVector const &, unsigned char, unsigned char, CAFile &, std::list<CNavRegion> const &, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x013D2834 | `std::list<std::vector<CSteeringAgent const *> *> CNavigatorExternalInterface::AgentLists` | 0x006CDD50, 0x006CE670 |

**Not a plain rename.** Ten class tables were short in the objects of these rows: those of the quad tree nodes have 23 slots in Fable.exe, those of the navigator interfaces 25, those of the progress display 7 and that of `CNavigatorManagerExternalInterface` 3. The objects wrote one to three slots. A call through a missing slot would read the bytes behind the table. The kit has 24 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x012387A0 | `CAProgressDisplay` | 7 | 1, 3 | 0, 1 | 7 | 0 | 0x00497850 0x00497860 0x00497870 0x00499CE0 0x00499FB0 |
| 0x012388B4 | `CProgressDisplay` | 7 | 3 | 1 | 7 | 0 | 0x00497850 0x00497860 0x00497870 0x00499CE0 0x00499FB0 |
| 0x01238B8C | `CNavigatorManagerExternalInterface` | 3 | 1 | 0 | 3 | 0 | 0x0049CDD0 |
| 0x01238C58 | `CGameNavigatorManagerExternalInterface` | 3 | - | - | 3 | 0 | 0x0049CDD0 |
| 0x01241D04 | `CObstacleNavigatorExternalInterface` | 25 | 2, 25 | 1, 2 | 25 | 0 | 0x004DF365 0x004DF507 0x004DF532 |
| 0x01241D74 | `CNavigatorExternalInterface` | 25 | 1, 2, 25 | 1, 2 | 25 | 0 | 0x004DF365 0x004DF507 0x004DF532 0x006CDD50 0x006CE670 |
| 0x0125EC9C | `CGroundNavigatorExternalInterface` | 25 | 2 | 2 | 25 | 0 | 0x006CDD50 0x006CE670 |
| 0x0129CBBC | `CANavQuadTreeNode` | 23 | 1, 2 | 0, 1, 2 | 23 | 0 | 9 rows |
| 0x0129DCD4 | `CNavQuadTreeNode` | 23 | 1 | 0 | 23 | 0 | 0x00A19C00 0x00A75C20 0x00A76370 0x00A76580 0x00A768C0 0x00A772D0 0x00A7D900 |
| 0x0129DD3C | `CNavBlockedQuadTreeNode` | 23 | 1 | 1 | 23 | 0 | 0x00A19C00 0x00A76370 0x00A76580 0x00A768C0 0x00A772D0 |
| 0x0129DDA4 | `CNavNavigableLeafNode` | 23 | 1, 2 | 0, 1 | 23 | 0 | 0x00A19C00 0x00A76370 0x00A76580 0x00A768C0 0x00A76A80 0x00A772D0 0x00A80340 |

**Renamed homes.** 7 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00497850 | `?CAProgressDisplay_InitialiseTextures@@YGXHH@Z` | `?InitialiseTextures@CAProgressDisplay@@UAEX_N0@Z` |
| 0x00497860 | `?CAProgressDisplay_SetToDisplayText@@YGXH@Z` | `?SetToDisplayText@CAProgressDisplay@@UAEX_N@Z` |
| 0x0049B460 | `?IsActive@CProgressDisplay@@QBE_NXZ` | `?IsActive@CProgressDisplay@@UBE_NXZ` |
| 0x004DF3D4 | `?CObstacleNavigatorExternalInterface_GetTerrainHeightAt@@YGMPAX@Z` | `?GetTerrainHeightAt@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z` |
| 0x004DF46E | `?CObstacleNavigatorExternalInterface_PeekNavigatorMaxSpeed@@YGMPAX@Z` | `?PeekNavigatorMaxSpeed@CObstacleNavigatorExternalInterface@@UBEMABVC3DVector@@@Z` |
| 0x004DF47F | `?CObstacleNavigatorExternalInterface_GetPNavigatorObstacles@@YIHXZ` | `?GetPNavigatorObstacles@CObstacleNavigatorExternalInterface@@UAEPAV?$vector@PBVCSteeringAgent@@V?$allocator@PBVCSteeringAgent@@@std@@@std@@XZ` |
| 0x00A772D0 | `??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEAAVCAFile@@AAUCRegionList@@_N@Z` | `??0CNavNavigableLeafNode@@QAE@ABVC2DVector@@EEAAVCAFile@@ABV?$list@VCNavRegion@@V?$allocator@VCNavRegion@@@std@@@std@@_N@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00497870 | CAProgressDisplay | none |
| 0x00499CE0 | CAProgressDisplay CCharString CProgressDisplay CTexture CVector CWideString | none |
| 0x00499FB0 | CAProgressDisplay CCharString CProgressDisplay CTexture CVector CWideString | none |
| 0x0049CDD0 | CNavigatorManagerExternalInterface | none |
| 0x004DF507 | CNavigatorExternalInterface CObstacleNavigatorExternalInterface | none |
| 0x004DF532 | CNavigatorExternalInterface | none |
| 0x006CDD50 | CGroundNavigatorExternalInterface CNavigatorExternalInterface CObstaclesList CTCCreatureNavigation_Retail CThingCreatureBase _List_iterator _List_node pair | none |
| 0x006CE670 | CAgentLists_Retail CGroundNavigatorExternalInterface CNavigatorExternalInterface CTCCreatureNavigation_Retail CThingCreatureBase _List_node pair | none |
| 0x00A19C00 | CANavQuadTreeNode | none |
| 0x00A75C20 | C2DVector CANavQuadTreeNode CNavBlockedQuadTreeNode CNavQuadTree CNavQuadTreeNode | none |
| 0x00A76370 | C2DVector CANavQuadTreeNode CBaseClassNonCopyable | none |
| 0x00A76580 | C2DVector CAFile CANavQuadTreeNode CBaseClassNonCopyable CNavQuadTreeNode | none |
| 0x00A768C0 | CANavQuadTreeNode CBaseClassNonCopyable CNavBlockedQuadTreeNode | none |
| 0x00A76A80 | CANavQuadTreeNode CBaseClassNonCopyable CNavNavigableLeafNode CSmallVector | none |
| 0x00A772D0 | C2DVector CAFile CANavQuadTreeNode CBaseClassNonCopyable CNavNavigableLeafNode CNavRegion CRegionIterator CRegionList CSmallVector SRegionNode | none |
| 0x00A7D900 | CNavQuadTreeNode | none |
| 0x00A80340 | CNavNavigableLeafNode | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CNavNavigableLeafNode.h | FABLE_RETAIL_CSMALLVECTOR_DTOR_BODY | `~CSmallVector`, `Clear`, `size` and `operator[]` of `CSmallVector`, in the class (Ego_r.pdb) | 0x00A76A80 |

**The rows change from local classes to the shared headers (not a plain rename).** The rows wrote stand-ins for `CANavQuadTreeNode`, `CNavQuadTreeNode`, `CNavNavigableLeafNode`, `CNavBlockedQuadTreeNode`, `CBaseClassNonCopyable`, `CAFile`, `C2DVector`, `CSmallVector`, `CNavRegion`'s list, `CNavigatorExternalInterface`, `CGroundNavigatorExternalInterface`, `CObstacleNavigatorExternalInterface`, `CThingCreatureBase` with its component map, `CProgressDisplay`, `CAProgressDisplay`, `CTexture` and the strings. The shared headers of all of them were there already; only `~CSmallVector`, `Clear`, `size` and `operator[]` are new, behind a switch.

**0x004DF365 `CTCObstacle::OnInitialActivate`** is in the kit for the class table 0x01241D04, which it writes too: its copy of the deleting destructor 0x004DF507 called the destructor of the class, where Fable.exe has it expanded. Both PDBs mark that destructor as written; it stands empty in the class now, as in 0x004DF4E7.

**One unit of four constructors.** Fable.exe expands the constructor of `CANavQuadTreeNode` (0x00A76370) in the constructors of `CNavQuadTreeNode` (0x00A76580), `CNavBlockedQuadTreeNode` (0x00A768C0) and `CNavNavigableLeafNode` (0x00A772D0). All four are ordinary functions of one source file (lib_nav_quad_tree.obj in both PDBs, and in this order in Fable.exe), so they stand in the file of 0x00A76370 and the other three rows are thin rows of it. 0x00A76370 stays strong.

**0x00A76A80, the destructor of `CNavNavigableLeafNode`**, holds the body of `CSmallVector::resize` 0x00A7DB10, because the compiler uses what it knows of that function. The landed text had another body for it, so its copy differed from Fable.exe (127 bytes for 179). It has the body of the function's own row now, and the copy is equal.

**0x013D2834 is `CNavigatorExternalInterface::AgentLists`** (Ego_r.pdb, FableWin.pdb), a list of pointers to vectors of `CSteeringAgent` pointers. 0x006CDD50 had it as `g_registeredObstacles`, a list of a made-up `CNavigatorObstacles`; it uses the shared declaration now, as 0x006CE670 and 0x006CD890 do.

**Copies that differed at HEAD and are equal now:** the deleting destructor of `CObstacleNavigatorExternalInterface` 0x004DF507 in 0x004DF365; that of `CNavigatorExternalInterface` 0x004DF532 in 0x006CDD50 and 0x006CE670 (Fable.exe has the size form of 29 bytes, the objects had the speed form of 31), that of `CANavQuadTreeNode` 0x00A19C00 in 0x00A76370 and 0x00A76580, the constructor 0x00A76370 in 0x00A76580 (unused), and `resize` 0x00A7DB10 in 0x00A76A80. The objects of 0x00499CE0 and 0x00499FB0 have no copy of a landed function that differs, before or after.

**0x00497850 `InitialiseTextures` and 0x00497860 `SetToDisplayText`** of `CAProgressDisplay` are empty bodies in the class, as engine/CAProgressDisplay.h has them. In FableWin.pdb they stand directly behind the first user, the constructor of `CProgressDisplay`, and before the deleting destructor of their class (#1 to #5 of progress_debug_display.obj); in Ego_r.pdb they stand with it at the end of the object (#17 to #19), and in Fable.exe next to it. The interface has no source file of its own.

**0x00A772D0** has the list of regions as `const std::list<CNavRegion>&` in both PDBs; its row had a made-up `CRegionList&`. The callers 0x00A79A30 and 0x00A7AF60 use the name of the PDBs already.

**0x0049B460 `IsActive`** is virtual in both PDBs (`UBE`), slot 6 of 0x012388B4; the landed name was that of an ordinary function. No landed row calls it by either name.

**Second names.** 0x004A6E30 binds `??_ECNavigatorManagerExternalInterface` to 0x0049CDD0 and 0x004DF365 binds `??_ECNavigatorExternalInterface` to 0x004DF532: the compiler writes the slot of a deleting destructor under this second name. Nothing changes there.

**Pick-any copies of strong constructors, as at HEAD.** Rows outside the kit keep an inline copy of the constructor of `CANavQuadTreeNode` 0x00A76370 (0x00A76900, 0x00A76A30, 0x00A79930, 0x00A79B30, 0x00A7A570, 0x00A7A8D0, 0x00A7D990, 0x0122AAD0, 0x012243D0), of `CNavBlockedQuadTreeNode` 0x00A768C0 (0x0122AAD0, 0x012243D0) and of `CProgressDisplay` (0x0049B7D0). The names and those copies are the same before and after; the kit adds none.

**One landed row runs with the kit.** 0x0049B7D0, the deleting destructor of `CProgressDisplay`, is a thin row of 0x00499CE0, a file that the kit changes. Its own text stays as it is, and its function keeps Fable.exe's bytes. So the checks below count 25 rows, not 24.

**Tests.** Three tests change with the names of their functions: 0x0049B460, 0x004DF3D4 and 0x004DF46E call them as virtual member functions now. They check the same results as before. The test of every row was run with the new text and passes.

**Comments.** The rows have full names in their `// Leaf:` lines now; the head comments of the thin rows are new, and notes on local classes that are gone are left out there.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00497870, 0x00499CE0, 0x00499FB0, 0x0049CDD0, 0x004DF365, 0x004DF507, 0x004DF532, 0x006CDD50, 0x006CE670, 0x00A19C00, 0x00A75C20, 0x00A76370, 0x00A76580, 0x00A768C0, 0x00A76A80, 0x00A772D0, 0x00A7D900, 0x00A80340.
- Slot names against the homes: all 970 slots of the 11 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 25 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- `CNavigatorExternalInterface::AgentLists` 0x013D2834 is protected in all three PDBs (`@@1V`); the shared header and the landed rows of six files (0x006CC1E0, 0x006CD890, 0x006CE670, 0x00A47D10, 0x00A47D80, 0x01224320) have it public (`@@2V`). 0x006CDD50 takes the landed spelling, so that the address has one name; the access letter changes for all of them together in a later name kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 25.
- Behaviour tests (`logs/kit_tests.log`): 25 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 25 rows pass, 0 stop.
- Call targets (step 4c): C_NAVTAB_1: 82 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NAVTAB_1: 25 rows read, 5 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 25 row objects, 0 clashes; 12 new self names, 19 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NAVTAB_1 renamed homes 12 call sites 3 groups to look at 1
- Local classes (`local_models.py`): 24 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 278 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 2 homes, 0x00497850, 0x00497860, go from strong to pick-any: 2 with the reason in HOME_CHANGE.tsv (0x00497850, 0x00497860).

## Landing

- Queue subject: land: the navigation classes write their whole class tables, 24 rows
- Body: The nodes of the navigation quad tree, the navigator interfaces and the progress display had local copies of their classes, whose objects wrote class tables of one to three slots where Fable.exe has up to 25. The rows use the shared headers now, and every slot has the name of the PDBs.
