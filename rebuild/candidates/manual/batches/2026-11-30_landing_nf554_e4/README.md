# NF554 landing (2026-11-30): seven rows below `CF` onto engine headers (themes, combat rings, bordello / demon-door scripts, CBankFile)

The hand-back is in `pending/2026-11-30_nf554_handback/` (VERDICTS.tsv, POOL.tsv, FOLLOWUPS.tsv, HELD_BINS.tsv). Batches:
`_e4/` (this one) and `../2026-11-30_landing_nf554_{e1,e2,e3}/`. 7 rows; agree_pdb 32,481 -> 32,488 (7 moves). Landed with
`land_all.sh` (order E1, E2, E4, E3) against NF553's post rec dump.

## Runs
- **E1 (2 rows, one unit 0x008861D0):** StartThemeTransition 0x008861D0 and its callee GetThemeWeight 0x00886160 move onto
  `engine/CEnvironmentThemePriorityStackEntry.h` (NEnvironmentInternal scope). One TABLE_CHANGES replace: the const stand-in
  `?GetThemeWeight@CEnvironmentThemePriorityStackEntry@@QAEMJ@Z` -> `?GetThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEMJ@Z`
  (0x00886160, witness 0x008861D0).
  - **0x00886160's identity (NF542-2, coordinator check):** retail 0x008861D0 calls GFGetTime then 0x00886160; Ego_r's
    StartThemeTransition (0x008C5730) calls GFGetTime then GetThemeWeight (0x008C56D0), and FableWin's (0x02A4D060) calls GFGetTime then
    the GetThemeWeight thunk. 0x008861D0 itself is bound in the table from the landed caller 0x006B37A0, outside the unit. (BSim 0.81
    and the catalog label are predictors only.)
- **E2 (2 rows):** CCombatRing::GetAttackerProng 0x006E87D0 (const) and CCombatWheel::Update 0x006E8560 onto
  `engine/CDefendingCombatantInfo.h`. The landed caller 0x006E89B0 binds the const spelling to 0x006E87D0; the non-const twin
  0x006E8790 is F554-1 (header lane). The row uses the header's typed `CProng::GetPOccupyingAttacker()`.
- **E4 (1 row): CBankFile::GetEntryDataType 0x009CC210**, row-carried pick-any form (NF543-3 / NF550-1). The coordinator's own pk on
  the five census emitters (0x009CC8B0 / 0x009CCEF0 / 0x009CDA70 / 0x009CEC60 / 0x009CF3A0) reads each copy EQ at 0x009CC210. DEBT
  D554-1: the row goes strong once those emitters stop emitting the header's inline body.
- **E3 (2 rows):** CBordelloLady::GetLHTSTag 0x00E403D0 and CDF_ThreeSuits::DressedAsBandit 0x00E72F00 onto the NScript level-script
  headers. 0x00E403D0's test is rewritten: its test-local model takes the PDB scope and private access, declares (does not define) the
  member so the test still links the row, and calls it through the test's own friend (DEBT D554-2).

## Not landed
- **Held (644)**, re-binned (HOLDS / HEADER_QUEUE pointer lines, `HELD_BINS.tsv`):
  - 430 deleting destructors (`??_G` / `??_E`): held under NF553-1 by mistake; their name comes from the vftable's RTTI class. Deleting-dtor lane.
  - 121 `pass_hdr_new` slot-named rows: the next below-CF pool, once the non-circular NF553-1 control clears their slots.
  - 71 `pass_nodecl` rows: header lane, waiting on NF553-1.
  - 22 manual rows (18 undemangled, 4 manual_hdr_other).
- **Header lane (40)**, FOLLOWUPS without the NF553-1 mark (incl. F554-1 0x006E8790, F554-2 0x006EBEE0), and 0x006EC7D0 AddRing.
- **no_time (27):** 13 implicit `operator=` (deleting-dtor lane); 9 split_fixable rows and the 4 CBankFile rows go to NF556.

## Checks
- land_all: pre / land / relabel (6) / tracker (exactly the 7 expected moves) / pk / witness all OK.
- Gained pick-any copies are NOADDR, leafref n / reach n (R524-1). No NEQ.
