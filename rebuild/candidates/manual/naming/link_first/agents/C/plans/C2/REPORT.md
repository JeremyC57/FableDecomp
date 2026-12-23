# C2: spellings of landed script rows (752 entries)

**Counts.** auto 714 (713 auto_respell, 1 auto_header), hand 6, open 1, for_others 31; sum 752. 1,159 rows were trial-compiled (landed against edited, retail compared): 998 equal with sections in another order, 111 equal section by section, 50 with the own function equal and helper copies added or changed (each copy that has a retail home equals it). No row I edit is claimed.

**Coverage curve** (groups in the order of GROUPS.tsv): G1 (14 kits, 997 rows, one kind of edit) 71.9 %; + P2 75.3; + P3 77.4; + P1 79.4; + P5 83.5; + P6 86.7; + P4 87.9; + P7 88.7; + P8 and P9 94.8; + P10 94.9; + hand 95.7. The rest is held by B (31) or open (1).

**Files.** `patches/<group>.patch` (-p1, all pass a dry run on wt_research), `kits/` (respell_batch input; `kits/G1/*.classes.tsv` feeds `tools/drop_dtor_decl.py`), `edits/<group>.jsonl` (`tools/apply_edits.py ROOT FILE --write`), `RESULTS.tsv` (one line per row), `blocks/`, `CLAIMS_NEEDED.tsv`, `HEADER_DEBT.txt`.

**What decides.** A PDB name stands over a descriptive one. No used name has a landed home of its own and none is used at two addresses. For each closed entry the retail call target in the edited row was compared with the entry's address.
G1: both PDBs flag all 541 entity destructors as compiler-generated; for 536 the retail vtable's deleting destructor calls 0x00F35B40 (the other 5 rows store no vtable).

**Checks.** 20 random entries read in Fable.exe: 20 held. Deliberate mistakes: swapped callees, a wrong class name, an old text that is not there, a wrong destructor line and a wrong target address were all caught. A changed float constant was first missed; `prove.py` was corrected and every row proven before that was checked again with it.
Corrected byte-twin rule (lower address = base class): 0 spellings changed. One pair is concerned: ~_Rb_tree 0x00CDBEB0 and ~map 0x00CDBFB0, already that way round. (`tools/twins.py`)

**Pitfalls for editors**
- P8 and P9 belong in one landing; P9 needs four claims outside the range. P6 before P7.
- Rows rewritten whole in P6 and P8 lose comments that stood below their first code line: write the header comment again. `// Leaf:` lines are updated where the name changed; many of these rows have none.
- 24 rows newly count as "local model of a class with a shared header" (`HEADER_DEBT.txt`): most are bare owner scopes for a nested class; real stand-ins are 00cd3604, 00f25cb0, 00f2a0f0, 00f344c0, 00cbf647.
- 00f388d0, 00f39d10, 00f25cb0 need a function that makes the object, so that the compiler emits the deleting destructor.
- 0x00CD3640 and its family: the frame-pointer pragma must be switched back on at the end of 00cd365e.
- P10 changes a shared header: use `--headers`.

**Not checked.** The behaviour tests were not run (all 162 P tests hold their own model, none includes the row). The kits were not run through `respell_batch.py prep` or `build`, nor any row through the lander. The link order after the section moves was not looked at. FOR_OTHERS lines are name decisions without a trial compile.

**Questions for the owner**
1. 0x00F3B640: `CArray<unsigned short>::operator=` and `vector<unsigned short>::operator=` are both proven names of one folded body. Proposal: book them as a pair, edit nothing.
2. May a row declare a bare owner scope (`class Owner { public: class Nested; };`) though the owner has a shared header? Proposal: yes, as landed rows do already.
