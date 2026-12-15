# Landing adv_r12 (2026-12-15): advisor work, kit r12

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r12/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 4 to apply; 0 adds already in the table
    {'replace': 3, 'delete': 1} misses 0
    multi-target before 45 after 45 new []
    self_symbols lines added 2 replaced (in-place rows) 7
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 9 / 9 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 4 NOADDR 36 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    owner link: 9 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 8 expected 8
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_R12_GATES_PASS
