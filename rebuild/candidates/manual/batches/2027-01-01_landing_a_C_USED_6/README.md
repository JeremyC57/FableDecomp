# Landing a_C_USED_6 (2027-01-01): LF, kit C_USED_6 C_USED_6

Prepared and gated by the agent (`pending/2027-01-01_a/C_USED_6/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00559230: LEAFEQ PASS (292 bytes, 8 relocations, map 1 lines)
    leaf equality 00559700: LEAFEQ PASS (292 bytes, 8 relocations, map 1 lines)
    leaf equality 0055a890: LEAFEQ PASS (292 bytes, 8 relocations, map 1 lines)
    leaf equality 0055ef00: LEAFEQ PASS (385 bytes, 13 relocations, map 3 lines)
    leaf equality 0056f615: LEAFEQ PASS (138 bytes, 10 relocations, map 1 lines)
    leaf equality 005791e5: LEAFEQ PASS (59 bytes, 3 relocations, map 1 lines)
    leaf equality 00cd3f50: LEAFEQ PASS (867 bytes, 69 relocations, map 1 lines)
    [step 7b] 21:21:27 +44s
    owner link: 10 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:21:27 +44s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:21:36 +53s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:21:36 +53s
    [step end] 21:21:36 +53s
    steps (s): 0=9 0b=1 0e=1 1=2 1e=0 1b=1 2=1 2b=1 3=1 3d=0 3b=1 4=8 4c=1 4d=0 4b=0 4w=0 4p=0 5=10 6=0 6b=4 7=0 7c=0 7d=3 7b=0 8=9 9=0 10=0 total=53
    KIT_C_USED_6_GATES_PASS
