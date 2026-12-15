# Landing p33_g45 (2026-12-15): Codex pass 33 rows, kit g45

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g45/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest bad []
    table lines 0 to apply; 0 adds already in the table
    self_symbols lines replaced 1
    self_symbols lines added 0
    descriptive lines added 0 (already present 0 )
    regrade 1 / 1 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    header includers to check 154 via 1 headers
    header equivalence: 154 includers, 1 differ (kit rows only: yes)
    0065a5bb pk debt (EXTRA_RULES 2026-11-24): ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z @ 004118c0 object-identical to landed 0065a41c's copy
    pk_all EQ 3 NOADDR 19 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 1)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    owner link: 1 new owner objects + 4 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 1
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    P33_G45_GATES_PASS
