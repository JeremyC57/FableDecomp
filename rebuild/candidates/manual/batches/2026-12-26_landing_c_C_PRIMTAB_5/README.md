# Landing c_C_PRIMTAB_5 (2026-12-26): LF, kit C_PRIMTAB_5 C_PRIMTAB_5

Prepared and gated by the agent (`pending/2026-12-23_c/C_PRIMTAB_5/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b1af40: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 00b1b030: LEAFEQ PASS (130 bytes, 2 relocations, map 2 lines)
    leaf equality 00b1b350: LEAFEQ PASS (35 bytes, 2 relocations, map 1 lines)
    leaf equality 00b1b490: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    leaf equality 00b21530: LEAFEQ PASS (112 bytes, 3 relocations, map 1 lines)
    leaf equality 00b215a0: LEAFEQ PASS (62 bytes, 2 relocations, map 3 lines)
    leaf equality 00b230c0: LEAFEQ PASS (30 bytes, 2 relocations, map 2 lines)
    [step 7b] 03:16:05 +125s
    owner link: 14 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 03:16:06 +126s
    moves 15 expected 15
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 03:16:19 +139s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 03:16:19 +139s
    [step end] 03:16:19 +139s
    steps (s): 0=13 0b=5 0e=1 1=2 1e=1 1b=0 2=1 2b=3 3=1 3d=25 3b=5 4=13 4c=1 4d=0 4b=7 4w=0 4p=0 5=17 6=8 6b=15 7=0 7c=2 7d=4 7b=1 8=13 9=0 10=0 total=139
    KIT_C_PRIMTAB_5_GATES_PASS
