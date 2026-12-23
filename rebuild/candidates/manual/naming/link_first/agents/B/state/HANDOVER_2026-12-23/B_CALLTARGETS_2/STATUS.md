# B_CALLTARGETS_2 (21 rows)
**What.** PeekWorld, AddRelative, log book transfer, AllocStringData. Rows: rows.txt. New names: HAND.tsv.
**State.** edits proven one by one in a trial tree (row by row, objects kept). Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests on record (trial tree): 21 of 21 rows PASS, none failing.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** 1. Offline proof open for 0x00619890 (switch labels) and 0x00662820 (the new object lacks the old self). 2. Compare 0x006AEE40. 3. Build, pre-check, gate with --pk-debt.
**Waits for.** B_CALLERNAMES_6 (0x006AEE40).
**Waiting for it.** None known.
**Agreements and claims.** engine/CCombatManager.h claimed. Stay out: 008e57d0 008e60d0 006689e0 006fe5b0 00877eb0 00877f40 0048d0d0 0048d5c0 004adcb0 007f7810 0077b1c0 and the wide string rows.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x008E60D0 on the shared CThingSearchTools.h: 704 bytes with one load-order difference left.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
