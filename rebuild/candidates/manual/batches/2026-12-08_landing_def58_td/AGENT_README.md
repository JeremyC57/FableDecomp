# runs/td (DEF58, from DEF57's held/td): 0x00594CD2, CTCInventory's scalar deleting destructor, thin row of 0x00589C55's file

DEF57's held run (Q57-1), unchanged in content (rows/, orig/, tests none, TABLE_CHANGES empty, SELF_SYMBOLS, relabel, EXPECTED_MOVES, RESULTS as
handed back by DEF57; its evidence kept under evidence/def57/). **Lands after run ca**, which answers Q57-1: ca's ported 0x00590D32 emits the
frameless 11-instruction ??_GCTCInventory (SYMEQ_G.txt: 0x00590D32 = 0x00589C55 = 0x00594CD2 objects, hash 71c66fe2c933), so binding
`??_GCTCInventory@@UAEPAXI@Z` at 0x00594CD2 leaves no NEQ copy (run ca PK_AFTER_TABLE.txt).

Re-graded on this worktree (tc landed, so no source overlay): HEAD non-strict RELOCATION_MATCH PASS, HEAD strict HEADER_POLICY; new non-strict
and strict RELOCATION_MATCH PASS (STANDIN_LEAF on the catalog label: relabel.tsv). gates: relsym 0 problems, pk_all 5 EQ / 22 NOADDR / 0 NEQ
(PK_MAIN same against the main repo). ppcheck same. Stacked tracker ca + td (TRACKER_trkrun_ca_td.txt): ca's 7 moves + 0x00594CD2
agree_unverified -> agree_pdb. Witness (with ca): see run ca. land_check pre stops at the claim line; lcrest PASS.
Object-level gate: definers of ??_GCTCInventory after ca + td are 0x00589C55, 0x00590D32, 0x00594CD2 (run ca CENSUS_ca.txt), all EQ.
