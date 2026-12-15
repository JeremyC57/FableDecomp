# Landing p3_S2_02 (2026-12-15): PLAN3, kit S2_02

Prepared and gated by the agent (`pending/2026-12-15_plan3/S2_02/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 6 / 6 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 0 NOADDR 17 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 5 objects with a vftable, 5 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 00854610: OBJEQ_RENAME PASS (1 map lines, 5 sections, 7 symbols)
    rename equality 00855b50: OBJEQ_RENAME PASS (1 map lines, 4 sections, 8 symbols)
    rename equality 00855be0: OBJEQ_RENAME PASS (1 map lines, 5 sections, 9 symbols)
    rename equality 00852d10: OBJEQ_RENAME PASS (1 map lines, 11 sections, 22 symbols)
    rename equality 00852d90: OBJEQ_RENAME PASS (1 map lines, 10 sections, 22 symbols)
    rename equality 00851700: OBJEQ_RENAME PASS (1 map lines, 2 sections, 2 symbols)
    owner link: 6 new owner objects + 0 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 6 expected 6
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 2
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_S2_02_GATES_PASS
