# Landing p33_g14 (2026-12-14): Codex pass 33 rows, kit g14

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g14/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    relabel 2 rows
    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 2 to apply; 0 adds already in the table
    {'add': 2} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 2
    descriptive lines added 0 (already present 0 )
    regrade 8 / 8 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 31 NOADDR 74 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0)
    vtgate2: 1 objects with a vftable, 1 OK, 0 as recorded in VT_ACCEPT.tsv
    link: 2 row objects + 24 definers: rc=145 LNK2005/LNK1169 lines=4; definers alone: rc=145 LNK2005/LNK1169 lines=2; new LNK2005 symbols 0
    owner link: 6 new owner objects + 4 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols gained 0
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 2
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 2
    RESERVED marked 2
    P33_G14_GATES_PASS
