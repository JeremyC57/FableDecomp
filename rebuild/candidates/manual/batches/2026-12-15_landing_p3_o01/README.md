# Landing p3_o01 (2026-12-15): PLAN3, kit o01

Prepared and gated by the agent (`pending/2026-12-15_plan3/o01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    {'delete': 3} misses 0
    multi-target before 45 after 45 new []
    self_symbols lines added 0 replaced (in-place rows) 0
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 2 / 2 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    header includers to check 5628 via 86 headers
    header equivalence: 5628 includers, 2 differ (kit rows only: yes)
    pk_all EQ 0 NOADDR 0 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 006cd9c0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 4 symbols)
    rename equality 006cd9e0: OBJEQ_RENAME PASS (2 map lines, 2 sections, 4 symbols)
    owner link: 2 new owner objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 3 expected 3
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_O01_GATES_PASS
