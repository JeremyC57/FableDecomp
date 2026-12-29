# Landing c_C_NR407_3 (2026-12-29): LF, kit C_NR407_3 C_NR407_3

Prepared and gated by the agent (`pending/2026-12-23_c/C_NR407_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 006e6e50: LEAFEQ PASS (66 bytes, 3 relocations, map 3 lines)
    leaf equality 006f4e40: LEAFEQ PASS (237 bytes, 6 relocations, map 3 lines)
    leaf equality 00782f60: LEAFEQ PASS (66 bytes, 3 relocations, map 3 lines)
    leaf equality 00783a30: LEAFEQ PASS (393 bytes, 21 relocations, map 5 lines)
    leaf equality 00783cc0: LEAFEQ PASS (66 bytes, 3 relocations, map 1 lines)
    leaf equality 008131b0: LEAFEQ PASS (66 bytes, 3 relocations, map 3 lines)
    leaf equality 00883230: LEAFEQ PASS (66 bytes, 3 relocations, map 3 lines)
    [step 7b] 00:55:15 +266s
    owner link: 45 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:55:16 +267s
    moves 13 expected 13
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:55:29 +280s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:55:29 +280s
    [step end] 00:55:29 +280s
    steps (s): 0=13 0b=5 0e=2 1=6 1e=1 1b=0 2=2 2b=3 3=1 3d=68 3b=9 4=30 4c=1 4d=0 4b=0 4w=0 4p=0 5=59 6=3 6b=48 7=0 7c=8 7d=6 7b=1 8=13 9=0 10=0 total=280
    KIT_C_NR407_3_GATES_PASS
