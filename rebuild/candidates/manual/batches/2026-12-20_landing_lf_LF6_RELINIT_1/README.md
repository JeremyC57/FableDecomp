# Landing lf_LF6_RELINIT_1 (2026-12-20): LF, kit LF6_RELINIT_1 LF6_RELINIT_1

Prepared and gated by the agent (`pending/2026-12-20_lf6/LF6_RELINIT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 6 candidate objects read (4 landed compiled, 0 not compilable), 2 define the self: 2 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 03:22:25 +288s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:22:25 +288s
    rename equality 00834970: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    [step 7d] 03:22:27 +290s
    leaf equality 00834d30: LEAFEQ PASS (103 bytes, 3 relocations, map 2 lines)
    [step 7b] 03:22:28 +291s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:22:29 +292s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:22:41 +304s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:22:41 +304s
    [step end] 03:22:41 +304s
    steps (s): 0=11 0b=2 0e=0 1=2 1e=1 1b=0 2=1 3=1 3d=13 3b=2 4=6 4b=0 4w=0 4p=0 5=4 6=0 6b=245 7=0 7c=2 7d=1 7b=1 8=12 9=0 10=0 total=304
    KIT_LF6_RELINIT_1_GATES_PASS
