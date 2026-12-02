# Coordinator rulings (2026-12-02): C22

- **C22-R1: yes, R502-2 / RN-W2B-1 hold u16 (0x007ED870).** A strong same-TU stand-in the row defines on purpose, with a leaf-referenced NEQ copy (GetSubDef 0x007E1D30, 30 v 182), is exactly what those rulings bar, even when HEAD has the same NEQ. u16 stays held until GetSubDef binds the landed owner.
- **C22-R2: yes, the sizeof DIFF 44 -> 476 is accepted for 0x0089A070 / 0x0089A0E0.** A truncated row-local view moved onto the full engine/CTCHeroStats.h class (0x1DC), reached through a pointer, with every used member SAME_OFFSET (Morality +0x28) and the leaf RAW_EQUAL, is the NF531-2 case, not the RN570-4 one. The test-local CTCHeroStats mock with the old layout stays test debt (R-WFB1-TEST).
- **0x00946E10 / 0x00917AF0 kept row-local self classes:** unchanged from HEAD and not the unit's callee class: debt C22-D2 (C06 / C15-D2), not a pull.
- **Verifier fix item:** the two missing follow-ups are queued in NEXT_ITEMS (C22-FOLLOW).
