# B_CALLERNAMES_5 (82 rows)
**What.** Camera keys, danger list, hero modifier vectors, texture decals and blends, AI creature searches. Rows: rows.txt. New names: HAND.tsv.
**Names it closes (33, computed from the edits, not from a landing).** 00450a14 0048ca60 00515cc0 0052b270 005baf28 005bb346 00615420 0067c720 0067c8b0 0067c9f0 0067ca70 006cab60 006cac20 00709030 007091a0 00709350 0070afe0 00710980 00710f70 00721060 00748a40 00748aa0 00748af0 00749420 0075f860 0081c7d0 0086c890 00916d50 00916ef0 0099a2f0 009d31b0 00a376a0 00b2ef70
**State.** edits proven one by one in a trial tree (row by row, objects kept). vtpre OK (25 rows), offline proof check 0 open, tests PASS, 3 PK_DEBT copies tested. Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests on record (trial tree): 81 of 82 rows PASS, none failing. No record for: 00709970.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** 1. After B_CALLERNAMES_4. 2. Look whether A's version of engine/CEnginePrimitiveRenderer.h landed: if so drop my hunk and FABLE_RETAIL_CENGINEPRIMITIVERENDERER_VIRTUAL_MODEL from the rows. 3. Watch the NOHOME_BOOK line 00709970 against nohome_copies. 4. Real step 6b early (see B_CALLERNAMES_7). 5. Build, pre-check, gate with --pk-debt.
**Waits for.** B_CALLERNAMES_4 (its 0x00603000 holds copies of 0x006186F0 and 0x00618790).
**Waiting for it.** C_BANK_1 (0x00415C10 turning pick-any). B_HARMLESS_1, B_HOTNAMES_1.
**Agreements and claims.** MAY list has 0x00415C10 0x00A98680 0x00A98710. Its three rows 0x0070B240 0x0070AAF0 0x0070B350 are also in B_HARMLESS_1.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x0070B240 keeps used copies of 0x0070AA50 (60 bytes) and 0x0070AAF0 (56), as at HEAD; not in retail. 0x009F9A50 dropped: tree clear, home v 51-byte copy, needs an opt-in in fable_map.h. 0x00A0BAC0 waits for the CSoundBankLH slot names.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
