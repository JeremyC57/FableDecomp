# STATE_PB1 (PDB-named self-side rows, groups 1+2; link-first)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Brief: $S/prompt_PB1.md (scratchpad), common $S/lfc/common_brief.md, $S/fz1/FEASIBILITY.md.
Env $S/p9_pb1.env (FABLE_ROOT wt_mc1, prefix PB1_, INFLIGHT p7_inflight/PB1.txt). Kits $S/p9_pb1/kits/<KIT> (KIT.tsv, src/, META.json, HDRS.txt, hdr/ patches).
Chain: setsid nohup bash p9_pb1/tools/kchain.sh KIT ROWS TAG [rl] -> b_TAG.log / c_TAG.log (own tree lock tools/lock.sh; gate via gate_slot).
Probe: tools/try.sh SRC ADDR (proot = tools/mkproot.sh, include from wt_mc1 FETCH_HEAD); clerr.sh SRC; curbind.py ADDR; comdat_cmp:
  python3 $S/wt_p3/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py SYM a.obj b.obj
Candidates: cands_all.json (groups 1/2 split rows, OPEN.tsv side), self_fix2.json (320 self-side split_fixable, advisor exclusions dropped).
Recipe HDRHOME: row whose PDB spelling already has an EQ pick-any copy from a header inline body in another object -> row = same
  opt-ins + address-of scaffolding helper (rule-3 inline+address-of home); comdat_cmp IDENTICAL vs the copy. Survey: survey/res.tsv
  (tools/survey.sh over survey_pairs.tsv: owner object compiled at HEAD, grade of its copy).
Excluded for main (advisor): 00af5090 (Dinkumware _List_val PDB name), 00856780/00809210 (anon-ns held), 005bc277 ??_G, 00401400 ??_I,
  0046230e 00477428 004e78d4 004e793c 006af1e0 006af290 (target is another class/member: need address-level binder evidence),
  00434d60 (binders disagree: IsActive@CFrontEnd vs IsRenderingNormalScene; header inline returns DrawGame; body tests fade Active).
## Log
- 07:30 setup done. 004364c0 HDRHOME probe: RELOCATION_MATCH, comdat_cmp IDENTICAL vs 00435530's copy.
- 08:10 main: ruling (a) pick-any homes for .cpp bodies + divergence line. Additions: after PDB self rows -> strong-copy rows (FZ2 302 differing / 88 identical; pl_decl rules 1+4 then self respell); rows 0x00819320, 0x00A6B000; undecidable direction: cheaper edit + created/best-guess name; kits >=10 rows. 00434d60/00661600 later: PDB wins, binders respelt in kit.
- main: hp_samples/active.txt = B_LIST copy, not a claim; removed from pause files. Exclude B1-3 inflight + queued unlanded B kits (landq.txt - landq.done).
- HDRHOME_1 gate#1 stop 3d: 006e7820 defines 004ab8b0's old spelling -> 004ab8b0 held (p9_pb1/held). Requeue h1 (7 files).
- 08:40 kits: HDRHOME_1 (7 files: 0040ed10 004364c0 0048bc40 0066c6a0 006afcb0 007449b0 + binder 00557ca0; HAND 007449b0->00744730 SetLastAwareInfo) requeued q4 -> h4.
  TOKRESP_1 (7: 0044b770 004e78d4 004e793c 0057f5e1 00bcdad0 00c1beb0 00c5e130; DESCRIPTIVE 5) gating t2. HDRHOME_2 (15, decls-only, LOCAL_MODEL_CLEANUP 6) q3 -> h3.
  MAPRESP_1 (5: 0040e1e0 005cc6c0 0064cc11 006af1e0 007e3930) q5 -> m1. Held: 004ab8b0 (006e7820 defines old spelling), 007461c0/008abdf0 (LF22),
  00766050/007660c0 (GetSubDef NEQ copies gained). Tools: gen_hdrhome.py (owner prefix), gen_decl.py (FZ2 decls_only), prune2.py, tidy.py, mkkit_hh.py, gen_tok.py, tokresp_pb1.py.
