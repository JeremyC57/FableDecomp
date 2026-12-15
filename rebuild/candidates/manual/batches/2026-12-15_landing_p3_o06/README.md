# Landing p3_o06 (2026-12-15): PLAN3, kit o06

Prepared and gated by the agent (`pending/2026-12-15_plan3/o06/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    descriptive lines added/replaced 0 (already present 0 )
    # residual binders: 0
    regrade 3 / 3 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)
    00d22f30 pk debt (EXTRA_RULES 2026-11-24): ??1CIsThingConscious@NScript@@UAE@XZ @ 00ef7ab0 object-identical to landed 00cdd6b0's copy
    00db7e10 pk debt (EXTRA_RULES 2026-11-24): ??1CIsThingConscious@NScript@@UAE@XZ @ 00ef7ab0 object-identical to landed 00cdd6b0's copy
    00db80c0 pk debt (EXTRA_RULES 2026-11-24): ??1CIsThingConscious@NScript@@UAE@XZ @ 00ef7ab0 object-identical to landed 00cdd6b0's copy
    pk_all EQ 14 NOADDR 54 NEQ 0 (gained; owners' NEQ copies their HEAD objects also have: 13; PK_DEBT copies object-identical to the landed emitter's: 3)
    vtgate2: 3 objects with a vftable, 0 OK, 3 as recorded in VT_ACCEPT.tsv
    link: no new row objects (in-place kit; the owner link 7b covers the changed rows)
    rename equality 00d22f30: OBJEQ_RENAME PASS (7 map lines, 91 sections, 157 symbols)
    leaf equality 00db7e10: LEAFEQ PASS (476 bytes, 22 relocations, map 3 lines)
    leaf equality 00db80c0: LEAFEQ PASS (232 bytes, 12 relocations, map 3 lines)
    owner link: 3 new owner objects + 3 definers: rc=0 LNK2005/LNK1169 lines=0; HEAD owner objects: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols gained 0
    moves 0 expected 0
    addresses that gain a spelling outside EXPECTED_MOVES: 0
    T3_PORT_QUEUE lines added 3
    rebuild/candidates/manual/UNMATCHED_ROWS.tsv dropped 0
    rebuild/candidates/manual/UNMATCHED_NOW.tsv dropped 0
    RESERVED marked 0
    ADV_O06_GATES_PASS
