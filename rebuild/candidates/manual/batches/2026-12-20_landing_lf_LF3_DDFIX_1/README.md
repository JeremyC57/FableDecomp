# Landing lf_LF3_DDFIX_1 (2026-12-20): LF, kit LF3_DDFIX_1 LF3_DDFIX_1

Prepared and gated by the agent (`pending/2026-12-19_lf3/LF3_DDFIX_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:39:30 +237s
    rename equality 00a110d0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    rename equality 00acf440: OBJEQ_RENAME PASS (1 map lines, 2 sections, 1 symbols)
    [step 7d] 00:39:32 +239s
    leaf equality 00a2e9a0: LEAFEQ PASS (126 bytes, 6 relocations, map 2 lines)
    leaf equality 00acd5a0: LEAFEQ PASS (670 bytes, 18 relocations, map 2 lines)
    [step 7b] 00:39:33 +240s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 00:39:34 +241s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:39:46 +253s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:39:46 +253s
    [step end] 00:39:46 +253s
    steps (s): 0=11 0b=2 0e=0 1=2 1e=1 1b=0 2=2 3=0 3d=1 3b=1 4=9 4b=0 4w=0 4p=0 5=8 6=0 6b=199 7=0 7c=2 7d=1 7b=1 8=12 9=0 10=0 total=253
    KIT_LF3_DDFIX_1_GATES_PASS
