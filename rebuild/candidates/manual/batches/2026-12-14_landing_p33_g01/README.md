# Landing p33_g01 (2026-12-14): Codex pass 33 rows, kit g01

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    relabel 16 rows
    manifest gaps added 2 of 2
    flags bad 0
    manifest bad []
    table lines 35 to apply; 0 adds already in the table
    {'add': 35} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 24
    descriptive lines added 1 (already present 0 )
    regrade 24 / 24 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 396 NOADDR 1453 NEQ 0
    vtgate2: 3 objects with a vftable, 3 OK, 0 as recorded in VT_ACCEPT.tsv
    link: 24 row objects + 224 definers: rc=145 LNK2005/LNK1169 lines=31; definers alone: rc=145 LNK2005/LNK1169 lines=26; new LNK2005 symbols 0
    moves 16 expected 16
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 16
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 15
    RESERVED marked 16
    UNMATCHED_NOW orphans dropped 4
    P33_G01_GATES_PASS
