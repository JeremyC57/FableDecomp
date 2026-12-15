# Landing adv_r02 (2026-12-15): advisor work, kit r02

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r02/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest bad []
    table lines 22 to apply; 0 adds already in the table
    {'replace': 6, 'delete': 16} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 1 replaced (in-place rows) 7
    descriptive lines added/replaced 6 (already present 0 )
    # residual binders: 0
    regrade 46 / 46 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    header includers to check 71 via 3 headers
    header equivalence: 71 includers, 11 differ (kit rows only: yes)
    pk_all EQ 2 NOADDR 301 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 16 objects with a vftable, 13 OK, 3 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    owner link: 31 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=15; LNK2005 symbols gained 0
    moves 12 expected 12
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_R02_GATES_PASS
