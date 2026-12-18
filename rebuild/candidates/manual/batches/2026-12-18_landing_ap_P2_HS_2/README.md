# Landing ap_P2_HS_2 (2026-12-18): PLAN5, kit P2_HS_2 P2_HS_2

Prepared and gated by the agent (`pending/2026-12-18_autoport/P2_HS_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 006d0180: OBJEQ_RENAME PASS (1 map lines, 14 sections, 35 symbols)
    rename equality 008995d0: OBJEQ_RENAME PASS (6 map lines, 17 sections, 28 symbols)
    [step 7d] 05:25:00 +170s
    leaf equality 0057aad9: LEAFEQ PASS (59 bytes, 2 relocations, map 1 lines)
    leaf equality 0057ab6a: LEAFEQ PASS (86 bytes, 1 relocations, map 1 lines)
    leaf equality 008986d0: LEAFEQ PASS (262 bytes, 10 relocations, map 2 lines)
    leaf equality 00898940: LEAFEQ PASS (271 bytes, 7 relocations, map 2 lines)
    [step 7b] 05:25:02 +172s
    owner link: 11 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 05:25:03 +173s
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 05:25:12 +182s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 05:25:12 +182s
    [step end] 05:25:12 +182s
    steps (s): 0=9 0b=5 0e=0 1=4 1e=0 1b=1 2=1 3=0 3d=58 3b=8 4=13 4b=10 4w=0 4p=0 5=17 6=1 6b=40 7=0 7c=2 7d=2 7b=1 8=9 9=0 10=0 total=182
    KIT_P2_HS_2_GATES_PASS
