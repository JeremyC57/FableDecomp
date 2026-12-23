# Landing ne_E2_HOME_2 (2026-12-23): LF, kit E2_HOME_2 E2_HOME_2

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_HOME_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0052ada0: LEAFEQ PASS (33 bytes, 4 relocations, map 1 lines)
    leaf equality 006f46d0: LEAFEQ PASS (116 bytes, 6 relocations, map 3 lines)
    leaf equality 006f4990: LEAFEQ PASS (97 bytes, 2 relocations, map 2 lines)
    leaf equality 006f5610: LEAFEQ PASS (18 bytes, 2 relocations, map 2 lines)
    leaf equality 006f5650: LEAFEQ PASS (18 bytes, 2 relocations, map 2 lines)
    leaf equality 006f5ac0: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 0070b930: LEAFEQ PASS (89 bytes, 6 relocations, map 1 lines)
    [step 7b] 22:49:39 +699s
    owner link: 74 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 22:49:40 +700s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:50:00 +720s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:50:00 +720s
    [step end] 22:50:00 +720s
    steps (s): 0=10 0b=19 0e=1 1=16 1e=1 1b=0 2=3 2b=2 3=1 3d=5 3b=3 4=34 4c=0 4d=0 4b=0 4w=0 4p=0 5=138 6=97 6b=326 7=0 7c=1 7d=41 7b=1 8=20 9=0 10=0 total=720
    KIT_E2_HOME_2_GATES_PASS
