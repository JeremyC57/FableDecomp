# Landing lf_LF1_NOHDR_2 (2026-12-19): LF, kit LF1_NOHDR_2 LF1_NOHDR_2

Prepared and gated by the agent (`pending/2026-12-19_lf1/LF1_NOHDR_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 54 candidate objects read (52 landed compiled, 0 not compilable), 0 define the self: 0 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 06:42:50 +259s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 06:42:50 +259s
    rename equality 004c74f0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    [step 7d] 06:42:50 +259s
    leaf equality 00661ff0: LEAFEQ PASS (13 bytes, 0 relocations, map 1 lines)
    [step 7b] 06:42:52 +261s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 06:42:53 +262s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:43:05 +274s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:43:05 +274s
    [step end] 06:43:05 +274s
    steps (s): 0=12 0b=1 0e=1 1=3 1e=0 1b=1 2=1 3=0 3d=5 3b=3 4=12 4b=0 4w=0 4p=0 5=6 6=1 6b=212 7=0 7c=0 7d=2 7b=1 8=12 9=0 10=0 total=274
    KIT_LF1_NOHDR_2_GATES_PASS
