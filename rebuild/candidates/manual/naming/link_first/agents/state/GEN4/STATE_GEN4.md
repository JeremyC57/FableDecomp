# STATE_GEN4 (2026-12-21, paused by the owner at 12:45) — RESUME POINT
GEN4 = generated-names lane (successor of GEN3). All builds and gates stopped by PID; both worktrees clean; nothing running.

## Kits
| kit | rows | tracker moves | state |
|---|---:|---:|---|
| GEN_SO_P1 | 53 self-only | 0 (link-fix only) | GATES_PASS, shipped df873d4ad6 (queued) |
| GEN_B04 | 180 game stand-ins | 180 standin->generated_linkonly | GATES_PASS, shipped cec6a23ffc |
| GEN_V02 | 76 vendor | 73 | GATES_PASS, shipped 5d3aa64a0d |
| GEN_V01 | 199 vendor | 198 | GATES_PASS, shipped 919f848454 |
| GEN_SO_2 | 16 self-only (PB1 hand-back + vendor) | 0 | GATES_PASS, shipped 171932b45f |
| GEN_B05 | 24 game (7 + 18 anon-namespace RTTI rows minus 1 SO overlap) | 24 | BUILT at 2299a9b225 (kit $S/codex_review/kits/GEN_B05), gate STOPPED at step 6b by the pause: re-gate (`bash $S/gen4/gate_kit.sh GEN_B05` with W=wt_gen1, or rebuild at HEAD) |
| GEN_G01 | 332 deleting destructors (EXTRA_RULES 443fa539d0: 192 no-reference + 140 RTTI-less-table rows) | expect < 332 (rows with a real class token are held, e.g. 112 CLandscapeBackgroundPatch param rows) | PLANNED; build stopped in pre-proof. Rebuild: `GEN4_WT=$S/wt_gen4 GEN_DTOR_SHAPE=$S/gen4/G_SHAPE.tsv CAND=$S/gen4/CANDIDATES_ALL4.tsv CLASSES=$S/gen4/CLASSES_ALL_t2.tsv GEN_CLASSIFIED_AT="87823cd6ef, census refresh 39" ./build_kit.sh GEN_G01 rows_G01.txt`. One kit (families span both pools); split along families if > 2,048 KB. |
Each shipped kit's README / EXPECTED_MOVES / FILES are in $S/codex_review/kits/<kit>. B-band rows used: B04 128, SO_P1 5 (main logged 133, 0fa794a277); V01/V02/SO_2/B05 0.
Drift caution: B04/V01/V02 were built at their own bases while the others were queued; a side-effect move mismatch at landing is fixed by main in EXPECTED_MOVES.

