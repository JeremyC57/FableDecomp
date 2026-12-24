# Landing ne_E2_HOME_5 (2026-12-24): LF, kit E2_HOME_5 E2_HOME_5

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_HOME_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00579e1b: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00579E1B mod 1 = 0, mod 16 = 11; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 00579e1b: LEAFEQ PASS (29 bytes, 1 relocations, map 1 lines)
    leaf equality 00579e4e: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00579E4E mod 1 = 0, mod 16 = 14; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 00579e4e: LEAFEQ PASS (29 bytes, 1 relocations, map 1 lines)
    leaf equality 00579fd8: LEAFEQ PASS (136 bytes, 3 relocations, map 1 lines)
    leaf equality 0057a060: LEAFEQ PASS (136 bytes, 3 relocations, map 1 lines)
    leaf equality 00597228: LEAFEQ PASS (2296 bytes, 140 relocations, map 1 lines)
    [step 7b] 00:04:06 +139s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=8; LNK2005 symbols or definers gained 0
    [step 8] 00:04:07 +140s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:04:18 +151s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:04:19 +152s
    [step end] 00:04:19 +152s
    steps (s): 0=11 0b=6 0e=1 1=8 1e=0 1b=1 2=1 2b=2 3=1 3d=6 3b=2 4=23 4c=1 4d=0 4b=0 4w=0 4p=0 5=25 6=4 6b=41 7=0 7c=0 7d=5 7b=1 8=11 9=1 10=0 total=152
    KIT_E2_HOME_5_GATES_PASS
