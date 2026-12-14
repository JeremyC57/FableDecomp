# Landing p33_g13 (2026-12-14): Codex pass 33 rows, kit g13

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g13/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 6 to apply; 1 adds already in the table
    {'add': 6} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 5
    descriptive lines added 0 (already present 0 )
    regrade 13 / 13 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 142 NOADDR 524 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 2)
    vtgate2: 5 objects with a vftable, 5 OK, 0 as recorded in VT_ACCEPT.tsv
    option S: the row link drops the parent objects 0092a3f0 
    link: 5 row objects + 91 definers: rc=145 LNK2005/LNK1169 lines=8; definers alone: rc=145 LNK2005/LNK1169 lines=8; new LNK2005 symbols 0
    owner link: 8 new owner objects + 32 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols gained 0
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 5
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 5
    RESERVED marked 5
    P33_G13_GATES_PASS
