# Landing c_C_NHARD_2 (2026-12-30): LF, kit C_NHARD_2 C_NHARD_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_NHARD_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00ef7b10: LEAFEQ PASS (53 bytes, 5 relocations, map 1 lines)
    leaf equality 00ef7b50: LEAFEQ PASS (61 bytes, 5 relocations, map 1 lines)
    leaf equality 00ef7b90: LEAFEQ PASS (74 bytes, 6 relocations, map 1 lines)
    leaf equality 00ef84d0: LEAFEQ PASS (499 bytes, 31 relocations, map 1 lines)
    leaf equality 00ef8700: LEAFEQ PASS (53 bytes, 5 relocations, map 1 lines)
    leaf equality 00ef8740: LEAFEQ PASS (61 bytes, 5 relocations, map 1 lines)
    leaf equality 00ef8780: LEAFEQ PASS (74 bytes, 6 relocations, map 1 lines)
    [step 7b] 18:51:21 +780s
    owner link: 72 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 18:51:23 +782s
    moves 59 expected 59
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:51:38 +797s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:51:38 +797s
    [step end] 18:51:38 +797s
    steps (s): 0=22 0b=18 0e=3 1=19 1e=1 1b=1 2=4 2b=3 3=2 3d=156 3b=3 4=60 4c=1 4d=0 4b=233 4w=0 4p=0 5=95 6=25 6b=99 7=0 7c=3 7d=31 7b=2 8=15 9=0 10=0 total=797
    KIT_C_NHARD_2_GATES_PASS
