# Landing lf_LF8_EVTGDEL_1 (2026-12-20): LF, kit LF8_EVTGDEL_1 LF8_EVTGDEL_1

Prepared and gated by the agent (`pending/2026-12-20_lf8/LF8_EVTGDEL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 08:48:07 +41s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 08:48:07 +41s
    [step 7d] 08:48:07 +41s
    leaf equality 005c0754: LEAFEQ PASS (29 bytes, 2 relocations, map 3 lines)
    leaf equality 00864e00: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    leaf equality 0087dd70: LEAFEQ PASS (31 bytes, 2 relocations, map 3 lines)
    [step 7b] 08:48:09 +43s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 08:48:09 +43s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:48:19 +53s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:48:19 +53s
    [step end] 08:48:19 +53s
    steps (s): 0=10 0b=1 0e=0 1=2 1e=1 1b=0 2=1 3=0 3d=1 3b=2 4=4 4b=0 4w=0 4p=0 5=6 6=2 6b=11 7=0 7c=0 7d=2 7b=0 8=10 9=0 10=0 total=53
    KIT_LF8_EVTGDEL_1_GATES_PASS
