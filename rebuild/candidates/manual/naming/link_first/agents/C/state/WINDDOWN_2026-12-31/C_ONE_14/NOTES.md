# C_ONE_14: state when the work stopped (31 Dec 2026, lane 2)
All 48 texts are written. The kit is NOT packed and NOT built.
## Files
e/ 48 row sources (name = address), et/ 5 changed tests, inc/engine/ 6 changed shared headers, in.txt the rows, out.txt rows left out with the reason,
HAND0.tsv owner / old name / new name / target, README.draft.md, lists/ the proposed tables, workshop/ small scripts of the preparation (set SCRATCH to the scratch folder first).
lists/ADDR_PLAN.tsv holds the evidence for each address. Lists that do not exist yet: EXPECTED_ADD, EXPECTED_MOVES, HOME_CHANGE, LEFT, VT_GONE.
## Base
Tables and measurements: head 7f095b0865; the claims for the 48 rows and 6 headers are in bbcf1c196f.
The texts were begun on b468566204. None of the 48 row files and 6 headers had changed at the head by bbcf1c196f, and nothing in rebuild/ (include, src, tests, oracles) changed from there to 7f095b0865.
C_ONE_13 (landed ed2be0bde4) has no common row, no common header and none of its retired names in the texts or the name list.
## Measured
- Own functions against Fable.exe with all relocation targets: 47 of 48 equal (exe.py); 008077b0 is not found by that script, because its class stands in an unnamed namespace.
- retail.sh: 48 of 48 EQUAL. Trial against the head's objects in the lane tree (on ea5c0ca2f9): 48 of 48.
- chk.py: 9 rows change in names only, 39 have the right own function and other copies than at the head; none graded 0.
- Alignment: 47 read, 0 wrong (008077b0 not read). msvcguard.py counts 22 files with new unguarded pragmas among the 1325 files of the workshop; none of them is one of the 48 rows.
- Tests, workshop run with the kit's texts: 48 of 48 PASS. The lane run (ktest.sh) gave 47 of 48 before the test of 00c49650 was respelled; it was not repeated.
- The new form of the test of 008077b0 was tried with two wrong rows (type number, ghost flag): it failed both times. The four other tests are respelled only, without a control of their own.
- Local classes: localdefs.py names four without a shared header (README.draft.md).
## NOT done
- dry pass (drypass.sh); a first start on ea5c0ca2f9 was stopped after trial and tests
- header proof: that readers outside the kit stay the same (HDREQ part of the dry pass)
- steps 3d, 6, 6b and 7b ahead (gate6.sh, outclash.py, own7b.sh); step3b.sh; orph.sh
- pack, pre-check, build, README checks, moves
- the new inline controls taken out one by one and measured (list in README.draft.md)
- count of casts and of scaffolding for the README
- lists/MODEL_TESTS.tsv: 43 lines, 35 for rows whose classes changed; those tests hold a copy of the function and prove nothing about the new text
## Open points
1. tables.py ends with "TABLES NOT CLEAN": 0 bad, 2 other (lists/OTHER.tsv). Rows 00c1c030 and 00c35d50 also take the right name of a callee outside the address list (00c33400, 00c43e20). C_ONE_13 had 16 such lines and landed.
2. lists/DESCRIPTIVE.tsv: 22 names. 008077b0 was taken out, its name is in the PDBs. Nobody has read the lines again since they were made.
3. The number in ?A0x5cbdcd6b (008077b0) is the PDB's; the object has its own number, which depends on the path of the source. Use nameshere6.py as in the kits before.
4. reloc_bindings.tsv keeps old names of two addresses of this kit through rows outside it: 00bd8a10 by 00bd9250, 013bc870 by 0098f0e0. Fresh objects hold only the right names. The coordinator takes these lines out in one list; do not put them into the kit.
5. 0124f2b8 (TWO_PI) is split by 005e1420, whose object still defines a file-local _TWO_PI. Not a row of this kit; the coordinator checks it.
6. 00d6aea0 and 00cfd6c0 assign through .PImp instead of the class's operator=. For 00cfd6c0 the plain assignment gave the right function too, but also a copy of CScriptThing::operator= whose bytes copyhome.py did not accept.
7. 00af56e0: the earlier text defined a stand-in ClearParticle under the real name. Do not go back to it.
8. lists/LINES_GONE.tsv: old table lines of the kit's addresses, 42; five belong to rows outside the kit (0098f0e0 00bd9250 0121a7ca 005e1420 00749a50).
## Next command
Lay the folder as a lane input, then the dry pass (tools in ../lane2_tools, how-to SWARM_HOWTO.md there):
    python3 lay.py C_ONE_14 <this folder with e/, et/, inc/>      (puts it into r/C_ONE_14)
    copy in.txt to r/C_ONE_14/in.txt and all.txt, HAND0.tsv and lists/new_names.tsv to r/C_ONE_14/, the .tsv lists that a kit takes (CATALOG_EDITS DESCRIPTIVE LABELS MANIFEST_RELABEL MODEL_TESTS ORACLE_EDITS) to extra/C_ONE_14/
    in the head's tree: python3 dryin.py C_ONE_14 base ; bash one14n.sh   (rehd, trial, tests, copychk, drypass.sh; result dry/C_ONE_14.txt)
Before that: compare the 6 headers with the new head; only the added lines may differ.
