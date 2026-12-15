# Landing p3_o03 (2026-12-15): PLAN3, kit o03

Prepared and gated by the agent (`pending/2026-12-15_plan3/o03/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    flags bad 0
    manifest bad []
    table lines 0 to apply; 0 adds already in the table
    self_symbols lines added 0 replaced (in-place rows) 0
    descriptive lines added/replaced 0 (already present 0 )
    regrade 3 / 3 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 53 NOADDR 51 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 2 objects with a vftable, 2 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 005502e0: OBJEQ_RENAME PASS (0 map lines, 66 sections, 101 symbols)
    leaf equality 0052e580: LEAFEQ PASS (80 bytes, 5 relocations, map 1 lines)
    leaf equality 00550a20: LEAFEQ PASS (65 bytes, 3 relocations, map 1 lines)
    owner link: 3 new owner objects + 11 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=10; LNK2005 symbols gained 0
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_O03_GATES_PASS
