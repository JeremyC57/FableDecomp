# STATE_GEN1 (2026-12-21)
RESUME POINT: pilot GEN_PILOT_1 built and gated (KIT_GEN_PILOT_1_GATES_PASS at eda20beeb4), handed to main. Next (main's call): the 43 respell-only
map names (MAP_NAMES.tsv tool_ok=yes, fix_kind respell only) as the next tool batch; then more generated kits from CANDIDATES.tsv (834 rows: 832 R9 + 2 R8b; 79 R9 families).
- Worktree $S/wt_gen1 (detached, clean). Env $S/gen1/env.sh. In-flight $S/p7_inflight/GEN1.txt = the 20 pilot rows (clear when it lands).
- Tools ($S/gen1/tools): build_index.py / evidence.py (RP1, SYMMAP env), candidates.py, map_names.py, shapes.py, stems.py, probe.py, gen_lib.py,
  gen_kit.py (KIT ROWS.txt; GEN_PRE_ONLY=1 for the pre-proof only), check_class_rename.py, hpcheck.py.
- Rebuild inputs: idx_old (map 7eefa5473e) and idx_new (map d1bddab846 fixed) -> EVIDENCE_OLDMAP / EVIDENCE_NEWMAP; candidates = intersection of
  both maps' runs (evidence in either map excludes). FAMILY_STEMS.tsv approved by main (draft1 kept as FAMILY_STEMS.draft1.tsv).
- Gate: copy kit into $W/rebuild/candidates/manual/pending/<KIT> on a clean tree, run gen1/gate_pilot.sh (gate_slot), then git checkout -- . and rm the pending copy.
- Never build index/evidence while a gate runs in wt_gen1 (the gate applies the kit to the tree: rows read as stale).
- Blocker: 81 CTCCarryable_OnKill candidates wait for a census refresh of stale rows 0x00566BA0 / 0x0079F070 (land_check 3b text census).
