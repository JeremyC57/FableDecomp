# Landing c_C_OWNNAMES_1 (2026-12-24): LF, kit C_OWNNAMES_1 C_OWNNAMES_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_OWNNAMES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bbbdb0: LEAFEQ PASS (34 bytes, 2 relocations, map 1 lines)
    leaf equality 00bbbf70: LEAFEQ PASS (309 bytes, 11 relocations, map 2 lines)
    leaf equality 00bbd480: LEAFEQ PASS (28 bytes, 2 relocations, map 2 lines)
    leaf equality 00be0cd0: LEAFEQ PASS (258 bytes, 15 relocations, map 2 lines)
    leaf equality 00dfa0b0: LEAFEQ PASS (45 bytes, 2 relocations, map 1 lines)
    leaf equality 00e00610: LEAFEQ PASS (75 bytes, 3 relocations, map 1 lines)
    leaf equality 00e00660: LEAFEQ PASS (40 bytes, 3 relocations, map 3 lines)
    [step 7b] 10:32:50 +167s
    owner link: 19 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=4; LNK2005 symbols or definers gained 0
    [step 8] 10:32:51 +168s
    moves 13 expected 13
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 10:33:06 +183s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 10:33:06 +183s
    [step end] 10:33:06 +183s
    steps (s): 0=17 0b=6 0e=1 1=5 1e=0 1b=1 2=1 2b=2 3=1 3d=12 3b=5 4=15 4c=1 4d=0 4b=5 4w=1 4p=0 5=26 6=18 6b=41 7=0 7c=1 7d=7 7b=1 8=15 9=0 10=0 total=183
    KIT_C_OWNNAMES_1_GATES_PASS
