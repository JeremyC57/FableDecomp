# Landing c_C_LISTDEL_1 (2026-12-26): LF, kit C_LISTDEL_1 C_LISTDEL_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_LISTDEL_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00c23840: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c23950: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c23990: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c2aca0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c2acb0: LEAFEQ PASS (7 bytes, 1 relocations, map 2 lines)
    leaf equality 00c2adf0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00c2af00: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 09:04:46 +138s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 09:04:47 +139s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 09:04:59 +151s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 09:04:59 +151s
    [step end] 09:04:59 +151s
    steps (s): 0=11 0b=2 0e=1 1=3 1e=0 1b=1 2=2 2b=3 3=1 3d=7 3b=5 4=13 4c=0 4d=0 4b=0 4w=0 4p=0 5=18 6=19 6b=47 7=0 7c=0 7d=4 7b=1 8=12 9=0 10=0 total=151
    KIT_C_LISTDEL_1_GATES_PASS
