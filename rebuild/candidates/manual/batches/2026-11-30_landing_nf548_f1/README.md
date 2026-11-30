# NF548 landing (2026-11-30): the F544-13 GetChunkInfo units and nine table-bound class-move accessors below CF

The hand-back is in `pending/2026-11-30_nf548_handback/` (screen in `evidence/screen/`, held 0x004A9210 in `held_rows/A2`). NF548 needed
no ruling; see the NF547 / NF548 section of BRIEF_NF_BATCH.md. Batches: `_f1/` (this one) and `../2026-11-30_landing_nf548_{c1,b1,a1}/`.
15 rows; agree_pdb 32,422 -> 32,431 (9 moves). Landed with `land_all.sh` against NF547's post rec dump.

## Runs
- **F1 (6 rows, F544-13): one unit per class.**
  - The definers 0x00AA9AD0 (ConvexVolume) and 0x00ABFBF0 (Material) move onto their engine headers and take
    `?GetChunkInfo@...@@UBE?BVCCharString@@XZ`, which returns `const CCharString`.
  - Their four vftable emitters 0x00AAAA10, 0x00AAAA60, 0x00AC0AB0 and 0x00AC0FC0 keep their selves. Only the return-type token of their
    row-local slot 2 changes. 0x00AAAA60 / 0x00AC0FC0 also gained a `// Leaf:` comment naming the unchanged self.
  - **Table:** two replace lines move the old `?AV` spelling to `?BV`. No `?AV` GetChunkInfo line remains.
  - **Thin includers.** The Option S rows 0x00AAB6E0 / 0x00AC1E90 include the edited ctor owners, so their objects change through the
    include. The coordinator found exactly these two by grepping `rebuild/src` and `rebuild/tests`, and checked them by hand, because
    land_check covers only `rows.txt`:
    - HEAD and new objects both grade RELOCATION_MATCH PASS;
    - pk `--leaf` output is identical HEAD v new;
    - they witness no table line;
    - each now references the `?BV` spelling its definer defines.
- **C1 (1 row): 0x00647308 `?OracleSymbolSize@CDrawQuestInfo@NPlayerGui@@QAEJXZ`.** The stand-in GetElementCount moves onto
  `engine/NPlayerGui_CDrawQuestInfo.h`. The size-optimisation pragma HEAD already had now sits after the includes (F519-3).
- **B1 (2 rows):** CEngineCamera::SetGameCamera 0x00B2FBF0 and CBankFile::GetAlignment 0x009CBB80.
- **A1 (6 rows):**
  - CEnvironment GetSnowStrength / GetMistStrength;
  - CDisplayEngine GetLetterBoxRatio / EndLetterBoxMode;
  - CAIBrain::EnableCreatureAutoPlacing;
  - CDateAndTime::IsValid.
- **Naming evidence:** for every class-move row, a landed caller already binds the PDB spelling to the address in the table. All 11 new
  selves are in two PDB sets.
- **Still split:** 0x004349D0 and 0x009CBB80 narrow from 3 spellings to 2. Each keeps a stand-in line witnessed outside the run (F548-5,
  DEBT).

## Held
- 0x004A9210: held under NF532-3; port 0x00439070 first (F548-8, NF550 item 3).

## Before landing
- **Marker:** written by hand first.
- **T3 line 3190** (nf388, which names 0x00647308 only in reason text) was pulled before pre and restored byte-for-byte after
  LAND_ALL_OK (cmp-equal to the saved copy).
- **Census:** precheck's one class-token hit (0x00829D90) is `CRegionMinimap::IsValid`, a different class.
- **pk evidence:** no `leaf=y` NEQ.
- **Cross-check against NF547:** none of NF547's 14 old selves appears in the runs.

## Checks
- **land_all.sh:**
  - The first run stopped at pre because the claim was not done; nothing landed.
  - On the second run, pre was OK on all four runs. Land: 6 + 1 + 2 + 6, 0 held; multi-target 21 -> 21; relabel 9.
- **Tracker:** exactly the 9 expected moves, giving agree_pdb 32,431.
- **pk:** 0 leaf-referenced NEQ and 0 reach-only NEQ.
- **Re-witness:** 0 missing pairs. F1's control: 7 of 7 table lines reproduced, 4 of them through a slot.
