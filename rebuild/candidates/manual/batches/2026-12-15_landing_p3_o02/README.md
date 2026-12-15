# Landing p3_o02 (2026-12-15): PLAN3, kit o02

Prepared and gated by the agent (`pending/2026-12-15_plan3/o02/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 7 / 7 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    pk_all EQ 4 NOADDR 15 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 0; PK_DEBT copies object-identical to the landed emitter's: 0)
    vtgate2: 0 objects with a vftable, 0 OK, 0 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 0063a5f0: OBJEQ_RENAME PASS (1 map lines, 3 sections, 6 symbols)
    rename equality 0063bf20: OBJEQ_RENAME PASS (1 map lines, 8 sections, 13 symbols)
    rename equality 0063c230: OBJEQ_RENAME PASS (1 map lines, 8 sections, 13 symbols)
    rename equality 0063aee0: OBJEQ_RENAME PASS (2 map lines, 10 sections, 14 symbols)
    rename equality 0063b0f0: OBJEQ_RENAME PASS (2 map lines, 8 sections, 13 symbols)
    leaf equality 0063bb40: LEAFEQ PASS (114 bytes, 4 relocations, map 2 lines)
    leaf equality 0063a7e0: LEAFEQ PASS (106 bytes, 4 relocations, map 1 lines)
    owner link: 7 new owner objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=145 LNK2005/LNK1169 lines=5; LNK2005 symbols gained 0
    moves 2 expected 2
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_O02_GATES_PASS
