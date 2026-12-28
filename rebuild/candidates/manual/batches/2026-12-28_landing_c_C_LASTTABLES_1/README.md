# Landing c_C_LASTTABLES_1 (2026-12-28): LF, kit C_LASTTABLES_1 C_LASTTABLES_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_LASTTABLES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    SELECTION_CHANGE 00d907b0 NODUPLICATES -> ANY stated in HOME_CHANGE.tsv ?Main@CJamesCommentMarker@CQ_HobbeCaveScript@NScript@@EAEXXZ
    SELECTION_CHANGE 00d90b30 NODUPLICATES -> ANY stated in HOME_CHANGE.tsv ?Main@CJamesCommentMarkerAdv@CQ_HobbeCaveScript@NScript@@EAEXXZ
    SELECTION_CHANGE summary: 2 rows measured, 0 unchanged, 2 changed, 0 not measured
    HOME_CHANGE 00d907b0 NODUPLICATES -> ANY, as measured (inline function of the class: FableWin.pdb and Ego_r.pdb have its lines in q_hobbecave.hpp 1700-1740 (Alloc and constructor 1693))
    HOME_CHANGE 00d90b30 NODUPLICATES -> ANY, as measured (inline function of the class: FableWin.pdb and Ego_r.pdb have its lines in q_hobbecave.hpp 1751-1792 (Alloc and constructor 1744))
    leaf equality 00d907b0: LEAFEQ PASS (659 bytes, 32 relocations, map 3 lines)
    leaf equality 00d90b30: LEAFEQ PASS (855 bytes, 40 relocations, map 3 lines)
    [step 7b] 19:52:03 +97s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 19:52:04 +98s
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 19:52:16 +110s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 19:52:16 +110s
    [step end] 19:52:16 +110s
    steps (s): 0=29 0b=7 0e=1 1=4 1e=0 1b=1 2=1 2b=1 3=1 3d=14 3b=3 4=6 4c=1 4d=0 4b=3 4w=0 4p=0 5=3 6=3 6b=15 7=0 7c=1 7d=2 7b=1 8=12 9=0 10=0 total=110
    KIT_C_LASTTABLES_1_GATES_PASS
