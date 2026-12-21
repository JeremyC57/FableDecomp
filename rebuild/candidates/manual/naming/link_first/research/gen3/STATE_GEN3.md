# STATE_GEN3 (2026-12-21)
RESUME POINT: building GEN_B01 (rows $S/gen3/rows_B01.txt, 200: Reset@AutoTinyCountedHandle 136, Clear@List 42, Fixup@T 21, CTCInventoryItem_OnDie 1).
- env: source $S/gen3/env.sh (GEN=$S/gen3, STEMS=$S/gen3/FAMILY_STEMS2.tsv = t6 table: GEN2's approved table minus the stem of
  ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z hash 45a1b7a2fe5c9f11 (now AGENT); old table kept as FAMILY_STEMS2.approved_gen2.tsv).
- Classes at HEAD f3380ba9db / census 32 (01082ec962): t6/ (tmatch, step2, classify with RECLASS.tsv copied from gen2/t5, xref, stems2).
  Pilot rows read generated_linkonly (20) and leave the plan by status.
- Change at HEAD: 00473023 i -> T/ii (exact hit vector<CEnvironmentThemeDef>::~vector 0x0045359e, binder 00477169) -> AGENT_ROWS (36).
- HELD for main's ruling (HOLD_FAMILIES.txt, 10 families, 118 rows): template-shaped bodies whose callee's landed self spells the instance
  (t6/CALLEE_SCAN.tsv, 83 rows) or conflict-only shape hits (t6/CONFLICT_SCAN.tsv, 19 rows). plan: HOLD_FAMILIES=... plan_batches.py t6 plan1.
- Plan plan1: B01 200, B02 200, B03 156 (556 generatable after holds).
- Build: in wt_gen1 synced to HEAD: CLASSES=$S/gen3/t6/CLASSES.tsv python3 tools/gen_kit2.py GEN_B01 $S/gen3/rows_B01.txt ; gate: gate_kit.sh GEN_B01.
  After the gate: wt_gen1 `git checkout -- .` and rm -r rebuild/candidates/manual/pending/GEN_B01.

## Update (B01 built)
- Ruling "a callee can fix T" (main): 83 CALLEE_SCAN rows -> AGENT_ROWS.tsv (now 119 rows: 36 step 1 + 83 callee; tools/agent_rows.py t6 writes
  evidence, shared-callee pairs, proposed names; LF21 takes it). 15 callee-conflict rows HELD (HELD_CONFLICT.tsv) until an agent checks one.
- LF21 pair kit addresses (EXCLUDE_LF21.txt) excluded via owned.py.
- Planner now: EXCL_GEN1=1 HOLD_ROWS="$S/gen3/AGENT_ROWS.tsv $S/gen3/HELD_CONFLICT.tsv" plan_batches.py t6 plan2 -> 378 rows after B01
  (families with leftover rows return; re-check at each batch). HOLD_FAMILIES no longer used.
- GEN_B01 rebuilt at ff2b0ff85c after a generator README fix (first build's README carried the pilot intro; gate stopped by me before
  step 1). 200 rows, 199 moves (0x004DE60A stays split_unknown: callers bind other spellings). Gate: gate_kit.sh (stages pending, copies
  scrubbed log / GATED_AT / kit tsv to kit logs). gen_kit2 README now takes GEN_CLASSIFIED_AT (set it for B02).
- After main says B01 landed + census FINAL_OK: rm $S/gen3/gate/GEN_B01, kitwork/GEN_B01; GEN1.txt -> B02 rows; re-run run_t6.sh into t7.

## Update (B01 rebuilt at 199 rows, 2409c975f6)
- Typed-callee extension (main OK): tools/typed_callee.py t6 -> t6/TYPED_CALLEE.tsv; agent_rows.py adds route typed_callee (agree_* /
  split_fixable callees, not GetPItem, not descriptive stand-ins). AGENT_ROWS 140. HELD_CONFLICT now 3 (00cd26d7, 00558b00, 0043e0a0 [pilot, landed]).
- 0x004DE60A dropped from B01 (calls ~CTCBase). rows_B01.txt = 199. Build: build_kit.sh KIT ROWS (owned check pre-build and pre-gate).
- LAST_BATCH_ONLY.txt (0043fdc0, 0043fe80, 00673dd0): main says put them in the LAST batch, re-check their callees then.
- owned.py now also excludes every AGENT_ROWS.tsv / HELD_CONFLICT.tsv address (note: AGENT_ROWS.tsv text holds other addresses too,
  e.g. callee / binder addresses in evidence columns: over-exclusion is safe). B01 rebuilding at 5102cf5cf8 (after census 33 255f0aac7e).
- Pending from LF21: 4 CDefPointer::Release rows returned as Q/iii; their note must state the self-contradicting sandwich (EXTRA_RULES
  fca37aa2b9; e.g. 007ca070 between CCreatureGenerationFamilyDef rows 0074c8e0 / 0074cc20 whose T already has Release and ~CDefPointer).

