# Landing ap_P3_NUIFWD (2026-12-18): PLAN5, kit P3_NUIFWD P3_NUIFWD

Prepared and gated by the agent (`pending/2026-12-18_autoport/P3_NUIFWD/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 0061e6d0: OBJEQ_RENAME PASS (0 map lines, 501 sections, 585 symbols)
    rename equality 006224c0: OBJEQ_RENAME PASS (0 map lines, 542 sections, 645 symbols)
    rename equality 00622a00: OBJEQ_RENAME PASS (0 map lines, 582 sections, 678 symbols)
    [step 7d] 08:19:13 +783s
    leaf equality 005419d0: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 00543ed0: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 0054eca0: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    [step 7b] 08:19:15 +785s
    owner link: 51 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=14; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=14; LNK2005 symbols or definers gained 0
    [step 8] 08:19:16 +786s
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:19:25 +795s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:19:25 +795s
    [step end] 08:19:25 +795s
    steps (s): 0=11 0b=41 0e=1 1=2 1e=1 1b=0 2=2 3=0 3d=3 3b=12 4=126 4b=6 4w=0 4p=0 5=204 6=26 6b=314 7=0 7c=33 7d=2 7b=1 8=9 9=0 10=0 total=795
    KIT_P3_NUIFWD_GATES_PASS
