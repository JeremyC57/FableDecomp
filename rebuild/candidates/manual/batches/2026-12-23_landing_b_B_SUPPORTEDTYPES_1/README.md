# Landing b_B_SUPPORTEDTYPES_1 (2026-12-23): LF, kit B_SUPPORTEDTYPES_1 B_SUPPORTEDTYPES_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_SUPPORTEDTYPES_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00bc97c0: LEAFEQ PASS (62 bytes, 1 relocations, map 2 lines)
    leaf equality 00bca910: LEAFEQ PASS (62 bytes, 1 relocations, map 2 lines)
    leaf equality 00bcc7c0: LEAFEQ PASS (62 bytes, 1 relocations, map 2 lines)
    leaf equality 00bce030: LEAFEQ PASS (62 bytes, 1 relocations, map 2 lines)
    leaf equality 00bd27f0: LEAFEQ PASS (176 bytes, 3 relocations, map 2 lines)
    leaf equality 00be1a80: LEAFEQ PASS (62 bytes, 1 relocations, map 2 lines)
    leaf equality 00be2280: LEAFEQ PASS (62 bytes, 1 relocations, map 2 lines)
    [step 7b] 14:52:39 +145s
    owner link: 20 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols or definers gained 0
    [step 8] 14:52:40 +146s
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 14:52:55 +161s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:52:56 +162s
    [step end] 14:52:56 +162s
    steps (s): 0=14 0b=7 0e=0 1=3 1e=1 1b=0 2=2 2b=2 3=1 3d=41 3b=6 4=18 4c=0 4d=0 4b=3 4w=0 4p=0 5=25 6=1 6b=9 7=0 7c=1 7d=10 7b=1 8=15 9=1 10=0 total=162
    KIT_B_SUPPORTEDTYPES_1_GATES_PASS
