# run tmap (agent DEF70, 2026-12-09): the NThingMap::CThingMapManager game-map unit (RN69D-2 (a), F-DEF69-3 / -4 / -6, T3 nf378)

HAND_TABLE_CHANGES is empty. **T3: land with `--release-t3` for nf374 and nf378** (see "T3" below). Base: wt_T1B2 at 1778ef2e76.
7 rows: 5 self respells (3 full ports onto shared headers, 1 port of a generated stand-in, 1 declaration-only respell) + 2 binder ports.
Table: 5 deletes + 5 adds. Header: engine/CThingMapManager.h, one add-only opt-in. relabel 4 lines. T3_PULL 1 line. No catalog, test or descriptive change.

Rows (rowchk 2026-12-09 on each: UNMATCHED 0, B pools 0, acctB rows.txt 0, no open claim; T3 as below):
| row | self | what |
|---|---|---|
| 0x006381A0 | `?AddGameMapWithArea@CThingMapManager@@QAEXJABVC2DBoxI@@@Z` -> `?AddGameMapWithArea@CThingMapManager@NThingMap@@IAEXJABVC2DBoxI@@@Z` | full port onto engine/CThingMapManager.h (PLACE_PASS27 layout arm; ThingMaps / ActiveThingMaps are the header's CArray members), engine/C2DBoxI.h (four-coordinate ctor), engine/NThingMap_CThingMap.h (ctor). `SetGameMapActive` 0x00638180 is a same-TU out-of-line body (retail expands it in line); `vector<CThingMapInfo*>::_M_insert_overflow` 0x00639090 is the STLport header body, kept out of line (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE) |
| 0x00638340 | `?RemoveGameMap@CThingMapManager@@QAEXJ@Z` -> `?RemoveGameMap@CThingMapManager@NThingMap@@QAEXJ@Z` | full port: the same headers plus engine/CWorld.h (`GetWorldMap()`, slot 12) and engine/CWorldMap.h (`GetMapBox`, FableWin.pdb inline), `std::find` on stlport/fable_algorithm.h (FIND_RANDOM_DISPATCH + FIND_NOINLINE_BODY), `SetGameMapInactive` as a same-TU out-of-line body |
| 0x00638310 | `?AddGameMap@CThingMapManager_Methods@@QAEXJ@Z` -> `?AddGameMap@CThingMapManager@NThingMap@@QAEXJ@Z` | full port: `AddGameMapWithArea(game_map, PWorld->GetWorldMap().GetMapBox(game_map))` (was a derived stand-in calling a made-up `AddThingMap(long, CGameMapRecord*)`) |
| 0x006387F0 | `?Find_006387f0@@YIPAJPAJ0ABJUCIteratorTag@@@Z` -> `??$__find@PAPAVCThingMapInfo@CThingMapManager@NThingMap@@PAV123@@std@@YIPAPAVCThingMapInfo@CThingMapManager@NThingMap@@PAPAV123@0ABQAV123@ABUrandom_access_iterator_tag@0@@Z` | the generated `long*` stand-in ("one of 23 bodies") replaced by an explicit instantiation of the header's STLport `__find` over `CThingMapInfo**`. Status stays MATCH |
| 0x0085D370 | `??0CThingMap@NThingMap@@QAE@PAVCThingMapManager@1@ABUC2DBoxI@1@@Z` -> `??0CThingMap@NThingMap@@QAE@AAVCThingMapManager@1@ABVC2DBoxI@@@Z` | declaration-only edit of the row-local model (manager by reference, global `class C2DBoxI`). Joined the run because 0x006381A0 on the header binds this spelling |
| 0x004FEDE0 | unchanged (`?UnloadLevel@CWorldMap@@IAEXJ@Z`) | binder port: the row-local global `struct CThingMapManager` replaced by the header's light arm + the opt-in |
| 0x004FEEC0 | unchanged (`?UnloadRegion@CWorldMap@@IAEXJ_N@Z`) | binder port, same edit. NOT in the brief: it is the second landed caller of 0x00638340 (retail call at 0x004FEFF8) and shared the one table line witnessed by 0x004FEDE0; left out it would have gone unbound |

## Names (evidence)
- AddGameMapWithArea: Ego_r.pdb 0x00678D00 + FableWin.pdb 0x0221F850 (protected). RemoveGameMap: Ego_r 0x00678F40 + FableWin 0x0221FF20. AddGameMap: Ego_r 0x00678F10 +
  FableWin 0x0221F600. CThingMap ctor: Ego_r 0x00853B90 + FableWin 0x029D8D20. All read in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv.
- 0x006387F0 (STLport instance spelling; no PDB set carries STLport instance names, FableWin is a Dinkumware build): retail has two call sites, 0x006383CC
  (RemoveGameMap) and 0x00638B1A, both inside the thing-map manager's block; the address sits among that TU's STLport instances over CThingMapInfo; the port of
  0x00638340 emits this instance as a pick-any copy that pk reads EQ at 0x006387F0. The element type at the second call site (0x00638B1A) was NOT examined: the
  identification rests on the RemoveGameMap site plus adjacency (inference for the "which TU owns the copy" part; retail folds no identical COMDATs).
- Members: ThingMaps `CArray<CThingMapInfo>`, ActiveThingMaps `CArray<CThingMapInfo*>` (FableWin.pdb CArray ctor / dtor symbols over both), as the header had them.

## Header (add-only, HEADERS/engine/CThingMapManager.h)
`FABLE_RETAIL_CTHINGMAPMANAGER_GAMEMAPS`: protected `AddGameMapWithArea(long, const C2DBoxI&)` and `SetGameMapInactive(long)` in the PLACE_PASS27 arm; public
`RemoveGameMap(long)` and (only where `FABLE_RETAIL_LEVEL_LOADER_OBJECT_LOAD_PASS29` has not declared it) `AddGameMap(long)` in the common public part.
ppid (evidence/PPID_includers.txt): 23 landed includers same, 0 DIFF; control: the 5 rows that define the macro DIFF, the other 2 same.

## Tables
- SELF_SYMBOLS.tsv: 5 respells (above). TABLE_CHANGES.tsv: 5 deletes (`?AddThingMap@CThingMapManager_Methods@@...` 006381a0; `?RemoveGameMap@CThingMapManager@@QAEXJ@Z`
  00638340; `??$_M_insert_overflow@U__true_type@@@CThingMapInfoPtrVector@@...` 00639090; `??0CThingMap@@QAE@PAUCThingMapManager@@ABVC2DBoxI@@@Z` 0085d370;
  `?__find@@YIPAPAUCThingMapInfo@@...` 006387f0) and 5 adds (the new spelling of each pair, witnesses 00638310, 004fede0, 006381a0, 006381a0, 00638340).
- 0x00639090 has a landed row but no self_symbols line (its `// Leaf:` is a prefix of the added spelling); the add line gives it its first full spelling. Its row was not touched.
- relabel.tsv: 006381a0 / 00638340 / 00638310 -> NThingMap::CThingMapManager; 006387f0 -> std::__find<...>.
- Left out on purpose: the derive's `??_ECThingMap@NThingMap@@UAEPAXI@Z 0085ecf0` slot line (an `??_E` alias line; none taken so far, DEF68 note).

## T3
- nf378 `0x00638310` is resolved by this run: T3_PULL.tsv has the exact line.
- nf374 `0x004FEDE0` (col 2) is about ANOTHER row's binder, 0x004FF390 (RN67-1): not resolved here, to be set aside by the coordinator.
- nf374 `0x00436FB0` names binder 0x004FEDE0 in its reason text (CEngineManager::Get): not resolved here; land_check did not hold on it.
- land_check pre stops at the holds stage on exactly these two (evidence/land_check_pre.txt = the no-release log); lcrest with REL=nf374,nf378 is PASS
  (land_check_rest.txt; the REL=nf374-only log is kept as land_check_rest_REL_nf374_only.txt).

## Gates (evidence/)
- Non-strict: 7 x PASS at head, new, after (6 RELOCATION_MATCH, 0x006387F0 MATCH as before).
- Strict: 0x006381A0 / 0x00638340 HEADER_POLICY -> RELOCATION_MATCH PASS; 0x00638310 / 0x006387F0 LEAF_MISMATCH -> RELOCATION_MATCH / MATCH PASS; 0x004FEDE0 / 0x004FEEC0 /
  0x0085D370 stay HEADER_POLICY as at HEAD (the two binders lose their CThingMapManager warning; R-NFB11-3).
- relsym 0 problems (head and after). pk (main tables + run): 0 NEQ; 006381a0 4 EQ, 00638340 10 EQ. The same-TU / pick-any copies read EQ at their addresses:
  SetGameMapActive 0x00638180, _M_insert_overflow 0x00639090, __find 0x006387F0, the set<long> tree members; evidence/SAMETU_COPIES.txt is a direct byte compare
  of those and of SetGameMapInactive v retail 0x00638300 (16 bytes EQ). postsim 0 holds (37 gained NOADDR notes: header inlines such as GetMapBox, CArray operator[]).
- purity genuine x7; passchk 0 bad; ppcheck 7 same; vtgate2 / vtmi OK x7; land_check rest PASS (REL above); witness: 16 pairs reproduced, 0 rows with a missing pair.
- Tracker (main, fresh before): exactly EXPECTED_MOVES.tsv (5 moves).

## Not clean / left as debt
- Tests unchanged: they are self-contained models of the old stand-in bodies (same bytes); their PASS is not coverage of the ported sources (as F-DEF69-5).
- 0x00638300: `SetGameMapInactive` (Ego_r 0x00678E80 / FableWin 0x02220B90) is byte-equal to the same-TU body of row 0x00638340, and PDB order puts it between
  AddGameMapWithArea and AddGameMap, as retail has it. No row or self line added (F-DEF69-6 stays a flag, now with evidence); pk reads the copy NOADDR.
- 0x006387F0's source re-exports the protected nested type through a small derived class (`CThingMapInfoName_006387f0`) because VC7.1 refuses the protected
  name in a namespace-scope explicit instantiation (C2248). The helper adds no symbol to the object.
- 0x0085D370 keeps its row-local layout model (strict HEADER_POLICY as at HEAD); 0x004FEDE0 / 0x004FEEC0 keep their other row-local models and made-up binders
  (`?Get@CEngineManager@@SIAAV1@XZ` / `SIAAU1`, `?Find@@YIPAJ...`, `?IsNavigationMapLoaded@CNavigatorManager@@QBE_NJ@Z` v a `_Retail` self): untouched.
- Seen, not touched: 0x00638540 self `?Init@CThingMapManager@NThingMap@@QAEXPAVCWorld@@J@Z` v both PDBs `...QAEXAAVCWorld@@J@Z` (FLAGS).
- The row sources of 0x006381A0 / 0x00638340 each carry a same-TU body of a sibling (0x00638180 / 0x00638300): the five functions 0x00638180..0x00638340 are one
  retail TU slice and could become one Option S unit later.
