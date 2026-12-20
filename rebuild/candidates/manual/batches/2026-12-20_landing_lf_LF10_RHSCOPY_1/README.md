# Landing lf_LF10_RHSCOPY_1 (2026-12-20): LF, kit LF10_RHSCOPY_1 LF10_RHSCOPY_1

Prepared and gated by the agent (`pending/2026-12-20_lf10/LF10_RHSCOPY_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 1 new selves (0 homes define no copy, 0 anonymous-namespace), 92 candidate objects read (91 landed compiled, 0 not compilable), 88 define the self: 88 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 09:50:04 +166s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 09:50:04 +166s
    [step 7d] 09:50:05 +167s
    leaf equality 0049cf80: LEAFEQ PASS (43 bytes, 0 relocations, map 1 lines)
    leaf equality 007bd2d1: LEAFEQ PASS (598 bytes, 33 relocations, map 2 lines)
    [step 7b] 09:50:06 +168s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 09:50:07 +169s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:50:17 +179s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:50:17 +179s
    [step end] 09:50:17 +179s
    steps (s): 0=9 0b=3 0e=0 1=1 1e=1 1b=0 2=1 3=0 3d=1 3b=1 4=7 4b=30 4w=0 4p=0 5=4 6=0 6b=107 7=0 7c=1 7d=1 7b=1 8=10 9=0 10=0 total=179
    KIT_LF10_RHSCOPY_1_GATES_PASS
