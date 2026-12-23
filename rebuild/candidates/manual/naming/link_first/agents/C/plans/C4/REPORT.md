# C4: engine spellings, landed row 0x00A80000 and up (794 entries of SPELLINGS.tsv)

W = 4ff669056a; claims read from origin/FullDecomp 1e3b0f6c64. This is a **trial compile, not a gate pass**. Nothing outside research/C4 was changed.

**Counts:** auto 221, hand 344, open 1, for_others 228 (B's rows or headers; one row of A) = 794. EDITS lines, 243 row patches + 11 header patches; all apply to W.
Of the 221 auto entries, 120 have every test ready (names resolve, symbols only); 101 need the callee's stand-in in the test respelt by hand. 7 also need a row of B.

**Curve:** auto groups in order A1 15, A2 51, A3 105, A4 120, A5 195, A6 221 (28% of 794). By files, best first: 25 files 10%, 50 17%, 100 29%, 200 43%, 300 56%, 423 71%; the rest is B's.

**First groups:** A2_thin_dtor (36 entries), A1_use_ready (15), A3_use_test_by_hand (54). A5 (75) needs owner question 1.

**Checks**
- Every patched row: object equal section by section under one name map, own function equal to retail, each new name stands at retail's call target. 6 of 6 wrong targets and 12 of 12 changed numbers were refused. The first version of the check let a wrong target pass; it was corrected and every row was run again.
- 20 random auto edits read by hand in Fable.exe: 20 held. Two of them are empty functions (0x00BD9AB0, 0x00BD9B50): only the PDB order and the argument size speak for the name.
- Destructor names against retail RTTI tables: 111 confirmed, 6 are base destructors, 8 have no table. This and the uniqueness check found two wrong names of mine: 0x00BF34B0 (corrected) and 0x00BF3160 (now OPEN). Letters U/V now also use RTTI (3 decisions changed).
- A's corrected order rule for byte-twin containers: **0 spellings changed**. No decision used the order, and no home of the list has an equal container twin within 0x8000.
- C6: 13 shared addresses, 11 same, 2 different (0x00B05890, 0x00AF2C50: take V, all PDB lines). 34 shared rows: SHARED_WITH_C6.tsv.

**Pitfalls**
- A text can be proven and still be refused at the gate: a stand-in that takes the name of a class with a shared header becomes a new local model. 67 rows stopped there, 17 moved onto the header by script, the others are group H_onto_header; their names are proven.
- Renaming a home without all its callers makes a new mismatch: keep a home, its users and followers in one kit (112 further call sites are unlanded code).
- Thin rows: 11 need `operator delete` declared in the unit's class; the unit's patch has it.
- Rows that C6 edits too must be merged by hand.

**Not checked:** respell_batch build, gate, linking and running of tests; the thin row files themselves were not compiled (the unit's ??_G was compared with retail); 5 patched rows have a name that their own function does not call, so only the object map speaks for it; second targets outside the list.
