# Landing c_C_BASEDTOR_2 (2026-12-24): LF, kit C_BASEDTOR_2 C_BASEDTOR_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_BASEDTOR_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00bb1df0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00bb6cc0: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    rename equality 00bbd480: OBJEQ_RENAME PASS (1 map lines, 2 sections, 3 symbols)
    [step 7d] 00:07:53 +147s
    SELECTION_CHANGE 00a46420 NODUPLICATES -> ANY NOT STATED (deleting destructor) ??_GC3DSkeletalMorphParameter@@UAEPAXI@Z
    SELECTION_CHANGE summary: 9 rows measured, 8 unchanged, 1 changed, 0 not measured
    leaf equality 00a46420: LEAFEQ PASS (40 bytes, 3 relocations, map 3 lines)
    [step 7b] 00:07:54 +148s
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 00:07:55 +149s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 00:08:06 +160s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 00:08:06 +160s
    [step end] 00:08:06 +160s
    steps (s): 0=13 0b=3 0e=1 1=4 1e=1 1b=0 2=2 2b=3 3=1 3d=7 3b=6 4=16 4c=1 4d=0 4b=0 4w=0 4p=0 5=21 6=1 6b=64 7=0 7c=2 7d=1 7b=1 8=11 9=0 10=0 total=160
    KIT_C_BASEDTOR_2_GATES_PASS
