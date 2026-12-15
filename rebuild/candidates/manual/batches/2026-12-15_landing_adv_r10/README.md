# Landing adv_r10 (2026-12-15): advisor work, kit r10

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r10/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest bad []
    table lines 2 to apply; 0 adds already in the table
    {'replace': 2} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 0 replaced (in-place rows) 1
    descriptive lines added/replaced 1 (already present 0 )
    # residual binders: 0
    regrade 33 / 33 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    header includers to check 152 via 11 headers
    header equivalence: 152 includers, 24 differ (kit rows only: yes)
    pk_all EQ 8 NOADDR 23 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 2 objects with a vftable, 2 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    owner link: 30 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols gained 0
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_R10_GATES_PASS
