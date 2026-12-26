# C_MAPTAB_1: the map classes write their whole class tables, 13 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

13 rows. 5 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_MAPTAB_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0081E7E0 | `void CMap::Clear(void)` | `void CMap::Clear(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00820E20 | `void NManager00820e20::CMap::Destroy(void)` | `CMap::~CMap(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008270C0 | `void * CScriptedMapBrush_scalar_deleting_destructor(CScriptedMapBrush *, int, unsigned ...` | `void * CScriptedMapBrush::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00827870 | `float CMap_DrawGetSeaLevel(CMap *, int, int)` | `float CMap::DrawGetSeaLevel(float) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x008278B0 | `void * CMap::ScalarDeletingDestructor(unsigned int)` | `void * CMap::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00824580 | `void std::_List_base<CScriptedMapBrush>::clear(void)` | 0x00820CC0, 0x008224E0 |
| 0x00824DD0 | `std::vector<CScriptedMapBrush::CScriptedMapCell>::vector<CScriptedMapBrush::CScriptedMapCell>(std::vector<CScriptedMa...` | 0x00827040 |
| 0x00825CF0 | `CMap::CScriptedMapBrushUpdateArea * std::vector<CMap::CScriptedMapBrushUpdateArea>::erase(CMap::CScriptedMapBrushUpda...` | 0x00820CC0, 0x008224E0 |
| 0x00826000 | `std::set<unsigned __int64, std::less<unsigned __int64>>::set<unsigned __int64, std::less<unsigned __int64>>(std::set<...` | 0x00827040 |
| 0x008267C0 | `std::map<unsigned __int64, CScriptedMapBrush::CThingPosAndOrientation, std::less<unsigned __int64>>::map<unsigned __i...` | 0x00827040 |
| 0x008F6050 | `void CHeightMap::Clear(void)` | 0x0081E7E0 |
| 0x0099A300 | `CBaseClassNonCopyable::~CBaseClassNonCopyable(void)` | 0x00820E20 |
| 0x0099EAE0 | `CCharString::~CCharString(void)` | 0x00820E20 |
| 0x01272494 | `const CIDrawMap::`vftable'` | 0x00820E20 |
| 0x01272524 | `const CMap::`vftable'{for `CBaseClassNonCopyable'}` | 0x00820E20 |
| 0x0127252C | `const CMap::`vftable'{for `CIDrawMap'}` | 0x00820E20 |

**Not a plain rename.** The class table of `CMap` (0x0127252C) has 14 slots in Fable.exe and that of `CIDrawMap` (0x01272494) has 10; the objects wrote one to three. That of `CScriptedMapBrush` (0x01272518) has two; three objects wrote a third one. A call through a missing slot would read the bytes behind the table. The kit has 13 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01272494 | `CIDrawMap` | 10 | 1, 3 | 0 | 10 | 0 | 0x0081E250 0x0081E7E0 0x00820CC0 0x00820E20 0x008224E0 0x00827880 0x008278B0 |
| 0x01272518 | `CScriptedMapBrush` | 2 | 2, 3 | 0, 1 | 2 | 0 | 0x00827040 0x008270C0 0x0082E600 0x0082E6E0 0x0082E780 |
| 0x01272524 | `CMap (for CBaseClassNonCopyable)` | 1 | 1 | 0 | 1 | 0 | 0x0081E250 0x0081E7E0 0x00820CC0 0x00820E20 0x008224E0 0x00827880 0x008278B0 |
| 0x0127252C | `CMap (for CIDrawMap)` | 14 | 3 | 0 | 14 | 0 | 0x0081E250 0x0081E7E0 0x00820CC0 0x00820E20 0x008224E0 0x00827880 0x008278B0 |

**Renamed homes.** 5 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x0081E7E0 | `?Clear@CMap@@QAEXXZ` | `?Clear@CMap@@IAEXXZ` |
| 0x00820E20 | `?Destroy@CMap@NManager00820e20@@QAEXXZ` | `??1CMap@@UAE@XZ` |
| 0x00827870 | `?CMap_DrawGetSeaLevel@@YIMPAVCMap@@HH@Z` | `?DrawGetSeaLevel@CMap@@UBEMM@Z` |
| 0x008270C0 | `?CScriptedMapBrush_scalar_deleting_destructor@@YIPAXPAVCScriptedMapBrush@@HI@Z` | `??_GCScriptedMapBrush@@UAEPAXI@Z` |
| 0x008278B0 | `?ScalarDeletingDestructor@CMap@@QAEPAXI@Z` | `??_GCMap@@UAEPAXI@Z` |

**Deleting destructors.** 2 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x008270C0 0x008278B0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0081E250 | CIDrawMap | none |
| 0x0081E7E0 | CGameMapGrid CMap | none |
| 0x00820CC0 | C2DBoxI C2DCoordI CAllocProxy CAllocator CBaseClassNonCopyable CHeightMap CIDrawMap CMap CMapInit CRetailVector CScriptedMapBrushList CScriptedMapBrushUpdateArea CThemePaletteEntry CVectorBase node scoped_ptr | none |
| 0x00820E20 | CBaseClassNonCopyable CCharString CCharStringData CMap CWorldMap Context Control Node Object Strings Target vector | none |
| 0x008224E0 | C2DBoxI C2DCoordI CAllocProxy CAllocator CBaseClassNonCopyable CHeightMap CIDrawMap CMap CMapInit CRetailVector CScriptedMapBrushList CScriptedMapBrushUpdateArea CThemePaletteEntry CVectorBase node scoped_ptr | none |
| 0x00827040 | C2DBoxI CCharString CScriptedMapBrush CScriptedMapCellVector CThingIDSet CThingPosMap | none |
| 0x00827870 | CMap | none |
| 0x00827880 | C2DBoxI C2DCoordI CAllocProxy CAllocator CBaseClassNonCopyable CHeightMap CIDrawMap CMap CMapInit CRetailVector CScriptedMapBrushList CScriptedMapBrushUpdateArea CThemePaletteEntry CVectorBase node scoped_ptr | none |
| 0x008278B0 | CMap | none |
| 0x0082E600 | C2DBoxI C3DAngles CCharString CScriptedMapBrush CScriptedMapBrushInit CScriptedMapCell CThingPosAndOrientation _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy allocator less map pair set vector | none |
| 0x0082E6E0 | C2DBoxI C3DAngles CCharString CScriptedMapBrush CScriptedMapBrushInit CScriptedMapCell CThingPosAndOrientation _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy allocator less map pair set vector | none |
| 0x0082E780 | C2DBoxI C3DAngles CArray CCharString CScriptedMapBrush CScriptedMapCell CThingPosAndOrientation _Identity _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st _Vector_base __false_type __true_type __type_traits allocator less map pair set vector | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CIDrawMap.h | FABLE_RETAIL_CIDRAWMAP_INLINE_DTOR | the written, empty destructor in the class | 0x00820CC0 0x00820E20 0x008224E0 0x00827870 |
| engine/CMap.h | FABLE_RETAIL_CMAP_CLASS | `CMap` with bases, virtual functions, constructors, destructor, protected functions and typed containers; `CMapInit` | 0x00820CC0 0x00820E20 0x008224E0 0x00827870 |
| engine/CScriptedMapBrush.h | FABLE_RETAIL_CSCRIPTEDMAPBRUSH_CTORS | the two written constructors | 0x00827040 0x0082E600 0x0082E6E0 0x0082E780 |
| engine/CWorldMap.h | FABLE_RETAIL_CWORLDMAP_DEREGISTERSCRIPTEDMAPBRUSH | `DeregisterScriptedMapBrush` 0x004FE5B0 (all three PDBs) | 0x00820E20 |

**The rows change from local classes to the shared headers (not a plain rename).** The constructors and the destructor wrote stand-ins for `CMap`, `CIDrawMap`, `CMapInit`, `CScriptedMapBrush`, `CScriptedMapBrushInit`, `C2DBoxI`, `CBaseClassNonCopyable`, the STLport containers and the strings. The shared headers were there already; `CMap` gets its bases, virtual functions, constructors and typed containers behind one switch, with the slots of Fable.exe, which are those of Ego_r.pdb. `CMapInit` (two `long`, a written constructor in both PDBs) had no shared header and stands in engine/CMap.h, before its only user.

**0x00820E20 is `~CMap`.** It stores both class tables of `CMap` (0x0127252C, 0x01272524), the deleting destructor 0x008278B0 calls it, and it destroys the members in reverse order of the class record. The landed name was `Destroy` in a made-up namespace; its test keeps the model it had.

**One unit of two functions.** Fable.exe expands `Clear` (0x0081E7E0) in the constructor 0x00820CC0. Both are ordinary functions of map.obj in both PDBs, so they stand in the file of 0x00820CC0 and the row of `Clear` is a thin row of it. Both PDBs have `Clear` protected (`IAE`); no landed row calls it by either name.

**0x00827040, the copy constructor of `CScriptedMapBrush`,** is marked compiler-generated in Ego_r.pdb and FableWin.pdb, and both have it in map.obj, away from scripted_map_brush.obj, where the written constructors stand. The class does not declare it; a small unused function in the row's file copies a brush, so that the compiler writes it.

**`~CIDrawMap`** is marked written in both PDBs and is expanded in `~CMap` and in its own deleting destructor 0x0081E250, so it stands empty in the class.

**0x00827870 `DrawGetSeaLevel`** is slot 8 of `CMap`'s table and takes a `float`; the landed name was that of an ordinary function with two spare integers.

**Other work on the same headers.** A later header kit of this account adds a switch for `CWorldMap::ApplyScriptedMapBrush` (0x004FE510) to engine/CWorldMap.h; this kit goes first, and the later one takes this version. The older draft DTOR_1 only declares the virtual destructor of `CScriptedMapBrush` in 0x00827040 and 0x0082E600, which the shared header does here; the draft SIG_2 changes engine/CMap.h and engine/CWorldMap.h for other rows (0x0081E960, 0x00820C90, 0x004FE510), and nothing of it is needed here.

**Tests.** One test changes with the name of its function: that of 0x00827870 calls `DrawGetSeaLevel` as a member function now and checks the same value. The test of every row was run with the new text and passes.

**Comments.** The head comments of the thin rows are new; notes on local classes that are gone are left out there.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x0081E250, 0x00820CC0, 0x008224E0, 0x00827040, 0x00827880, 0x0082E600, 0x0082E6E0.
- Slot names against the homes: all 185 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the objects of the 13 compiled rows differs from its home, the landed rows that run with the kit included.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00824580: 0x008254C0; 0x0099A300: 37 rows; 0x0099EAE0: 0x00591F62, 0x005DCF70, 0x006D41F0, 0x006E11F0, 0x009EB590.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 13.
- Behaviour tests (`logs/kit_tests.log`): 13 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 13 rows pass, 0 stop.
- Call targets (step 4c): C_MAPTAB_1: 82 references, 0 BAD, 0 BAD VALUE, 2 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_MAPTAB_1: 13 rows read, 4 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 13 row objects, 0 clashes; 10 new self names, 11 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 6.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_MAPTAB_1 renamed homes 9 call sites 5 groups to look at 0
- Local classes (`local_models.py`): 13 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 210 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- Header text (`hdreq.py`): 507 landed rows can reach the four headers, 0 outside the kit change. The three plain size and offset checks of engine/CIDrawMap.h that stand behind the new text keep their old line numbers (FABLE_STATIC_ASSERT_AT), because the number is part of the text that the compiler sees.
- The rows built are the rows claimed: 13.
- `erase` 0x00825CF0 has another signature in the PDBs, whose builds use another container library than Fable.exe (iterator classes in place of plain pointers); the name is that of the landed home.
- **Selection change (step 7d).** 3 homes, 0x00827040, 0x008270C0, 0x008278B0, go from strong to pick-any: 2 deleting destructors, 1 with the reason in HOME_CHANGE.tsv (0x00827040).
- Full gate, all steps, on this stage: GATES_PASS on 44682288f9 (`logs/land_check.log`).

## Landing

- Queue subject: land: the map classes write their whole class tables, 13 rows
- Body: CMap, its interface CIDrawMap and CScriptedMapBrush had local copies in most of these rows, whose objects wrote class tables of one to three slots where Fable.exe has 14 and 10, or three where it has two. The rows use the shared headers now, and every slot has the name of the PDBs.
