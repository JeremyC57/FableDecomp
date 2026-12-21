# Landing b_B_SUBDEFSORT_1 (2026-12-20): LF, kit B_SUBDEFSORT_1 B_SUBDEFSORT_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_SUBDEFSORT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 00:01:25 +433s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:01:25 +433s
    [step 7d] 00:01:25 +433s
    leaf equality 009b3c00: LEAFEQ PASS (101 bytes, 1 relocations, map 1 lines)
    leaf equality 009b6ad0: LEAFEQ PASS (160 bytes, 3 relocations, map 3 lines)
    leaf equality 009b7dd0: LEAFEQ PASS (242 bytes, 3 relocations, map 3 lines)
    [step 7b] 00:01:28 +436s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:01:29 +437s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:01:41 +449s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:01:41 +449s
    [step end] 00:01:41 +449s
    steps (s): 0=11 0b=2 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=196 3b=5 4=9 4b=0 4w=0 4p=0 5=7 6=0 6b=198 7=0 7c=0 7d=3 7b=1 8=12 9=0 10=0 total=449
    KIT_B_SUBDEFSORT_1_GATES_PASS