## Update: GEN_B01 KIT_GEN_B01_GATES_PASS at 5102cf5cf8 (199 rows, FILES 335 entries, 199 moves) REPORTED to main
RESUME POINT: wait for main: B01 landed + census FINAL_OK. Then: rm -r gate/GEN_B01 kitwork/GEN_B01; new t7 = run_t6.sh with t7
(copy t6/RECLASS.tsv into t7 first; add the 4 LF21-returned CDefPointer::Release rows to RECLASS as Q/iii, members '-' keys '-',
and their contradiction lines to $S/gen3/ROW_NOTES.tsv: address<TAB>note); typed_callee.py t7; agent_rows.py t7; owned.py;
plan: EXCL_GEN1=1 HOLD_ROWS="AGENT_ROWS.tsv HELD_CONFLICT.tsv" plan_batches.py t7 plan3; keep LAST_BATCH_ONLY.txt rows for the last
batch; diff stems2 output vs FAMILY_STEMS2.tsv -> send main any changes; GEN1.txt := B02 rows; GEN_CLASSIFIED_AT=... build_kit.sh GEN_B02.
- Tools added: gen_kit2 ROW_NOTES.tsv per-row note lines; classify RECLASS optional members column ('-' = keep).

## Update: B01 LANDED a51ab5d9f0 (census 34 FINAL_OK ab00281bb8). GEN_B02 building (rows_B02.txt, 200) at ab00281bb8, log build_B02.log
- t7 = classes at ab00281bb8 (run_t7.sh incl. typed_callee; callee_scan.py t7; agent_rows.py t7 -> AGENT_ROWS 132). No stem changes.
- plan3 (t7): B02 200, then 166 (+3 LAST_BATCH_ONLY) = B03, the last batch.
- Asked main to confirm the 4 CDefPointer rows = 00415830 006adef0 006aded0 007ca070 (00415830 only half contradicts). On confirm:
  RECLASS lines (class Q, sub iii, keys -, members -) in t8/RECLASS.tsv + ROW_NOTES.tsv contradiction lines; they go to B03.
- Step 5 preview: tools/mapcheck.py mapchk0 -> 28 OK / 15 NO; re-run after B02 lands and propose the respell kit.

## Update: GEN_B02 KIT_GEN_B02_GATES_PASS at ab00281bb8 (200 rows, FILES 217 entries, 200 moves), REPORTED
RESUME POINT: wait for B02 landed + census FINAL_OK. Then: rm gate/GEN_B02 kitwork/GEN_B02; GEN1.txt cleared; t8: copy t7/RECLASS.tsv
+ RECLASS_CDEF.tsv lines (3 LF21-released rows; RECLASS header needs the members column: merge with members '-' for CDEF lines,
'operator==' for the thingbuilding lines), run_t7.sh as t8, callee_scan t8, agent_rows t8, owned; plan with LAST=1 (all rows incl.
LAST_BATCH_ONLY: re-check their callees in TYPED_CALLEE first); ROW_NOTES.tsv is read by gen_kit2 from $GEN; build GEN_B03.
Then step 5: mapcheck.py mapchk1 at HEAD -> propose the respell kit (28 OK in preview).
- vftable-slot check (main): tools/vslot_rows.py VSLOT_ROWS.tsv (run in $S/gen3 before agent_rows.py; agent_rows reads it from cwd):
  4 rows to agents (00550b80 [lands generated in B02, LF21 replaces], 00550b90, 00550bc0, 0055a370). Routine per batch:
  run_tN.sh -> callee_scan.py tN -> vslot_rows.py VSLOT_ROWS.tsv -> agent_rows.py tN -> owned.py -> plan_batches.py.

## Update: B02 LANDED 206be7012c (census 35 FINAL_OK 56dee04e95). GEN_B03 (last, 169 rows, rows_B03.txt) building at b0586f34f1
- t8 classes (RECLASS incl. the 3 CDEF rows; ROW_NOTES.tsv applies their notes). AGENT_ROWS 126. plan4 (LAST=1): all 169 generatable.
- After B03: gate report; then step 5 MAP_NAMES: mapcheck.py mapchk1 at HEAD -> proposal to main.
- B03 build 1 stopped by the generator (tracker side effects): fixed gen_kit2 (side-effect moves standin -> agree_unverified of the last
  other definer of a kit spelling are expected and listed; kit rows already agree_unverified stop the build) and plan_batches (agree_unverified
  rows excluded: no collision left). Build 2 used t6 classes (build_kit.sh hardcoded) -> the 3 CDEF rows were refused: build_kit.sh now
  REQUIRES CLASSES=<tN>/CLASSES.tsv and env.sh no longer sets CLASSES. ??1T rows 00550800 / 008ee900 dropped (class-rename path off).
  Build 3: 163 rows at f0d0d90c4a (CLASSES=t8).
- New scope from main (EXTRA_RULES 7175c6b3d3), NOT started: (1) vendor stand-ins (~640) generated only after an SDK check ($S/sdk/gamecoda;
  DirectShow / vorbis public sources, hold if blocked); (2) B band open: B_LIST dropped from owned.py (done); hp_samples/active.txt (899,
  looks like B_LIST) still read: ask main; re-run step 1 over the widened set (FZ1 ~320 B-band + ~1,270 collision stand-ins outside the
  gen1 candidate set: needs a new CANDIDATES list); (3) full link probe after B03 lands (ask main first; $S/lb1/BRIEF.md task D).

