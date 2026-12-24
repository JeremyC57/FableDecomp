# Landing ne_E1_CALLS_3 (2026-12-24): LF, kit E1_CALLS_3 E1_CALLS_3

Prepared and gated by the agent (`pending/2026-12-22_ne/E1_CALLS_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0051b770: LEAFEQ PASS (105 bytes, 3 relocations, map 2 lines)
    leaf equality 0054da50: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 0054da60: LEAFEQ PASS (8 bytes, 1 relocations, map 1 lines)
    leaf equality 005bff07: LEAFEQ PASS (409 bytes, 20 relocations, map 2 lines)
    leaf equality 00788555: LEAFEQ PASS (194 bytes, 10 relocations, map 2 lines)
    leaf equality 0122add0: LEAFEQ PASS (10 bytes, 2 relocations, map 2 lines)
    leaf equality 0122ade0: LEAFEQ PASS (10 bytes, 2 relocations, map 2 lines)
    [step 7b] 09:58:40 +667s
    owner link: 80 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 09:58:42 +669s
    moves 28 expected 28
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:58:56 +683s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:58:56 +683s
    [step end] 09:58:56 +683s
    steps (s): 0=14 0b=22 0e=1 1=10 1e=0 1b=1 2=3 2b=6 3=1 3d=36 3b=18 4=37 4c=0 4d=1 4b=335 4w=0 4p=0 5=93 6=21 6b=45 7=0 7c=18 7d=4 7b=2 8=14 9=0 10=0 total=683
    KIT_E1_CALLS_3_GATES_PASS
