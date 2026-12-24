# Landing ne_E2_LISTNAMES_1 (2026-12-24): LF, kit E2_LISTNAMES_1 E2_LISTNAMES_1

Prepared and gated by the agent (`pending/2026-12-22_ne/E2_LISTNAMES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 02:40:37 +107s
    [step 7d] 02:40:37 +107s
    SELECTION_CHANGE 00579786 NODUPLICATES -> ANY NOT STATED (template) ??$insert@U?$_List_iterator@JU?$_Const_traits@J@std@@@std@@@?$list@JV?$allocator@J@std@@@std@@QAEXU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@1@U?$_List_iterator@JU?$_Const_traits@J@std@@@1@1@Z
    SELECTION_CHANGE summary: 3 rows measured, 2 unchanged, 1 changed, 0 not measured
    leaf equality 00513b60: LEAFEQ PASS (66 bytes, 1 relocations, map 1 lines)
    leaf equality 005794c3: LEAFEQ PASS (48 bytes, 1 relocations, map 1 lines)
    leaf equality 00579786: LEAFEQ PASS (30 bytes, 1 relocations, map 2 lines)
    [step 7b] 02:40:39 +109s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 02:40:40 +110s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 02:40:55 +125s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 02:40:55 +125s
    [step end] 02:40:55 +125s
    steps (s): 0=15 0b=2 0e=0 1=5 1e=1 1b=0 2=1 2b=3 3=1 3d=8 3b=3 4=13 4c=1 4d=0 4b=0 4w=0 4p=0 5=11 6=0 6b=42 7=0 7c=0 7d=2 7b=1 8=15 9=0 10=0 total=125
    KIT_E2_LISTNAMES_1_GATES_PASS
