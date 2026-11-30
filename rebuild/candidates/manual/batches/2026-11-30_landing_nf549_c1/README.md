# NF549 landing (2026-11-30): CSurface / CTexture class moves, the CHandleBasedMemoryPool Option S unit, the last CTCPerceiveThing setters

The hand-back is in `pending/2026-11-30_nf549_handback/`, with the held 0x00A02C00 in `held_rows/S1c`. Rulings NF549-1 and NF549-2 are
in BRIEF_NF_BATCH.md. Batches: `_c1/` (this one) and `../2026-11-30_landing_nf549_{s1,u2}/`. 15 rows; agree_pdb 32,436 -> 32,447
(11 moves). Landed with `land_all.sh` against NF550's post rec dump.

## Runs
- **S1 (3 rows, Option S unit 0x00A02DF0, NF547-1).**
  - Thin rows: 0x00A01F50 FindLargestFreeArea and 0x00A02020 TestIfAreaIsGrowable (UNITS kind `S`).
  - The owner, PartialDefragment, already defined all four bodies strong in address order on the DEFRAG branch of
    `engine/CHandleBasedMemoryPool.h`. Its edit is comment-only, and its object is byte- and symbol-identical to HEAD.
  - The thin objects gain the owner TU's STL copies; all are NOADDR, leaf n / reach n.
- **C1 (9 rows):**
  - CSurface: 0x009F3FF0 Clear, 0x009F3470, 0x009F35D0 CanDoProperSignedConversion, 0x009F2F60 GetPixelFormat.
  - CTexture: 0x009F9D80 GetPixelFormat, 0x009F9DB0 GetDimensions.
  - Others: 0x007E5D00 CTCOracleMinigame::OutputsFiring, 0x008023C0 CTCTargetingPlayer, 0x0078BF00 CTCBerserk.
  - **0x009F2F60 lands strong under NF549-2.** It is the name's own address, and the link adds 0 by symbol. 0x009F3390 still defines the
    old self, so no object is left with an unresolved reference; that copy is debt (F549-4), as are the TU-mate strong copies in
    0x009F31C0 / 0x009F2FC0 (F549-3).
  - **0x007E5D00 lands pick-any (NF550-1).** The coordinator's pk on HEAD's 0x007E6450 object reads its OutputsFiring copy EQ at 0x007E5D00.
  - **Link:** every extra line names a symbol set 0 already duplicates: CSurface / CTexture GetDimensions and GetPixelFormat.
- **U2 (3 rows, F547-2): SetSoundRadius 0x00744470 and SetSmellRadius 0x007444A0**, with the owner OnCreate 0x00744ED0, in U1's form
  (NF547-2).
  - The landing's own pk reads all four setter copies EQ: 0x00744470, 0x007444A0, 0x00744500, 0x00744540.
  - HEAD's two strong-v-strong duplicates are gone.
  - The selves were already PDB spellings, so there is no tracker move.

## Held
- **0x00A02C00 GrowFreeArea (NF549-1):** stays held, the same shape as 0x009FC4F0 (R499-2). Route: F549-1 (the DEFRAG branch needs
  InsertFreeArea / ResizeArea / RemoveFreeArea), then one unit with the four callees.

## Before landing
- **Marker:** written by hand first.
- **T3 line 3294** (nf417 `_Methods` debt, which names two rows in its reason text) was pulled and then restored byte-for-byte.
- **Includers.** A grep of `rebuild/src` and `rebuild/tests` found five, which the hand-back had not listed: 0x00A03A50 (a comment
  mention only), 0x007E6450, 0x004E231A, 0x0078DAF0 and 0x007460E0. The coordinator graded all five on HEAD and after landing:
  - MATCH / RELOCATION_MATCH PASS on both sides, 0 NEQ;
  - pk output identical, except that 0x007E6450's OutputsFiring copy is now also a known self (still EQ).
  - 0x007460E0 also includes 0x00744ED0, which NF547's U1 changed earlier; its HEAD grade covers that change.

## Checks
- **land_all.sh:** pre OK. Land 3 + 9 + 3, 0 held; multi-target 21 -> 21; relabel 2.
- **Tracker:** exactly the 11 expected moves, giving agree_pdb 32,447.
- **pk:** 0 leaf-referenced NEQ.
- **Re-witness:** 0 missing pairs.
