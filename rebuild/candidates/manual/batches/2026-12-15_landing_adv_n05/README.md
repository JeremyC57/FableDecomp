# Landing adv_n05 (2026-12-15): advisor work, kit n05

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/n05/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    table lines 2 to apply; 0 adds already in the table
    {'delete': 1, 'replace': 1} misses 0
    multi-target before 45 after 45 new []
    self_symbols lines added 0 replaced (in-place rows) 1
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 2 / 2 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 5 NOADDR 14 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 1 objects with a vftable, 1 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 009ad6e0: OBJEQ_RENAME PASS (1 map lines, 16 sections, 44 symbols)
    leaf equality 009ad2e0: LEAFEQ PASS (98 bytes, 3 relocations, map 3 lines)
    owner link: 2 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_N05_GATES_PASS
