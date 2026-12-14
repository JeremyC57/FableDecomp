# Landing p33_g06 (2026-12-14): Codex pass 33 rows, kit g06

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g06/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    catalog 2 manifest 0 oracle 2
    bounds added 0
    relabel 1 rows
    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 0 to apply; 0 adds already in the table
    self_symbols lines added 2
    descriptive lines added 0 (already present 0 )
    regrade 6 / 6 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 22 NOADDR 118 NEQ 0
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: 2 row objects + 16 definers: rc=145 LNK2005/LNK1169 lines=3; definers alone: rc=145 LNK2005/LNK1169 lines=3; new LNK2005 symbols 0
    owner link: 4 new owner objects + 5 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 2
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 2
    RESERVED marked 2
    P33_G06_GATES_PASS
