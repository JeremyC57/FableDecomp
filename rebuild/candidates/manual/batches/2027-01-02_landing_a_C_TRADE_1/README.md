# Landing a_C_TRADE_1 (2027-01-02): LF, kit C_TRADE_1 C_TRADE_1

Prepared and gated by the agent (`pending/2027-01-02_a/C_TRADE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 01228f89: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 01228f93: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x01228F93 mod 1 = 0, mod 16 = 3; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 01228f93: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 01228f9d: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x01228F9D mod 1 = 0, mod 16 = 13; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 01228f9d: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    leaf equality 01228fa7: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x01228FA7 mod 1 = 0, mod 16 = 7; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 01228fa7: LEAFEQ PASS (10 bytes, 2 relocations, map 1 lines)
    [step 7b] 01:14:13 +529s
    owner link: 51 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=18; LNK2005 symbols or definers gained 0
    [step 8] 01:14:14 +530s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:14:25 +541s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:14:25 +541s
    [step end] 01:14:25 +541s
    steps (s): 0=9 0b=12 0e=1 1=10 1e=1 1b=0 2=1 2b=2 3=1 3d=0 3b=2 4=131 4c=0 4d=2 4b=0 4w=0 4p=0 5=279 6=1 6b=20 7=0 7c=1 7d=55 7b=1 8=11 9=0 10=0 total=541
    KIT_C_TRADE_1_GATES_PASS
