# Landing p3_S2_01 (2026-12-15): PLAN3, kit S2_01

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    vtgate2: 5 objects with a vftable, 2 OK, 3 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 00845ce0: OBJEQ_RENAME PASS (1 map lines, 48 sections, 60 symbols)
    rename equality 00845270: OBJEQ_RENAME PASS (1 map lines, 17 sections, 25 symbols)
    rename equality 0084fc20: OBJEQ_RENAME PASS (4 map lines, 5 sections, 8 symbols)
    rename equality 008425e0: OBJEQ_RENAME PASS (2 map lines, 3 sections, 5 symbols)
    rename equality 00842ec0: OBJEQ_RENAME PASS (3 map lines, 9 sections, 21 symbols)
    rename equality 00842bc0: OBJEQ_RENAME PASS (1 map lines, 3 sections, 5 symbols)
    rename equality 00848730: OBJEQ_RENAME PASS (1 map lines, 30 sections, 38 symbols)
    rename equality 0084a350: OBJEQ_RENAME PASS (1 map lines, 26 sections, 31 symbols)
    rename equality 0084a4a0: OBJEQ_RENAME PASS (1 map lines, 27 sections, 32 symbols)
    leaf equality 00848db0: LEAFEQ PASS (343 bytes, 16 relocations, map 5 lines)
    leaf equality 0084b7c0: LEAFEQ PASS (59 bytes, 4 relocations, map 2 lines)
    owner link: 11 new owner objects + 7 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 11 expected 11
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_S2_01_GATES_PASS
