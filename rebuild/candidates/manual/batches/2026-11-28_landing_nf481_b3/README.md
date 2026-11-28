# Landing nf481 round 2 (Account A, 2026-11-28): b3, b1, b2, b5, b6 — 78 T1 callers kept, 14 reverted (r449d); agree_pdb 31,054 -> 31,088

Hand-back: `pending/2026-11-28_nf481_handback/round2/` (README, NOTES, STATUS, RULINGS_NEEDED, PULLED, CLASS_PORT_FOR_NF482). Tools:
`naming_batch/agent_tools/nf481/` (gen481 = gen14, ref_scan with the scope-token filter and symbol cache, linkv481, xr2, refin481.sh ...).
Batch dirs: `2026-11-28_landing_nf481_b3` (this README, plus the revert), `_b1`, `_b2`, `_b5`, `_b6`.

## Landed
NF481's 92 locks released; land_scripted.py in order b3, b1, b2, b5, b6: 21 / 17 / 10 / 16 / 28 PASS, 0 held. TABLE_CHANGES 71 deletes + 16 adds,
HAND_TABLE_CHANGES 33 rewitness (apply_table.py, 0 misses). NF481's gates per batch: vland HEAD = new at one path, objgate ALL_EQ with
`.drectve` equal, name_gate NO_WORSE, pk OK, /FORCE link PASS, xrcheck OK, compiled census.

## Coordinator checks at landing
- **Added local classes:** every class / struct definition a row adds is a bodiless declaration (no non-static data member, no base); the
  only member additions are three non-virtual static declarations (R481-6). Bodiless declarations of classes with a header are r3 debt,
  as in 2,084 r3 declarations already landed.
- **r449d strict check** (`LANDVERIFY_STRICT_HEADERS=1`, HEAD v new, on the 53 rows adding a bodiless class that has a header):
  **14 rows went strict PASS -> HEADER_POLICY**, which r449d declined (2026-11-25). They are **restored to HEAD**
  (`REVERTED_r449d.txt`): 00401FE0 004554AA 0045791A 004CA390 005BC6B3 006AA2E0 0088FB80 0088FB90 0088FBA0 0088FBB0 0088FBF0 00892050
  0089AFF0 008D9530. Their 18 delete / add lines are inverted (`REVERT_TABLE_CHANGES.tsv`, 0 misses); the rewitness lines naming them stay
  (each points to another row the census showed binding the symbol). The 14 restored rows regrade 14 / 14 RELOCATION_MATCH PASS, and their
  objects name none of the 58 spellings the kept rows delete. The other 39 rows were HEADER_POLICY at HEAD already or stay PASS
  (`evidence/strict_head.log`, `strict_new.log`).
- **R481-12 recall control:** the scope-token filter keeps every known referencing row (REFS hits and table witnesses, 26 testable pairs,
  0 dropped).
- **Deleted spellings:** no row object of the five batches names any deleted W (the 41 hits are test objects, whose stub definitions under
  stand-in names stay, NF284 D2).
- **R481-13b:** 0x00BCEB40's line binds 0x0143B8E0, the symbol's own address.

## After
Tracker: agree_pdb 31,054 -> 31,088 (+34, all split_fixable -> agree_pdb, nothing else moved), T1 1,738 -> 1,704. NF481's dry run of the
92 rows predicted +47; the 14 reverted rows account for the rest.
