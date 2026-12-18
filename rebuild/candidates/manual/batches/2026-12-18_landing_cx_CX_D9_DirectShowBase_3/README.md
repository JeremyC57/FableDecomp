# Landing cx_CX_D9_DirectShowBase_3 (2026-12-18): PLAN6 Codex, kit CX_D9_DirectShowBase_3 CX_D9_DirectShowBase_3

Prepared and gated by the agent (`pending/2026-12-17_codex_plan5/CX_D9_DirectShowBase_3/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 01217180: OBJEQ_RENAME PASS (2 map lines, 8 sections, 12 symbols)
    rename equality 012173a0: OBJEQ_RENAME PASS (2 map lines, 6 sections, 16 symbols)
    rename equality 012173ab: OBJEQ_RENAME PASS (2 map lines, 6 sections, 16 symbols)
    [step 7d] 08:44:22 +99s
    leaf equality 00cb1030: LEAFEQ PASS (197 bytes, 12 relocations, map 5 lines)
    leaf equality 012173c0: LEAFEQ PASS (18 bytes, 3 relocations, map 5 lines)
    [step 7b] 08:44:23 +100s
    owner link: 13 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols or definers gained 0
    [step 8] 08:44:24 +101s
    moves 14 expected 14
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    [step 9] 08:44:33 +110s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 08:44:33 +110s
    [step end] 08:44:33 +110s
    steps (s): 0=9 0b=3 0e=0 1=2 1e=0 1b=0 2=1 3=1 3d=12 3b=6 4=8 4b=0 4w=1 4p=0 5=22 6=0 6b=32 7=0 7c=2 7d=1 7b=1 8=9 9=0 10=0 total=110
    KIT_CX_D9_DIRECTSHOWBASE_3_GATES_PASS
