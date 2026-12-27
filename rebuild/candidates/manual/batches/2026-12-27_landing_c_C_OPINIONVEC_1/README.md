# Landing c_C_OPINIONVEC_1 (2026-12-27): LF, kit C_OPINIONVEC_1 C_OPINIONVEC_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_OPINIONVEC_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 00471f60: LEAFEQ PASS (51 bytes, 3 relocations, map 2 lines)
    leaf equality 0047200d: LEAFEQ PASS (38 bytes, 3 relocations, map 2 lines)
    leaf equality 00472033: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x00472033 mod 1 = 0, mod 16 = 3; step-4 grade MATCH = HEAD MATCH (R1c / R1d, measured)
    leaf equality 00472033: LEAFEQ PASS (5 bytes, 1 relocations, map 2 lines)
    leaf equality 00479574: LEAFEQ PASS (33 bytes, 2 relocations, map 1 lines)
    leaf equality 006c5d70: LEAFEQ PASS (284 bytes, 12 relocations, map 1 lines)
    leaf equality 006c9c30: LEAFEQ PASS (30 bytes, 2 relocations, map 1 lines)
    [step 7b] 07:37:24 +163s
    owner link: 7 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 07:37:25 +164s
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:37:37 +176s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:37:37 +176s
    [step end] 07:37:37 +176s
    steps (s): 0=10 0b=4 0e=0 1=2 1e=1 1b=0 2=1 2b=2 3=1 3d=9 3b=2 4=10 4c=0 4d=1 4b=1 4w=1 4p=0 5=8 6=6 6b=100 7=0 7c=1 7d=2 7b=1 8=12 9=0 10=0 total=176
    KIT_C_OPINIONVEC_1_GATES_PASS
