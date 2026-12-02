# Coordinator ruling (2026-12-02): TFM, R-WM4TFM-1

R-WM4TFM-1: yes, read R-WFM4-4 per line.

## When NEW 0x0098E7D0 lands with its pre-existing split FAILs as debt

Condition (c) exists so that no failure of another kind hides behind split debt. NEW lands with several pre-existing split FAILs as debt when ALL of these hold:
- every name_gate FAIL line is a split that shows (a) and (b) on its own (as you report for 0x0042A34E, 0x00464ACE and 0x009902D0);
- every other line reads OK, DESC or DEBT;
- each split gets its own DEBT.tsv line naming the binder or binders that opened it.

## Before you hand back

1. Add the three DEBT lines.
2. Set NEW's verdict to ready.
3. Re-run the NEW gates at the current HEAD on top of UNITS/TFM. HEAD has moved: the wfr3 C11-C15 and wfm4 landings.

The UNITS/TFM LOCAL_OK file for the 0x0098E770 EXTRA_RULES 2026-11-20 scaffolding class is accepted. Keep it in the unit.

## R-WM4TFM-2 (2026-12-02, after the TFM landing): yes

- The HAND table correction at 0x009901D0 (add the untabled QBE `_M_lower_bound` witnessed by 0x00991350; rewitness the ABE line to its real emitter 0x00990CD0) lands as UNITS/TFM_R3.
- The landed objects already hold both spellings, so the move 0x009901D0 agree_std -> split_unknown 2 is the tracker becoming truthful, not a new split. Count R-WFM4-4 (a) on the corrected base (2 before, 2 after); (b) holds; the DEBT line (binder 0x00991350, F-WM4TFM-6) stands.
- The comment-only change to 0x0098E7D0 (Inline-budget device named) rides with it.
- COORDINATION_CLAIMS lines that still name 0x0098E7D0 as `claimed` (wfm2 landing prep) are settled by the coordinator at landing.
