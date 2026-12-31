# Account C, wind-down of 31 December 2026

The owner asked on 31 December, 02:41 UTC: no new kits; build and send the kits that are done; save the progress. This folder is where the next session begins.

**State when this was written** (updated at the end of the session)

- Goal: one name per address. After C_ONE_11 landed (04:13 UTC) 413 addresses still have more than one name: 141 split_fixable, 267 split_unknown, 5 split_pdb_multi (538 before it).
- Landed: C_ONE_01 to 05, 07, 08, 09, 10, 11, 13, 15.
- Queued with account A: C_ONE_14 (stored f2a99d8c9e, 04:40 UTC).
- Last kit of this session: C_ONE_16 (148 rows), being packed; C_ONE_16/ here is a safety copy from before its pack (134 texts, begin with NOTES.md).
- Saved, not built: C_NCURE_14/ (131 rows, texts and tests done; begin with its NOTES.md). lane1_tools/ holds the scripts of that lane, INDEX.md first.
- C_ONE_14/ here is an old state (02:45), only for reading; the kit itself is in ../../kits/C_ONE_14.
- lane1_tools/ and lane2_tools/ hold the scripts of the lanes, INDEX.md first.
- Not begun: C_ONE_06, C_ONE_12, C_ONE_17; the two LATER lists; the 14 copy kits and the clean-up round at the very end. The lists stand in ../RESUME.md.
- Table lines that are outdated: 19 of the lines of ../STALE_BINDINGS_2026-12-31.tsv and later are out. Four stayed: 0049c770 (C_ONE_16), 00bd8a10 (C_ONE_14), 00c3d090 and 00d9fd80 (later).
- Account A takes 0x00725B70 (it calls 0x00726610 in Fable.exe, our text the wrong functor of 0x00727500): leave that row out of kits.
- C_NCURE_14 was written before C_ONE_11, C_ONE_14 and C_ONE_16: check its shared headers and rows against the head before anything else.
- The second machine has ended its work; everything of it is on branch FullDecomp-B.

**Read in this order:** ../RESUME.md (the last 60 lines first), ../REFERENCE.md (rules and commands), lists/ANSWERS.md (settled names), lists/LATER_NOTES.txt, lists/LATER_ROWS.tsv.

**What the last builds taught** (each one stopped a build of C_ONE_11): before a build run on trial objects, for every row including unwind and thin rows: its own test, class tables (gate step 6), names defined twice (6b), the owner link (7b), and compare the measured moves exactly with EXPECTED_MOVES.tsv on the present head.

tools/ holds the scripts as they were; they use paths of the old machine and are meant for reading.
