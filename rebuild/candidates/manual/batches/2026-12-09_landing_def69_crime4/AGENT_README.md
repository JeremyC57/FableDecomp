# run crime4 (agent DEF69, 2026-12-09): the last made-up binder lines at 00512da0 / 00638ee0; two propagated-label rows take their PDB names (PRIORITY nfb21, D-DEF64-6)

HAND_TABLE_CHANGES is empty. Two shared headers get one add-only opt-in each (HEADERS/, ppid 30 same + 2 control same, 0 DIFF). No test, T3, catalog-flag or
descriptive change; relabel.tsv has 2 lines. Rows: 0x00638180, 0x0075DCF0, 0x006381A0, 0x00638340 (all A's landed rows; checked 2026-12-09 against
UNMATCHED_ROWS.tsv, pending/2026-12-09_b_authoring, batches/*acctB*/rows.txt and T3_PORT_QUEUE columns 2 / 3: no hit).
Order: independent of crime2 / crime3 sources; the 00512da0 tracker move needs crime3's delete of the 006bbe30 line (main has it).

| row | self | what |
|---|---|---|
| 0x00638180 | `?CTCLook_IsTurningBody@@YI_NPAXHH@Z` -> `?SetGameMapActive@CThingMapManager@NThingMap@@IAEXJ@Z` | `ActiveGameMaps.insert(game_map)` on engine/CThingMapManager.h (opt-in FABLE_RETAIL_CTHINGMAPMANAGER_SETGAMEMAPACTIVE: protected declaration) |
| 0x0075DCF0 | `?IsTurningBody@CTCLook@@QAE_NUArg@@@Z` -> `?AddAnimIndexToAvailableAnimList@CTCCameraPointScriptedSpline@@QAEXJ@Z` | `ValidAnimList.insert(anim_index)` on engine/CTCCameraPointScriptedSpline.h (opt-in FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_ADDANIMINDEX: public declaration) |
| 0x006381A0 | unchanged `?AddGameMapWithArea@CThingMapManager@@QAEXJABVC2DBoxI@@@Z` | made-up CLongSet -> `std::set<long>`; the insert goes through an in-line `SetGameMapActive(map)` (see below) |
| 0x00638340 | unchanged `?RemoveGameMap@CThingMapManager@@QAEXJ@Z` | made-up CLongSet with forced-inline bounds -> `std::set<long>` erase(key), the header's STLport text (ERASE_KEY + ERASE_KEY_DISTANCE), through an in-line `SetGameMapInactive(map)` |

## Names (read in ghidra_out/egor_pdb_names.tsv, fablewin_pdb_names.tsv, struct_layouts_egor.tsv on 2026-12-09)
- 0x00638180: both PDB name sets carry `?SetGameMapActive@CThingMapManager@NThingMap@@IAEXJ@Z` (Ego_r 0x00678AF0, FableWin 0x02220B50). Body evidence: the callee is
  the set<long> insert_unique 0x00512DA0 on this+0x20 = ActiveGameMaps (the shared header asserts the retail layout); the function sits between the manager's
  0x006380C0 and AddGameMapWithArea 0x006381A0; and AddGameMapWithArea only byte-matches when this body is expanded in line (with `ActiveGameMaps.insert(map)`
  written directly the row is 340 bytes against retail's 348: retail copies the by-value index to a temporary first). Inference: no other void(long) member of
  the class inserts into the set (AddGameMap 0x00638310 and RemoveGameMap 0x00638340 are landed).
- 0x0075DCF0: both PDB name sets carry `?AddAnimIndexToAvailableAnimList@CTCCameraPointScriptedSpline@@QAEXJ@Z` (Ego_r 0x0076D630, FableWin 0x025CAEB0). Body
  evidence: insert_unique 0x00512DA0 on this+0xC0 = ValidAnimList (header assert); neighbours 0x0075D8B0 and 0x0075DDF0 are the same class. Inference: it is the
  class's only void(long) member in the PDB.
- The in-line members of the two binder rows are named from the same PDB sets (SetGameMapActive, SetGameMapInactive `IAEXJ`).

## Not done here (FLAGS / NAME_FIXES at the agent root)
- 0x006381A0 / 0x00638340 keep their landed selves on a row-local, un-namespaced `CThingMapManager` (PDB: `...@CThingMapManager@NThingMap@@IAEXJABVC2DBoxI@@@Z` and
  `...@NThingMap@@QAEXJ@Z`). Their respell needs the binders 0x00638310 (T3 nf378) and 0x004FEDE0 and a port of the row-local vector stand-ins: a unit of its own.
  Consequence: the two rows emit NOADDR in-line copies `?SetGameMapActive@CThingMapManager@@QAEXJ@Z` / `?SetGameMapInactive@CThingMapManager@@QAEXJ@Z` (local-model
  spellings; no table line).
- 0x00AD3940 carries the same propagated self `?IsTurningBody@CTCLook@@QAE_NUArg@@@Z` (calls 0x00514C10); not examined.
- The two behaviour tests are unchanged and still model the old stand-ins (their PASS is not coverage of the new bodies; as F-DEF68-7).

## Tables
- SELF_SYMBOLS: 2 respells. relabel: 2 lines (catalog module / name were CTCLook / IsTurningBody).
- TABLE_CHANGES: 4 deletes, no add (`?Sub_Compute@@YI_NPAUSub@@PAH11@Z` 00512da0/00638180; `?Compute@SubObj@@QAE_NPAULoc@@PAUArg@@@Z` 00512da0/0075dcf0;
  `?insert_unique@CLongSet@@...` 00512da0/006381a0; `?erase@CLongSet@@QAEXUiterator@1@0@Z` 00638ee0/00638340). The STLport pairs are already bound (witnesses 00514230, 00639590).

## Gates (evidence/)
- Non-strict: 4 x RELOCATION_MATCH PASS at head, new and after. Strict: 0x00638180 and 0x0075DCF0 HEADER_POLICY -> RELOCATION_MATCH PASS; 0x006381A0 / 0x00638340
  HEADER_POLICY as at HEAD (R-NFB11-3).
- relsym 0 problems (head, new, after). pk: 0 gained NEQ; 0x006381A0 keeps 1 NEQ inherited from HEAD (`_M_insert_overflow` stand-in at 0x00639090); 0x00638340
  10 EQ (all tree copies EQ). postsim 0 holds (first allgates pass printed 1 hold because lcrest's pk_head files came out empty once; rerun: 0, POST_SIM.txt is the rerun).
- purity genuine x4; passchk 0 bad; ppcheck 4 same; ppid 30 same / 0 DIFF; vtgate2 / vtmi OK; land_check pre PASS, rest PASS.
- witness: 3 of 3 table lines reproduced, 0 rows with a missing pair; 3 other-spelling pairs, all HEAD's own stand-ins untouched by this run (CThingMap ctor 0x0085D370,
  `_M_insert_overflow` 0x00639090, `__find` 0x006387F0).
- Tracker (main, fresh before): exactly EXPECTED_MOVES.tsv (5 moves; 00ad3940 is a side effect explained there).
