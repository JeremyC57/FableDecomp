# HP24 landing (2026-11-30): the CDrawMeleeActionButtonEffects and CDrawMiniMap destructor pairs

The hand-back is in `pending/2026-11-30_hp24_handback/`, and rulings RHP24-1 / RHP24-2 are in BRIEF_NF_BATCH.md.
- `_minimap_dtor/` is the same landing.
- 4 rows, 0 held. agree_pdb 31,973 -> 31,976 (31,977 before the R495-2 repair below).
- The `??_7` slot census is partial (1,200 of 3,551 prefiltered rows) and stays in the hand-back as evidence. It is not landed work.

## Melee (this batch): 0x004420D0 `??1` + 0x00443010 `??_G`
- **The selves:**
  - 0x004420D0 keeps `??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ` (FableWin, one PDB).
  - 0x00443010: `?vector_deleting_destructor@CLandscapeBackgroundPatch@@QAEPAXI@Z` -> `??_GCDrawMeleeActionButtonEffects@NPlayerGui@@QAEPAXI@Z`
    (FableWin, one PDB). Its descriptive_names line (formerly 197) is removed.
- **Header (add-only):** `engine/NPlayerGui_CDrawMeleeActionButtonEffects.h` gains a new opt-in
  `FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24`.
  - It holds the PDB ctor declaration (retail 0x00654258) and `sizeof == 0x48`.
  - The size comes from the retail `new` at 0x0043C232: Ego_r's 80 bytes less two STLport vectors.
  - It `#error`s without FABLE_RETAIL_DEF_CLASS_BASE.
  - Its only includer, 0x00437650, does not define the opt-in. equiv_check reads 0 of 1 differing.
- **HP24's gates:**
  - Leaves raw-equal (115 / 30); pk_all `--leaf` 0 NEQ; strict HEADER_POLICY -> PASS for both rows.
  - r449d: 0 changes. No `??_7` is emitted.
  - Definer link: duplicates 3 -> 2, added 0 (it removes the HEAD duplicate with 0x00656E6F); the planted control adds exactly +1.
  - Callee pairs are the same, and there are no table changes.
- **RHP24-1 (the added RHP20-1 gate):** in the scratch 0x0043B570, DeleteData (EQ 23) and `??_G` (EQ 30) read EQ.
  - `??1` stays NEQ (131 v 115) only because of 0x0043B570's own TU-wide `FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF`.
  - The coordinator diffed both scratch pk TSVs over all 435 copies. Without COUNTREF, the only status change is this `??1`
    NEQ -> EQ; two NOADDR CDefPointer helpers change size only, and nothing goes EQ -> NEQ.
  - The gate counts as met. The COUNTREF scope is 0x0043B570 debt (RHP22-3's sense).
- **T3:** nf334 line 2848 (0x004420D0) stays open. DeleteData 0x00443AA0 still uses a row-local bodiless class. It was pulled for the
  lander and restored at its index.

## The coordinator's checks (both batches)
- **Staleness:** orig/ (8 files) equals HEAD, and both head/payload.json files equal a fresh recheck.py payload.
- **Lander:** 2 + 2 landed, 0 held. Multi-target lines: 21 -> 21.
- **Tracker** against the post-NF517 base (31,973), before the R495-2 repair: 0x00442610, 0x00443010, 0x00443CF0 and 0x00444E90 move to
  agree_pdb. 0x00643DE5 goes standin -> split_unknown, from the 0x0064E83F hand line (minimap README).
- **Re-witness** of the 4 rows plus binders 0x00445350, 0x00445400 and 0x00443AA0:
  - 1 missing pair: 0x00445350's `?Cleanup_00443cf0@T@@QAEXXZ` -> 0x00443CF0, added as R495_2_REWITNESS.tsv (RHP23-1);
  - the control reproduces 5 of 5;
  - after it, 0x00443CF0 reads split_fixable until NF519 lands 0x00445350 (expected; agree_pdb 31,976).
  - 0x00443AA0 already binds the PDB `??1`.
