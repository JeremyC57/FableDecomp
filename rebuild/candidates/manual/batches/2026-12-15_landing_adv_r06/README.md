# Landing adv_r06 (2026-12-15): advisor work, kit r06

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r06/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    table lines 11 to apply; 1 adds already in the table
    {'replace': 6, 'add': 5} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 7 replaced (in-place rows) 0
    descriptive lines added/replaced 7 (already present 0 )
    # residual binders: 0
    regrade 9 / 9 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    header includers to check 31 via 3 headers
    header equivalence: 31 includers, 7 differ (kit rows only: yes)
    pk_all EQ 2 NOADDR 11 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    option S: the row link drops the parent objects 00c645d0 
    link: 1 row objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; definers alone: rc=0 LNK2005/LNK1169 lines=0; new LNK2005 symbols 0
    owner link: 8 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols gained 0
    moves 7 expected 7
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_R06_GATES_PASS
