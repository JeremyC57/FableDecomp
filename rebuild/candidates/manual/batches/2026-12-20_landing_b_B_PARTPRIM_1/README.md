# Landing b_B_PARTPRIM_1 (2026-12-20): LF, kit B_PARTPRIM_1 B_PARTPRIM_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_PARTPRIM_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 14:43:43 +70s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 14:43:43 +70s
    rename equality 00afcc30: OBJEQ_RENAME PASS (2 map lines, 180 sections, 196 symbols)
    [step 7d] 14:43:44 +71s
    leaf equality 00afe220: LEAFEQ PASS (115 bytes, 0 relocations, map 1 lines)
    leaf equality 00afe2a0: LEAFEQ PASS (116 bytes, 0 relocations, map 1 lines)
    [step 7b] 14:43:46 +73s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 14:43:47 +74s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 14:43:58 +85s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:43:58 +85s
    [step end] 14:43:58 +85s
    steps (s): 0=10 0b=3 0e=0 1=3 1e=0 1b=1 2=1 3=0 3d=5 3b=1 4=11 4b=0 4w=0 4p=0 5=12 6=0 6b=22 7=0 7c=1 7d=2 7b=1 8=11 9=0 10=0 total=85
    KIT_B_PARTPRIM_1_GATES_PASS
