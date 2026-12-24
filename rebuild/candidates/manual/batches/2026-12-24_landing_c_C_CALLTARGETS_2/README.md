# Landing c_C_CALLTARGETS_2 (2026-12-24): LF, kit C_CALLTARGETS_2 C_CALLTARGETS_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_CALLTARGETS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0099b940: LEAFEQ PASS (95 bytes, 3 relocations, map 2 lines)
    leaf equality 0099b9a0: LEAFEQ PASS (203 bytes, 5 relocations, map 6 lines)
    leaf equality 0099cc40: LEAFEQ PASS (51 bytes, 1 relocations, map 2 lines)
    leaf equality 00a23f00: LEAFEQ PASS (38 bytes, 1 relocations, map 1 lines)
    leaf equality 00c73ea0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c88890: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    [step 7b] 10:40:02 +185s
    owner link: 22 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 10:40:03 +186s
    moves 22 expected 22
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 10:40:16 +199s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:40:16 +199s
    [step end] 10:40:17 +200s
    steps (s): 0=13 0b=7 0e=1 1=5 1e=1 1b=0 2=2 2b=2 3=1 3d=32 3b=13 4=19 4c=1 4d=0 4b=5 4w=0 4p=0 5=27 6=4 6b=40 7=0 7c=2 7d=9 7b=1 8=13 9=0 10=1 total=200
    KIT_C_CALLTARGETS_2_GATES_PASS
