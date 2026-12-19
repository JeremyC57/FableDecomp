# Landing cx1_CX1_DELDATA_1 (2026-12-19): LF, kit CX1_DELDATA_1 CX1_DELDATA_1

Prepared and gated by the agent (`pending/2026-12-19_cx1/CX1_DELDATA_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00443b20: LEAFEQ PASS (63 bytes, 2 relocations, map 1 lines)
    leaf equality 00444600: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 004447c0: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 00444910: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 004449f0: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 00444bb0: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    leaf equality 00444c90: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    [step 7b] 15:28:28 +341s
    owner link: 12 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 15:28:29 +342s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:28:40 +353s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:28:40 +353s
    [step end] 15:28:40 +353s
    steps (s): 0=9 0b=5 0e=0 1=3 1e=0 1b=0 2=1 3=1 3d=15 3b=14 4=8 4b=0 4w=0 4p=0 5=21 6=0 6b=257 7=0 7c=1 7d=6 7b=1 8=11 9=0 10=0 total=353
    KIT_CX1_DELDATA_1_GATES_PASS
