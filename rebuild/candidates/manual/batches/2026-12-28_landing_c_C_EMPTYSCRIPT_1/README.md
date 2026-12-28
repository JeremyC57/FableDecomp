# Landing c_C_EMPTYSCRIPT_1 (2026-12-28): LF, kit C_EMPTYSCRIPT_1 C_EMPTYSCRIPT_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_EMPTYSCRIPT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE summary: 3 rows measured, 0 unchanged, 3 changed, 0 not measured
    HOME_CHANGE 00ef4320 NODUPLICATES -> ANY, as measured (inline in jonathan_test_scripts.hpp, lines 1430-1448, behind Alloc and GetParentScript on line 1423, the line of the class CMeanBandit itself (FableWin.pdb); the body stands in engine/CPersonalScript_EmptyScript.h)
    HOME_CHANGE 00ef5cb0 NODUPLICATES -> ANY, as measured (inline in jonathan_test_scripts.hpp, lines 796-811, behind Alloc and GetParentScript on line 789, the line of the class CLookAtMe1 itself (FableWin.pdb); the body stands in engine/CPersonalScript_EmptyScript.h)
    HOME_CHANGE 00ef87d0 NODUPLICATES -> ANY, as measured (inline in jonathan_test_scripts.hpp, lines 1521-1540, behind Alloc and GetParentScript on line 1515, the line of the class CUndeadFellow itself (FableWin.pdb); the body stands in engine/CPersonalScript_EmptyScript.h)
    leaf equality 00ef4320: LEAFEQ PASS (420 bytes, 17 relocations, map 1 lines)
    leaf equality 00ef5cb0: LEAFEQ PASS (817 bytes, 45 relocations, map 1 lines)
    leaf equality 00ef87d0: LEAFEQ PASS (1003 bytes, 63 relocations, map 1 lines)
    [step 7b] 13:18:35 +86s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 13:18:36 +87s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:18:51 +102s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:18:51 +102s
    [step end] 13:18:51 +102s
    steps (s): 0=13 0b=5 0e=1 1=4 1e=0 1b=0 2=2 2b=2 3=1 3d=1 3b=0 4=9 4c=0 4d=0 4b=3 4w=0 4p=0 5=4 6=8 6b=28 7=0 7c=1 7d=3 7b=1 8=15 9=0 10=0 total=102
    KIT_C_EMPTYSCRIPT_1_GATES_PASS
