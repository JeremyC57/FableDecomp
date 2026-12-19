# Landing lf_LF4_CPRESET_1 (2026-12-19): LF, kit LF4_CPRESET_1 LF4_CPRESET_1

Prepared and gated by the agent (`pending/2026-12-19_lf4/LF4_CPRESET_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 398 candidate objects read (396 landed compiled, 0 not compilable), 2 define the self: 2 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 08:13:06 +228s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 08:13:06 +228s
    [step 7d] 08:13:07 +229s
    leaf equality 00695a00: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    leaf equality 006d6260: LEAFEQ PASS (103 bytes, 3 relocations, map 1 lines)
    [step 7b] 08:13:08 +230s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:13:08 +230s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:13:17 +239s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:13:18 +239s
    [step end] 08:13:18 +240s
    steps (s): 0=8 0b=1 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=10 3b=1 4=7 4b=0 4w=0 4p=0 5=3 6=0 6b=194 7=0 7c=1 7d=1 7b=0 8=9 9=0 10=1 total=240
    KIT_LF4_CPRESET_1_GATES_PASS
