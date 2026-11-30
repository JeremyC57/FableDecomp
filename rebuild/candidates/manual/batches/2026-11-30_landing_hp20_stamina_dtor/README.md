# HP20 landing (2026-11-30): the Stamina and SpiritTargetingCursor destructor pairs, and 0x0056FAD7's LowerBound copy

The hand-back is in `pending/2026-11-30_hp20_handback/`, and rulings RHP20-1..3 (and RHP19-1 narrowed) are in BRIEF_NF_BATCH.md.
`_hp20_stc_dtor/` and `_hp20_lowerbound_56fad7/` are the same landing. 5 rows, 0 held; agree_pdb 31,932 -> 31,934.

## hp20_stamina_dtor (this batch): 0x00441870 `??1CDrawStamina`, 0x00442980
- **The change:** both rows are on engine/NPlayerGui_CDrawStamina.h plus CDrawBase's retail branch (`_IMPLICIT_DTOR` + `_HANDLES`).
- **0x00442980's self:** `??_GCDrawStamina@NPlayerGui@@QAEPAXI@Z` (FableWin, one PDB, no descriptive line). Its leaf calls
  `??1CDrawStamina`, the self of 0x00441870.
  - That pair had no table line. The re-witness derived it, and it was added: witness 0x00442980.
- **Catalog:** relabelled to ``NPlayerGui::CDrawStamina::`scalar deleting destructor'``.
- **0x00441870's gained names** (llvm-nm, HEAD v lander): all are PDB or std. HP20 dropped the whole-class template instantiation that
  had added 9 non-PDB members.

## The coordinator's checks (all three batches)
- **Claim and staleness:** HP20's claim was closed and its 5 locks released. orig/ (rows and tests) equals HEAD, and the payloads equal
  fresh recheck.py payloads as parsed JSON. All rows are standalone TUs, so s_unit_check stays at 245.
- **Header:** HP20's STC ctor-declaration opt-in is **not** landed (RHP20-2; no unit row defines it). It waits in the hand-back's
  HEADERS/ for the 0x0043B570 unit.
- **Lander:** 5 RELOCATION_MATCH, behaviour PASS. pk_all `--leaf`: 0 NEQ except 0x0056FAD7's pick-any, non-leaf-referenced `HasTC`
  (HEAD-identical).
- **`??1` storage** in 0x00441870 / 0x00442190: storage class 2 on both sides, unchanged.
- **Tracker** against the dump after NF513: exactly 2 moves, as stated.
  - 0x00442980: standin -> agree_pdb.
  - 0x00443080: agree_unverified -> agree_pdb.
  - 0x00442190 stays split_fixable: 0x00443B00 still binds a stand-in. So its one-source descriptive line stays (HOLDS).
- **Re-witness** of the 5 rows: 5 RELOCATION_MATCH; 1 missing pair (`??1CDrawStamina` -> 0x00441870), which was added as a line. The
  control reproduces 3 of 3.
- **0x00444050**, which HP20 flagged as a revert candidate, was measured at HEAD:
  - Its leaf-referenced DeleteData<CDrawHealth> copy is NEQ (8 v 23, col 8 = y).
  - Its source is unchanged since the 2026-11-15 import, so there is no earlier version to revert to.
  - It gets HOLDS and DEBT lines, and HP21's Health pair fixes it.
  - DRAWERS.tsv shows no other drawer row with such a copy.
