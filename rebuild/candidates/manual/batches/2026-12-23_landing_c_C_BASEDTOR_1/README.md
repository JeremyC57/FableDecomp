# Landing c_C_BASEDTOR_1 (2026-12-23): LF, kit C_BASEDTOR_1 C_BASEDTOR_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_BASEDTOR_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00ba7f40: OBJEQ_RENAME PASS (2 map lines, 3 sections, 4 symbols)
    [step 7d] 20:31:49 +124s
    SELECTION_CHANGE summary: 18 rows measured, 18 unchanged, 0 changed, 0 not measured
    leaf equality 00d408b0: LEAFEQ PASS (292 bytes, 16 relocations, map 4 lines)
    leaf equality 00e11bb0: LEAFEQ PASS (274 bytes, 15 relocations, map 4 lines)
    leaf equality 00e4a060: LEAFEQ PASS (292 bytes, 14 relocations, map 4 lines)
    leaf equality 00ec46b0: LEAFEQ PASS (259 bytes, 14 relocations, map 4 lines)
    [step 7b] 20:31:52 +127s
    owner link: 18 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 20:31:53 +128s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 20:32:09 +144s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 20:32:09 +144s
    [step end] 20:32:09 +144s
    steps (s): 0=14 0b=6 0e=0 1=5 1e=1 1b=0 2=1 2b=2 3=1 3d=14 3b=8 4=19 4c=0 4d=0 4b=0 4w=1 4p=0 5=24 6=10 6b=12 7=0 7c=5 7d=3 7b=1 8=16 9=0 10=0 total=144
    KIT_C_BASEDTOR_1_GATES_PASS
