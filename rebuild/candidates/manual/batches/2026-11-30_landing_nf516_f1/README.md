# NF516 landing (2026-11-30): the Health / Perceivers DeleteData and Reset rows, 0x00644644 ClearEffects, 0x00856240's self

The hand-back is in `pending/2026-11-30_nf516_handback/`, and rulings R516-1 / R516-2 are in BRIEF_NF_BATCH.md.
- `_h1/` and `_i1/` are the same landing.
- 5 rows, 0 held. agree_pdb 31,958 -> 31,961.
- 0x008C74F0 stays held (item 2, below).

## F1 (this batch): 3 rows, one unit each, graded by R514-1
- **0x00443500:** `@OnDie@4` -> `DeleteData<CDrawHealth>`.
- **0x00443820:** `@OnDie@4` -> `DeleteData<CDrawPerceivers>`. Relabelled to `CCountedPointer<NPlayerGui::CDrawPerceivers>::DeleteData`.
- **0x00444670:** -> `Reset<CDrawPerceivers>`, in the NF428 form.
- **Checks:**
  - The other two rows already had 0x00443520's / 0x004441A0's catalog form.
  - Leaf raw-equal 3 of 3. pk: 22 / 18 / 2 gained copies, all EQ or NOADDR.
  - Definer link: 1 -> 0 duplicates.
- **Table:** one replace (`?Destroy_00443820` -> the PDB DeleteData, witness 0x00444670).

## The coordinator's checks (all three batches)
- **Claim and staleness:**
  - The claim is closed, and all locks were released.
  - orig/ (10 files) equals HEAD, and each batch's head/payload.json equals a fresh recheck.py payload. rebuild/include has no diff.
  - T3 (case-blind, columns 2 and 3): only nf324 line 2524 (0x00856240), released with I1.
- **Lander:** 3 + 1 + 1 landed, 0 held.
- **Old stand-ins in code:** `Destroy_00443820`, `CCountedPointer_00443820` and `CCombatActionBase_InitialiseActionMovement`: 0 code
  hits.
- **Tracker** against the post-HP22 base, with the relabel and I1's hand line applied first: exactly 4 moves, 0 new splits.
  - 0x00443500 and 0x00444670: split_fixable -> agree_pdb.
  - 0x00443820: split_unknown -> agree_pdb.
  - 0x00856240: rtti_identified -> split_fixable. R516-2: a narrowing, not a new split; its spelling count stays 2.
- **Re-witness** of the 5 rows: 4 RELOCATION_MATCH and 1 MATCH, 0 missing pairs, and the control reproduces 1 of 1. 0x00908A20 (I1's
  hand-line witness) is left out, because its binding is in its vftable (verified with llvm-nm at the NF515 landing).
- **Held: 0x008C74F0 / 0x008C7D30.**
  - Two spellings of the GetTrollBattle copy failed: HEAD 157 B, then 210 B and 157 B, against retail's 182 B.
  - Its letters stay held under RHP18-4: a pure callee respell of a row whose object keeps a leaf-referenced NEQ copy.
  - Route (b) (R516-1) is in the research HOLDS line and goes to NF517.
