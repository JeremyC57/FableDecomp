# Landing p3_P4B_R18C (2026-12-17): PLAN5, kit P4B_R18C P4B_R18C

Prepared and gated by the agent (`pending/2026-12-15_plan3/P4B_R18C/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 17:28:32 +610s
    rename equality 00b83c30: OBJEQ_RENAME PASS (15 map lines, 19 sections, 21 symbols)
    [step 7d] 17:28:33 +611s
    leaf equality 0045bcf2: LEAFEQ PASS (50 bytes, 2 relocations, map 2 lines)
    leaf equality 00462f50: LEAFEQ PASS (45 bytes, 2 relocations, map 2 lines)
    leaf equality 008b24f0: LEAFEQ PASS (50 bytes, 0 relocations, map 1 lines)
    leaf equality 00b82df0: LEAFEQ PASS (50 bytes, 0 relocations, map 1 lines)
    [step 7b] 17:28:34 +612s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 17:28:35 +613s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 17:28:44 +622s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 17:28:44 +622s
    [step end] 17:28:44 +622s
    steps (s): 0=9 0b=1 0e=0 1=3 1e=1 1b=0 2=1 3=0 3d=276 3b=5 4=5 4b=0 4w=0 4p=0 5=8 6=0 6b=301 7=0 7c=1 7d=1 7b=1 8=9 9=0 10=0 total=622
    KIT_P4B_R18C_GATES_PASS
