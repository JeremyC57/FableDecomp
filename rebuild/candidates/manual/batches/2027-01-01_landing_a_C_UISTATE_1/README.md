# Landing a_C_UISTATE_1 (2027-01-01): LF, kit C_UISTATE_1 C_UISTATE_1

Prepared and gated by the agent (`pending/2027-01-01_a/C_UISTATE_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7d] 13:53:09 +126s
    SELECTION_CHANGE 00429cfb NODUPLICATES -> ANY NOT STATED (template) ??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ
    SELECTION_CHANGE summary: 4 rows measured, 3 unchanged, 1 changed, 0 not measured
    leaf equality 00429cfb: LEAFEQ PASS (17 bytes, 1 relocations, map 2 lines)
    leaf equality 005461d0: LEAFEQ PASS (331 bytes, 2 relocations, map 1 lines)
    leaf equality 00546d90: LEAFEQ PASS (331 bytes, 2 relocations, map 1 lines)
    leaf equality 005ff190: LEAFEQ PASS (4176 bytes, 163 relocations, map 8 lines)
    [step 7b] 13:53:12 +129s
    owner link: 4 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 13:53:13 +130s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:53:26 +143s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:53:26 +143s
    [step end] 13:53:26 +143s
    steps (s): 0=12 0b=3 0e=1 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=5 3b=2 4=10 4c=1 4d=0 4b=0 4w=0 4p=0 5=17 6=1 6b=63 7=0 7c=1 7d=3 7b=1 8=13 9=0 10=0 total=143
    KIT_C_UISTATE_1_GATES_PASS
