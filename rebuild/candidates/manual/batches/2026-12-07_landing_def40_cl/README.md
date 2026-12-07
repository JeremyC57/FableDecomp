# Landing DEF40 (2026-12-07): the tree `clear()` / `_M_erase` selves (cl), ConfiscateAllItems (ci), Copy (cp), F39-2 (ie5), `~vector<NInventory::CItem>` (vi)

Landing order cl, ci, cp, ie5, vi (8 rows).

| record | rows | kind |
|---|---|---|
| this (cl) | the tree `clear()` rows 0x00579353 / 0x005F8890 from the made-up `?OnKill@@` to the STLport `?clear@?$_Rb_tree@...` spellings 0x005F1B10 already binds, with their `_M_erase` callees 0x00578FA1 / 0x005F80F4 (made-up `?BuildTreeArray@@`) in the same run, so no address gets a second spelling; 2 adds; relabel | respell |
| `..._def40_ci` | 0x005BFA8E ported onto NInventory_CTCInventoryBase.h, self `?ConfiscateAllItems@CTCInventoryBase@NInventory@@QAEXXZ` (Ego_r + FableWin); 1 delete; relabel; 1 hand rewitness (`??1CItemVector@@QAE@XZ` to witness 0x005BFAC6) | port |
| `..._def40_cp` | 0x005BFB96 Copy ported onto the shared header, self `?Copy@CTCInventoryBase@NInventory@@UAEXABVCTCBase@@@Z`, on a new add-only `FABLE_RETAIL_CTCINVENTORYBASE_MENUDISPLAYLISTS` (the two display lists typed `vector<long>`, no layout change); 3 deletes; R40-1 | port |
| `..._def40_ie5` | F39-2: 0x0057832D's primary slot 0 is the virtual dtor (`??_E`), so the made-up `?v00@` is gone; `#pragma optimize("y", off)` dropped (the ctor keeps retail's frame without it); narrow (R40-4) | port (narrow) |
| `..._def40_vi` | 0x005C1E30 from the made-up `?CActiveFile_OnReadFinished@@` to `~vector<NInventory::CItem>` (FableWin, one PDB) on the 0x005FA0E7 recipe; relabel (R40-2) | respell |

## Rulings
1. **R40-1, accepted:** cp keeps one row-local `CItemVector::operator=` stand-in, called through `reinterpret_cast`. The STLport spelling
   would give 0x005C1F42 a second spelling before 0x005C1F42 and 0x006255B0's call are ported. The 0x005C1F42 port is queued (`PRIORITY def41`).
2. **R40-2, accepted by re-key:** land_check has no release switch. T3 nf303's line for the ~vector target (entry 766: its binders bind
   made-up spellings) was re-keyed onto the first made-up binder row, 0x005C1F03, with the CTCMapwho OnDie row and the five
   `??1CItemVector` emitters named in its text. vi's self respell then passes pre. The line retires with the last binder port.
3. **R40-3, held:** 0x0057A28B's self stays `?ScalarDeletingDestructor@CTCInventoryExperience@@`. Two forms fail:
   - The real ctor signature emits a pick-any copy that would collide with the landed ctor (F39-1).
   - Any other signature is a made-up ctor spelling.
   The bytes are proven (11 of 11 instructions, the agent's probe). ie5's derived `??_E` slot line conflicts with that self and was not applied
   (`..._def40_ie5/DERIVED_skipped_conflict.tsv`).
4. **R40-4, accepted:** ie5 is narrow (R37-2 terms). Strict headers fail exactly as at HEAD, with the same two warnings. The strict leaf is
   RELOCATION_MATCH. relsym shows 0 problems (HEAD had 1), and vtmi slot 0 is OK (HEAD BAD). The full primary-table port is listed debt:
   12 of its 91 slot owners need respelling first.

## Coordinator checks
Header base unchanged since the agent's worktree (113976d65e); NInventory_CTCInventoryBase.h is add-only. land_check pre PASS x5; land
4 + 1 + 1 + 1 + 1, 0 held. ci's hand line was applied after the land, and the hand-line gate confirms it. pk 0 NEQ on all five. Witness OK on
all five.

Derived lines:
- cp's witness found one missing pair and derived 2 leaf adds: the two `CCountedPointer<vector<...>>::operator=` spellings onto
  0x005C07E4 / 0x005C0800, the rows cp moves to agree_pdb. They were applied (`..._def40_cp/DERIVED_TABLE_CHANGES_applied.tsv`) with no
  new multi-target symbol.
- ie5's one `??_E` line is a CONFLICT (ruling 3) and was skipped.

Tracker: exactly the 9 expected moves before and after the derived lines (`EXPECTED_MOVES_ALL_coordinator.tsv`):
- 4 to agree_std.
- 0x005BFA44 / 0x005C07E4 / 0x005C0800 to agree_pdb.
- 0x005BFA8E / 0x005BFB96 to split_fixable.

agree_pdb is now 33,908; agree_std is 5,522.

## Open (`PRIORITY def41`)
- 0x005C1F42 (+ 0x006255B0).
- 0x005FA1BA with the 0x005FA018 binder.
- nf303's ~vector binders.
- 0x0057A28B (ruling 3).
- The nf308 primary bases.
- The narrow rows' full header ports.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.

F40-1 (pre-existing): the objects of 0x005BF9E3 and 0x00621A20 already read NEQ for `~vector<NInventory::CItem>` at HEAD.
