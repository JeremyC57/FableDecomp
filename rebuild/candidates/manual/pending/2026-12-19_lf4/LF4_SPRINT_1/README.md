# LF4_SPRINT_1: CTCHeroSpecialMovement::SetSprinting takes its PDB spelling as a pick-any home

LF4 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF4_SPRINT_1.tsv`, `logs/edits.patch`). Built at dcdaa23490. Gated at dcdaa23490: `KIT_LF4_SPRINT_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007E0670 `?SetSprinting@CTCHeroSpecialMovement@@QAEX_N@Z` (was `?SetSprinting@CTCHeroSpecialMovement_Retail@@QAEX_N@Z`).

**Headers.** engine/CTCHeroSpecialMovement.h gains the guarded add-only opt-in `FABLE_RETAIL_CTCHEROSPECIALMOVEMENT_SETSPRINTING`: the declaration `void SetSprinting(bool)` (Ego_r.pdb 0x007DC1C0), no layout change. The row defines it `inline` out of class.

**Rule 3 pilot home 18 of 20** (coordinator reservation, 2026-12-19). The home changes from a strong definition on a made-up local view to pick-any selection with the anonymous-namespace address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a NODUPLICATES home", the r16 / 0x008C3510 form, as LF4_PICKANY_1/2).
**Copy (comdat_cmp IDENTICAL: selection 2, bytes, relocation names).** FrameUpdate 0x007E0750. Retail call site 0x0062C499 (rel32); a 4-byte absolute search of Fable.exe finds no address reference to the home.
**Comment fix in includer 0x00651B04** (NPlayerGui::CDrawAbilityButtons::Draw, reached by the header opt-in through `respell_batch --headers`): its `// Flags: none (size TU: ...)` line read as real flags against the catalog's empty CompilerFlags. It becomes `// Flags: none` plus a separate `// Size TU: ...` comment line. Comments only; the object does not change.
**Tests.** The row keeps its HEAD test.
**Gate numbers.** Step 5 pk_all NEQ 0 gained (40 owner NEQ copies unchanged HEAD debt); step 6b 11 row objects, 0 clashes, the one outside copy (FrameUpdate 0x007E0750) identical; step 7c OBJEQ_RENAME PASS on the 10 includer owners (0x00651B04's Flags comment split only), step 7d LEAFEQ PASS on 0x007E0670; step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Link items cleared (1).** 0x007E0670 now defines the spelling its caller binds (group 2 wrong binding W_nonrow_copy_pickany: the caller bound the copy in 0x007E0750).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 007e0670 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCHeroSpecialMovement::SetSprinting takes its PDB spelling as a pick-any home, 1 rows, 1 tracker moves (LF4 kit LF4_SPRINT_1)`
- Body: `Link-first group 2: 0x007E0670 defined the SetSprinting body on a made-up local view, so its retail caller bound FrameUpdate 0x007E0750's pick-any copy. The row now emits the Ego_r/FableWin spelling on the shared engine/CTCHeroSpecialMovement.h (guarded declaration opt-in) as a pick-any home (scaffolding helper; rule 3 pilot home 18 of 20); the copy is comdat_cmp IDENTICAL. Includer 0x00651B04's Flags comment line is split so the flags check reads it. Built at dcdaa23490: 1 moves expected (split_fixable -> agree_pdb).`
