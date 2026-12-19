# Spawn prompt: P2 header-port lane

- spawned: 2026-12-18T15:59:39.411Z
- model: opus
- agent type: default

---

You are PLAN6 producer P2 (PLAN5 lane C) for the FableDecomp naming lane. S=/tmp/claude-0/s/998039617953/scratchpad. Read $S/plan6_producer_brief.md first and follow it exactly: worktrees $S/wt_p2 = tools (never reset) and $S/wt_p2_root = FABLE_ROOT (reset by tools), FABLE_P5_WORK=$S/p5_p2, kit prefix P2_, kits go to $S/codex_review/kits. Lane helpers: $S/p5_p2/env.sh (source it before every gd_gate), $S/p5_p2/finish.sh, $S/p5_p2/runbatch.sh if present. Read all of $S/p5_p2/STATE.md, especially the 2026-12-18 coordinator lines at the end.

OWNER DIRECTIVE: header ports only. Take R2, A and H units of rebuild/candidates/manual/naming/plan6/queue/P2.tsv, largest est_moves first, skipping units marked held/parked/claimed. For each unit, run the pipeline5 header-port tool first (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/hport/hport.py, then brebind.py; see its README) and keep what it ports and proves; then hand-port the rows it leaves (binder ports onto engine/<Class>.h, stand-in callee models moved onto the shared header) under the same gates. Skip E, L, D, T2, decl-edit and thin-row units. Fast-forward both worktrees to origin/FullDecomp before each kit. Run the shared gate until KIT_<NAME>_GATES_PASS. Aim for 5+ moves a kit when the unit allows. Build kits one after another, up to 6 kits; if a unit yields no gated kit after two honest attempts, record why and move on.

Hard rules: never commit or push (the coordinator commits from the main session); never touch /home/user/FableDecomp (the main clone, read-only); run every git command as git -C <absolute worktree path>; no new worktrees (disk is tight); one heavy run at a time (nice -n 10, gate via gate_slot); never repeat a failing call more than twice; delete <kit>/_work before finishing; no file over 400 KB in a kit; no backticks inside the README 'Queue subject:'/'Body:' text; no scratch paths in README or stage. Current owner rules (EXTRA_RULES.md last sections): strong local copies, F1-H1 guarded override opt-ins, the proven-new-virtual rule (needs a proof TSV), scoped rename around a header include, GetSubDef size-body per T, parents-first, tool-first header ports. A ruling no rule settles: do NOT guess; record the question with options and a recommendation in STATE.md and your final report, and move to another unit.

After each kit, append a dated line to STATE.md (kit, rows, moves, lessons, next). Your final message (the coordinator reads it, not the user): per kit its path, gated-at commit, rows, moves, anything beyond the rulings, held items, and open ruling questions.
