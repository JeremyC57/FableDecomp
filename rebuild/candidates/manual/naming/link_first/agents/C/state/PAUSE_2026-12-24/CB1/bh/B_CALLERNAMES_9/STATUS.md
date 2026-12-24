# B_CALLERNAMES_9 (37 rows)
**What.** UI tree, ability vector and clothing map functions called by their real names; five parts (README.md). Rows: rows.txt. Names: HAND.tsv.
**Headers.** engine/CTCInventoryAbilities.h (three add-only opt-ins); new engine/CTCInventoryTrade_ComponentMapFinds.h.
**State.** Edits proven one by one in a trial tree. Never built.
edits.patch applies to 28533024df06a3550a12d6464270ea6bd5992ef9 (`git apply --check` done; no row of the kit had changed there since the trial).
**NOT run.** The build and everything after it. The used-copy cures (below) were not tried yet.
**To do.** 1. Wait for B_LEFTOVER_1 (00471a09's new text; without it clash6b stops on 005dd440 and 005e3c60) and B_CALLERNAMES_6 (005f64dd stands on its text).
2. Used differing copies, 59 left as at HEAD: 005a3734 7, 005a8175 7, 005af64e 12, 005b76d1 15, 005b8743 15, 005f91e5 1, 0064db2b 1, 00707b10 1. Run extcure.py (`extern template`); what stays goes into the README as open work with "Cures tried".
3. Build, pre-check, gate.
**Claims.** The rows of rows.txt and the two headers. Most of the rows are not in B's claim list yet (only 005f9f14 005f9f37 005f4b30 005f64dd 0064db2b are): claim them first.
**Waiting for it.** None known.
**Agreements.** README must name the scaffolding (size-mode helper copies in 005fa10a) and the homes that go strong to pick-any: 005f9f14 005e3c60 005bacec 005f9f37. 00707b10's used differing copy of 005bbdf1 stands under its own heading.
**Tools.** ../tools_B6.
**Cures and failed trials.** 005e3c60 and 005dd440 match only with the whole chain of the shared STLport header in sight, each body out of line. 005fa10a's helper copies equal their homes 005f79f7 and 005f7a1d when built without a frame pointer.
