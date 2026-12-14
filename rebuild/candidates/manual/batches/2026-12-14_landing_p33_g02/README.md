# Landing p33_g02 (2026-12-14): Codex pass 33 rows, kit g02

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g02/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    bounds added 4
    relabel 11 rows
    manifest gaps added 1 of 1
    flags bad 0
    manifest bad []
    table lines 21 to apply; 0 adds already in the table
    {'add': 21} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 22
    descriptive lines added 0 (already present 0 )
    regrade 22 / 22 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 124 NOADDR 391 NEQ 0
    vtgate2: 8 objects with a vftable, 6 OK, 2 as recorded in VT_ACCEPT.tsv
    link: 22 row objects + 82 definers: rc=145 LNK2005/LNK1169 lines=14; definers alone: rc=145 LNK2005/LNK1169 lines=11; new LNK2005 symbols 0
    moves 13 expected 13
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 16
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 15
    RESERVED marked 20
    P33_G02_GATES_PASS
