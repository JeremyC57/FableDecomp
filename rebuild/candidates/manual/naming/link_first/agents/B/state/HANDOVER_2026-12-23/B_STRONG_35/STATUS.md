# B_STRONG_35 (28 rows)
**What.** Message-event, inventory-item and thing-search callers on the shared templates. Rows: rows.txt. New names: HAND.tsv.
**Names it closes (13, computed from the edits, not from a landing).** 00401400 00472038 004ab490 004baa50 004e366b 005c1121 005c135e 00615520 00856780 0085b720 008d46d0 0090dee0 00969760
**State.** edits proven one by one in a trial tree (row by row, objects kept). The five cured texts in cure_00401400/ are graded one by one too (all RELOCATION_MATCH), except 0x0122A20A (thin row of 0x0121F86F), never compiled on its own. They are NOT in edits.patch. Not built.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on f25bd056b6, not again on this commit.
Tests on record (trial tree): 27 of 28 rows PASS, none failing. No record for: 00963640.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. 
**To do.** 1. Add rows 0x0121A7CA 0x0121F86F 0x01228ED8 0x0122A20A (claimed), and 0x00CBFB7D on B_FILLN_1's text (cure_00401400/00cbfb7d.fin.cpp is the text before B_FILLN_1: carry only the EmitArrayHolder block over). 2. Take the 0x00401400 lines out of DIFFCOPY_REF.tsv and DIFFCOPY_OK.txt. 3. README: table of STRONG_00401400.md. 4. 0x00615520: see below. 5. All pre-checks again, build, gate with --pk-debt.
**Waits for.** B_FILLN_1 (0x00CBFB7D).
**Waiting for it.** None known.
**Agreements and claims.** MAY list has 0x00401400 0x006AF2B0.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** 0x00401400: ??_I is written once per unit in the mode of the first function that uses it; an emit helper in speed mode before the first use gives retail's 49 bytes (42 before). Failed: resetting optimize at the row end. OPEN: 0x0064DD9A uses a 27-byte copy of 0x00615520 (32); look for a declared-only opt-in, else leave the home 0x00615520 out.
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
