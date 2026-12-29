# Landing a_A_SIZE_4 (2026-12-29): LF, kit A_SIZE_4 A_SIZE_4

Prepared and gated by the agent (`pending/2026-12-29_a/A_SIZE_4/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 009031f3: LEAFEQ PASS (3 bytes, 0 relocations, map 1 lines)
    leaf equality 00cbfab8: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00CBFAB8 mod 1 = 0, mod 16 = 8; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 00cbfab8: LEAFEQ PASS (18 bytes, 2 relocations, map 1 lines)
    leaf equality 00cd1fb1: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00CD1FB1 mod 1 = 0, mod 16 = 1; step-4 grade MATCH = HEAD MATCH (R1c / R1d / R1e, measured)
    leaf equality 00cd1fb1: LEAFEQ PASS (15 bytes, 0 relocations, map 1 lines)
    leaf equality 00cd2395: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00CD2395 mod 1 = 0, mod 16 = 5; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 00cd2395: LEAFEQ PASS (29 bytes, 1 relocations, map 1 lines)
    [step 7b] 11:39:51 +377s
    owner link: 207 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 11:39:53 +379s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 11:40:05 +391s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 11:40:05 +391s
    [step end] 11:40:05 +391s
    steps (s): 0=10 0b=24 0e=2 1=10 1e=1 1b=0 2=4 2b=2 3=0 3d=1 3b=1 4=69 4c=0 4d=0 4b=0 4w=1 4p=0 5=190 6=3 6b=3 7=0 7c=0 7d=55 7b=2 8=12 9=0 10=0 total=391
    KIT_A_SIZE_4_GATES_PASS
