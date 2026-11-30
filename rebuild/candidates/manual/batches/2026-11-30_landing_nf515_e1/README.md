# NF515 landing (2026-11-30): the three landed drawers' DeleteData / Reset rows, the CCreatureActionBase rest, the F514-1 letters

The hand-back is in `pending/2026-11-30_nf515_handback/`, and rulings R515-1..3 are in BRIEF_NF_BATCH.md.
- The other batch dirs of this landing are `_e2/` + `_e2b/` and `_e3/` + `_e3b/` (the `b` dirs: the rerun of the rows the lander held
  first; below).
- 13 rows land, and 0x008C74F0 is held. agree_pdb 31,942 -> 31,954 by the batches, then 31,953 after the R495-2 table repair below.

## E1 (this batch): 5 rows, one unit each
- **Reset rows** 0x00444590, 0x004440C0 and 0x00444C20 move to the landed NF428 Reset form (sibling 0x004441A0, agree_pdb). Their
  catalog labels already had 0x004441A0's form.
- **DeleteData rows** 0x00443520 and 0x00443B00 move to D1's 0x004437C0 form on HP20's drawer headers. They are relabelled to
  `CCountedPointer<NPlayerGui::CDraw{Stamina,SpiritTargetingCursor}>::DeleteData`.
- **Grading:** R514-1's set; objgate differs only by the form change.
  - The Reset rows gain pick-any FableWin-named NOADDR copies.
  - The DeleteData rows gain `??1` / `??_G` copies, EQ at their landed rows.
  - Leaf raw-equal 5 of 5.
  - Definer link: 1 -> 0 duplicates (`@OnDie@4`).
- **Table:** three replaces (`Destroy_*` -> the PDB DeleteData), and one delete (`?Cleanup_00442190@T@@QAEXXZ`).
- **Descriptive:** 0x00442190's one-source line is deleted.
- **Research HOLDS lines close:** 0x004437C0 and 0x00442190.
- **Unrecorded binders:** a grep of rebuild/src/compiled for `Destroy_004437c0`, `Destroy_00443520`, `Destroy_00443b00`,
  `Cleanup_00442190` and `TimeConverter` hits only comment lines of the landed rows.

## The coordinator's checks (all batches)
- **Claim and staleness:** the claim is closed, and all 14 locks were released. orig/ (26 files) equals HEAD, and each batch's
  head/payload.json equals a fresh recheck.py payload (parsed JSON).
- **Rulings (advisor):** R515-1..3 are accepted, each with the check below.
  - **R515-1:** reloc_bindings has 0 lines naming the dropped QAE copy.
  - **R515-2:**
    - BankIndex is CAnimationEntry's offset-0 field (struct_layouts_egor).
    - 0x00692870's one gained copy (`??C?$CCountedPointer@VCAnimationEntry@@@@...`, FableWin) is pick-any and NOADDR.
  - **R515-3:** the MAE InitialiseActionMovement spelling is in both Ego_r and FableWin.
  - 0x00692960, which NF515 called ready: its objgate gains one pick-any NOADDR FableWin-named copy. Layout is SAME by lay514 (sizeof
    168 = 168, 0 named fields moved), so it is graded by R514-1's set too.
- **The lander held 5 rows on its first run.** They landed on the rerun (`_e2b`, `_e3b`: 2 + 3 landed, 0 held). There were two causes:
  - **Symbol check:** 0x00692DB0, 0x00906380 and 0x00908B50 keep their self, but RESULTS.tsv carried `-` as old / new. In the
    rerun copies, old = new = the self from the rec dump.
  - **T3 reservation:** 0x00692C80 is named in nf290 line 283 (column 3), and 0x00908A20 in nf295 line 356. Both units change only
    access letters (objgate ALL_EQ), so neither binding changes. Both lines were pulled and restored at their positions (R505-1). nf384
    closed with E3b.
- **T3:** closed nf324 (0x00692960, E2), nf384 (0x00908A20, E3b), and nf303 (0x006627F0) by hand, once the tracker showed agree_pdb.
  The last one is in `_e2/T3_CLOSED.tsv`.
- **E3 vtable checks** (llvm-nm):
  - The three landed letter objects carry only the protected MBE / MAE spellings of slot 64, InitialiseActionMovement and
    OnAnimationLoaded.
  - 0x008C74F0's HEAD object still binds the UAE / UBE spellings. That is the evidence for line 3762's rewitness to 0x008C74F0
    (E3 HAND_TABLE_CHANGES, applied).
- **R495-2 table repair:** 0x008C74F0's vftable binds two spellings that the table never recorded. Retail vftable 0x0128154C
  (rtti-vtables-full.tsv) gives both targets, and both were added as hand lines (`R495_2_HAND.tsv`, in this batch dir):
  - slot 64 `?GetActionStartRunningTimeSeconds@CCreatureActionBase@@UBEMXZ` -> 0x006923A0;
  - slot 61 `?InitialiseActionMovement@CCombatActionBase@@UAEXXZ` -> 0x00856240.

  So 0x006923A0 shows split_fixable (31,954 -> 31,953). It closes when NF516 lands 0x008C74F0's letters (HOLDS line).
- **Tracker** against the post-HP21 base: exactly 12 moves with the batches, and 0 new splits.
  - E1: 7 moves (0x00442190, 0x00443520, 0x004437C0, 0x00443B00, 0x004440C0, 0x00444590, 0x00444C20).
  - E2: 4 moves (0x006627F0, 0x00692870, 0x00692960, 0x00692C80).
  - E3: 1 move (0x0056FAD7).

  Then the repair's 1 move, 0x006923A0 agree_pdb -> split_fixable.
- **Re-witness** of the 13 landed rows: 12 RELOCATION_MATCH and 1 MATCH, 0 missing pairs, and the control reproduces 19 of 19.
  0x008C74F0 is left out.
