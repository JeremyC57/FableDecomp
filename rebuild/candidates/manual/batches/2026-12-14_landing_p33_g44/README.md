# Landing p33_g44 (2026-12-14): Codex pass 33 rows, kit g44

Prepared and gated by the agent (`pending/2026-12-14_pass33_rows/g44/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    flags bad 0
    manifest bad []
    table lines 14 to apply; 0 adds already in the table
    {'add': 13, 'replace': 1} misses 0
    multi-target before 20 after 20 new []
    self_symbols lines replaced 1
    self_symbols lines added 1
    descriptive lines added 0 (already present 0 )
    # residual binders: 0
    regrade 3 / 3 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 30 NOADDR 85 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0)
    vtgate2: 2 objects with a vftable, 1 OK, 1 as recorded in VT_ACCEPT.tsv
    link: 1 row objects + 26 definers: rc=0 LNK2005/LNK1169 lines=0; definers alone: rc=0 LNK2005/LNK1169 lines=0; new LNK2005 symbols 0
    owner link: 2 new owner objects + 10 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 10 expected 10
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 1
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 1
    RESERVED marked 1
    P33_G44_GATES_PASS
