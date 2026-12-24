# Landing c_C_CMHOMES_1 (2026-12-24): LF, kit C_CMHOMES_1 C_CMHOMES_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CMHOMES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 07:44:18 +57s
    SELECTION_CHANGE 00a32960 NODUPLICATES -> ANY stated in HOME_CHANGE.tsv ??4C3DMeshVolume@@QAEAAV0@ABV0@@Z
    SELECTION_CHANGE 00a97850 NODUPLICATES -> ANY NOT STATED (no template and no deleting destructor) ??1CTriangleList@N3DPrimitive@@UAE@XZ
    SELECTION_CHANGE summary: 2 rows measured, 0 unchanged, 2 changed, 0 not measured
    HOME_CHANGE 00a32960 NODUPLICATES -> ANY, as measured (copy assignment, compiler-generated (compgen=1) in Ego_r and FableWin (home_change.py MAY list))
    leaf equality 00a32960: LEAFEQ PASS (80 bytes, 2 relocations, map 1 lines)
    leaf equality 00a97850: LEAFEQ PASS (43 bytes, 3 relocations, map 1 lines)
    [step 7b] 07:44:20 +59s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 07:44:20 +59s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:44:33 +72s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:44:33 +72s
    [step end] 07:44:33 +72s
    steps (s): 0=12 0b=2 0e=0 1=2 1e=1 1b=0 2=1 2b=1 3=1 3d=1 3b=0 4=5 4c=1 4d=0 4b=6 4w=0 4p=0 5=5 6=1 6b=18 7=0 7c=0 7d=2 7b=0 8=13 9=0 10=0 total=72
    KIT_C_CMHOMES_1_GATES_PASS
