# Landing lf_LF21_TPLINST_1 (2026-12-21): LF, kit LF21_TPLINST_1 LF21_TPLINST_1

Prepared and gated by the agent (`pending/2026-12-20_lf14/LF21_TPLINST_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    new-self check (S2_CST-2): 2 new selves (0 homes define no copy, 0 anonymous-namespace), 50 candidate objects read (48 landed compiled, 0 not compilable), 36 define the self: 29 identical pick-any copies, 0 T3 pick-any debt, 7 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
    [step 7] 03:24:00 +395s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 03:24:00 +395s
    [step 7d] 03:24:00 +395s
    leaf equality 004110b0: LEAFEQ PASS (32 bytes, 1 relocations, map 1 lines)
    leaf equality 00742210: LEAFEQ PASS (50 bytes, 1 relocations, map 1 lines)
    [step 7b] 03:24:02 +397s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:24:03 +398s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:24:16 +411s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:24:16 +411s
    [step end] 03:24:16 +411s
    steps (s): 0=10 0b=2 0e=0 1=2 1e=1 1b=0 2=1 3=0 3d=1 3b=2 4=8 4b=0 4w=0 4p=0 5=6 6=0 6b=361 7=0 7c=0 7d=2 7b=1 8=13 9=0 10=0 total=411
    KIT_LF21_TPLINST_1_GATES_PASS
