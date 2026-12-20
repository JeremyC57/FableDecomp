# Landing lf_LF6_FACESEG_1 (2026-12-20): LF, kit LF6_FACESEG_1 LF6_FACESEG_1

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_FACESEG_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 05:58:18 +255s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 05:58:18 +255s
    rename equality 00a6dd80: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 05:58:19 +256s
    leaf equality 00a6da40: LEAFEQ PASS (255 bytes, 9 relocations, map 1 lines)
    leaf equality 00a6e9a0: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    [step 7b] 05:58:20 +257s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:58:21 +258s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:58:32 +269s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:58:32 +269s
    [step end] 05:58:32 +269s
    steps (s): 0=9 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=1 3d=12 3b=2 4=7 4b=0 4w=0 4p=0 5=6 6=1 6b=212 7=0 7c=1 7d=1 7b=1 8=11 9=0 10=0 total=269
    KIT_LF6_FACESEG_1_GATES_PASS
