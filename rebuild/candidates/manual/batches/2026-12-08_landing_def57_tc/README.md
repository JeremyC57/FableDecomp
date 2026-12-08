# Landing DEF57 (2026-12-08): ~CTCInventory 0x00589C55 onto engine/CTCInventory.h (T3 nf334 answered), its two container destructors

Two records land 4 rows, with 5 tracker moves; agree_pdb 34,130 → 34,133.

| record | rows | kind |
|---|---|---|
| this (tc) | 0x00589C55 `??1CTCInventory@@UAE@XZ` ported onto engine/CTCInventory.h (the PASS22 complete class) with the shared STLport containers and the CTCInventoryBase / CBase headers; the row-local model is gone. It answers T3 nf334's 0x00589C55 line (the class port of its destructor family), which is retired here (`T3_PULL.tsv`). This replaces DEF56's held tb (Q56-1). New model test, same pass pattern. Strict: HEADER_POLICY at HEAD → RELOCATION_MATCH PASS. 0x005931F5: made-up self `??1list_T_005931f5@std@@QAE@XZ` → STLport `??1?$_List_base@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE@XZ` (the port's own call and COMDAT, pk EQ at 0x005931F5); LEAF_MISMATCH at HEAD → RELOCATION_MATCH PASS; catalog relabelled | port + respell |
| `..._te` | New rows 0x00593EE9 `??1?$map@JPAVCComponent@NUISystem@@...@std@@QAE@XZ` (retail `jmp 0x00593AC7`) and 0x00593A08 `??1?$list@PAVCEditBox@NUISystem@@...@std@@QAE@XZ` (retail `jmp 0x005931F5`), unreferenced stubs, the landed 0x004DF885 / 0x004DF54F forms; both spellings in FableWin.pdb only (one PDB set) | new x2 |

Table (tc): 4 deletes, 3 adds, all witness 0x00589C55. **For account B** (a new row calling an old spelling no longer binds):
- `??1CComponentByLongMap@@QAE@XZ 00593ac7` → `??1?$_Rb_tree@JU?$pair@$$CBJPAVCComponent@NUISystem@@@std@@...@std@@QAE@XZ`
- `??1CEditBoxList@@QAE@XZ 005931f5` → `??1?$_List_base@PAVCEditBox@NUISystem@@...@std@@QAE@XZ`
- `??1CRetailHandleVector@@QAE@XZ 00440c40` deleted (the vector spelling is already bound, witness 0x0057846F)
- `?ClearCachedDefs_005d9320@CTCInventory@@QAEXXZ 005d9320` → `?ClearCachedDefs@CTCInventoryItem@@SIXXZ` (Ego_r + FableWin)

## Rulings (coordinator)
1. **Q57-1: no, td waits.** td (0x00594CD2 `??_GCTCInventory@@UAEPAXI@Z`, a thin row of tc's file) grades strict RELOCATION_MATCH, but the
   landed ctor 0x00590D32's object emits a frame-pointer copy of that COMDAT that turns NEQ once bound (R41-1). As Q56-1, it waits for the
   ctor 0x00590D32's port onto engine/CTCInventory.h (queued `PRIORITY def58`). The run stays in the agent's `held/td`.
2. **Q57-2: no descriptive line for a plain std:: spelling.** GOTCHAS (landing beh34, 2026-12-07): STLport instantiation names track as
   agree_std; a descriptive_names line demotes them. tc's line for 0x005931F5 is not applied (`AGENT_DESCRIPTIVE_NAMES_not_applied.tsv`),
   and DEF56 ta's line for 0x00593AC7 (same kind) is removed by this landing (hook `session_kit/desc_remove.py 00593ac7`). Both move to agree_std.
3. **Header:** engine/CTCInventoryItem.h, add-only `FABLE_RETAIL_CTCINVENTORYITEM_CLEARCACHEDDEFS` (`static void __fastcall ClearCachedDefs();`,
   Ego_r + FableWin), claimed as an A header item today. Outside DEF56's named set; nobody else holds it.

## Coordinator checks
- Synced with FullDecomp-B before the land (merged 5e8eaeaacc: B's docs / claims for its unmatched-row authoring; no header, no row).
- Every row file equalled HEAD (agent base 37b88c577e; no row or header changed since).
- Header: `coordinator/PPID_CTCInventoryItem.txt`: with HEAD's header as overlay, 175 landed includers preprocess identically except
  0x00589C55 itself (the row that defines the opt-in macro); 0 errors.
- land_check (`session_kit/run_template.sh`, tc):
  - First attempt: the lander held both rows on "open claim". A's own 2026-12-08 queue claim listed the addresses in its note, and
    land_scripted scans the whole newest line. The queue claims were restated without addresses, the partial outputs reverted, and it was rerun
    (GOTCHAS line).
  - pre PASS; land 2 / 2, 0 held; multi-target 21 → 21.
  - Tracker: exactly the 3 expected moves: 0x005931F5 and 0x00593AC7 split_unknown → agree_std, 0x005D9320 split_fixable → agree_pdb.
  - pk_all --leaf OK (0 leaf-referenced NEQ). Witness OK (control 6 / 6).
- Derived slot lines: 37 proposed; slotscreen kept 33 and skipped 4 CONFLICTs. These are made-up or QAE selves at 0x005907A6 / 0x00591E5E /
  0x00591E8C and the `??_E` at 0x00594CD2. Of the 33, all are PDB spellings and 32 are applied (`DERIVED_TABLE_CHANGES_applied.tsv`).
  One is held (`..._held.tsv`): `?OnCreate@CTCInventory@@UAEXXZ` at 0x00582944 would give that address a second spelling, because its row's leaf
  is `?OnCreate@CTCInventory@@QAEXXZ` (agree_unverified → split_fixable). It is queued as a self flip. After the 32 lines the tracker
  moves 0.
- te (`session_kit/batch_template.sh`, R56-2): manifest lines appended; `vland --land` strict RELOCATION_MATCH PASS 2 / 2; objcheck9 0 bad
  of 2; multi-target 21 → 21; tracker 2 moves (None → agree_pdb for both).

## Open (`PRIORITY def58`, NAME_FIXES_QUEUE.tsv)
td / Q57-1 (the 0x00590D32 ctor port), 0x00593ED0 (same dependency), 0x004DD56C (list dtor; binder 0x004E3275's class unidentified), the
0x00582944 self flip, the agent's vtmi BAD slots (AGENT_NAME_FIXES / AGENT_R522_7), the iterator / distance selves, D55-1, DEF57 scopes 2-3.
