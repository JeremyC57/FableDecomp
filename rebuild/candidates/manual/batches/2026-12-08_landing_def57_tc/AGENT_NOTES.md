# Agent DEF57 (2026-12-08): the DEF naming lane after DEF56 (worktree wt_DEF57)

## Running count
- Runs handed back: 2. Rows: 4.
  - tc: 0x00589C55 class port (T3 nf334 pull), 0x005931F5 self respell; both RELOCATION_MATCH strict.
  - te: new rows 0x00593EE9 (~map stub) and 0x00593A08 (~list stub); both RELOCATION_MATCH strict (sandbox manifest); R56-2 new-row recipe.
- Runs held: 1 (td, 1 row: 0x00594CD2 ??_GCTCInventory), on ruling Q57-1.
- Landing order: tc (pull T3 nf334 0x00589C55; copy HEADERS/engine/CTCInventoryItem.h), then te (new-row recipe; 0x00593A08 needs tc's
  ~_List_base binding), then td (held/td) once Q57-1 is ruled.

## Status
| run | rows | what | state |
|---|---|---|---|
| tc | 0x00589C55, 0x005931F5 | replaces DEF56's held tb: the nf334 class port of ~CTCInventory onto engine/CTCInventory.h (PASS22 complete class) + the self respell of its list member's ~_List_base<CEditBox*> | handed back (runs/tc) |
| te | 0x00593EE9, 0x00593A08 (new) | the unreferenced ~map / ~list tail-jump stubs 0x00589C55's port emits; FableWin one-PDB spellings; manifest lines in MANIFEST_ROW.tsv | handed back (runs/te) |
| td | 0x00594CD2 | thin row: ??_GCTCInventory beside tc's vftable (DEF48 0x005D88FA precedent); self respell of the made-up `?CTCInventory_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | held (Q57-1, HELD.tsv; saved in held/td, not under runs/) |

## Header changes
- engine/CTCInventoryItem.h (overlay, add-only): `FABLE_RETAIL_CTCINVENTORYITEM_CLEARCACHEDDEFS` declares `static void __fastcall ClearCachedDefs();`
  (Ego_r 0x0055A280 + FableWin 0x01E04120 `?ClearCachedDefs@CTCInventoryItem@@SIXXZ`). The header is outside DEF56's named set; it is not in
  BRIEF_BEH67's set (BEH's: NScript*, NCreatureMode*, CAIStateGroup*, CLevelScriptNoMasterBase, CGlobal_DebugCycleThroughSpeechScript,
  CThingSearchTools) nor UNMATCHED. Recorded in HEADER_REQUESTS.tsv for the coordinator.

## Learned
- 0x00589C55 (tb) is answered by the full class port; nothing blocks it now. The T3 line is pulled in runs/tc/T3_PULL.tsv.
- 0x004DD56C is a ~_List_base (clear 0x004DBC3A), not a tree; its binder is 0x004E3275 (`??1CMember_004dd56c@@QAE@XZ`). Retail 0x004DFAC0 = `jmp 0x004DD56C`.
- 0x00593ED0's binder is the ctor 0x00590D32 (row-local model, `#pragma optimize("y", off)`): the map unit needs that ctor ported first.
- Stub rows with no manifest line grade OUTSIDE_MANIFEST unless FABLE_ROOT's manifest carries them: graded in a symlink sandbox ($A/sbx) with
  MANIFEST_ROW.tsv appended (run te). land_check pre cannot take new rows (stale needs orig/): the R56-2 batch_template recipe lands them.
- The ~map<long,NUISystem::CComponent*> and ~list<NUISystem::CEditBox*> spellings are in FableWin.pdb (one PDB set): no descriptive line.
- Grading a thin row before its parent lands: a source overlay (x/tdovl) with the parent at src/compiled/<aa>/<bb>/ beside inc/; the overlay is searched first.
- Not reached this session (HELD.tsv): 0x00593ED0 (needs the ctor 0x00590D32 port), 0x004DD56C (binder 0x004E3275's class), the made-up
  iterator selves 0x004293DB..0x005CBF58, the distance selves 0x0042A8BD / 0x004753B1, D55-1, scope 2 and 3.