- TOKRESP_2 (5: 00b93df0 00bdc000 00c34320 00c3d970 00c573e0; propagated PDB labels proven elsewhere -> caller spelling, descriptive) queued t4. Pending: 004e0a05 (map P1 self; respell binder 004e284b), 00c34aa0 (binder 00c1f7e0 also binds CProfile proven at 009f8c60), 00caaac0 (HEAD DIFFER). NOTE: 00c5d550 agree_pdb as CFireEffectCreationSet ctor contradicts map P1 at 004e0a05.

## 2026-12-21 09:05 resume notes
- HDRHOME_2 first build: 8 LEFT (6 objeq/leafeq: leaf bytes EQ, callee spellings differ; 2 header policy). Fix: HAND_ADD callee pairs
  (tools/leafdiff.py from _work obj pairs), 00641eb0 / 00661ec0 held in held/hdrmodel (respell_batch header policy refuses
  shared-header local models; needs a shared-header port). Requeued as h3b, 13 rows.
- try.sh now runs one.py in its own process group and kills the group at TRY_TIMEOUT (default 300) -> "grade TIMEOUT"; main asked
  after two orphaned cl.exe (7316, 30048, killed by PID).
- New assignment (gen4/AGENT_ROWS.tsv): map_P* (18), pdb_evidence (38), tinst (112, token-respell/port). Only 1 tinst row claimed by LF1.
  tinst: g4/tinst_targets.tsv (107 with a template caller spelling; 4 made-up list_T_ + 1 plain skipped for cheaper-edit).
  Generator tools/gen_hdr.py (donor rows with the same template member, stlport + engine headers, explicit instantiation),
  runner tools/g4run.sh -> g4/run_00.log, run_01.log.
- pause_agentrows.txt is built from gen3 AGENT_ROWS: rows now routed to PB1 must be removed from it before kits.
- 09:35 MAPRESP_1 gate stop 3d: 005cc6c0's old TransferOut spelling still defined by 0057f78f, 006c78f0, 00755a30 -> held (held/005cc6c0.cpp); requeued m2 with 4 rows.
- HDRHOME_3 (h5b) and TOKRESP_2 (t4b, 00c573e0 dropped: vftable renamed to a made-up class) rebuilt with LOCAL_MODEL_CLEANUP + rb/ override
  (rb/respell_batch.py accepts SHARED_HEADER_AVAILABLE only for classes the kit lists per address; env PB1_HDRMODEL; mk_pb1 switches automatically).
