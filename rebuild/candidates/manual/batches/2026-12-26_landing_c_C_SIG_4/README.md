# Landing c_C_SIG_4 (2026-12-26): LF, kit C_SIG_4 C_SIG_4

Prepared and gated by the agent (`pending/2026-12-23_c/C_SIG_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 008800a0: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00880120: LEAFEQ PASS (111 bytes, 2 relocations, map 1 lines)
    leaf equality 008801c0: LEAFEQ PASS (63 bytes, 2 relocations, map 1 lines)
    leaf equality 008cbca0: LEAFEQ PASS (79 bytes, 4 relocations, map 2 lines)
    leaf equality 008eda90: LEAFEQ PASS (169 bytes, 10 relocations, map 2 lines)
    leaf equality 009621f0: LEAFEQ PASS (733 bytes, 41 relocations, map 2 lines)
    leaf equality 00962920: LEAFEQ PASS (58 bytes, 2 relocations, map 2 lines)
    [step 7b] 06:19:58 +468s
    owner link: 25 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 06:19:59 +469s
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:20:19 +489s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:20:19 +489s
    [step end] 06:20:19 +489s
    steps (s): 0=18 0b=7 0e=1 1=5 1e=1 1b=0 2=2 2b=2 3=1 3d=80 3b=5 4=26 4c=0 4d=0 4b=50 4w=0 4p=0 5=36 6=23 6b=197 7=0 7c=3 7d=10 7b=1 8=20 9=0 10=0 total=489
    KIT_C_SIG_4_GATES_PASS
