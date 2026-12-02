# STAM gates: 0x0064CCB3 NPlayerGui::CDrawStamina::Draw (WM4STAM, 2026-12-02, round 2)

Verdict: **ready, on top of UNITS/STAM and UNITS/STAM_HEROSTATS.** Round 2 does R-WM4STAM-1's route F-WM4STAM-3 (UNITS/STAM: 0x00652FA4 ported
onto its header, its six leaf-referenced copies EQ, the mis-binding table line deleted). The round-2 grades were taken at 05:09Z on the
current HEAD (after the 04:58 landing) with FABLE_HDR_OVERLAY = UNITS/STAM/HEADERS, the way the lander will see NEW after land_all.
`$S/LANDING_IN_PROGRESS` was absent before and after. The row text is unchanged from round 1 (sha1 e4fd61d4e8).

| Gate | Result | Evidence |
|---|---|---|
| vland non-strict | RELOCATION_MATCH PASS (1,526 bytes, real test), on the UNITS/STAM headers (05:09Z) and at HEAD (04:26Z) | evidence/GRADES_LOG.tsv, work/GRADES_LOG.tsv |
| vland strict (HEADERS / LEAF / RELOCS) | RELOCATION_MATCH PASS, both again | same |
| test (R-WFM4-1) | row text verbatim on the engine headers, derived receivers TestEngine : CIEngine and TestBank : CGraphicDataBank, recording stubs; 11 scenarios (12 cases); 8 body mutations all FAIL | tests/0064ccb3_test.cpp, evidence/test_mutations.py |
| purity | genuine (crawl/purity.py; no asm, no volatile) | NOTES |
| names | self in Ego_r + FableWin; name_gate FAIL (1): 0x004365B0 split_unknown | evidence/name_gate_0064ccb3.txt |
| R-WFM4-4 for that FAIL | (a) base tracker reads 0x004365B0 split_unknown, 9 spellings, unchanged with the row (tracker run 2); (b) the row binds `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@...@@QBEPBU?$pair@...@std@@ABW4ETCInterfaceType@@@Z`, character for character the landed self of 0x004365B0 (its `// Leaf:` line; also the table line witnessed by 0x005C47D5); (c) it is the only FAIL. The split comes from eight binders' row-local spellings (DEBT.tsv) | DEBT.tsv, F-WM4STAM-5 |
| pk_all `--leaf`, HEAD table | 1 NEQ: the derived `??1?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAE@XZ` at table address 0x00A01C10 (5 v 52, leafref n, reach n): the old blocker (NF559-1). UNITS/STAM's TABLE_CHANGES deletes that mis-binding line | evidence/pk_0064ccb3_head_table.tsv |
| pk_all `--leaf`, table after UNITS/STAM (object of 05:09Z, unit headers) | **0 NEQ**: 6 EQ (gained reach-y copies 0x00493AC2, 0x0043DBF0, 0x004365B0 all EQ), 36 NOADDR n,n | evidence/pk_0064ccb3_unit_table.tsv |
| definer link | planted control first (EXPECT); NEW adds 2 pairs, both already in HEAD: C2DBoxF ctor v NoDuplicates owner 0x0041A7E0 and CDrawBase::GetPlayer v 0x00643D7C (run H reproduces them from landed rows; 25 / 12 landed objects carry the copies). R-WFM2-DUP debt | evidence/link_expect_and_results.txt, pair_census.tsv, DEBT.tsv |
| tracker | round 2 (05:10Z base): stage A (UNITS/STAM_HEROSTATS + UNITS/STAM) moves 0x0057A939 standin -> agree_pdb and 0x00645292 split_fixable -> agree_pdb; stage B (+ NEW) moves only 0x0064CCB3 landed n -> y (agree_pdb), 0 new splits | ../UNITS/STAM/evidence/tracker_*.txt |
| T3_PULL | 9 lines (relocation targets); nf378 line 2904 (0x0057A939) answered by UNITS/STAM_HEROSTATS | T3_PULL.tsv |
| catalog / flags | CATALOG.tsv, FLAGS.tsv `/O1 /Oy-`; DESCRIPTIVE none | |

Grading on top of the units: UNITS/STAM changes four headers (add-only opt-ins NEW does not define), and NEW was graded with them on the
include path. Its name_gate there is the same FAIL (1) (evidence/name_gate_0064ccb3.txt). Landing order: land_all UNITS/STAM_HEROSTATS
and UNITS/STAM (with TABLE_CHANGES, and CATALOG_FIELDS applied by hand: required), then NEW. NEW itself needs no ruling; UNITS/STAM's
two questions are in ../RULINGS_NEEDED.tsv.
