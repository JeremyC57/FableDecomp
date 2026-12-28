# Landing c_C_MAPPOS_1 (2026-12-28): LF, kit C_MAPPOS_1 C_MAPPOS_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_MAPPOS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 5 rows measured, 4 unchanged, 1 changed, 0 not measured
    HOME_CHANGE 005b3440 NODUPLICATES -> ANY, as measured (on the MAY list for C_MAPPOS_1: inline member of CDefString, lib_definition_string.hpp line 78 in the line table of FableWin.pdb; call 0x005B3CCF in 0x005B3C95)
    leaf equality 005b3440: LEAFEQ PASS (90 bytes, 2 relocations, map 1 lines)
    leaf equality 005faba0: LEAFEQ PASS (118 bytes, 4 relocations, map 3 lines)
    leaf equality 005fbaa0: LEAFEQ PASS (634 bytes, 16 relocations, map 1 lines)
    leaf equality 005fe840: LEAFEQ PASS (2379 bytes, 100 relocations, map 5 lines)
    leaf equality 00603000: LEAFEQ PASS (9571 bytes, 364 relocations, map 3 lines)
    [step 7b] 06:27:59 +177s
    owner link: 5 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=6; LNK2005 symbols or definers gained 0
    [step 8] 06:28:00 +178s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 06:28:11 +189s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 06:28:12 +190s
    [step end] 06:28:12 +190s
    steps (s): 0=11 0b=4 0e=0 1=3 1e=1 1b=0 2=1 2b=2 3=1 3d=6 3b=1 4=36 4c=1 4d=0 4b=0 4w=0 4p=0 5=36 6=0 6b=64 7=0 7c=1 7d=8 7b=1 8=11 9=1 10=0 total=190
    KIT_C_MAPPOS_1_GATES_PASS
