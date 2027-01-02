# Landing a_C_CLEAN_2 (2027-01-02): LF, kit C_CLEAN_2 C_CLEAN_2

Prepared and gated by the agent (`pending/2027-01-02_a/C_CLEAN_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0043a570: LEAFEQ PASS (2770 bytes, 64 relocations, map 1 lines)
    leaf equality 004405d0: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00440650: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00440cb0: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00440d40: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 00443e20: LEAFEQ PASS (360 bytes, 18 relocations, map 1 lines)
    leaf equality 00444f20: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 01:41:57 +99s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 01:41:58 +100s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 01:42:08 +110s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 01:42:08 +110s
    [step end] 01:42:08 +110s
    steps (s): 0=9 0b=25 0e=1 1=3 1e=0 1b=1 2=0 2b=2 3=0 3d=1 3b=1 4=7 4c=1 4d=0 4b=11 4w=0 4p=0 5=22 6=6 6b=4 7=0 7c=0 7d=4 7b=1 8=10 9=0 10=0 total=110
    KIT_C_CLEAN_2_GATES_PASS
