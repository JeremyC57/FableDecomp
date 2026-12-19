# STATE_LF3 (link-first producer LF3, group 1 collisions >= 0x00900000)
2026-12-19 start. Clone $W=wt_lf3 (standalone clone; history incomplete below some old commit: gc disabled, gc.log removed;
FABLE_SCRATCH_OK=1 appended to p9_lf3.env so the p5 guard accepts this private clone).
- List: g1_lf3.tsv (1,800). Rebuilt at head by tools/openlist.py -> open.tsv (self = landed Leaf else probe self; state open = spelling
  defined at >1 landed address). Fresh tracker: ns/NAMES.tsv.
- egor/fablewin_pdb_names col 1 = PDB build address, NOT retail: use only for membership + order. Placement from MAP (g1_evid/proven.tsv),
  ref_binder_pdb.tsv, caller bindings, Ego_r order.
- Tools: tools/{mkproot.sh (proot from $W), try.sh, dup.sh, openlist.py, mk_lf3.sh, run_kits.sh, finish_lf3.py, post_gate.sh}.
- Holds by ruling: ??_G rows (route-closed); LIB-tier rows (strmbase CUnknown/CAMEvent/CBaseList/CBaseFilter, @ilog2@4) -> report to main.
## Kits (kit dirs $S/p9_lf3/kits/<KIT>; run: cd $S/p9_lf3; bash tools/run_kits.sh KIT...; gate log gate/<KIT>.log)
Status legend: READY = src probed + KIT/META/HDRS written; GATING; PASSED (sent to main); LANDED.
- LF3_DATABANK_1: LANDED 783a93ab42.
  + callers 009e2ba0 009e2c10 respelt to PeekFontInfo. Output kits/LF3_DATABANK_1/gate2.out.
