# Landing p33_g65 (2026-12-15): Codex pass 33 rows, kit g65

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g65/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    manifest gaps added 0 of 0
    flags bad 0
    manifest bad []
    table lines 6 to apply; 0 adds already in the table
    {'replace': 3, 'delete': 3} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines added 0 replaced (in-place rows) 2
    descriptive lines added/replaced 2 (already present 0 )
    # residual binders: 0
    regrade 5 / 5 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 4 NOADDR 9 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    owner link: 5 new owner objects + 2 definers: rc=145 LNK2005/LNK1169 lines=3; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=3; LNK2005 symbols gained 0
    moves 4 expected 4
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    P33_G65_GATES_PASS
