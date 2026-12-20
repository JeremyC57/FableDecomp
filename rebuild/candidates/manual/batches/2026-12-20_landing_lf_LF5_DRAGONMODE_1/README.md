# Landing lf_LF5_DRAGONMODE_1 (2026-12-20): LF, kit LF5_DRAGONMODE_1 LF5_DRAGONMODE_1

Prepared and gated by the agent (`pending/2026-12-20_lf5/LF5_DRAGONMODE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 02:57:24 +57s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 02:57:24 +57s
    [step 7d] 02:57:25 +58s
    leaf equality 008d69d0: LEAFEQ PASS (27 bytes, 2 relocations, map 2 lines)
    leaf equality 008d69f0: LEAFEQ PASS (27 bytes, 2 relocations, map 1 lines)
    leaf equality 008d6aa0: LEAFEQ PASS (27 bytes, 2 relocations, map 2 lines)
    [step 7b] 02:57:27 +60s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 02:57:28 +61s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:57:40 +73s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:57:40 +73s
    [step end] 02:57:40 +73s
    steps (s): 0=10 0b=1 0e=1 1=2 1e=0 1b=1 2=1 3=0 3d=6 3b=3 4=8 4b=0 4w=0 4p=0 5=6 6=0 6b=17 7=0 7c=1 7d=2 7b=1 8=12 9=0 10=0 total=73
    KIT_LF5_DRAGONMODE_1_GATES_PASS
