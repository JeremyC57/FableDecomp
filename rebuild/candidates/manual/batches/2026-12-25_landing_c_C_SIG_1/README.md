# Landing c_C_SIG_1 (2026-12-25): LF, kit C_SIG_1 C_SIG_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_SIG_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00741b60: LEAFEQ PASS (136 bytes, 12 relocations, map 2 lines)
    leaf equality 007710a0: LEAFEQ PASS (35 bytes, 1 relocations, map 1 lines)
    leaf equality 007710d0: LEAFEQ PASS (25 bytes, 2 relocations, map 2 lines)
    leaf equality 00771120: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 0077c7e0: LEAFEQ PASS (76 bytes, 6 relocations, map 1 lines)
    leaf equality 008d8620: LEAFEQ PASS (191 bytes, 15 relocations, map 4 lines)
    leaf equality 008e31a0: LEAFEQ PASS (34 bytes, 4 relocations, map 1 lines)
    [step 7b] 00:09:48 +298s
    owner link: 55 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 00:09:49 +299s
    moves 42 expected 42
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:10:02 +312s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:10:02 +312s
    [step end] 00:10:02 +312s
    steps (s): 0=19 0b=10 0e=1 1=6 1e=0 1b=1 2=2 2b=2 3=1 3d=37 3b=14 4=21 4c=1 4d=0 4b=2 4w=0 4p=0 5=59 6=65 6b=40 7=0 7c=10 7d=6 7b=1 8=13 9=0 10=0 total=312
    KIT_C_SIG_1_GATES_PASS
