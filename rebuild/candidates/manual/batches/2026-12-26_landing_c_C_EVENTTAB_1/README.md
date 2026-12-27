# Landing c_C_EVENTTAB_1 (2026-12-26): LF, kit C_EVENTTAB_1 C_EVENTTAB_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_EVENTTAB_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00695690: LEAFEQ PASS (65 bytes, 4 relocations, map 1 lines)
    leaf equality 006956e0: LEAFEQ PASS (48 bytes, 4 relocations, map 1 lines)
    leaf equality 00695710: LEAFEQ PASS (75 bytes, 4 relocations, map 1 lines)
    leaf equality 00695760: LEAFEQ PASS (40 bytes, 3 relocations, map 1 lines)
    leaf equality 00871250: LEAFEQ PASS (59 bytes, 3 relocations, map 1 lines)
    leaf equality 008718b0: LEAFEQ PASS (341 bytes, 17 relocations, map 4 lines)
    leaf equality 00871a10: LEAFEQ PASS (112 bytes, 5 relocations, map 4 lines)
    [step 7b] 13:07:49 +234s
    owner link: 40 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=12; LNK2005 symbols or definers gained 0
    [step 8] 13:07:50 +235s
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 13:08:02 +247s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 13:08:02 +247s
    [step end] 13:08:02 +247s
    steps (s): 0=16 0b=5 0e=1 1=4 1e=1 1b=1 2=1 2b=2 3=1 3d=10 3b=4 4=20 4c=0 4d=0 4b=38 4w=0 4p=0 5=42 6=38 6b=36 7=0 7c=1 7d=12 7b=1 8=12 9=0 10=0 total=247
    KIT_C_EVENTTAB_1_GATES_PASS
