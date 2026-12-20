# Landing lf_LF10_EVTBASE_1 (2026-12-20): LF, kit LF10_EVTBASE_1 LF10_EVTBASE_1

Prepared and gated by the agent (`pending/2026-12-20_lf10/LF10_EVTBASE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00859d80: LEAFEQ PASS (314 bytes, 15 relocations, map 3 lines)
    leaf equality 0085a7b0: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    leaf equality 0085a7d0: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    leaf equality 008643a0: LEAFEQ PASS (305 bytes, 12 relocations, map 2 lines)
    leaf equality 00864e00: LEAFEQ PASS (31 bytes, 2 relocations, map 2 lines)
    leaf equality 0087dd70: LEAFEQ PASS (31 bytes, 2 relocations, map 2 lines)
    leaf equality 0087fea0: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    [step 7b] 09:59:37 +89s
    owner link: 12 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 09:59:38 +90s
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:59:47 +99s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:59:47 +99s
    [step end] 09:59:47 +99s
    steps (s): 0=9 0b=5 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=0 3b=5 4=11 4b=2 4w=0 4p=0 5=20 6=8 6b=18 7=0 7c=1 7d=5 7b=1 8=9 9=0 10=0 total=99
    KIT_LF10_EVTBASE_1_GATES_PASS
