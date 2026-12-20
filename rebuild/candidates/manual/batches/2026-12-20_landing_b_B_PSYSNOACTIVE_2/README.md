# Landing b_B_PSYSNOACTIVE_2 (2026-12-20): LF, kit B_PSYSNOACTIVE_2 B_PSYSNOACTIVE_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_PSYSNOACTIVE_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 18:42:21 +78s
    [step 7d] 18:42:21 +78s
    leaf equality 00aedca0: LEAFEQ PASS (48 bytes, 1 relocations, map 2 lines)
    leaf equality 00aedcd0: LEAFEQ PASS (48 bytes, 1 relocations, map 2 lines)
    leaf equality 00af3f30: LEAFEQ PASS (60 bytes, 0 relocations, map 1 lines)
    leaf equality 00af3f70: LEAFEQ PASS (60 bytes, 0 relocations, map 1 lines)
    [step 7b] 18:42:25 +82s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 18:42:26 +83s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:42:39 +96s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:42:39 +96s
    [step end] 18:42:39 +96s
    steps (s): 0=12 0b=4 0e=1 1=3 1e=0 1b=1 2=1 3=1 3d=7 3b=3 4=9 4b=3 4w=0 4p=0 5=10 6=1 6b=22 7=0 7c=0 7d=4 7b=1 8=13 9=0 10=0 total=96
    KIT_B_PSYSNOACTIVE_2_GATES_PASS
