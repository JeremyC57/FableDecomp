# Landing adv_r15 (2026-12-15): advisor work, kit r15

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r15/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 3 to apply; 0 adds already in the table
    {'replace': 2, 'delete': 1} misses 0
    multi-target before 45 after 45 new []
    self_symbols lines added 1 replaced (in-place rows) 5
    descriptive lines added/replaced 4 (already present 0 )
    # residual binders: 0
    regrade 48 / 48 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 5 NOADDR 109 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 6 objects with a vftable, 2 OK, 4 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    owner link: 8 new owner objects + 22 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols gained 0
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_R15_GATES_PASS
