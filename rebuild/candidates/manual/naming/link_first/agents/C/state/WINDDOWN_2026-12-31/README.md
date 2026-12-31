# Account C, wind-down of 31 December 2026

The owner asked on 31 December, 02:41 UTC: no new kits; build and send the kits that are done; save the progress. This folder is where the next session begins.

**State when this was written** (updated at the end of the session)

- Goal: one name per address. On 31 Dec, 06:48 UTC, 376 addresses have more than one name (128 split_fixable, 244 split_unknown, 4 split_pdb_multi; 803 when this work began). C_ONE_16 is not in this number yet.
- Landed: C_ONE_01 to 05, 07 to 11, 13 to 15. C_ONE_16 (148 rows, stored dbc848964c) is the last kit of this session, queued by account A at 06:38 UTC. It had not landed when this session ended (06:50 UTC). After its landing: compare it, set its claims to done (`landed.sh` in tools/ shows the steps), and count again with tools/decomp_pipeline/naming_status.py.
- **Account A continues the rest** (the owner told A so on 31 Dec, about 05:58 UTC): C_NCURE_14 first (C_NCURE_14/ here: 131 rows, begin with its NOTES.md, six missing points), then the lists. Ask A before anything of them is opened.
- C_ONE_14/ and C_ONE_16/ here are old states, only for reading; the kits are in ../../kits/.
- lane1_tools/ and lane2_tools/ hold the scripts of the lanes, INDEX.md first.
- Not begun: C_ONE_06, C_ONE_12, C_ONE_17; the two LATER lists; the 14 copy kits and the clean-up round at the very end. The lists stand in ../RESUME.md.
- Known open points: table lines of 00c3d090 and 00d9fd80 (../STALE_BINDINGS_2026-12-31.tsv); the constructor 0x00A5D870 and its caller 0x0098B860 have the access letter public, the PDBs say private (both rows together); 0x00AF56E0 is left out of C_ONE_14, so 0x00AF5090 keeps two spellings; Fable.exe has functions without a row at 0x00A469C0, 0x00A5E5A0, 0x00A5E5C0, 0x00675720, 0x006757F0 (on A's list of missing rows).
- C_NCURE_14 was written before C_ONE_11, C_ONE_14 and C_ONE_16: check its shared headers and rows against the head before anything else.
- The second machine has ended its work; everything of it is on branch FullDecomp-B.

**Read in this order:** ../RESUME.md (the last 60 lines first), ../REFERENCE.md (rules and commands), lists/ANSWERS.md (settled names), lists/LATER_NOTES.txt, lists/LATER_ROWS.tsv.

**What the last builds taught** (each one stopped a build of C_ONE_11): before a build run on trial objects, for every row including unwind and thin rows: its own test, class tables (gate step 6), names defined twice (6b), the owner link (7b), and compare the measured moves exactly with EXPECTED_MOVES.tsv on the present head.

**What the last three kits taught** (31 Dec; none of these needed a new build, each cost a round after it):

- An unwind row without a line in self_symbols.tsv at HEAD needs its line in SELF_ADD.tsv, or the reader compares it with its parent function (0x01213C1A).
- A name that HEAD binds to a wrong address makes its right copies look like new differing copies (NEWDIFF). Read the copies in Fable.exe at their own address, name that address in the README, and let the kit delete the line.
- Run the access reader (access_def.py) and the reader of lost class tables (vtleft.py) on the trial objects, before the build. VT_GONE.tsv needs a line for every table of a local stand-in that leaves an object, also when the gate itself passes.
- After every landing, also one of account A's own kits, refill the census before a build (refill.sh); gateb.sh stops otherwise.
- Before the store: claims of all rows and headers (claimchk.py), and rows on the old in-flight lists (inflightkit.py).

tools/ holds the scripts as they were; they use paths of the old machine and are meant for reading.
