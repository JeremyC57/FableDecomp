# Landing adv_r01 (2026-12-15): advisor work, kit r01

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    flags bad 0
    manifest bad []
    table lines 3 to apply; 0 adds already in the table
    {'delete': 1, 'add': 1, 'replace': 1} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 2 replaced (in-place rows) 3
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 5 / 5 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 35 NOADDR 165 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 5 objects with a vftable, 5 OK, 0 as recorded in VT_ACCEPT.tsv
    option S: the row link drops the parent objects 00a85ff0 00a85ff0 00a85ff0 00a85ff0 
    link: 1 row objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; definers alone: rc=0 LNK2005/LNK1169 lines=0; new LNK2005 symbols 0
    owner link: 3 new owner objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols gained 0
    moves 5 expected 5
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_R01_GATES_PASS
