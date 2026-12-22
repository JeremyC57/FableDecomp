# Landing b_B_LISTSWAP_1 (2026-12-22): LF, kit B_LISTSWAP_1 B_LISTSWAP_1

Prepared and gated by the agent (`pending/2026-12-20_b/B_LISTSWAP_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 004e1856: LEAFEQ PASS (40 bytes, 2 relocations, map 2 lines)
    leaf equality 004e74f8: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x004E74F8 mod 1 = 0, mod 16 = 8; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c, measured)
    leaf equality 004e74f8: LEAFEQ PASS (27 bytes, 3 relocations, map 2 lines)
    leaf equality 0065b598: LEAFEQ PASS (325 bytes, 27 relocations, map 2 lines)
    leaf equality 006af080: LEAFEQ PASS (40 bytes, 3 relocations, map 2 lines)
    leaf equality 006d58f0: LEAFEQ PASS (48 bytes, 4 relocations, map 2 lines)
    leaf equality 00944730: LEAFEQ PASS (526 bytes, 14 relocations, map 3 lines)
    [step 7b] 08:18:32 +114s
    owner link: 13 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 08:18:33 +115s
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 08:18:45 +127s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:18:45 +127s
    [step end] 08:18:45 +127s
    steps (s): 0=10 0b=4 0e=0 1=4 1e=1 1b=0 2=1 3=1 3d=5 3b=4 4=14 4b=0 4w=0 4p=0 5=16 6=4 6b=44 7=0 7c=0 7d=5 7b=1 8=12 9=0 10=0 total=127
    KIT_B_LISTSWAP_1_GATES_PASS
