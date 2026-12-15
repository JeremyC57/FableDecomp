# Landing p33_g61 (2026-12-15): Codex pass 33 rows, kit g61

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g61/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    catalog 1 manifest 0 oracle 1
    bounds added 0
    relabel 1 rows
    manifest gaps added 0 of 1
    flags bad 0
    manifest bad []
    table lines 0 to apply; 0 adds already in the table
    self_symbols lines added 1 replaced (in-place rows) 0
    descriptive lines added/replaced 0 (already present 0 )
    regrade 1 / 1 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 7 NOADDR 1 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    option S: the row link drops the parent objects 00cb48a0 
    link: 1 row objects + 2 definers: rc=145 LNK2005/LNK1169 lines=4; definers alone: rc=145 LNK2005/LNK1169 lines=4; new LNK2005 symbols 0
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 1
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 1
    P33_G61_GATES_PASS
