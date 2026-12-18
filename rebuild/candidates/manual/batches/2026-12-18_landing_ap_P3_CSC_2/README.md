# Landing ap_P3_CSC_2 (2026-12-18): PLAN5, kit P3_CSC_2 P3_CSC_2

Prepared and gated by the agent (`pending/2026-12-18_autoport/P3_CSC_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00553520: OBJEQ_RENAME PASS (0 map lines, 11 sections, 10 symbols)
    rename equality 00553fd0: OBJEQ_RENAME PASS (0 map lines, 30 sections, 185 symbols)
    rename equality 00553fe0: OBJEQ_RENAME PASS (0 map lines, 30 sections, 185 symbols)
    rename equality 00554030: OBJEQ_RENAME PASS (0 map lines, 45 sections, 47 symbols)
    rename equality 005540d0: OBJEQ_RENAME PASS (0 map lines, 30 sections, 185 symbols)
    [step 7d] 16:52:27 +237s
    leaf equality 00550c50: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    [step 7b] 16:52:28 +238s
    owner link: 10 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 16:52:29 +239s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 16:52:40 +250s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 16:52:40 +250s
    [step end] 16:52:40 +250s
    steps (s): 0=11 0b=7 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=3 3b=2 4=17 4b=2 4w=0 4p=0 5=22 6=4 6b=157 7=0 7c=7 7d=1 7b=1 8=11 9=0 10=0 total=250
    KIT_P3_CSC_2_GATES_PASS
