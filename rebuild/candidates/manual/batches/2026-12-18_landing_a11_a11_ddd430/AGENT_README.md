# auth11 kit a11_ddd430: new row 0x00DDD430 CPrisonRaceStartingGuard::Main (2026-12-18)

- **Row:** `?Main@CPrisonRaceStartingGuard@CQ_PrisonRaceScript@NScript@@EAEXXZ` (Ego_r and FableWin PUBLIC32).
  - Size and grade: 2044 bytes (4 INT3 bytes follow), RELOCATION_MATCH.
  - Test: the pass 32 test passes (4,608 cases per pass 32).
- **Gate base:** origin/FullDecomp 383b20734b, after a11_e7b60 landed (`logs/land_check.log`).

## Text
- **Source:** the Codex pass 32 unit `pending/2026-12-11_codex_pass32_return/t1b/00ddd430`, read as text, plus a header comment.
- **Devices:** no scaffolding helper, no pragma, no factory address.
- **Inferred:** the `if (false) {} else for (;; Game.NewScriptFrame())` prefix matches FableWin's line records (+0x4A4, pass 32 PROBES).

## What the pass 32 notes say (grep for a rejection reason)
- **No rejection reason.** STATUS.tsv lists the row as `BODY_MATCH_UNDER_VERIFICATION`, 2044 bytes. HANDOFF says "reproduces 2,044 bytes
  with 103 operands and 34 virtual table entries".
- **Only open item:** the MovieBase destructor pair (25 v 66, 46 v 87).
- **Why it was held:** the object-mode hold (RECONCILE 2026-12-14) was based on older or helper texts. The pass 32 text needs neither.

## Pick-any debt (EXTRA_RULES 2026-11-24)
- **The copies:**
  - `??1CScriptGameResourceObjectMovieBase@@UAE@XZ`: 25 bytes against 66 at 0x006E7B80, referenced by the leaf.
  - `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z`: 46 bytes against 87 at 0x006E7BD0.
- **Same copies already landed:** both are comdat_cmp IDENTICAL to the copies that landed 0x00D62480 and 0x00ED8680 emit.
- **Kit records:** PK_DEBT names emitter 00d62480, and T3_ADD has the 0x006E7B80 and 0x006E7BD0 lines.
- **Probe (`logs/PROBES_COPY.txt`):** dropping `FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31` removes both NEQ copies but moves Main
  (2012 v 2044).
- **VT_ACCEPT:** records the MovieBase slot-0 BAD verdict, the same as r05 and a11_d9c680.
- **The ctor:** `??0CScriptGameResourceObjectMovieBase` is now pick-any at home (a11_e7b60).

## Landing
- Queue subject: `land: 0x00DDD430 CPrisonRaceStartingGuard::Main on its PDB name, with the MovieBase destructor copies as pick-any debt (auth11 kit a11_ddd430)`
- Body: `New row 0x00DDD430 ?Main@CPrisonRaceStartingGuard@CQ_PrisonRaceScript@NScript@@EAEXXZ (Ego_r + FableWin), 2044 bytes RELOCATION_MATCH, test PASS, from the Codex pass 32 text with no scaffolding helper or factory address. Its 25-byte ~CScriptGameResourceObjectMovieBase and 46-byte ??_G copies are identical to those 0x00D62480 / 0x00ED8680 emit (2026-11-24 debt, T3 0x006E7B80 / 0x006E7BD0; the copy-EQ text moves Main to 2012). Pass 32 notes give no rejection reason.`
