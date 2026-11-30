# NF523 landing (2026-11-30): the stat-bar list selves, the stat-bar DeleteData / Reset pairs, three stat-bar headers

The hand-back is in `pending/2026-11-30_nf523_handback/`, and rulings R523-1..4 are in BRIEF_NF_BATCH.md. `_b1/` is the same landing.
- 9 rows in two batches plus three header changes. agree_pdb 32,003 -> 32,007 (see the tracker line).

## A1: the three stat-bar list selves, plus two access fixes
- **0x004407B0** -> `?clear@?$_List_base@VCChangeText@CStatBar@NPlayerGui@@...@std@@QAEXXZ`.
- **0x0043FD40** -> `??1?$_List_base@VCStatUpdate@CMultiStatBar@NPlayerGui@@...QAE@XZ`.
- **0x0043FD80** -> `??1?$_List_base@VCAutoPickup@CAutoPickupBar@NPlayerGui@@...QAE@XZ`, which needs the new header.
- All three are in the 0x0043FCF0 explicit-instantiation form, and all three are relabelled.
- **Fold test on 0x004407B0:** none of its six binding spellings is in a PDB set, so it is not a fold.
- **0x00444D90 / 0x00444DD0:** their local `clear()` goes from protected to public, IAE -> QAE (R522-7). TABLE_CHANGES has one replace.

## B1: DeleteData / Reset for CMultiStatBar and CAutoPickupBar
- 0x00444E10 `?DeleteData@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@SIXPAX@Z` (FableWin only: one PDB, used as proven).
- 0x00444E50 `DeleteData<CAutoPickupBar>` (Ego_r + FableWin).
- Reset 0x00445270 (Ego_r + FableWin) and 0x004452E0 (FableWin only), in the 0x00445400 form.
- The implicit-dtor opt-ins are needed. Without them, the plain header form gives a 23- or 33-byte leaf against retail's 60.

## Headers (R523-2: landed after the coordinator's includer proof)
- New `engine/NPlayerGui_CAutoPickupBar.h`.
  - Retail proves `Pickups` at +0x68 (DeleteData 0x00444E50).
  - The later members follow Ego_r's order on retail's 4-byte STLport list, so their offsets and the 0x7c size are DEBT.
  - There is no other CAutoPickupBar definition under rebuild/include. CPlayerGui.h's global `struct CAutoPickupBar;` is a different
    entity.
  - Its header comment was updated at landing, from "proposed" to landed.
- `engine/NPlayerGui_CStatBar.h` / `engine/NPlayerGui_CMultiStatBar.h`: `#ifndef ..._IMPLICIT_DTOR` around the destructor declaration.
  The CMultiStatBar assert is pinned to `_AT(25)`.
- **The coordinator's proof:**
  - Closure, including header-to-header includes: the two headers plus NPlayerGui_CCrimeStatBar.h.
  - All 8 landed includer rows compiled before and after: 0x00646762, 0x0064619F, 0x00644263, 0x00646F67, 0x006553D0, 0x004376B0,
    0x00439070, 0x00439BB0.
  - All 8 are objeq SYMS_EQUAL / SECTIONS_EQUAL, with unchanged grades.

## The coordinator's checks (`land_check.py`)
- **Old-spelling census** for the dropped spellings:
  - `?SortTreeRecursively@GuiSortStateOverlay` / `GuiTreeStorageOverlay5` appear only in run rows (0x00444E10, 0x00444E50).
  - The only other `_List_base<CChangeText>` row, 0x00655B69, never calls `clear`.
- Per-batch results follow below.
- **pre:**
  - the screen (run dirs and the committed copy): clean;
  - holds: none;
  - RESULTS shape: OK;
  - staleness: orig/ equals HEAD, and the payloads are fresh;
  - HEAD graded with pk.
- **land:** A1 5 landed, B1 4 landed, 0 held. Multi-target lines 21 -> 21. The TABLE_CHANGES counts equal the lander's.
- **Relabels** with `relabel_tab.py`: 0x004407B0, 0x0043FD40, 0x0043FD80, 0x00444E10, 0x00444E50.
- **Tracker:** against the post-HP28 rec dump, with the moves written first.
  - NF523's own EXPECT file was a stale NF519 copy, so the coordinator wrote the expectation.
  - Exactly 5 moves: 0x00444E10, 0x00444E50, 0x00445270 and 0x004452E0 to agree_pdb, and 0x0043FD40 to agree_std. agree_pdb is now
    32,007.
  - 0x004407B0 and 0x0043FD80 stay split, narrowed.
- **pk_all `--leaf`:** 0 NEQ in all 9 objects.
- **Re-witness (slot reader):** 0 missing pairs. The controls reproduce 2 of 2 (A1) and 4 of 4 (B1).
- **Next:**
  - the stat-bar binders and the four copies in 0x0043B570 go to HP30 (R523-1);
  - F523-1 / F523-2 / R523-3 are in HOLDS.
