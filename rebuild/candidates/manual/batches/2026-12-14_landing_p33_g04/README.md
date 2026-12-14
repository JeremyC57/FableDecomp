# Landing p33_g04 (2026-12-14): Codex pass 33 rows, kit g04

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g04/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    bounds added 0
    relabel 2 rows
    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 1 to apply; 0 adds already in the table
    {'add': 1} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 3
    descriptive lines added 0 (already present 0 )
    regrade 3 / 3 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 27 NOADDR 105 NEQ 0
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: 3 row objects + 24 definers: rc=145 LNK2005/LNK1169 lines=5; definers alone: rc=145 LNK2005/LNK1169 lines=6; new LNK2005 symbols 0
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 3
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 3
    RESERVED marked 3
    P33_G04_GATES_PASS
