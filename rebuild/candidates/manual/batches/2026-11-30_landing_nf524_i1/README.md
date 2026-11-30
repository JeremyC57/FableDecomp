# NF524 landing, I1 (2026-11-30): 14 port_onto_header rows (NF520's SLOT_QUEUE, incl. 0x00477288)

The hand-back is in `pending/2026-11-30_nf524_handback/`, and rulings R524-1..3 are in BRIEF_NF_BATCH.md.
- 14 rows, 0 held. agree_pdb 32,025 -> 32,040.
- **Yield of the recipe's first batch:** 14 of 18 ported. 0x00548790 needs 14 accessors on its header, 0x0052EEC0 is held, and two rows
  waited on CIntelligentPointer.h. This is the calibration for NF525's port_onto_header recipe.

## NF524's gates
- vland HEAD = new; leaf RAW_EQUAL; `.drectve` equal. Strict 14 HEADER_POLICY -> 14 PASS. name_gate NO_WORSE.
- Callee respells: xrcheck and rgate pass. Definer link 1 -> 1 (HEAD debt `?Clear@CEnginePrimitiveHandle`).
- objgate ALL_EQ on 7 rows. The other 7 differ only by gained pick-any copies and `__fltused` (R524-1).

## The coordinator's checks (`land_check.py`)
- **pre:** screen, holds, RESULTS shape, staleness (28 orig files) and HEAD pk: all OK.
- **Table:** `--dry` on the current table: TABLE_CHANGES 4 deletes + 1 replace, HAND 14 adds; misses 0.
- **land:** 14 landed, 0 held. Multi-target lines 21 -> 21. HAND applied by hand: 14 adds.
- **pk_all `--leaf` with the R524-1 gained-copy check:** 0 leaf-referenced NEQ, and 0 gained copies that are reachable and not EQ.
  - The gained NOADDR copies all read `leafref n, reach n`, so they may land. They are listed in the post report: three implicit `??4`
    Def copies, and the CIVCountedPointer helpers in 0x0053FC90.
- **Tracker:** against the post-HP29 rec dump, with NF524's diff checked against fresh statuses before the run. Exactly 16 moves:
  - 15 to agree_pdb: the 13 selves, plus 0x004537E9 and 0x004772A7;
  - 0x00686900 split_unknown -> split_fixable;
  - agree_pdb 32,040.
- **Re-witness (slot reader):** 22 rows, with the 8 slot emitters as extras. 0 missing pairs; the control reproduces 262 of 262 lines,
  243 through a slot.
  - The derive's 159 further slot adds are other-spelling pairs and stay unapplied (RHP25-5).
