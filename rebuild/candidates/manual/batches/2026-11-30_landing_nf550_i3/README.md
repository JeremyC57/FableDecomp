# NF550 landing (2026-11-30): the CDisplayEngine fade unit and six table-bound class moves below CF

The hand-back is in `pending/2026-11-30_nf550_handback/`, with the held 0x005BCF61 in `held_rows/H1`. Ruling NF550-1 is in
BRIEF_NF_BATCH.md. Batches: `_i3/` (this one) and `../2026-11-30_landing_nf550_g1/`. 8 rows; agree_pdb 32,431 -> 32,436 (5 moves). Landed
with `land_all.sh` against NF548's post rec dump.

This is under the owner's 15-row floor, so the below-`CF` naming half is exhausted.

## Runs
- **I3 (2 rows, unit 0x00439070): F548-8.**
  - 0x00439070 CPlayerGui::DrawPreparePrimitivesForEngine now writes `IsScreenFadeOut() && GetScreenFadeOutAlpha() == 255` instead of
    calling IsScreenFullyFadedOut. Its 2,613-byte leaf stays raw-equal under the row's catalog flag `/d2inlT63`.
  - HEAD v new symbol diff of its object: only the 45-byte NEQ `?IsScreenFullyFadedOut@CDisplayEngine@@QBE_NXZ` copy leaves (plus
    local labels). All 38 of its table lines reproduce.
  - 0x004A9210 then takes that self in NF535-1's pick-any form (NF548's `held_rows/A2`). The two remaining emitters, 0x006D0830 and
    0x007EC710, read EQ at 0x004A9210.
  - It narrows from 3 spellings to 2: the non-const stand-in is still bound by 0x0064401C / 0x00644179 / 0x006441BE (DEBT).
- **G1 (6 rows): F548-1 class-move accessors.** Each moves onto its engine header and takes the PDB spelling that a landed caller already
  binds to the address in the table:
  - 0x00993E50 CDataOutputStream::WriteUBYTE, in the pick-any form (NF550-1). The coordinator's pk on HEAD's 0x00996BE0 object reads its
    WriteUBYTE copy EQ at 0x00993E50, and the census shows no other definer. It stays at 2 spellings (WriteUChar line, DEBT).
  - 0x00AAE4D0 HasMovementVector and 0x00AAE920 HasMovementTrack;
  - 0x009BEF50 CDisplayManager::EndRender. Its test is rewritten on the shared headers; it still links the row object and checks
    EndRender with the same pass pattern.
  - 0x009CC3B0 CBankFile::CountEntries and 0x009CBF10 GetBankPathname.
- **Names:** all 7 new selves are in two PDB sets. No includers of the 8 sources.

## Before landing
- **Marker:** written by hand first.
- **HOLDS line 54** (HP16 CDrawStatUpdates namers): 0x00439070 removed with a note, because HP18 already put it on the header.
- **T3:** none.
- **Census:** the class-token hits outside the rows are callers and the known stand-in binders.
- **pk evidence:** no `leaf=y` NEQ.

## Checks
- **land_all.sh:** pre OK. Land 2 + 6, 0 held; multi-target 21 -> 21; relabel 3.
- **Tracker:** exactly the 5 expected moves, giving agree_pdb 32,436.
- **pk:** 0 leaf-referenced NEQ.
- **Re-witness:**
  - I3: 38 of 38 lines reproduced. `witness501s` compiles with the catalog flags, which include `/d2inlT63`.
  - G1: 1 of 1.
