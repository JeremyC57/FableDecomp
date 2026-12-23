# B_TARGETING_1 (31 rows)
**What.** The player-targeting shuffle, the hit-location sort, the ally filter and the combo sounds call their homes by the right names (twelve names of the original lists, two further links). Rows: rows.txt. Names: HAND.tsv.
**Headers.** engine/NPlayerTargeting.h (one declaration moves into the unnamed namespace), engine/CTCTargetingPlayer.h (one add-only opt-in), one new header with the hit-location sort record.
**State.** Edits proven one by one in a trial tree; 29 HAND lines for callers were added later. Never built.
edits.patch applies to 28533024df06a3550a12d6464270ea6bd5992ef9 (`git apply --check` done; no row of the kit had changed there since the trial).
**NOT run.** The build and everything after it; usedleft.py on this kit (the README says that no used differing copy is left; that count is from an older tool); neqpre, selfdup and secondtarget.
**To do.** 1. Refresh the trial objects, run the pre-checks. 2. Build, pre-check, gate.
**Waits for.** Nothing known. engine/NPlayerTargeting.h is changed, not only added to: compare its includers.
**Claims.** The rows of rows.txt and the three headers.
**Waiting for it.** None known.
**Agreements.** None beyond the general rules.
**Tools.** ../tools_B6.
**Cures and failed trials.** 00802d10 keeps one unused differing copy, PeekTC<const CTCCarrying> 0059422b (67 bytes), as at HEAD. Others are cured (README "Copies.").
