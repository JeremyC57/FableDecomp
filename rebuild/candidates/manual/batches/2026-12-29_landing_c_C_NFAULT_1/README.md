# Landing c_C_NFAULT_1 (2026-12-29): LF, kit C_NFAULT_1 C_NFAULT_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_NFAULT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00cbf647: OBJEQ_RENAME PASS (1 map lines, 3 sections, 7 symbols)
    rename equality 00ec2240: OBJEQ_RENAME PASS (1 map lines, 23 sections, 32 symbols)
    [step 7d] 15:49:26 +218s
    SELECTION_CHANGE summary: 6 rows measured, 6 unchanged, 0 changed, 0 not measured
    leaf equality 00cbfb7d: LEAFEQ PASS (74778 bytes, 4602 relocations, map 3 lines)
    leaf equality 00cd3ef0: LEAFEQ PASS (6 bytes, 1 relocations, map 2 lines)
    leaf equality 00f2a0f0: LEAFEQ PASS (220 bytes, 22 relocations, map 2 lines)
    [step 7b] 15:49:55 +247s
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 15:49:56 +248s
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 15:50:12 +264s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 15:50:12 +264s
    [step end] 15:50:12 +264s
    steps (s): 0=27 0b=33 0e=1 1=6 1e=1 1b=0 2=2 2b=2 3=1 3d=16 3b=3 4=68 4c=0 4d=1 4b=2 4w=0 4p=0 5=20 6=0 6b=32 7=0 7c=1 7d=29 7b=1 8=16 9=0 10=0 total=264
    KIT_C_NFAULT_1_GATES_PASS
