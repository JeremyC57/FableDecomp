# Landing c_C_TESTS_3 (2026-12-28): LF, kit C_TESTS_3 C_TESTS_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_TESTS_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00e7c010: OBJEQ_RENAME PASS (0 map lines, 46 sections, 180 symbols)
    rename equality 00e97070: OBJEQ_RENAME PASS (0 map lines, 41 sections, 172 symbols)
    rename equality 00e9e420: OBJEQ_RENAME PASS (0 map lines, 119 sections, 267 symbols)
    rename equality 00ece7f0: OBJEQ_RENAME PASS (0 map lines, 46 sections, 157 symbols)
    rename equality 00f2d6e0: OBJEQ_RENAME PASS (0 map lines, 1155 sections, 1289 symbols)
    [step 7d] 00:14:44 +209s
    SELECTION_CHANGE summary: 26 rows measured, 26 unchanged, 0 changed, 0 not measured
    [step 7b] 00:14:45 +210s
    owner link: 26 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=111; LNK2005 symbols or definers gained 0
    [step 8] 00:14:47 +212s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:14:58 +223s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:14:58 +223s
    [step end] 00:14:58 +223s
    steps (s): 0=16 0b=12 0e=1 1=4 1e=1 1b=0 2=2 2b=2 3=1 3d=1 3b=0 4=32 4c=1 4d=0 4b=0 4w=0 4p=0 5=55 6=21 6b=46 7=0 7c=13 7d=1 7b=2 8=11 9=0 10=0 total=223
    KIT_C_TESTS_3_GATES_PASS
