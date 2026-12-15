# Landing adv_r25 (2026-12-15): advisor work, kit r25

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r25/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    flags bad 0
    manifest bad []
    table lines 0 to apply; 0 adds already in the table
    self_symbols lines added 1 replaced (in-place rows) 0
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 3 / 3 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 60 NOADDR 346 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 6; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 1 objects with a vftable, 1 OK, 0 as recorded in VT_ACCEPT.tsv
    option S: the row link drops the parent objects 
    link: 1 row objects + 149 definers: rc=145 LNK2005/LNK1169 lines=9; definers alone: rc=145 LNK2005/LNK1169 lines=9; LNK2005 symbols 6 v 6, new 0
    leaf equality 00a78680: LEAFEQ PASS (62 bytes, 1 relocations, map 1 lines)
    leaf equality 00a7af60: LEAFEQ PASS (2503 bytes, 76 relocations, map 1 lines)
    owner link: 2 new owner objects + 147 definers: rc=145 LNK2005/LNK1169 lines=9; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=10; LNK2005 symbols gained 0
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 1
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 1
    ADV_R25_GATES_PASS
