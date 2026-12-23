# Landing ne_NE3_ROW_FAULTS_1 (2026-12-23): LF, kit NE3_ROW_FAULTS_1 NE3_ROW_FAULTS_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_ROW_FAULTS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 08:19:35 +107s
    [step 7d] 08:19:36 +108s
    leaf equality 0047eee4: LEAFEQ PASS (1067 bytes, 76 relocations, map 3 lines)
    leaf equality 004804de: LEAFEQ PASS (11203 bytes, 632 relocations, map 2 lines)
    leaf equality 009944a0: LEAFEQ PASS (90 bytes, 6 relocations, map 2 lines)
    leaf equality 0099a6a0: LEAFEQ PASS (640 bytes, 51 relocations, map 8 lines)
    leaf equality 00cb09a0: LEAFEQ PASS (520 bytes, 21 relocations, map 2 lines)
    [step 7b] 08:19:39 +111s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:19:40 +112s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:19:57 +128s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:19:57 +129s
    [step end] 08:19:57 +129s
    steps (s): 0=15 0b=4 0e=1 1=3 1e=1 1b=0 2=1 2b=2 3=1 3d=4 3b=0 4=12 4c=1 4d=0 4b=38 4w=0 4p=0 5=9 6=3 6b=11 7=0 7c=1 7d=3 7b=1 8=16 9=1 10=0 total=129
    KIT_NE3_ROW_FAULTS_1_GATES_PASS
