# B_SCRIPT_SLOTS_1 (27 rows)
**What.** Nine deleting destructors of script classes, eight slot methods. Closes no name in the list. Rows: rows.txt. New names: HAND.tsv.
**State.** Edits proven one by one on an OLD base; many of these rows and headers changed since (C_SCRIPTNAMES). headers_to_port.patch: two header opt-ins that no longer apply (CV_TravellingHeroesScript.h, CV_BookCollectingScript.h); edits.patch leaves them out, so rows that use them do not compile yet.
edits.patch applies to 617ea69cba (`git apply --check` done there). A text check only: the rows were graded on an older base, not again on this commit.
Tests: NO record kept for this kit; treat its row tests as not run.
**NOT run.** No build, so no kit tests, tracker, steps 4 to 7 of the pre-check on the kit, no orphan link (3d), no gate. The rows were not graded on the present base.
**To do.** 1. Drop the rows C holds: 00ce0ec0 00d2d900 00d732c0 00e37660 00e57a80 00e5fcb0 00e5fce0 00e5fd10 00ee1be0. 2. Port the headers if still needed. 3. Grade again.
**Waits for.** C's script table kits.
**Waiting for it.** None known.
**Agreements and claims.** C holds the rows named above.
**Tools.** ../tools_B7 (README.md there); mkho.py made the patch.
**Cures and failed trials.** CV_BookCollectingScript is 0xB8 in retail (Alloc 0x00E57A50).
README.md is a draft: tokens such as __BASE__ and __OUTSIDE__ are filled by the kit tools.
