# NFB11 notes (account A, brief BRIEF_NFB11.md, 2026-12-08)

Count: 6 runs, 19 rows (shape 5, ambcube 1, tree6140 2, b12a12 9 incl. 2 relabel-only, b12b13 1, b12b13b 1); 0 B rows edited; 0 UNMATCHED_ROWS addresses
touched (0x00C461E0, B's reserved row, appears only as a binding target of A's 0x00C36430, per the brief).

Landing order (as handed back; shape / ambcube / b12a12 already landed or landing per the coordinator):
1. shape (HAND_TABLE_CHANGES: 4 rewitness lines 00762d80 -> 00762e10; REL=nf374)
2. ambcube
3. tree6140 (REL=nf313; T3_PULL line)
4. b12a12 (ruling R-NFB11-2: nf303 released for the two self respells)
5. b12b13 (partial)
6. b12b13b (0x00991C10; after b12b13)
Runs are independent of each other except that ambcube / shape both touch engine/ overlays already landed.

Not started: brief items 2 fillnav (F60-4), 3 def58it, 4 nfb9b (B12A12 / B12B13 inserted ahead by the coordinator; context). acctB_b12b13: 0x00B428E0 + 0x00991C10 done; 0x00A25530 held by T3; sort family and vector<long> binders held (HELD.tsv).

Method notes
- $W (wt_BEH69) is older than main for 13 headers (B's 0x00502E90 opt-ins, landed shape / ambcube). b12a12 and b12b13 graded with
  x/mainhdr = unchanged copies of main's current versions as FABLE_HDR_OVERLAY (tools/after2.sh takes HOVX). Rows / orig equal main.
- Held after one honest attempt: 0x00762E10 EditUpdateDisplacement (300 v 311 bytes; needs same-TU bodies of UpdateDisplacePoints and
  GetInstantiationFromEnum), so 0x00762AB0 was not attempted; their shared stand-in table lines are rewitnessed, not deleted (DEBT D-NFB11-1).
- Rule slip, reported: one read-only `git log -1` was run in the main checkout while comparing it with $W (no write, no state change);
  the brief says no git anywhere. Not repeated.