## FINAL (GEN3 hands off, context full) 2026-12-21
Kits: GEN_B01 landed a51ab5d9f0 (199), GEN_B02 landed 206be7012c (200), GEN_B03 KIT_GEN_B03_GATES_PASS at f0d0d90c4a (154 rows, 151 moves:
149 generated + 2 side-effect agree_unverified), REPORTED, waiting to land. GEN1.txt = the 154 B03 rows. wt_gen1 clean.
After B03 lands: rm -r $S/gen3/gate/GEN_B03 $S/gen3/kitwork/GEN_B03; clear GEN1.txt.
MAP_NAMES proposal SENT (28 rows, $S/gen3/MAP_PROPOSAL.tsv; mapcheck.py). Waiting for main.

RESUME POINT for GEN4 (main's order, EXTRA_RULES 7175c6b3d3 + b8b2bf130d):
1. Self-only collision renames (~403 rows; FZ2 $S/fz2/PLAN.md section 5, binder table $S/fz2/work: binders.json / targets.json):
   generated self, callers keep their spelling (alias table carries them); only where the caller spelling has exactly one target after
   the rename; note "callers resolve through the alias table"; separate kits (2 x ~200). Needs a gen_kit2 self-only mode: today gen_kit2
   respells via respell_batch (which also respells binders) and refuses rows not in gen1 CANDIDATES.tsv / CLASSES; the stem table lookup
   keys on (family, body hash, size): rows outside it need stems -> main approval.
2. ~110 weak-hint game stand-ins (hints no longer block; keep the hint in the note).
3. 1,352 unclassified stand-ins: B band (B_LIST dropped from owned.py; B kits / state still excluded; ask main whether
   hp_samples/active.txt (899 lines, same addresses as B_LIST) should also be dropped), vendor (GameCODA $S/sdk/gamecoda; DirectShow /
   vorbis public sources, hold if blocked; SDK name wins), game. Needs a new candidate list (gen1 tools candidates.py / evidence.py) then
   the step 1 chain: run_tN.sh (tmatch, step2, classify [copy t8/RECLASS.tsv, it has the members column], xref, stems2, typed_callee),
   callee_scan.py, vslot_rows.py, agent_rows.py, owned.py, plan_batches.py; new stem lines -> main for approval.
4. Link probe after B03 lands: ask main first ($S/lb1/BRIEF.md task D, $S/lb1/TASK_A.md).
Tool notes: build_kit.sh KIT ROWS needs CLASSES=<tN>/CLASSES.tsv and GEN_CLASSIFIED_AT; it checks ownership before build and gate, then
gates via gate_kit.sh (stages pending, copies scrubbed log). gen_kit2 reads $GEN/ROW_NOTES.tsv. AGENT_ROWS.tsv (126, routes step1 /
callee_fixes_T / typed_callee / vftable_slot) is LF21's input and is excluded by owned.py (first column).

## FINAL addendum (after main's last message)
- GEN_B03 SHIPPED by main as b31741959c (queued). After it lands + census FINAL_OK: rm -r $S/gen3/gate/GEN_B03 $S/gen3/kitwork/GEN_B03 and
  clear $S/p7_inflight/GEN1.txt (it holds the 154 B03 rows until then).
- MAP_NAMES: main accepted the 28-row proposal; the 28 go to PB1 (three overlap its rows). GEN does NOT build that kit.
- Deferred B03 rows (9): 004c3e10 0052d5a0 0052d620 (?StdList_Initialize family; residual text hit in the landed source of 0x0053C9A1
  with no census proof) and 0062e820 0070b8f0 0070b990 0070b9e0 0070ba50 007a3c80 (?OnReadFinished@@YIXPAUCActiveFile@@@Z family;
  residual text hit in the landed source of 0x004BA720 with no census proof). They are generatable (approved stems): kit them once
  a census refresh covers those sources (re-check classes and ownership first; 0x0053C9A1 / 0x004BA720 are LF21 rows).
- ??1T rows (2): 00550800 008ee900 (?? 1T@@QAE@XZ, class i): gen_kit2 refuses them because the class-rename path is off (amendment
  2026-12-21). They need the class-rename path enabled by main, or agent work.
- build_kit.sh requirement: CLASSES=$S/gen3/tN/CLASSES.tsv must be set on the command line (env.sh no longer sets CLASSES; build_kit
  stops without it), plus GEN_CLASSIFIED_AT="<sha>, census refresh <n>". Example:
  CLASSES=$S/gen3/t8/CLASSES.tsv GEN_CLASSIFIED_AT="56dee04e95, census refresh 35" setsid nohup $S/gen3/build_kit.sh GEN_Bnn $S/gen3/rows_Bnn.txt > $S/gen3/build_Bnn.log 2>&1 &
- Latest classes: $S/gen3/t8 (HEAD 56dee04e95, census 35). Re-run the chain at HEAD before any new kit.
