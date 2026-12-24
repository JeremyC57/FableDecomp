# Landing c_C_CALLERNAMES_7 (2026-12-24): LF, kit C_CALLERNAMES_7 C_CALLERNAMES_7

Prepared and gated by the agent (`pending/2026-12-23_c/C_CALLERNAMES_7/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00b31c70: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    leaf equality 00d823a0: LEAFEQ PASS (669 bytes, 30 relocations, map 5 lines)
    leaf equality 00e2a900: LEAFEQ PASS (499 bytes, 24 relocations, map 5 lines)
    leaf equality 00e3e720: LEAFEQ PASS (995 bytes, 46 relocations, map 6 lines)
    leaf equality 00e80d60: LEAFEQ PASS (417 bytes, 18 relocations, map 7 lines)
    leaf equality 00ee2db0: LEAFEQ PASS (902 bytes, 42 relocations, map 4 lines)
    [step 7b] 08:05:34 +413s
    owner link: 77 new owner objects + 0 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=7; LNK2005 symbols or definers gained 0
    [step 8] 08:05:35 +414s
    moves 58 expected 58
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 5
    [step 9] 08:05:51 +430s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:05:51 +430s
    [step end] 08:05:51 +430s
    steps (s): 0=11 0b=41 0e=1 1=12 1e=0 1b=1 2=5 2b=2 3=1 3d=37 3b=24 4=37 4c=1 4d=0 4b=2 4w=0 4p=0 5=108 6=26 6b=74 7=0 7c=3 7d=26 7b=1 8=16 9=0 10=0 total=430
    KIT_C_CALLERNAMES_7_GATES_PASS
