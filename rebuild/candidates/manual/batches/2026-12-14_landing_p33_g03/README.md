# Landing p33_g03 (2026-12-14): Codex pass 33 rows, kit g03

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g03/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    bounds added 0
    relabel 7 rows
    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 28 to apply; 0 adds already in the table
    {'add': 28} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 17
    descriptive lines added 0 (already present 0 )
    regrade 17 / 17 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 188 NOADDR 808 NEQ 0
    vtgate2: 6 objects with a vftable, 5 OK, 1 as recorded in VT_ACCEPT.tsv
    link: 17 row objects + 142 definers: rc=145 LNK2005/LNK1169 lines=30; definers alone: rc=145 LNK2005/LNK1169 lines=26; new LNK2005 symbols 0
    moves 9 expected 9
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 16
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 16
    RESERVED marked 16
    P33_G03_GATES_PASS
