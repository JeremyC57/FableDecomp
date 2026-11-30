# NF520 landing (2026-11-30): the QuestInfo DeleteData / Reset rows, five same_scope PDB-name vftable-slot respells

The hand-back is in `pending/2026-11-30_nf520_handback/`, and rulings R520-1..3 are in BRIEF_NF_BATCH.md.
- `_b1/` is the same landing.
- 7 rows, 0 held. agree_pdb 31,988 -> 31,996.
- The QuestInfo ctor 0x0064F659 waits for a header opt-in (R520-1, HP28). B1's sixth row 0x00477288 is held (R520-2 ii).

## A1 (this batch): 0x00445370 + 0x00445470
- **0x00445370:** `@OnDie@4` -> `?DeleteData@?$CCountedPointer@VCDrawQuestInfo@NPlayerGui@@@@SIXPAX@Z`, relabelled to
  `CCountedPointer<NPlayerGui::CDrawQuestInfo>::DeleteData`.
  - Its text is the landed 0x00443D70 text with HP25's preamble. Its object equals HEAD 0x00443D70's object.
- **0x00445470:** -> `Reset<CDrawQuestInfo>`, in NF428's form.
- **Table:**
  - a replace of `?Destroy_00445370`;
  - a delete of the R495-2 line `?Cleanup_00443d70@T@@QAEXXZ 00443d70 00445370`, so 0x00443D70's split closes.

## The coordinator's checks (both batches)
- **Staleness:**
  - The NF520 claim was set to done first.
  - orig/ equals HEAD (14 files). A1's head/payload.json equals a fresh payload.
  - B1's five rows equal the agent's HEAD payload entry for entry. The payload was regenerated without 0x00477288.
  - No T3 line names a unit row.
- **Lander:** 2 + 5 landed, 0 held. Multi-target lines: 21 -> 21.
- **pk_all `--leaf`** on all seven landed objects: 0 NEQ, and each `# leaf` line names the row's self.
- **Tracker** against the post-HP26 base (31,988): exactly 8 moves, all to agree_pdb, giving 31,996.
  - 0x00443D70 and 0x00445470 from split_fixable; 0x00445370 from split_unknown.
  - The B1 rows 0x0045E2E9, 0x00464B8A, 0x0047989B and 0x004E6248 from rtti_identified; 0x0071A4E0 from agree_unverified.
- **Re-witness with the slot reader:**
  - The 7 rows plus 0x00443D70: 0 missing slot pairs. 3 missing leaf pairs, the R520-3 `Xfer_` lines (B1's R495_2_REWITNESS.tsv).
  - The five vftable emitters (0x00455C8A, 0x00455E72, 0x00456D25, 0x004E3F21, 0x00717D40), control only: all 20 lines reproduce,
    including the five new slot lines as REPRODUCED_SLOT. Their other unrecorded slots are left for HP27's bulk derive (RHP26-1).
- **R520-3:** the three `Xfer_` stand-in bindings applied, with the result stated first and as observed:
  - agree_pdb unchanged at 31,996;
  - 0x004798AB and 0x004E6258 agree_std -> split_unknown;
  - 0x00464B9A agree_unverified -> split.
