# runs/standbase -- gates (agent BEH, round five; worktree 952d7a7a01 for compiles, repo HEAD for orig/ and head/payload.json)

| gate | HEAD | new |
|---|---|---|
| vland --recheck-landed non-strict (evidence/grade_head_ns.txt, grade_new_ns.txt) | 23 RELOCATION_MATCH PASS, 85 WARN | 23 RELOCATION_MATCH PASS, 85 WARN |
| vland strict headers + leaf (grade_new_st.txt) | HEADER_POLICY (row-local models; round four's head_st) | 23 HEADER_POLICY, the same warnings |
| rename gate (tools/rengate.py + objmap.py; RENAME_MAP.tsv) | - | 23 MAP_EQUAL under the one rename `??0CModeStandBase@@QAE@PAVCThing@@@Z` -> `@AAV...` |
| pk_all --leaf (pk_head.tsv / pk_new.tsv) | 0x0096DD10: one NEQ (CAnimFilterOfGroup ctor), leaf n / reach n | identical per row |
| old-spelling census | - | full (round four, 111 rows): the PAV spelling's only emitter outside this run is 0x00740340 (runs/modeunits) |
| land_check pre | - | see $A/lc/standbase.out (copied to evidence/land_check_pre.txt) |

Not run: name_gate (it writes under the shared `$S/wine/ng`, outside BEH's workspace), the definer link and the tracker dry run (both need
a shadow repo with the run applied; land_check post does that); EXPECTED_MOVES.tsv is written for it.
