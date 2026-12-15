# Landing adv_r21 (2026-12-15): advisor work, kit r21

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r21/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest bad []
    table lines 1 to apply; 0 adds already in the table
    {'add': 1} misses 0
    multi-target before 45 after 45 new []
    self_symbols lines added 1 replaced (in-place rows) 0
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 2 / 2 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 126 NOADDR 288 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 2 objects with a vftable, 2 OK, 0 as recorded in VT_ACCEPT.tsv
    option S: the row link drops the parent objects 0070d940 
    link: 1 row objects + 114 definers: rc=145 LNK2005/LNK1169 lines=39; definers alone: rc=145 LNK2005/LNK1169 lines=39; LNK2005 symbols 5 v 5, new 0
    leaf equality 0070d940: LEAFEQ PASS (2395 bytes, 99 relocations, map 1 lines)
    owner link: 1 new owner objects + 113 definers: rc=145 LNK2005/LNK1169 lines=39; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=39; LNK2005 symbols gained 0
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 1
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 1
    ADV_R21_GATES_PASS
