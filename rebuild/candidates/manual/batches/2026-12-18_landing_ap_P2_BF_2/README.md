# Landing ap_P2_BF_2 (2026-12-18): PLAN5, kit P2_BF_2 P2_BF_2

Prepared and gated by the agent (`pending/2026-12-18_autoport/P2_BF_2/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    [step 7] 07:17:00 +125s
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    [step 7c] 07:17:00 +125s
    rename equality 009ce360: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 00af15b0: OBJEQ_RENAME PASS (1 map lines, 4 sections, 6 symbols)
    [step 7d] 07:17:01 +126s
    leaf equality 009ce180: LEAFEQ PASS (473 bytes, 25 relocations, map 2 lines)
    [step 7b] 07:17:02 +127s
    owner link: 3 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 07:17:02 +127s
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 07:17:12 +137s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 07:17:12 +137s
    [step end] 07:17:12 +137s
    steps (s): 0=8 0b=2 0e=0 1=2 1e=0 1b=1 2=0 3=1 3d=6 3b=2 4=7 4b=22 4w=0 4p=0 5=6 6=1 6b=66 7=0 7c=1 7d=1 7b=0 8=10 9=0 10=0 total=137
    KIT_P2_BF_2_GATES_PASS
