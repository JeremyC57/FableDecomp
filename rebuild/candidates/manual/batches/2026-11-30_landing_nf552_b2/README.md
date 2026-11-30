# NF552 landing (2026-11-30): binder respells that close four still-split rows, three class moves, the CSurface pixel-format copies

The hand-back is in `pending/2026-11-30_nf552_handback/`, with VERDICTS.tsv and POOL.tsv. NF552 needed no ruling.
Batches: `_b2/` (this one) and `../2026-11-30_landing_nf552_{b1,b3}/`. 14 rows; agree_pdb 32,447 -> 32,455 (8 moves). Landed with
`land_all.sh` against NF549's post rec dump.

All 33 pool rows have a verdict (ported 3, header_lane 4, held 5, no_time 21: the 16 `??0` / `??1` rows and 5 method rows). Below `CF`,
naming is exhausted as of this hand-back.

## Runs
- **B2 (9 rows, binder respells; every row keeps its self).** Each renames one callee inside its row-local model; bytes are unchanged.
  - **Unit 0x004A9210, IsScreenFullyFadedOut QAE -> QBE:** 0x00644179, 0x0064401C and 0x006441BE.
    - 0x0064401C also respells its untabled stand-in `Start` call to `?Open@CFadeInFadeOutBase@@QAEXMMVCRGBColour@@@Z`. That is
      0x00434840's self, in both PDB sets, and already in the table.
  - **Unit 0x00993E50, WriteUChar -> WriteUBYTE:** 0x00A8E710, 0x00A4BEB0, 0x00A8E770 and 0x00A8FD40.
  - **Unit 0x004349D0, EndLetterBox -> EndLetterBoxMode:** 0x007795A0 (the CTCDRegionExit dtor; callee rename only) and 0x007796B0.
  - **Table:** two TABLE_CHANGES deletes, plus one HAND delete of `?EndLetterBox@CDisplayEngine@@QAEXXZ` (witness 0x006E7290).
    - Coordinator's census: only the two respelled rows declared `CDisplayEngine::EndLetterBox`. The 38 NScript EndLetterBox lines are
      CGameScriptInterface's virtual slot 378.
    - apply_table `--dry` by hand: 1 delete, 0 misses.
  - **Result:** all three units close (3 -> 1 spelling). 0x009CBB80 stays split (F552-2).
- **B1 (3 rows): F548-1 class moves.**
  - 0x00985420 FollowCloseUpdate, 0x0084CF40 SetRightStickLookAround and 0x00435000 `?RenderHeroFuckShit@CDisplayEngine@@...` (sic, in
    both PDB sets; catalog relabel).
  - **Table:** a delete of `?Method@CClass_00985420@@QAEXJJ@Z` (-> 0x009852C0) and a replace GiveGold -> GlobalDraw (0x00639E40). The
    symbol left bound at each target is that target's PDB self.
  - **Result:** 0x009852C0 and 0x00639E40 close too.
  - **T3:** line 11 (nf285, 0x009852C0) is answered and moved to `naming/T3_CLOSED_NF552.tsv`.
- **B3 (2 rows): F549-3.** 0x009F31C0 and 0x009F2FC0 make their TU-mate GetPixelFormat plain inline. The landing's pk reads the copy EQ
  at 0x009F2F60.

## Before landing
- **Marker:** written by hand first.
- **T3 lines 404 and 1352** (they name 0x0064401C) were pulled and then restored from the saved copy (diff: only those two lines).
- **Includers:** none for the 14 sources (coordinator's grep).
- **No stray cl.exe** before the run.
- **pk evidence:** no `leaf=y` NEQ.

## Checks
- **land_all.sh:** pre OK. Land 9 + 3 + 2, 0 held. HAND: 1 delete, 0 misses. Multi-target 21 -> 21; relabel 1.
- **Tracker:** exactly the 8 expected moves, giving agree_pdb 32,455.
- **pk:** 0 leaf-referenced NEQ.
- **Re-witness:**
  - B2: 9 of 9 lines.
  - B2 derived one `??_E` slot pair at an agree_unverified target (other spelling). It stays unapplied:
    `batches/B2/DERIVED_UNAPPLIED_SLOT_PAIRS.tsv`.
- **Table:** none of the five removed spellings is left in `reloc_bindings.tsv`.