## Pools (counts at census 39, 87823cd6ef)
- dtor-shape G01: 332 rows (G_SHAPE.tsv; all ScalarDeletingDestructor by body shape; ROW_NOTES lines written). 118 pool-2 rows whose table class is named -> AGENT_ROWS "dtor_named_vtable (agents)".
- split_fixable token respell (main's next step 1): 49 candidates (U bucket, one caller spelling, same shape: g1 20, g2 27, g3 2), PB1 measured ~40 % -> ~20 rows. Wait for PB1's hand-back state (p7_inflight/PB1.txt, its STATE); PB1 tools $S/p9_pb1/tools/gen_tok.py, tokresp_pb1.py (code-line-only rename + line-1 header).
- binder probe re-run (step 2): 56 split_fixable rows with no FZ2 probe (g1 7, g2 34, g3 15); FZ2 tools $S/fz2/tools/build_some.py, analyze.py, coff.py need a tree (`git archive` of rebuild/{src,include,sdk,oracles,manifest} + tools, ~581 MB; disk ~6 GB free, floor 4 GB).
- SID/SDF --decl dry run (step 3, prove-only, no build): 123 split_fixable rows (g1 1, g2 122) + split_unknown ones; tool respell_batch.py --decl DECL.tsv -> pipeline5/pl_decledit.py, decl_check.py; report pass rate and the R4b census-binding check.
- PID_FOR_LF22.tsv: 722 PID rows (g1 15 fixable / 207 unknown, g2 100 / 400), passed to LF22 (it owns tinst).
- Left stand-ins after my kits (1,041 in g1-3): 450 deleting dtors (G01 takes up to 332, 118 agents), 154 real_name_possible, 95 main_hold, 81 not tier-B, 60 PDB/RTTI/class evidence, 42 callee fixes T, 22 map, 19 other lanes, 106 AGENT_ROWS, 31 ctor/dtor class-rename held.
- Self-only: so_cands at census 39 gave 123 candidates; all ready rows kitted (SO_P1 + SO_2). 37 special-member selves held; 213 routed to agents (112 tinst -> PB1 tokresp lane).
- Vendor: GameCODA SDK check done (vendor/coda_log/unlinked_matches.tsv: 4 tiny ambiguous lib matches; strings none; RTTI none). DirectShow 6 COM stubs -> AGENT_ROWS dshow_vtable; vorbis 6 generated (C-only source). Sources: $S/thirdparty/gen4_{vorbis,ogg,strmbase} (data only).

## Tools ($S/gen4/tools; copies without PDB-derived data in $S/gen4/handoff/ for main to commit)
- gen_kit2.py (from GEN3) + GEN4 changes: CAND env (candidate table); GEN_SELF_ONLY=1 self-only mode (HEAD census re-check so_check via cidx.py, note "callers resolve through the alias table", basis generated:link-only:self-only, side moves of other definers, own README); GEN_DTOR_SHAPE=<table> dtor-shape mode (class G allowed, stem by body shape, basis generated:link-only:dtor-shape, real-class-token hold via REALCLS, last-definer keep for bound families); anon-namespace RTTI class stripped from stems (?A0x..::C -> C); Q-note "No exe reference" only for UNREFERENCED rows.
- build_kit.sh (GEN4): env gen4, CLASSES / CAND / GEN4_WT, ownership = owned.py + rows of my other unlanded GEN kits (skips GEN_PILOT_1); gate_kit.sh uses $W.
- env.sh: GEN=$S/gen4, STEMS=$S/gen4/FAMILY_STEMS2.tsv, pause files without hp_samples/active.txt, + B_CLAIMS.txt; GEN4_WT selects the worktree.
- owned.py (B claims via b_claims.py: B state B1-B3 + queued-not-landed B kits; AGENT_ROWS / HELD_CONFLICT / EXCLUDE_LF21 from gen4).
- candidates4.py (gen1 candidates.py: no B_LIST / hp exclusion, vendor -> CANDIDATES_VENDOR, weak hint pdb_order kept as note), so_cands.py, so_agent_rows.py, merge_agent.py, gen_ready.py, cidx.py, gtable.py (Q3 vtable table), g_tables.py (pool 2 per-vtable namer check), vendor_coda.py, vendor_strings.py.
- refresh.sh: whole candidate refresh at HEAD (tracker, index x2 maps, evidence x2, so_cands, candidates4, chains c4/v4/so). run_chain.sh WORKDIR TDIR CAND: step 1 chain (IDX=gen4/idx_new, SYMMAP=$MAP).
- Stem tables: FAMILY_STEMS2.tsv = GEN3's + 4 GEN4 blocks approved by main 2026-12-21 (STEMS_NEW_GEN4_game 26, _vendor 58, _so_vendor 11, _pb1back 11).
- Scratch-only data (PDB-derived names inside, not for the repo): ROW_NOTES.tsv (weak hints, PB1 rejected proposals, SDK / dtor notes), AGENT_ROWS.tsv (516 rows, read by LF22 / PB1), CANDIDATES*.tsv, EVIDENCE_*.tsv, idx/, idx_new/, so/, c4/, v4/.

## Worktrees
- $S/wt_gen1: linked worktree, clean, detached at 2299a9b225.
- $S/wt_gen4: `git clone --shared` of wt_gen1 (alternates -> /home/user/FableDecomp/.git/objects; origin = GitHub), clean at d99125f207, 4.1 GB. Delete it when the lane closes (`rm -rf $S/wt_gen4`).

## Claims
$S/p7_inflight/GEN1.txt = 880 lines: rows of SO_P1, B04, V01, V02, SO_2 (shipped, unlanded), B05 (built) and G01 (planned). Drop each kit's rows when it lands (or when G01 / B05 are abandoned). Previous content saved as gen4/GEN1.before_pause.txt.

## Link probe
Run once after B04 / V01 / V02 / SO_P1 / B05 / SO_2 land and a census refresh is FINAL_OK (main decides; $S/lb1/BRIEF.md task D, TASK_A.md). Not started.

## Lessons
- Stop only PIDs whose parent chain is your own build_kit.sh (GEN4 once killed LF22's respell_batch by pattern).
- A candidate list built before another of your kits exists can overlap it: build_kit.sh now checks your unlanded kits.
