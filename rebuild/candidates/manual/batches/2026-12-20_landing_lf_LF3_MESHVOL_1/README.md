# Landing lf_LF3_MESHVOL_1 (2026-12-20): LF, kit LF3_MESHVOL_1 LF3_MESHVOL_1

Prepared and gated by the agent (`pending/2026-12-19_lf3/LF3_MESHVOL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:44:47 +101s
    rename equality 00a75340: OBJEQ_RENAME PASS (1 map lines, 8 sections, 8 symbols)
    rename equality 00a754a0: OBJEQ_RENAME PASS (1 map lines, 4 sections, 5 symbols)
    [step 7d] 00:44:49 +103s
    leaf equality 00a2e700: LEAFEQ PASS (8 bytes, 1 relocations, map 2 lines)
    leaf equality 00a2e730: LEAFEQ PASS (8 bytes, 1 relocations, map 2 lines)
    [step 7b] 00:44:50 +104s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 00:44:51 +105s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:45:03 +117s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:45:03 +117s
    [step end] 00:45:03 +117s
    steps (s): 0=10 0b=3 0e=0 1=2 1e=1 1b=0 2=2 3=0 3d=9 3b=6 4=9 4b=10 4w=0 4p=1 5=8 6=0 6b=39 7=0 7c=2 7d=1 7b=1 8=12 9=0 10=0 total=117
    KIT_LF3_MESHVOL_1_GATES_PASS
