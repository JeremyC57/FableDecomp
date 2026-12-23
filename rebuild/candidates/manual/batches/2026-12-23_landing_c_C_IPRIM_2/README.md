# Landing c_C_IPRIM_2 (2026-12-23): LF, kit C_IPRIM_2 C_IPRIM_2

Prepared and gated by the agent (`pending/2026-12-23_c/C_IPRIM_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bc5ff0: LEAFEQ PASS (266 bytes, 0 relocations, map 1 lines)
    leaf equality 00bcf760: LEAFEQ PASS (464 bytes, 21 relocations, map 1 lines)
    leaf equality 00bcf930: LEAFEQ PASS (464 bytes, 21 relocations, map 1 lines)
    leaf equality 00bcfde0: LEAFEQ PASS (296 bytes, 9 relocations, map 1 lines)
    leaf equality 00be25f0: LEAFEQ PASS (42 bytes, 3 relocations, map 1 lines)
    leaf equality 00bebe90: LEAFEQ PASS (59 bytes, 2 relocations, map 2 lines)
    [step 7b] 23:09:27 +335s
    owner link: 22 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols or definers gained 0
    [step 8] 23:09:28 +336s
    moves 26 expected 26
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    [step 9] 23:09:44 +352s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 23:09:44 +352s
    [step end] 23:09:44 +352s
    steps (s): 0=15 0b=17 0e=1 1=6 1e=1 1b=1 2=3 2b=3 3=2 3d=72 3b=21 4=42 4c=1 4d=0 4b=54 4w=0 4p=0 5=59 6=2 6b=14 7=0 7c=8 7d=12 7b=1 8=16 9=0 10=0 total=352
    KIT_C_IPRIM_2_GATES_PASS
