# Landing c_C_LIPSYNC_1 (2026-12-24): LF, kit C_LIPSYNC_1 C_LIPSYNC_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_LIPSYNC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00a4a2a0: OBJEQ_RENAME PASS (0 map lines, 6 sections, 7 symbols)
    rename equality 00a4ae00: OBJEQ_RENAME PASS (0 map lines, 8 sections, 10 symbols)
    [step 7d] 18:31:55 +83s
    SELECTION_CHANGE summary: 9 rows measured, 9 unchanged, 0 changed, 0 not measured
    leaf equality 00a49bc0: LEAFEQ PASS (70 bytes, 1 relocations, map 1 lines)
    leaf equality 00a49ce0: LEAFEQ PASS (86 bytes, 2 relocations, map 1 lines)
    leaf equality 00a4ac60: LEAFEQ PASS (247 bytes, 7 relocations, map 1 lines)
    [step 7b] 18:31:57 +85s
    owner link: 9 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 18:31:58 +86s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 18:32:12 +100s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 18:32:12 +100s
    [step end] 18:32:12 +100s
    steps (s): 0=13 0b=3 0e=1 1=3 1e=1 1b=0 2=1 2b=1 3=2 3d=1 3b=0 4=8 4c=1 4d=0 4b=0 4w=0 4p=0 5=14 6=0 6b=31 7=0 7c=2 7d=2 7b=1 8=14 9=0 10=0 total=100
    KIT_C_LIPSYNC_1_GATES_PASS
