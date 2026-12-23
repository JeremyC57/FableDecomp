# Landing ne_NE3_ROW_FAULTS_2 (2026-12-23): LF, kit NE3_ROW_FAULTS_2 NE3_ROW_FAULTS_2

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_ROW_FAULTS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00a447d0: LEAFEQ PASS (100 bytes, 7 relocations, map 3 lines)
    leaf equality 00a5b020: LEAFEQ PASS (128 bytes, 10 relocations, map 3 lines)
    leaf equality 00a5b370: LEAFEQ PASS (534 bytes, 20 relocations, map 3 lines)
    leaf equality 00aa79c0: LEAFEQ PASS (683 bytes, 16 relocations, map 3 lines)
    leaf equality 00c064d0: LEAFEQ PASS (1279 bytes, 10 relocations, map 2 lines)
    leaf equality 00c0e0f0: LEAFEQ PASS (245 bytes, 16 relocations, map 2 lines)
    leaf equality 00c48860: LEAFEQ PASS (254 bytes, 22 relocations, map 2 lines)
    [step 7b] 09:26:01 +117s
    owner link: 16 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:26:02 +118s
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:26:14 +130s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:26:14 +130s
    [step end] 09:26:14 +130s
    steps (s): 0=12 0b=5 0e=0 1=8 1e=1 1b=0 2=2 2b=1 3=1 3d=6 3b=7 4=15 4c=1 4d=0 4b=3 4w=1 4p=0 5=22 6=10 6b=14 7=0 7c=1 7d=6 7b=1 8=12 9=0 10=0 total=130
    KIT_NE3_ROW_FAULTS_2_GATES_PASS
