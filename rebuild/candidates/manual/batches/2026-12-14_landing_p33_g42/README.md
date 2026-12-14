# Landing p33_g42 (2026-12-14): Codex pass 33 rows, kit g42

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g42/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    bounds added 0
    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 10 to apply; 0 adds already in the table
    {'add': 10} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 1
    descriptive lines added 0 (already present 0 )
    regrade 3 / 3 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 73 NOADDR 251 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: 1 row objects + 66 definers: rc=145 LNK2005/LNK1169 lines=14; definers alone: rc=145 LNK2005/LNK1169 lines=13; new LNK2005 symbols 0
    owner link: 2 new owner objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 1
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 1
    P33_G42_GATES_PASS
