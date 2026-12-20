# Landing lf_LF6_ANIMENTRY_1 (2026-12-20): LF, kit LF6_ANIMENTRY_1 LF6_ANIMENTRY_1

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_ANIMENTRY_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 03:03:45 +321s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:03:45 +321s
    rename equality 0073cc90: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 03:03:46 +322s
    leaf equality 0073d180: LEAFEQ PASS (78 bytes, 2 relocations, map 2 lines)
    leaf equality 00863090: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    [step 7b] 03:03:47 +323s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:03:48 +324s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:04:01 +337s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:04:01 +337s
    [step end] 03:04:01 +337s
    steps (s): 0=10 0b=1 0e=1 1=2 1e=1 1b=0 2=1 3=1 3d=12 3b=3 4=4 4b=0 4w=0 4p=0 5=6 6=0 6b=278 7=0 7c=1 7d=1 7b=1 8=13 9=0 10=0 total=337
    KIT_LF6_ANIMENTRY_1_GATES_PASS
