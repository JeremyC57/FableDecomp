# Landing lf_LF5_TCMSG_1 (2026-12-20): LF, kit LF5_TCMSG_1 LF5_TCMSG_1

Prepared and gated by the agent (`pending/2026-12-20_lf5/LF5_TCMSG_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 005d8cb0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 0071b820: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 007a6670: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 007e8330: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 02:26:05 +69s
    leaf equality 007e8310: LEAFEQ PASS (27 bytes, 2 relocations, map 2 lines)
    leaf equality 007e8590: LEAFEQ PASS (650 bytes, 40 relocations, map 5 lines)
    [step 7b] 02:26:07 +71s
    owner link: 7 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 02:26:08 +72s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:26:19 +83s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:26:19 +83s
    [step end] 02:26:19 +83s
    steps (s): 0=11 0b=3 0e=1 1=2 1e=1 1b=0 2=1 3=0 3d=1 3b=5 4=7 4b=0 4w=0 4p=0 5=13 6=2 6b=20 7=0 7c=2 7d=2 7b=1 8=11 9=0 10=0 total=83
    KIT_LF5_TCMSG_1_GATES_PASS
