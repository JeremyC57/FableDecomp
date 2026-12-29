# Landing a_A_SIZE_3 (2026-12-29): LF, kit A_SIZE_3 A_SIZE_3

Prepared and gated by the agent (`pending/2026-12-29_a/A_SIZE_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    leaf equality 008fd4fa: LEAFEQ PASS (19 bytes, 2 relocations, map 1 lines)
    leaf equality 008fd51f: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x008FD51F mod 1 = 0, mod 16 = 15; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 008fd51f: LEAFEQ PASS (19 bytes, 2 relocations, map 1 lines)
    leaf equality 008fd557: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x008FD557 mod 1 = 0, mod 16 = 7; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 008fd557: LEAFEQ PASS (19 bytes, 2 relocations, map 1 lines)
    leaf equality 008fd582: LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x008FD582 mod 1 = 0, mod 16 = 2; step-4 grade RELOCATION_MATCH = HEAD RELOCATION_MATCH (R1c / R1d / R1e, measured)
    leaf equality 008fd582: LEAFEQ PASS (19 bytes, 2 relocations, map 1 lines)
    [step 7b] 12:04:11 +402s
    owner link: 207 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 12:04:13 +404s
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 12:04:25 +416s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 12:04:25 +416s
    [step end] 12:04:25 +416s
    steps (s): 0=11 0b=28 0e=2 1=11 1e=1 1b=0 2=4 2b=2 3=0 3d=1 3b=1 4=76 4c=1 4d=0 4b=0 4w=0 4p=0 5=194 6=5 6b=2 7=0 7c=2 7d=61 7b=2 8=12 9=0 10=0 total=416
    KIT_A_SIZE_3_GATES_PASS
