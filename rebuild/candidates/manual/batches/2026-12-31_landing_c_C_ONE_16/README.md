# Landing c_C_ONE_16 (2026-12-31): LF, kit C_ONE_16 C_ONE_16

Prepared and gated by the agent (`pending/2026-12-23_c/C_ONE_16/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bef2b0: LEAFEQ PASS (156 bytes, 5 relocations, map 1 lines)
    leaf equality 00befa20: LEAFEQ PASS (405 bytes, 5 relocations, map 1 lines)
    leaf equality 00cbf9cf: LEAFEQ PASS (15 bytes, 2 relocations, map 1 lines)
    leaf equality 00cd2b1c: LEAFEQ PASS (92 bytes, 2 relocations, map 1 lines)
    leaf equality 00675820: LEAFEQ PASS (46 bytes, 1 relocations, map 1 lines)
    leaf equality 007b8090: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00c0a6b0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 06:53:55 +889s
    owner link: 148 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=21; LNK2005 symbols or definers gained 0
    [step 8] 06:53:56 +890s
    moves 100 expected 100
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:54:08 +902s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:54:09 +903s
    [step end] 06:54:09 +903s
    steps (s): 0=21 0b=26 0e=3 1=23 1e=1 1b=1 2=7 2b=3 3=1 3d=106 3b=4 4=97 4c=1 4d=0 4b=11 4w=0 4p=0 5=254 6=76 6b=191 7=0 7c=8 7d=52 7b=1 8=12 9=1 10=0 total=903
    KIT_C_ONE_16_GATES_PASS
