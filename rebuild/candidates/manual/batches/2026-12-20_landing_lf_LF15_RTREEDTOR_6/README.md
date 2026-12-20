# Landing lf_LF15_RTREEDTOR_6 (2026-12-20): LF, kit LF15_RTREEDTOR_6 LF15_RTREEDTOR_6

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF15_RTREEDTOR_6/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 19:28:59 +280s
    [step 7d] 19:28:59 +280s
    leaf equality 0069da60: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 0069db60: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 0076a6b0: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    leaf equality 0076ad30: LEAFEQ PASS (66 bytes, 2 relocations, map 2 lines)
    [step 7b] 19:29:03 +284s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 19:29:03 +284s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:29:17 +298s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:29:17 +298s
    [step end] 19:29:17 +298s
    steps (s): 0=11 0b=3 0e=1 1=2 1e=0 1b=1 2=1 3=1 3d=14 3b=4 4=6 4b=2 4w=1 4p=0 5=8 6=1 6b=223 7=0 7c=0 7d=4 7b=0 8=14 9=0 10=0 total=298
    KIT_LF15_RTREEDTOR_6_GATES_PASS
