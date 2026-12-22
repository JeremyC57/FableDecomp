# Landing ne_NE3_VIRT_1 (2026-12-22): LF, kit NE3_VIRT_1 NE3_VIRT_1

Prepared and gated by the agent (`pending/2026-12-22_ne/NE3_VIRT_1/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    rename equality 00edf3a0: OBJEQ_RENAME PASS (1 map lines, 33 sections, 85 symbols)
    rename equality 00edfa00: OBJEQ_RENAME PASS (1 map lines, 33 sections, 85 symbols)
    rename equality 00ee1500: OBJEQ_RENAME PASS (1 map lines, 25 sections, 115 symbols)
    rename equality 00ee1e40: OBJEQ_RENAME PASS (1 map lines, 31 sections, 128 symbols)
    rename equality 00efc500: OBJEQ_RENAME PASS (1 map lines, 24 sections, 46 symbols)
    [step 7d] 14:24:11 +173s
    leaf equality 00dcf920: LEAFEQ PASS (233 bytes, 6 relocations, map 2 lines)
    [step 7b] 14:24:12 +174s
    owner link: 37 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols or definers gained 0
    [step 8] 14:24:13 +175s
    moves 38 expected 38
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    [step 9] 14:24:23 +185s
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    [step 10] 14:24:23 +185s
    [step end] 14:24:23 +185s
    steps (s): 0=10 0b=9 0e=1 1=9 1e=0 1b=0 2=2 3=1 3d=12 3b=11 4=22 4b=0 4w=0 4p=0 5=38 6=31 6b=17 7=0 7c=10 7d=1 7b=1 8=10 9=0 10=0 total=185
    KIT_NE3_VIRT_1_GATES_PASS
