# auth11 kit a11_d9c680: new row 0x00D9C680 COrchardFarmFarmer::Main (2026-12-18)

- **The row.** One new row, `?Main@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@EAEXXZ`, named in Ego_r and FableWin PUBLIC32.
  It is 2048 bytes, RELOCATION_MATCH, test PASS (2,346 cases).
- **Gate.** Base: origin/FullDecomp 383b20734b, after a11_e7b60 landed, so no HOME_FIX_NEXT is needed.
  It passes as `KIT_A11_D9C680_GATES_PASS` (`logs/land_check.log`).

## Text
- **Source.** The Codex pass 32 unit `pending/2026-12-11_codex_pass32_return/t1b/00d9c680`, read as text, plus a header comment.
- **Devices.** No scaffolding helper, no pragma, no factory address.
- **Locals.** FableWin's record of Main names its eight locals, and the text keeps them.

## What the pass 32 / pass 33 notes say (grep for a rejection reason)
- **Pass 32 gives no rejection reason.**
  - STATUS.tsv: `BODY_MATCH_UNDER_VERIFICATION`, 2048 bytes, all 34 slots, two standalone builds of 2,346 cases.
  - The only open item named there is the movie destructor pair: 25 v 66 and 46 v 87.
- **Why the row was held.** The RECONCILE (2026-12-14) "object mode" hold rested on the pass 33 text, which carries anonymous-namespace
  factory helpers (`?FarmerFactory@?A0x...`, `?QuestFactoryAddress@?A0x...` in pass33 rows/00d9c680/RECONCILE.tsv). Those helpers are banned
  in Main rows (EXTRA_RULES 2026-12-08).
- **The pass 32 text needs none of them.**

## Pick-any debt (EXTRA_RULES 2026-11-24)
- **The two copies.** Both differ from retail:
  - `??1CScriptGameResourceObjectMovieBase@@UAE@XZ`: 25 bytes v 66 at 0x006E7B80, leaf-referenced.
  - `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z`: 46 bytes v 87 at 0x006E7BD0.
- **Same copies already landed.** Both are comdat_cmp IDENTICAL to the copies landed 0x00D62480 emits. PK_DEBT names emitter 00d62480.
- **Probe** (`logs/PROBES_COPY.txt`). Dropping the shared `FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31` makes both copies EQ
  (66 / 87), but moves Main to 2015 v 2048.
- **Bookings.**
  - T3_ADD extends the nf340 0x006E7B80 line and adds a 0x006E7BD0 line.
  - VT_ACCEPT records the MovieBase slot-0 BAD verdict. r05 recorded the same verdict.
- **The ctor.** `??0CScriptGameResourceObjectMovieBase` is now pick-any at home (a11_e7b60) and reads EQ.

## Gates
- Regrade: 1 / 1.
- pk_all: EQ 11, NOADDR 6, NEQ 0. The 2 PK_DEBT copies are identical to the emitter's. The 6 no-home copies are unbooked and unreached.
- vtgate2: as recorded.
- Strongdef: 0 clashes.
- Link: rc 0, no LNK2005.

## Landing
- Queue subject: `land: 0x00D9C680 COrchardFarmFarmer::Main on its PDB name, with the MovieBase destructor copies as pick-any debt (auth11 kit a11_d9c680)`
- Body: `New row 0x00D9C680 ?Main@COrchardFarmFarmer@CQ_HobbeToothContestScript@NScript@@EAEXXZ (Ego_r + FableWin), 2048 bytes RELOCATION_MATCH, test PASS, from the Codex pass 32 text with no scaffolding helper or factory address. Its 25-byte ~CScriptGameResourceObjectMovieBase and 46-byte ??_G copies are identical to those 0x00D62480 emits (2026-11-24 debt, T3 0x006E7B80 / 0x006E7BD0; the copy-EQ text moves Main to 2015). Pass 32 notes give no rejection reason; the object-mode hold was on the pass 33 helper text.`
