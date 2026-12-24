# Landing c_C_R3PLAIN_1 (2026-12-24): LF, kit C_R3PLAIN_1 C_R3PLAIN_1

Prepared and gated by the agent (`pending/2026-12-23_c/C_R3PLAIN_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 0054ff30: LEAFEQ PASS (24 bytes, 0 relocations, map 1 lines)
    leaf equality 00558de0: LEAFEQ PASS (45 bytes, 1 relocations, map 1 lines)
    leaf equality 0056e5de: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x0056E5DE mod 1 = 0, mod 16 = 14; step-4 grade MATCH = HEAD MATCH (R1c, measured)
    leaf equality 0056e5de: LEAFEQ PASS (14 bytes, 0 relocations, map 1 lines)
    leaf equality 006e7820: LEAFEQ PASS (243 bytes, 9 relocations, map 1 lines)
    leaf equality 006e7920: LEAFEQ PASS (182 bytes, 7 relocations, map 2 lines)
    leaf equality 00b3c5d0: LEAFEQ PASS (1363 bytes, 50 relocations, map 1 lines)
    [step 7b] 21:00:32 +331s
    owner link: 81 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 21:00:33 +332s
    moves 52 expected 52
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 21:00:46 +345s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 21:00:46 +345s
    [step end] 21:00:46 +345s
    steps (s): 0=11 0b=14 0e=0 1=8 1e=0 1b=1 2=3 2b=2 3=1 3d=55 3b=22 4=31 4c=0 4d=0 4b=0 4w=0 4p=0 5=85 6=5 6b=68 7=0 7c=9 7d=16 7b=1 8=13 9=0 10=0 total=345
    KIT_C_R3PLAIN_1_GATES_PASS
