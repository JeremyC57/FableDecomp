# NF551 landing (2026-11-30): eighteen type_model rows at CF and above (CPlayer and six more classes)

The hand-back is in `pending/2026-11-30_nf551_handback/`, with VERDICTS.tsv (188 verdicts) and POOL.tsv. NF551 needed no ruling.
Batches: `_p1/` (this one) and `../2026-11-30_landing_nf551_p{2..7}/`. 18 rows; agree_pdb 32,455 -> 32,473 (18 moves).

## Runs
- **P1 (6 rows, CPlayer):** 0x004887C0 (a unit with 0x00488A80 and 0x00488AB0), 0x004884D0, 0x006335E0 and 0x00636E90.
  - Table: deletes `?SetupInitialPlayerMode@CPlayer_Methods@@QAEXXZ` (0x004887C0, witness 0x00488A80).
- **P2 (2 rows):** CTattooDef 0x0057FC71 and 0x0057FC9C.
- **P3 (3 rows):** 0x008685A0, 0x00868640 and 0x00A15420.
- **P4 (3 rows):** 0x00681500, 0x00661EF0 and 0x00E38290.
  - 0x00681500 lands pick-any (NF543-3 / NF550-1). The coordinator's own pk on HEAD's 0x006D18A0 and 0x00960120 objects reads their
    GetAttitudeType copies EQ at 0x00681500. The link adds 0. Strong form is DEBT (F551-7).
- **P5 (2 rows):** 0x006E3B60 and 0x00DC2170.
- **P6 (1 row):** 0x00445BD0. Catalog relabel from `CGamePlayerInterface_Methods` to `CGamePlayerInterface`.
- **P7 (1 row):** 0x0082A270. Catalog relabel from `CMarkerInfo` to `CMiniMapDisplay::CMarkerInfo`.

## Landing (`land_all.sh`, finished by hand)
- **pre:** OK on all seven runs.
- **Lander:** P2..P7 landed.
  - P1's sources landed, but its lander stopped because its TABLE_CHANGES used the action `remove`, which apply_table does not know
    (it takes add / delete / replace).
  - The coordinator applied the same line as `delete` by hand: `--dry` first, 1 delete, 0 misses, multi-target 21 -> 21. The batch
    copy of TABLE_CHANGES is corrected.
  - It then ran the remaining stages by hand: relabel, tracker, and pk / witness per run.
- **Tracker:** exactly the 18 expected moves, giving agree_pdb 32,473.
- **pk:** P2..P7 OK. P1 stops on one finding by design: 0x004887C0's leaf-referenced NEQ GetAllThings copy at 0x0048D400 (HP31-1).
  - The pk line is identical on HEAD and new.
  - The coordinator's `hp31cmp.py` on HEAD's and the landed object reads IDENTICAL: disassembly with relocations 284 / 284, symbols
    46 / 46, no section differs. The object differs only in the self's name.
  - DEBT D551-1 / F551-6. The T3 nf313 line for 0x0048D400 records this same debt and stays open.
- **Re-witness:** 0 missing pairs on every run.
  - P1 derived one `??_E` slot pair at an agree_unverified target, which stays unapplied:
    `batches/P1/DERIVED_UNAPPLIED_SLOT_PAIRS.tsv`.

## Before landing
- **Marker:** written by hand first.
- **T3:** the nf313 lines for 0x0048D400 and 0x0084E420 were pulled and restored from the saved copy.
- **Includers:** none (coordinator's grep).
- **Cross-check:** none of NF552's old spellings appears in the runs.
- **Census:** precheck's class-token hits are callers and other classes.
