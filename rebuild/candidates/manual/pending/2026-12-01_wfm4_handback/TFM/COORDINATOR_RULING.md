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
