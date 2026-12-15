# Landing adv_r05 (2026-12-15): advisor work, kit r05

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/r05/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    flags bad 0
    manifest bad []
    table lines 0 to apply; 0 adds already in the table
    self_symbols lines added 0 replaced (in-place rows) 1
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 1 / 1 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    00eb5d50 pk debt (EXTRA_RULES 2026-11-24): ??1CScriptGameResourceObjectMovieBase@@UAE@XZ @ 006e7b80 object-identical to landed 00d62480's copy
    00eb5d50 pk debt (EXTRA_RULES 2026-11-24): ??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z @ 006e7bd0 object-identical to landed 00d62480's copy
    pk_all EQ 6 NOADDR 2 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 2; PK_DEBT copies object-identical to the landed emitter's: 2)
    vtgate2: 1 objects with a vftable, 0 OK, 1 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    owner link: 1 new owner objects + 8 definers: rc=145 LNK2005/LNK1169 lines=2; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols gained 0
    moves 1 expected 1
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_R05_GATES_PASS
