# HP22 landing (2026-11-30): the CDraw2DText pair on a new header, the CDrawQuickAccessIcons pair

The hand-back is in `pending/2026-11-30_hp22_handback/`, and rulings RHP22-1..4 are in BRIEF_NF_BATCH.md.
- `_hp22_qai_dtor/` is the same landing.
- 6 rows in 2 units, 0 held. agree_pdb 31,953 -> 31,958 (31,959 by the units, -1 for the R495-2 repair below).
- Item 3 (F514-5) is settled but not generated; it goes to HP23.

## hp22_2dtext_dtor (this batch): 0x00443140, 0x00443BB0, 0x00444D70, 0x00646567 + engine/NPlayerGui_CDraw2DText.h
- **The new header** (add-only), from the Ego_r layout:
  - one member, `std::list<CEnginePrimitive2DText> TextPrimitives` at +0x28;
  - sizeof 0x2C asserted (what 0x0043B570 allocates);
  - the ctor, Draw, AddText and `virtual ClearPrimitivesIfNecessary` declared (slot 0 of vftable 0x0125A5D0).
- **The new selves:**

  | Row | New self | PDB sets |
  |---|---|---|
  | 0x00443140 | `??1CDraw2DText` | FableWin, one PDB |
  | 0x00443BB0 | `??_GCDraw2DText` | FableWin, one PDB |
  | 0x00444D70 | `DeleteData<CDraw2DText>` | both |
  | 0x00646567 | `?ClearPrimitivesIfNecessary@CDraw2DText@NPlayerGui@@UAEXXZ` | both |

  - **RHP22-1:** a four-self unit. 0x00444D70's table line `@CTCMapwho_Cleanup@4` was the rival keeping 0x00443140 split.
  - **RHP22-2:** 0x00646567 is a self-respelling port, because the new header would have flipped it. Its test keeps every assertion
    (both call counts, both `this` arguments) and adds a sizeof check.
- **Table:** 4 replaces and 1 add, 0 misses. 0x00440770's std `clear` spelling is at the same reloc target (HP21-4); it stays
  split_unknown with 3 spellings, and its self respell goes to NF517.
- **Catalog:** relabelled in the HP20 / HP21 forms (5 rows, both units).

## The coordinator's checks (both units)
- **Claim and staleness:**
  - The claim is closed, and all 6 locks were released.
  - orig/ (12 files) equals HEAD, and each unit's head/payload.json equals a fresh recheck.py payload.
  - No T3 line names any of the six addresses (case-blind grep, columns 2 and 3).
- **UNITS.tsv:** HP22's `unit` column named the run, not the row. In the lander copies each row is its own unit, so the lander checks
  every row's graded symbol rather than treating it as a binder. 6 landed, 0 held.
- **Header:** the landed file equals HEADERS.diff.
  - **Strict count after landing:** exactly 6 rows flag `engine/NPlayerGui_CDraw2DText.h`, HP22's DEBT set (0x00438010, 0x00439070,
    0x0043B570, 0x0064B6DA, 0x0064DA8A, 0x006541D1). 0 flip.
- **RHP22-4:** in the landed 0x00442DA0 object, `??_7CEnginePrimitiveHandle@@6B@` is a COMDAT with one slot,
  `??_ECEnginePrimitiveHandle@@UAEPAXI@Z`. That is identical to HEAD 0x00441CB0's, and its table line to 0x0122F598 already exists.
- **R495-2 repair:** the ctor row 0x0064DA8A emits `??_7CDraw2DText@@6B@`, and its slot 0 binds the made-up
  `?v00@CDraw2DText@@UAEXXZ`, which has no table line. Retail vftable 0x0125A5D0 slot 0 = 0x00646567.
  - It is added as a hand line (`R495_2_HAND.tsv` here), so 0x00646567 shows split_fixable.
  - It closes when 0x0064DA8A is ported onto the new header (research HOLDS line).
- **Old stand-ins in code:** `CRecordWithVectorAndList`, `CPrimitiveHandleSet_00441cb0` and `CDraw2DText_ClearPrimitivesIfNecessary`
  occurred only in the landed rows.
  - 0x00AECBF0's `CTCMapwho_Cleanup` is the C++-mangled `?CTCMapwho_Cleanup@@YIXPAVCTCMapwho@@@Z`, with its own table line to
    0x00AECA80. It is unrelated.
- **Tracker** against the post-NF515 base: exactly 7 moves, 0 new splits.
  - 0x00441CB0 and 0x00443140: split_unknown -> agree_pdb.
  - 0x00442DA0 and 0x00443BB0: standin -> agree_pdb.
  - 0x00644627: split_fixable -> agree_pdb.
  - 0x00444D70: split_unknown -> split_fixable (Reset 0x00445120 still binds `?Destroy_00444d70`).
  - 0x00646567: agree_unverified -> split_fixable (the R495-2 line).
- **Re-witness** of the 6 rows: 6 RELOCATION_MATCH, 0 missing pairs, and the control reproduces 6 of 6.
