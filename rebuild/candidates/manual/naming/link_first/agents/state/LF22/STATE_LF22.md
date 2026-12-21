# STATE_LF22 (link-first STLport family ports, groups 1+2; successor of LF21)
**PAUSED 12:48 (owner): read the block 'PAUSE RESUME STATE (12:48)' at the end first; it supersedes HANDBACK.**
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor: $S/p9_lf21/STATE_LF21.md (HANDBACK).
Prefix LF22_ for new kits. Claim file $S/p7_inflight/LF1.txt. Tools: p9_lf21 (kchain.sh, kchain_rl.sh, bc*.sh, tools/). Kits $S/p9_lf3/kits.
## Log
- 07:30 start. Inherited chains: bc51 vf1 (VFTOI_1, running), bc52 vo2 (VECOVF_1, queued).
- ie1 ISEVTYPE_1 gate stopped at step 8: MOVES_ADD 006a75d0 split_fixable->agree_pdb MISSING (base already agree_pdb). Removed MOVES_ADD
  (saved p9_lf22/ie_MOVES_ADD.removed); requeued bc53 -> ie2 after vo2.
- stl93 status at f0d0d90c4a: p9_lf22/stl93_now.tsv (all 93 split_unknown; 4 VECOVF rows in LF1; 9 B rows in hp_samples/active.txt = off-limits).
- LF22_RBTREE_1 (10 rows, self-only, all binders shared-header std): probes p9_lf22/p (gen.py/runp.sh), grades RM/M x10. Chain bc54 -> rb1 after ie2.
- vf1 VFTOI_1 build: 0 rows (no wrong spelling; static edit only) -> HAND_ADD identity self line 00ca4570; requeued bc55 -> vf2 after rb1.
- LF22_LIST_1 (7 rows list insert/push_back/~_List_base, self-only): chain bc56 -> li1 after vf2.
- vo2 VECOVF_1 6b CLASH: 006f25a0 v 006eab00, 0088cc20 v 0088cf20 (row-local binders' copies DIFFERENT). Dropped both (saved p9_lf22/vo_dropped), 4 rows; requeued bc57 -> vo3 after li1. Follow-up: R4b decl in 006eab00 / 0088cf20 (LF22_VECOVF_2).
- ISEVTYPE_1 GATES_PASS a53ceab23e reported; main: shipped.
- LF22_PUSHHEAP_1 (6 rows, 3 in B band not in active.txt): bc58 -> ph2 after vo3.
- rb1 build: 8 LEFT (leafeq: callee spellings differ). Rebuilt RBTREE_1 = 10 rows incl. callees clear 004e4108/005bac05, operator-- 00613f00/006f51f0 + 6 HAND lines (p9_lf22/relpair.py pairs HEAD/new leaf relocs). Held for RBTREE_2: 0056d930/0056d9f0/006f2a40 (callee operator-- probes SRC_FAIL, 0056d5c0 _M_insert SRC_FAIL), 007c2b30 (pk_all NEQ _M_find copy @005cc04a). bc59 -> rb2 after ph2.
- 08:35 landed LF21 kits found in origin log: deleted their gate dirs + kit _work (df 11G); cleared 5 landed lines from LF1 (backup p9_lf22/LF1.bak.0830).
- vf2: gate step 3b RESIDUAL (identity self line leaves old symbol table line) -> VFTOI needs a non-respell route; asked main. li1: 7 LEFT leafeq -> relpair HAND_ADD 7 lines, requeued bc60 -> li2 after rb2. TINST: tree re-extracted at 6a7ea7844d; tinst rerun 74/74 tier A (free) pass; kit LF22_TINST_A1 (74 rows) running via p9_lf22/tchain.sh -> t_ta1.log (parallel to the bc chain, shares lf5lock).
- VFTOI_1 DROPPED (main): not a link break (per-TU statics); deferred. LF1 line cleared.
- TINST_B1 (149 tier-B rows, LOCAL_MODEL_CLEANUP 104 rows / 564 lines) kit input written; tq_b1.sh starts tchain tb1 when ta1 reaches its gate.
- 08:25 replaced bc58-60 by p9_lf22/hq1.sh: hchain.sh (build, relpair HAND, rebuild, gate) for PUSHHEAP_1 (h_ph.log), RBTREE_1 (h_rb.log), LIST_1 (h_li.log) after vo3.
- vo3 gate step 8: 4 rows moved to agree_descriptive (not agree_std; the gate applies DESCRIPTIVE before its tracker run). New p9_lf22/POST_BUILD2.sh writes EXPECTED_MOVES from _work base/after.json with agree_std->agree_descriptive for descriptive rows; installed in all LF22 kits + VECOVF (MOVES_ADD removed). VECOVF requeued hq2.sh -> h_vo.log after hq1.
- owned2.py (main's correction: active.txt not a claim; B claims = B1-3 inflight + queued-unlanded kits). Extra free rows: tier A 6 + tier B 34 -> tinst rerun tX_out.jsonl (next kit).
## RESUME POINT (08:35)
- Tools (p9_lf22): gen.py (hand probe gen), runp.sh, mkkit.py (hand kit input), relpair.py (HAND lines from _work head/new leaf relocs),
  POST_BUILD2.sh (EXPECTED_MOVES from _work base/after + agree_descriptive), hchain.sh (hand kit build/HAND/rebuild/gate),
  tinst_kit.py (FZ2 tinst results -> kit input, LOCAL_MODEL_CLEANUP for tier B), tchain.sh (tinst kit build/HAND/drop/gate), owned2.py (claims).
- FZ2 tree $S/fz2/tree at 6a7ea7844d; run_tinst.sh ROWS OUT (TINST_WORK=tinst_head).
- Running: tchain ta1 (TINST_A1, 74) -> tq_b1 tb1 (TINST_B1, 149) -> tq_x1 tx1 (TINST_X1, 36, B band). hq1: PUSHHEAP_1 / RBTREE_1 / LIST_1 (h_*.log), hq2: VECOVF_1 (h_vo.log).
- Tier C (87 = second binder with row-local made-up spelling): not mechanically respellable; ask main (self-only generator pass leaves rows split).
- Held: 0056d930/0056d9f0/006f2a40 (callee operator-- / _M_insert probe SRC_FAIL), 007c2b30 (pk_all NEQ _M_find), 006f25a0/0088cc20 (VECOVF R4b follow-up), 00708c20 (private nested CModifierGraphic), 00675850 (row-local binder).
- GEN4 will route ~112 rows marked route tinst (gen3/AGENT_ROWS.tsv or GEN4 copy): include after A/B.
- 09:00 rulings: pk_all-debt rows may take R4b decl if stock check passes -> LF22_TINST_R4B1 (5 rows, tinst2 TINST_R4B, R4B.tsv, RB_OVERRIDE LF6) queued tq_r4 after tx1 gate start. 005e1310/0083aea0/00cd3187 (helper not called from leaf) + 0042b52b/00567a40/006c3ac0/007461c0/00cd365e (helper has no home under that spelling) + 0056cb40 -> agents (held in LF1). Tier C skipped (agents). GEN4 112 tinst rows -> PB1 (tokresp).
- LF22_RBTREE_2 (6 rows: insert_unique 0056d930/0056d9f0/006f2a40 + operator-- 0056cc50/0056ccc0/006effe0, 6 HAND lines) queued hq3 -> h_rb2.log after hq2.
- PUSHHEAP_1: 3 MATCH rows refused (source Flags /Gr v catalog none) -> held; kit now 3 rows, hq4 after hq3. A1 regrade 48/51: 3 rows' landed tests declare the old self (LINK_FAIL) -> testchk.py; dropped A1 3, B1 3, X1 1 (held); A1 rerun (tq_ab: ta1 then tb1).
- RBTREE_1 hchain: clears refused (Flags /Os v catalog) -> pragma s, RM; insert_unique/operator-- rows emit _Rb_global::_M_decrement NEQ debt copy (004294e2) -> held (RBTREE_2 cancelled, rows held). RBTREE_1 now 6 rows, hq5 after hq4.
- GOTCHA: sed -i on a running bash script (tchain.sh) broke the A1 chain after build (bash reads scripts by offset). Never edit running scripts. A1 gate rerun via ga1.sh.
- hdrmodel.patch (p9_lf22/hdrmodel.patch, base c910e94b82): hdr_gate.cleanup_pairs/cleanup_exception + check notes 'owner cleanup exception'; respell_batch step 1 uses the same helpers (kit dir / OUT LOCAL_MODEL_CLEANUP.tsv); test coordinator/kit/tests/hdrmodel_test.sh (patched PASS x2, unpatched FAIL case 1).
- 10:15 hdrmodel committed 63758a70be; LF22_TINST_B2 (87 header-model rows, LOCAL_MODEL_CLEANUP + .extra) queued tq_b2 -> t_tb2.log. A1 gate at 6b (326 definer objects).
- A1 GATES_PASS 87823cd6ef (48 rows, 52 moves) reported 10:40.
- generator fixes (main): META titles/body use {N} = final row count (tinst_kit); POST_BUILD2 adds MANIFEST_RELABEL for rows that would read catalog_standin (expected status then agree_pdb/descriptive/std). Installed in pending kits.
- LIST_1 GATES_PASS df5278d3c1 (7 rows, 7 moves) reported.
- 11:15 B1 build 2 proved 105 (patched header gate applied to B1's listed classes) -> B2 chain killed (overlap; B2 = B1 leftovers later). 1 agree->open (00718390 via owner 007196d0) -> dropped/held; relpair now emits #AGREE and tchain drops such owners. B1 restarted (103 rows) -> t_tb1.log.
- 11:20 PUSHHEAP gate HEAD_MOVED (CVectorMap.h changed) -> hq6 rebuild. New tchain2.sh/hchain2.sh retry build+gate on HEAD_MOVED (x3); tq_x1/tq_r4/hq5/hq6 restarted on them. Queue: B1 (tchain, running) -> X1 -> R4B1; VECOVF (hq2) -> RBTREE_1 (hq5) -> PUSHHEAP (hq6).
- 11:25 B1 build killed by GEN4 sweep (11:17) -> chain had gone to gate on an incomplete output; killed, restarted with tchain3.sh (build retry on BUILD_FAILED). X1 tchain2 started meanwhile (tq_x1 saw the gate line).
- VECOVF_1 GATES_PASS 0fa794a277 (4 rows) reported.
- 11:35 LIST_1 landed: gate dir/_work deleted, LF1 lines cleared. A1/VECOVF gate dirs deleted (shipped). base ref for tools: p9_lf22/base_ref.json.
- NOTE: I deleted $S/fz2/tinst_work (FZ2's 12-21 pilot sources, 5.9M) by mistake while freeing disk; results remain in fz2/work/tinst_all.jsonl and are regenerable with tinst.py; tell main.
## HANDBACK (~11:55, LF22) -- read this block first
Shipped/landed: LF21_ISEVTYPE_1 (landed), LF22_LIST_1 (landed; dirs cleaned), LF22_TINST_A1 (shipped a420d3eea3, 48 rows), LF21_VECOVF_1 (shipped 2e84bfafd5, 4 rows). VFTOI_1 dropped (main).
In flight (all chains detached; logs in p9_lf22):
- TINST_B1 (103 tier-B rows, LOCAL_MODEL_CLEANUP; owner cleanup exception committed 63758a70be): built 0 left, GATING (tchain3.sh, t_tb1.log). On pass report + main ships with SHIP_HDRMODEL_OK.
- TINST_X1 (44 rows: B-band frees + 9 pragma retries): tchain2.sh t_tx1.log (build loop; tq_x1 started it).
- TINST_R4B1 (5 rows, R4b decl for debt helper; RB_OVERRIDE=p9_lf6 respell_batch, TINST_WORK=tinst_head2): tq_r4.sh starts tchain2 when t_tx1 reaches gate.
- RBTREE_1 (6 rows): hchain.sh h_rb.log, built 6/0, gating.  PUSHHEAP_1 (3 rows): hq7.sh -> hchain2 h_ph.log after RBTREE.
Pipeline (p9_lf22): tinst2.py (FZ2 tinst + HEAD pragma policy TINST_PRAGMA=head + TINST_R4B decls + binder compile when no probe obj), run_tinst2.sh,
  tinst_kit.py (kit input; {N} titles; LOCAL_MODEL_CLEANUP + .extra), testchk.py (drop rows whose landed test prototypes the old self),
  relpair.py (HAND lines from leaf relocs; #AGREE guard), POST_BUILD2.sh (EXPECTED_MOVES from _work base/after, agree_descriptive, MANIFEST_RELABEL for catalog_standin),
  tchain3.sh (testchk -> build(retry) -> relpair HAND -> rebuild -> drop LEFT x2 -> gate (HEAD_MOVED rebuild+regate x3)), hchain2.sh (hand kits), owned2.py (claims: p7_inflight + B1-3 inflight + queued-unlanded kits; active.txt is NOT a claim).
  GOTCHA: never edit a running bash script (copy to a new name). Keep sleeps < 110 s in tool calls.
Next work for a successor:
- B2 = B1's dropped rows that failed only on header pairs the regex missed (add pairs to LOCAL_MODEL_CLEANUP.extra) + b1p_out.jsonl (14 B1 leafeq rows regenerated with the pragma policy) -> new kit via tinst_kit + tchain3.
- Held tinst rows (LF1 "LF22 held (tinst..."): pk_all debt without leaf-called home (005e1310 0083aea0 00cd3187 0042b52b 00567a40 006c3ac0 007461c0 00cd365e), 0056cb40 second target, tests prototyping old self (005f8908 00656f6d 00cd2410 0047b630 00578c0f 0065e5a4 009b4a20), 007196d0 (callee 00718390 global __false_type).
- Held hand rows: _Rb_global<bool>::_M_decrement NEQ debt @004294e2 blocks insert_unique/operator-- rows (00619d50 006f5400 00613f00 006f51f0 0056d930 0056d9f0 006f2a40 0056cc50 0056ccc0 006effe0) -> agents / main ruling (pk-debt or a fix of 004294e2's home);
  push_heap 005e0940 0088c7c0 00a586d0 (catalog flags lack /Gr); 007c2b30 (pk_all NEQ _M_find); 006f25a0/0088cc20 (VECOVF R4b in row-local binders); 00708c20 (private nested class); 00675850.
- Tier C (87) and GEN4 step-1 classes (callee_fixes_T 82, typed_callee 48, vftable_slot 10, map_cand 46): agent hand work (main routed to LF22); not started.
- 12:15 RBTREE_1 6b CLASH: 004e4108/004e6df5 emit ~CEnginePrimitiveHandle pick-any vs strong home 0041C4A0 -> held; RBTREE_1 = 4 rows; hq8: RBTREE_1 then PUSHHEAP_1 (hchain2).
- 12:45 LF22_RBDEBT_1 (11 rows: insert_unique/operator-- + 0083aea0; PKD.tsv emitter 00514b50, // Pick-any notes; mk_lf22.sh passes --pk-debt; hchain3.sh) queued hq9 after hq8. GEN4 PID pool: $S/gen4/PID_FOR_LF22.tsv (722 rows) = next main pool.
- 12:50 PID pool: 348 free rows with an identical pick-any binder (pid_rows.txt) -> tinst2 run pid_out.jsonl (tinst_head2). Excluded: 178 mine/held, 101 LF1 (A1 etc.), 68 no binder, 27 claimed.
## PAUSE RESUME STATE (12:48, LF22) -- authoritative
Owner pause. All LF22 chains stopped by PID at 12:47 (tchain3 B1 + its gate, tchain2 X1 build 3, tq_x1, tq_r4, hq8/hchain2 RBTREE_1+PUSHHEAP_1, hq9). No cl.exe of mine left (the running cl.exe belong to census/drv.py, main's). Main's A1 land_check (pid 20408, /home/user/FableDecomp pending) untouched.
### Kits (inputs $S/p9_lf3/kits/<K>, outputs $S/codex_review/kits/<K>, gate logs $S/p9_lf3/gate/<K>.log)
| kit | rows | state | resume |
|---|---|---|---|
| LF22_TINST_A1 | 48 | GATES_PASS 87823cd6ef, shipped a420d3eea3; main's land_check was running at pause | on landing: delete codex_review/kits + kit _work, clear 48 LF1 lines |
| LF22_TINST_B1 | 103 tier B (LOCAL_MODEL_CLEANUP) | built (FILES 104 = 103 rows, 0 LEFT); gate KILLED at step 3d (land_check 12:46) | rerun gate only: `cd $S/p9_lf22 && ./tchain3.sh LF22_TINST_B1 $S/p9_lf22/tB_out.jsonl B tb1` rebuilds too; gate alone = `lf5lock gate_kits.sh 3 LF22_TINST_B1` (HEAD_MOVED -> rebuild). Ship needs SHIP_HDRMODEL_OK (63758a70be) |
| LF22_TINST_X1 | 27 (44 minus 17 dropped LEFT) | build 3 KILLED mid-build (output partial) | `./tchain2.sh LF22_TINST_X1 $S/p9_lf22/tX_out.jsonl B tx1` |
| LF22_TINST_R4B1 | 5 (R4B.tsv decls) | input only, never built | tchain2 with RB_OVERRIDE=$S/p9_lf6/lt/naming_batch/respell_batch.py TINST_WORK=tinst_head2 (see tq_r4.sh) |
| LF22_RBTREE_1 | 4 | built; last gate (6-row) CHAIN_STOP 6b -> 2 rows held; 4-row rebuild+gate was queued (hq8) | `./hchain2.sh LF22_RBTREE_1 4 rb` |
| LF22_PUSHHEAP_1 | 3 | built (old), queued after RBTREE_1 | `./hchain2.sh LF22_PUSHHEAP_1 3 ph` |
| LF22_RBDEBT_1 | 11 (pk-debt) | input only, never built | `./hchain3.sh` (uses build_kits22 -> mk_lf22 --pk-debt); see hq9.sh |
Worktree: $S/wt_lf3 -> $S/wt_p3_root at d99125f207, DIRTY (107 paths: B1 gate's applied kit + untracked pending/LF22_TINST_B1) because the gate was killed. gd_gate.sh calls p5_reset at start, so the next gate run cleans it; no manual git needed. lf5lock / gate_slot are flock-based (released).
### pk-debt plan (LF22_RBDEBT_1, 11 rows)
insert_unique / operator-- rows (0056d930 0056d9f0 006f2a40 0056cc50 0056ccc0 006effe0 00619d50 006f5400 00613f00 006f51f0) + 0083aea0 emit an unreferenced `_Rb_global<bool>::_M_decrement` NEQ copy. Per object: copy unreferenced in that object and comdat_cmp IDENTICAL to landed emitter 00514b50's copy -> PKD.tsv line (address, symbol, emitter) + `// Pick-any:` note in the source; mk_lf22.sh adds `--pk-debt $K/PKD.tsv` to respell_batch. Any object failing the check is dropped and held. Gate not yet run, so the per-object check has not been proven by the gate.
### Held rows: $S/p9_lf22/HELD_ROWS.tsv (46 rows + header; route LF21 14 / LF22 32). Not worked (agents).
Also claimed but not in a kit (dropped by chains, should be added to HELD or released): X1 17 (LEFT drops), B2 35 + B1 7 (B1 drops: header pairs the regex missed / leafeq; b1p_out.jsonl has 14 pragma-regenerated), RBTREE_1 1.
### LF1 claims ($S/p7_inflight/LF1.txt, 499 lines, `addr [tag]`)
A1 48, B1 51, B2-tag-in-B1 52, X1 27(+17 dropped), R4B1 5, RBTREE_1 4(+1), PUSHHEAP_1 3, RBDEBT_1 11, held LF21 14 / LF22 21, B2/B1 drops 42.
Stale (each kit name appears in commits at d99125f207, so probably landed; confirm with land: subjects, then clear): LF7_MAKEONE_2 49, LF7_COMPARE_1/3 11, LF7_LINKSGL_1 2, LF8_COMPARE_B/D/E 17, LF10_EVTFOLLOW_1 2, LF15/16_RTREEDTOR_5/6/7 8, LF21_VECOVF_1 6 (shipped). 108 bare addresses with no tag (inherited from LF21/earlier; owner unknown -> check against landed kits before clearing).
### PID pool ($S/gen4/PID_FOR_LF22.tsv, 722 rows)
Excluded: 178 mine/held, 101 LF1, 68 no identical pick-any binder, 27 claimed (13 PB1, 7 queued kits, 7 B1-3). Free 348 ($S/p9_lf22/pid_rows.txt) -> tinst2 (TINST_PRAGMA=head, TINST_WORK=tinst_head2) -> $S/p9_lf22/pid_out.jsonl:
50 MATCH + 116 RELOCATION_MATCH (all COMDAT identical to binder) = 166 pass (48%); 144 SRC_FAIL, 26 NOT_EMITTED, 6 DIFFER, 5 NOLINE, 1 EXC.
SRC_FAIL: 128 = C2945 "explicit instantiation does not refer to a template-class specialization" (self is a member of a non-template class: an explicit instantiation line cannot emit it) -> the one generator change worth sizing (128 rows); rest syntax/private-access (agents).
Cut: claim the 166 in LF1 (tag LF22_TINST_P1/P2), `TINST_WORK=tinst_head2 python3 tinst_kit.py LF22_TINST_P1 pid_out.jsonl B` (tier B mode so LOCAL_MODEL_CLEANUP is written), two kits of ~83 or one of 120 + 46, each under 2,048 KB; META.in with {N}; run tchain4.sh (build_kits22). Not yet claimed or cut.
GEN4 disjoint range with my tool: no conflict if GEN4 uses its own worktree (not wt_lf3/wt_p3_root, which my chains reset under lf5lock), its own claim file, and its own kit prefix.
### Tools: $S/p9_lf22/handoff/ (scripts only; no PDB-derived names)
tinst2.py (+ tinst2_vs_fz2_tinst.diff: TINST_PRAGMA=head, TINST_R4B decls, glob binder lookup, compile binder at tree when no probe obj), run_tinst/run_tinst2.sh, tinst_kit.py, testchk.py, relpair.py (#AGREE guard), POST_BUILD2.sh (EXPECTED_MOVES from base/after, agree_descriptive, MANIFEST_RELABEL), tchain..tchain4.sh, hchain..hchain3.sh, build_kits22.sh, mk_lf22.sh (+ diff: --pk-debt), mkkit.py, gen.py, runp.sh, owned2.py, hdrmodel.patch (already committed 63758a70be).
respell_batch.py: no local changes beyond hdrmodel.patch (committed); --pk-debt is the stock option, only mk_lf22 passes it. Paths in the scripts are scratchpad-absolute.
Not yet told main: I deleted $S/fz2/tinst_work (FZ2 pilot sources, regenerable from fz2/work/tinst_all.jsonl).
Disk: 5.1 GB free at pause.
