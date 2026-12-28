# Landing c_C_CARDPOS_1 (2026-12-28): LF, kit C_CARDPOS_1 C_CARDPOS_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_CARDPOS_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7c] 09:09:17 +70s
    [step 7d] 09:09:18 +71s
    SELECTION_CHANGE 004f9cfc NODUPLICATES -> ANY stated in HOME_CHANGE.tsv ??1CCardPositionsDef@@UAE@XZ
    SELECTION_CHANGE summary: 2 rows measured, 1 unchanged, 1 changed, 0 not measured
    HOME_CHANGE 004f9cfc NODUPLICATES -> ANY, as measured (on the MAY list for C_CARDPOS_1: destructor made by the compiler, class records of Ego_r.pdb and FableWin.pdb, no line in FableWin.pdb; call 0x004F9F3B in 0x004F9DF8)
    leaf equality 004f9cfc: LEAFEQ PASS (25 bytes, 2 relocations, map 1 lines)
    leaf equality 004f9df8: LEAFEQ PASS (362 bytes, 13 relocations, map 1 lines)
    [step 7b] 09:09:19 +72s
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 09:09:20 +73s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:09:32 +85s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:09:32 +85s
    [step end] 09:09:32 +85s
    steps (s): 0=22 0b=1 0e=0 1=4 1e=1 1b=0 2=1 2b=2 3=1 3d=1 3b=1 4=10 4c=1 4d=0 4b=0 4w=0 4p=0 5=4 6=2 6b=18 7=0 7c=1 7d=1 7b=1 8=12 9=0 10=0 total=85
    KIT_C_CARDPOS_1_GATES_PASS
