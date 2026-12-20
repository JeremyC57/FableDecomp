# Landing lf_LF15_RTREEDTOR_1 (2026-12-20): LF, kit LF15_RTREEDTOR_1 LF15_RTREEDTOR_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF15_RTREEDTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 18:51:28 +333s
    [step 7d] 18:51:28 +333s
    leaf equality 005e9030: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 005e9360: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00777560: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 00777a40: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    [step 7b] 18:51:32 +337s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 18:51:33 +338s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:51:47 +352s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:51:47 +352s
    [step end] 18:51:47 +352s
    steps (s): 0=12 0b=3 0e=1 1=2 1e=0 1b=1 2=1 3=1 3d=16 3b=5 4=6 4b=0 4w=0 4p=0 5=10 6=0 6b=274 7=0 7c=0 7d=4 7b=1 8=14 9=0 10=0 total=352
    KIT_LF15_RTREEDTOR_1_GATES_PASS
