# Landing c_C_PARSERCTOR_1 (2026-12-27): LF, kit C_PARSERCTOR_1 C_PARSERCTOR_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_PARSERCTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 22:57:23 +96s
    rename equality 00ae8d50: OBJEQ_RENAME PASS (0 map lines, 50 sections, 73 symbols)
    [step 7d] 22:57:24 +97s
    SELECTION_CHANGE 00404720 NODUPLICATES -> ANY stated in HOME_CHANGE.tsv ??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z
    SELECTION_CHANGE summary: 2 rows measured, 1 unchanged, 1 changed, 0 not measured
    HOME_CHANGE 00404720 NODUPLICATES -> ANY, as measured (constructor written in the header: lib_string_parser.hpp line 134 in FableWin.pdb (srclines.py), exact name at FableWin 0x01871F40; called at 0x00AEF8E6 and from 0x004B3760, two source files (home_change.py MAY list))
    leaf equality 00404720: LEAFEQ PASS (117 bytes, 8 relocations, map 3 lines)
    [step 7b] 22:57:25 +98s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 22:57:26 +99s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 22:57:39 +112s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 22:57:39 +112s
    [step end] 22:57:39 +112s
    steps (s): 0=17 0b=1 0e=0 1=4 1e=0 1b=0 2=1 2b=2 3=1 3d=12 3b=1 4=9 4c=1 4d=0 4b=0 4w=0 4p=1 5=4 6=2 6b=39 7=0 7c=1 7d=1 7b=1 8=13 9=0 10=0 total=112
    KIT_C_PARSERCTOR_1_GATES_PASS