- LESSON: never edit a .sh while a chain runs it (bash reads lazily; h3b's mk_pb1 re-ran prep after my edit). Gate result decides.
- TINST_1 (21 rows, gen_hdr passes, all descriptive STLport spellings; 5 rows with callee pairs dropped: their callees are local-model rows)
  queued ti1 rl. gen_hdr now: class-donor pp (MATCH row including the header), fable_string.h, sort opt-ins, headtypes, stubs
  (element type stub sized from HEAD's model; CSkeletalMorphs::CEntry 0081c080 MATCH). Rerun of 81 rows: g4/run2_00.log, run2_01.log.
- RULING (main 12-21): TOKRESP_2's 3 local-model renames accepted under b8b2bf130d. The PB1 respell_batch copy p9_pb1/rb/respell_batch.py
  (env PB1_HDRMODEL=<kit>/LOCAL_MODEL_CLEANUP.tsv, mk_pb1.sh switches when the file has lines) is approved for kits that list their classes;
  gate_kits/post_gate copy LOCAL_MODEL_CLEANUP.tsv into the kit; ship with SHIP_HDRMODEL_OK=1.
- 8 cheaper-edit tinst rows -> g4/TO_GEN4.tsv (main forwards to GEN4). Release their claims if any.
- Prefix-shape HDRHOME family stopped (two gate stops); residue 004364c0, 0048bc40, 004ab8b0 to main.
- map/pdb_evidence: Dinkumware proposals never name retail; take STLport spelling if a binder proves it, else cheaper edit.
  BeginInputLoading proposed at 4 addresses: right for at most one.
- 10:0x RETIRED rb/ copy (now rb_retired/): stock respell_batch has the cleanup exception since 63758a70be (main). mk_pb1 uses stock; p5_reset syncs wt_mc1 to FETCH_HEAD each build. Script edits: write .new then mv (running bash keeps the old inode).
- 10:3x TOKRESP_1 GATES_PASS (6 rows) reported.
- HDRHOME_1 GATES_PASS (5 files) reported. TINST_1 3d stop: 0043e060 held; requeued ti1b (20).
- kchain2.sh: build+gate in one lock hold (HEAD_MOVED stops hit h5c, ti2g: CVectorMap.h changed)
- TOKRESP_2 GATES_PASS (3) reported.
- TOKRESP_2 comment fix (00b93df0 Layout line; stage+FILES sha+edits.patch), tokresp tools now skip comment lines except line 1; regate t4g
- MAPRESP_1 GATES_PASS (2) reported, then main stopped it at ship (006af1e0 local model of shared-header class). Ported onto
  engine/CMessageEventFilters.h (`event.TargetUID == UID`, MATCH); requeued m4 (kchain2).
- HDRHOME_3 regrade 7/8: verify_and_land strict headers lacks the cleanup exception (main: not patched unless >=5 rows hit it;
  logged in coord_followups). 0063ec80 held (port onto C2DBoxI/CPlane/CWorldMap headers is the better route). Requeued h5e (7).
- TINST_2 GATES_PASS (10) reported.
- FINDING: 00b6c0d0 nested-type respell candidate (CSubPatchSorterEntry -> CEngineLandscapeRenderer::CSubPatchSorterEntry), FINDINGS_PB1.tsv

## RESUME STATE (PB1 stopped by owner instruction, 2026-12-21 ~12:30)
Shipped / passed: TOKRESP_1 (6), HDRHOME_1 (5 files), TOKRESP_2 (3; comment-fix regate t4g was the last gate run, see below),
MAPRESP_1 (2; stopped at ship -> 006af1e0 ported onto engine/CMessageEventFilters.h, MATCH, NOT re-gated), TINST_2 (10, shipped a2002f16b3).

Queued but cancelled (kit dirs ready in $S/p9_pb1/kits/<KIT>; run `bash tools/kchain2.sh KIT ROWS TAG [rl]` = build+gate in one lock hold):
- PB1_MAPRESP_1  2 rows (006af1e0 shared-header port, 007e3930)          -> kchain2.sh PB1_MAPRESP_1 2 m5
- PB1_HDRHOME_2 11 rows (HAND_ADD callee pairs; HEAD_MOVED last time)     -> kchain2.sh PB1_HDRHOME_2 11 h3f
- PB1_HDRHOME_3  7 rows (LOCAL_MODEL_CLEANUP lines; HEAD_MOVED/regrade)   -> kchain2.sh PB1_HDRHOME_3 7 h5f
- PB1_TINST_1   19 rows (descriptive STLport spellings, rl)               -> kchain2.sh PB1_TINST_1 19 ti1d rl
(old tags m2, h3c, h5b, t4b, h4b, h5e, ti1b/c are superseded by the above.) Kits with LOCAL_MODEL_CLEANUP lines ship with SHIP_HDRMODEL_OK=1.

Held rows (sources in $S/p9_pb1/held/):
- 0063ec80 (HDRHOME_3): gains 3 shared-header class models (C2DBoxI, CPlane, CWorldMap); verify_and_land strict headers lacks the cleanup
  exception (main: patch only if >=5 rows hit it); better route: port onto those headers.
- 006a92b0, 00987700 (HDRHOME_3): tracker reads the new self as catalog_standin (PDB spelling is a shared catalog label).
- 004364c0 (HDRHOME_1, 3c: also emits GetFadeInOutAlpha whose home 0x004348D0 is NODUPLICATES), 0048bc40 (3c: IsIncludedInThingScans copies
  in 0x0064DD9A / 0x00659800 / 0x0065F744 differ), 004ab8b0 (3d: 006e7820 defines the old non-const spelling). Prefix-shape HDRHOME family stopped.
- 004942c3 (HDRHOME_2: catalog_standin), 00655a2e (leafeq alignment-only diff, needs --retail-addr), 00641eb0 / 00661ec0 (held/hdrmodel: shared-header port).
- 005cc6c0 (MAPRESP 3d: old TransferOut spelling defined by 0057f78f, 006c78f0, 00755a30), 0040e1e0 (3c: GetDefaultVal<CCharString> copies in
  0047f58b / 00597228 differ), 0064cc11 (3c: 0065431d strongly defines CStatBase ctor).
- 00c573e0, 00c3d970 (TOKRESP_2: token rename turns the vftable into another class; objeq). 00c5e130 (TOKRESP_1 3c: strong v 0x00C5ED90 pick-any Close).
- 00c34aa0 (binder 00c1f7e0 also binds CProfile; undecided), 004e0a05 (keep CFireEffectCreationSet self, respell binder 004e284b; 00c5d550 agree_pdb
  with the same spelling contradicts), 00caaac0 (HEAD DIFFER, EH).
- 0043e060 (TINST_1 3d: old fill_n<unsigned long> spelling defined by 009afb90 / 00ae2e20), 00440e00 (3c: vector<C2DVector>::erase copy in 00475dfa
  differs), 006f00f0 (TINST_2: NEQ pick-any _Rb_global<bool>::_M_decrement copy gained).
- 12 MP_HAND rows ($S/p9_pb1/g4/MP_HAND.tsv): map P1 + PDB-set names needing body ports onto members (7 Def dtors: header declares ~X() w/o body,
  `{}` def DIFFER 37v31 for CDegradableDef; FlashQuickAccessDPadIcon, UseQuickAccessExpressionInCutscene, SetLeftStickLookAroundVector,
  IsInMeleeAsAttacked, UpdateRepeatedStaticMesh).
- 00b6c0d0 nested-type respell candidate (FINDINGS_PB1.tsv): global CSubPatchSorterEntry -> CEngineLandscapeRenderer::CSubPatchSorterEntry (self + caller 00b6cc90).
- tinst residue: $S/p9_pb1/g4/TINST_RESIDUE.tsv (56 shared-header body doesn't grade, 8 callee-pair rows + their 10 callee rows rr3 DIFFER);
  52 cheaper-edit rows handed to GEN4: $S/p9_pb1/g4/TO_GEN4.tsv.
- Earlier pending map rows (claimed under PB1_MAPRESP_1 in PB1.txt, not built): 00477428 0049b8d0 004ac2c0 004d7a76 00560bb0 00594a08 00617bb0
  006698d0 0066e5a0 0073d860 00762440 00783090 00783110 0084b010. 7 header-policy TOKRESP rows (0044c57d 004d4033 006bfb10 006d5ac0 00708a30
  0070d510 008fcf30) and 0052e1e0 (objeq) not claimed.

Claims ($S/p7_inflight/PB1.txt): lines for the 4 cancelled kits above are what a successor needs (MAPRESP_1: 006af1e0 007e3930; HDRHOME_2 /
HDRHOME_3 / TINST_1: the addresses in each kit's KIT.tsv). Other PB1 lines are held rows or shipped kits and can be released (the shipped
kits' rows once landed; held rows if no successor takes them). The 14 pending map rows above are also claimed under PB1_MAPRESP_1.

Tool changes (all in $S/p9_pb1/tools): try.sh process-group kill at TRY_TIMEOUT (default 300, "grade TIMEOUT"); kchain2.sh (+_inner) build+gate
under one lock hold (no HEAD_MOVED); gchain.sh gate-only; gen_tok.py / tokresp_pb1.py rename only code lines + line 1 (comments describing the
old label keep its class names); gen_hdr.py (template-instance generator: donor pp, class-donor pp, stlport/fable_string/sort opt-ins,
headtypes, sized stubs, dtor-def), g4run.sh / g4run2.sh, headobj.sh, handadd.py + leafdiff.py (callee pairs -> HAND_ADD), mkkit_g4.py,
POST_BUILD_desc.sh (adds descriptive moves from FINDINGS), watch.sh. rb/ override retired (rb_retired/): stock respell_batch has the cleanup
exception since 63758a70be. NEVER edit a running .sh in place (write .new + mv); never kill a lock.sh's flock child before its parent
(the queued command then runs without the lock).
- 12:5x PAUSED by owner (pause all work). t4g (TOKRESP_2 comment-fix re-gate) was cancelled while still waiting for a gate slot: the corrected
  kit OUT is ready ($S/codex_review/kits/PB1_TOKRESP_2: stage, FILES sha 02b72958..., edits.patch fixed); re-gate with
  `bash tools/gchain.sh PB1_TOKRESP_2 t4h` (if HEAD_MOVED: `bash tools/kchain2.sh PB1_TOKRESP_2 3 t4h rl`). MAPRESP_1 (m4) never started.
  No PB1 processes left running. Tools copied to $S/p9_pb1/handoff/tools (scripts only; no data / name lists).
