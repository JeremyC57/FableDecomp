# Landing b_B_STDAUX_2 (2026-12-21): LF, kit B_STDAUX_2 B_STDAUX_2

Prepared and gated by the agent (`pending/2026-12-20_b/B_STDAUX_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 7 candidate objects read (5 landed compiled, 0 not compilable), 5 define the self: 5 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 00:45:12 +346s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 00:45:12 +346s
    [step 7d] 00:45:12 +346s
    leaf equality 00ab2c20: LEAFEQ PASS (76 bytes, 1 relocations, map 1 lines)
    leaf equality 00ad1700: LEAFEQ PASS (60 bytes, 1 relocations, map 1 lines)
    [step 7b] 00:45:14 +348s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:45:15 +349s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:45:27 +361s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:45:27 +361s
    [step end] 00:45:27 +361s
    steps (s): 0=11 0b=1 0e=1 1=1 1e=1 1b=0 2=1 3=1 3d=134 3b=2 4=6 4b=0 4w=0 4p=0 5=4 6=0 6b=183 7=0 7c=0 7d=2 7b=1 8=12 9=0 10=0 total=361
    KIT_B_STDAUX_2_GATES_PASS
