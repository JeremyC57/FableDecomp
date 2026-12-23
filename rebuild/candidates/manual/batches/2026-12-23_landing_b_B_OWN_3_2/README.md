# Landing b_B_OWN_3_2 (2026-12-23): LF, kit B_OWN_3_2 B_OWN_3_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_OWN_3_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 006405b0: LEAFEQ PASS (54 bytes, 1 relocations, map 1 lines)
    leaf equality 00651904: LEAFEQ PASS (104 bytes, 6 relocations, map 2 lines)
    leaf equality 00656d0b: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00656D0B mod 1 = 0, mod 16 = 11; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 00656d0b: LEAFEQ PASS (21 bytes, 1 relocations, map 2 lines)
    leaf equality 00744fb0: LEAFEQ PASS (355 bytes, 14 relocations, map 5 lines)
    leaf equality 00c8e790: LEAFEQ PASS (230 bytes, 13 relocations, map 1 lines)
    leaf equality 00c8ea70: LEAFEQ PASS (127 bytes, 6 relocations, map 2 lines)
    [step 7b] 05:06:07 +238s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 05:06:08 +239s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:06:20 +251s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:06:20 +251s
    [step end] 05:06:20 +251s
    steps (s): 0=10 0b=5 0e=0 1=3 1e=1 1b=0 2=2 3=1 3d=18 3b=4 4=12 4c=0 4b=6 4w=0 4p=0 5=14 6=2 6b=154 7=0 7c=1 7d=4 7b=1 8=12 9=0 10=0 total=251
    KIT_B_OWN_3_2_GATES_PASS
