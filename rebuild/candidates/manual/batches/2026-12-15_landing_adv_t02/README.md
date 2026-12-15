# Landing adv_t02 (2026-12-15): advisor work, kit t02

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/t02/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    base 9ed0ee726ce63fe98c3eddc04fe52966a067eaf1; table sha1 as measured
    proof: 558 adds, 554 witnesses proven from the cache; 58624 catalog rows read; RELOC_CONFLICT warnings 766 before, 768 after, gained 2 (expected 2), lost 0
    descriptive_check: 2594 lines, 658 FAIL
    fidelity: 632 sample rows recompiled; 0 differ from the census cache
    linkage: 61 lines read from fresh witness objects; 0 differ
    {'add': 558} misses 0
    multi-target before 20 after 45 new ['??1A@@QAE@XZ', '??1B@@QAE@XZ', '??1CVtable_012b9584@@UAE@XZ', '??_7CCreaturePointer@@6B@', '??_7CFileVisitor@@6B@', '??_7CIntelligentPointerConstCreature@@6B@', '??_7CIntelligentPointerConstThing@@6B@', '??_7CIntelligentPointerTarget@@6B@', '??_7CIntelligentPointerThing@@6B@', '??_7CSpawnedFuncPhase3@@6B@']
    sample objects: 174; pk_all lines 858; vtgate2 objects 80
    delta PK_DELTA.tsv: 0 lines, expected 0: same
    delta VT_DELTA.tsv: 0 lines, expected 0: same
    descriptive_check: 2594 lines, 667 FAIL
    delta DESCRIPTIVE_DELTA.tsv: 11 lines, expected 11: same
    multi-target 20 -> 45 (expected 45; fin.sh then needs MULTI=45)
    tracker: moves 406 expected 406; spelling-count changes 36 expected 36; mismatches 0
    T02_GATES_PASS
