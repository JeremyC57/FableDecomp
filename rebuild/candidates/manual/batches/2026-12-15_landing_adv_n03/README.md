# Landing adv_n03 (2026-12-15): advisor work, kit n03

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/n03/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    # residual binders: 0
    regrade 6 / 6 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    header includers to check 6 via 1 headers
    header equivalence: 6 includers, 2 differ (kit rows only: yes)
    pk_all EQ 1 NOADDR 5 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 3 objects with a vftable, 3 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 0069f740: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 0069f7f0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    rename equality 0069f8a0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 2 symbols)
    leaf equality 006a0c90: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    leaf equality 006a0cc0: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    leaf equality 006a0cf0: LEAFEQ PASS (47 bytes, 3 relocations, map 2 lines)
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_N03_GATES_PASS
