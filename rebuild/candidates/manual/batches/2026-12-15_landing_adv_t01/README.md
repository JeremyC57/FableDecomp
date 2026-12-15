# Landing adv_t01 (2026-12-15): advisor work, kit t01

Prepared and gated by the agent (`pending/2026-12-15_advisor_work/t01/`, copied here as AGENT_README.md). Landed by the coordinator
(account A) with `coordinator/c32/land_followon.sh`, which runs that folder's `land_check.sh` in the shared tree. Its output is `land_check.log`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

    base bd6c9af5358b7865e7988a15a5f3eef7913bde4b; table sha1 as measured
    proof: 3281 adds, 3028 witnesses proven from the cache; 58623 catalog rows read; RELOC_CONFLICT warnings 771 before, 771 after, gained 0 (expected 0), lost 0
    descriptive_check: 2586 lines, 508 FAIL
    fidelity: 3031 sample rows recompiled; 0 differ from the census cache
    {'add': 3281} misses 0
    multi-target before 20 after 20 new []
    sample objects: 123; pk_all lines 732; vtgate2 objects 39
    delta PK_DELTA.tsv: 14 lines, expected 14: same
    delta VT_DELTA.tsv: 0 lines, expected 0: same
    descriptive_check: 2586 lines, 657 FAIL
    delta DESCRIPTIVE_DELTA.tsv: 167 lines, expected 167: same
    multi-target 20 -> 20 (expected 20; fin.sh then needs MULTI=20)
    tracker: moves 2187 expected 2187; spelling-count changes 474 expected 474; mismatches 0
    T01_GATES_PASS
