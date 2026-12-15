# Landing adv_n10 (2026-12-15): advisor work, kit n10

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/n10/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    {'replace': 1} misses 0
    multi-target before 45 after 45 new []
    self_symbols lines added 0 replaced (in-place rows) 1
    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 2 / 2 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    header includers to check 102 via 1 headers
    header equivalence: 102 includers, 1 differ (kit rows only: yes)
    pk_all EQ 20 NOADDR 229 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 2; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 1 objects with a vftable, 1 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 006d7550: OBJEQ_RENAME PASS (1 map lines, 3 sections, 6 symbols)
    rename equality 00839940: OBJEQ_RENAME PASS (4 map lines, 266 sections, 355 symbols)
    owner link: 2 new owner objects + 1 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=2; LNK2005 symbols gained 0
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_N10_GATES_PASS