- LF3_DATABANK_2: DROPPED (main: option a, Codex keeps 00a5f0a0 00a635d0 as CODEX C11). Kit kept in kits/LF3_DATABANK_2 in case Codex hands back.
- LF3_GEVENT_1 PASSED (sent), base 41f2f02db0.
- LF3_MESHLIST_1 PASSED (sent to main), base 7db9e36a24.
- LF3_MESHVOL_1 READY (00a2e700 00a2e730; hdr C3DMeshVolume CContainmentVolume). Callees 00a75340/00a754a0 left (group 4).
- LF3_DELDATA_1 rebuilt with 6 rows (0098ba10 00a110d0 00acf440 held: caller units emit DIFFERENT pick-any copies; kits/HELD_DELDATA_clash). RELABEL.tsv for catalog stand-ins.
- LF3_DEFVAL_1 PASSED (sent to main), base 99dab91445.
- LF3_MISC_1 rebuild: added caller lines for 00b948e0/00b91980 (owner 00b94a30) after OBJEQ_RENAME fail. RELABEL.tsv.
- LF3_RENDER_1 HELD for Codex (callee 00b9d650 CODEX; same as MESHVOL ruling). kits/LF3_RENDER_1 + HELD_RENDER_codex.
All the above are in $INFLIGHT ($S/p7_inflight/LF3.txt); clear each kit's lines after it is handed back.
## Next candidates (not started)
STL/CArray dtors 0090b7d0 00936910 009c6730 009c67d0 00a16cb0 00cd319b 00cd3c8b 00f25ce0 00af78d0 00a73ae0 00af7210;
others 00b840a0 00b8ebc0 00a155c0 00a44610 00f36c90 00b31fe0/00b31ff0/00b32000. Skipped: 00bddd50 (nested CQuadTreeElement), 00cd3ef0 (ICF, two binders).
## To report to main
LIB-tier holds; ??_G holds; env FABLE_SCRATCH_OK change; clone incomplete history (gc off).
- main 2026-12-19: DATABANK_1 committed+queued (wait for landed notice before DATABANK_2). Final report must LIST strmbase LIB-tier addresses (CUnknown/CAMEvent/CBaseList/CBaseFilter, @ilog2@4).
- main: 00e1e850 (?Hook@T -> CTraderToEscort::OnPredicateFail) is MC2's (MC2_ET_1); skip it; count cleared when MC2_ET_1 lands.
- W fast-forwarded to 783a93ab42; runB.out = DATABANK_2 GEVENT MESHLIST MESHVOL DELDATA DEFVAL MISC RENDER LIST_1 (runA killed before GEVENT build started).
- RENDER_1 cut to 00b31ff0 only: 00b31fe0/00b32000 are CODEX in plan5/RESERVED.tsv (rebuild/candidates/manual/naming/plan5). Work kept in kits/HELD_RENDER_codex for Codex. codex_addrs.txt = all CODEX addresses; filter every candidate against it.
- MESHVOL_1 HELD for Codex (main option a). Kit kept in kits/LF3_MESHVOL_1.
- tools/mk_lf3.sh appends kits/<KIT>/RELABEL.tsv into OUT/MANIFEST_RELABEL.tsv. tools/regate.sh re-gates without rebuild.
- LIST_1 in runB gate. Next queued: runC = DELDATA_1 MISC_1 after runB + regate GEVENT.
- DeleteData clash rows: same T, held with residue (kits/HELD_DELDATA_clash/RESIDUE.tsv); asked main whether to kit caller-unit fixes.
- LF3_DDFIX_1 READY (main approved): DeleteData 00a110d0 00acf440 + caller retypes 00a2e9a0 (CContainmentVolume.h) 00acd5a0 (chunk headers); copies EQ, symbols unchanged. 0098ba10 held (RESIDUE.tsv: CShaderResource header 8/0x3c bytes + private AAE ctor vs landed QAE).
- LF3_VEC_1 READY: 00af78d0 vector<CArray<long>> dtor (FableWin), RELABEL.
- Queue: runB (LIST_1 gate) -> regate1 (GEVENT) -> runC (DELDATA_1 MISC_1) -> runD (DDFIX_1 VEC_1).
- Probes pending: 00f25ce0 vector<CArenaCreatureDef> (try/arena1.cpp); 00a73ae0/00af7210 CArray dtors fail (CArray dtor only emitted with PASS22 opt-in, then out-of-line jmp; not retail).
- LF3_LIST_1 PASSED (sent), base 5c4aff3939.
## 2026-12-19 ~08:00 update (supersedes older lines above)
- Codex released (owner 07:30); CX1 (new agent) owns other Codex items: $S/p7_inflight/CX1_owned.txt is a pause file. My Codex-held set stays mine.
- Only naming work that blocks/breaks linking is in scope (owner).
- DELDATA_1 PASSED + committed (main). GEVENT_1 landed 5eb63c3272.
- MISC_1: 00bf2880 cut (step 6b clash) -> now LF3_TREEFILER_1 (main approved, no rule 3): 5 rows 00bf2880 00bca0d0 00bca4d0 00bca770 00bcc5f0 on engine/CEngineTreeFiler.h (INLINES + PASS31 ctor + new opt-in CENGINETREEFILER_INITIALISE, hdr/CEngineTreeFiler.patch). HAND_ADD identity lines for 00bca0d0/00bca4d0.
- DATABANK_2: caller 009e2b40 on shared font headers (RELOCATION_MATCH); MOVES_ADD.tsv 2 moves.
- DDFIX_1 failed 6b: callers 00a2e9a0/00acd5a0 were LEFT ("no kit pair respelt") so not staged -> HAND_ADD identity lines added, re-queued.
- MESHVOL_1: + callee self respells 00a75340/00a754a0 (CContainmentVolume.patch now declares them in generated branch too). 4 rows probe RELOCATION_MATCH.
- LF3_RENDER_2 = HELD_RENDER_codex + RENDER_1 + callees 00b991d0 00baa780 00b9d650 (8 rows; replaces LF3_RENDER_1). All probe MATCH/RELOCATION_MATCH.
- mk_lf3.sh hooks: RELABEL.tsv, MOVES_ADD.tsv (EXPECTED_MOVES), HAND_ADD.tsv (HAND map lines). tools/queue.sh PID KIT... waits then runs.
- Queue: runC (VEC_1 gating) -> runD [queue.sh 4127: MISC_1 DATABANK_2 TREEFILER_1] -> runE [queue.sh 2222: DDFIX_1 MESHVOL_1 RENDER_2].
- Always check build.log "lines left" + OUT/LEFT.tsv before gating results.
