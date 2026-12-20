# Landing lf_LF3_RENDER_2 (2026-12-20): LF, kit LF3_RENDER_2 LF3_RENDER_2

Prepared and gated by the agent (`pending/2026-12-19_lf3/LF3_RENDER_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 02:23:50 +213s
    rename equality 00baa780: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    rename equality 00bfa8a0: OBJEQ_RENAME PASS (2 map lines, 4 sections, 6 symbols)
    [step 7d] 02:23:52 +215s
    leaf equality 00b31ff0: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    leaf equality 00b32000: LEAFEQ PASS (11 bytes, 1 relocations, map 2 lines)
    leaf equality 00b9d650: LEAFEQ PASS (17 bytes, 0 relocations, map 1 lines)
    [step 7b] 02:23:54 +217s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 02:23:55 +218s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:24:06 +229s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:24:06 +229s
    [step end] 02:24:06 +229s
    steps (s): 0=10 0b=4 0e=1 1=2 1e=0 1b=1 2=1 3=1 3d=24 3b=7 4=10 4b=5 4w=0 4p=0 5=9 6=0 6b=137 7=0 7c=2 7d=2 7b=1 8=11 9=0 10=0 total=229
    KIT_LF3_RENDER_2_GATES_PASS
