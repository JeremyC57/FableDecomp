# NF551 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF551. Lock owner NF551. Pool: POOL.tsv
(185 rows, klass >= "CF") plus the brief's item-2 addresses 0x00734050 / 0x00445BD0 / 0x00488A80 (not in the pool) = 188 verdicts.
Tools: NF549's tools/, hptools/, hp18tools/, tracker/ copied (agentNF549 -> agentNF551, W501_OWNER NF551); tools/laymove548.py from NF550.
New: tools/screen551.py, verdicts551.py (VERDICTS.tsv from screen/ + screen/overrides.tsv), chainA551.sh (job_bat + job_post533 + census
objects), job_trk551.sh, mkspecall551.sh. tools/pr545.sh: outer `timeout 1800` removed (NF549's recorded departure; every grade inside
still runs under timeout 900).

## HEAD
- Screen and drafts only until "HEAD moved" (c101c500ea, agree_pdb 32,447). Marker checked absent before every base, orig copy and lock.
- base1 and work/root_head (a symlink farm onto the live tree) were taken on c101c500ea (work/head_at_base1.txt; 19:36). FullDecomp then
  moved c101c500ea -> 65c673a72f at 19:39 with no marker visible to me, during the P1 gate chain (orig/ copies 19:40, bat_P1 done 19:42).
  `find rebuild/include rebuild/src rebuild/tests rebuild/oracles rebuild/candidates/manual/naming rebuild/build_candidates.ps1
  tools/decomp_pipeline -newer work/base1.done -type f` lists one file, rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv (work/newer_base1.txt);
  outside those trees only README.md, rebuild/COVERAGE.*, rebuild/manifest/landed_metrics.json and COORDINATION_CLAIMS.tsv. No include,
  source, test or oracle changed, so no gate is stale. job_trk.sh's REPO_STABLE stamp (build_candidates.ps1 + the four oracles) is the same
  hash on every run base1..u_ALL. No spellings file exists for 65c673a72f (r29 has nf549_550 as the last one); it changed no row source.
- base2 / base3 and every u_ run on 65c673a72f (ref recorded before and after: work/head_at_* / head_after_*); every .stable REPO_STABLE + DONE;
  base3 agree_pdb 32,447 = the coordinator's figure. The tracker job ended 20:02.
- T3_PORT_QUEUE.tsv changed again at 20:10 (after the tracker job), and at hand-back FullDecomp reads efae7dbf3f with
  scratchpad/LANDING_IN_PROGRESS present: another landing is running. The two T3 lines P1 names are unchanged in content and now sit at lines
  1393 / 1389 (were 1395 / 1391); match them by tag and address (R499-8). I took no base or copy after the marker appeared.
- NF549 / NF550 old spellings (r29/nf549_550_spellings.tsv): no pool row and no new object matches. No NF549 row overlaps the pool.
- orig/ copies re-checked before releasing the locks (20:07, tree still 65c673a72f, no marker): 18 rows, 0 stale (work/origcheck_final.txt).
  No test edited (every run's tests/ is empty). The landing now in progress may move them: re-check orig/ at landing.

## Run dirs (18 rows, all full gates; +18 agree_pdb measured = expected)
| run | rows | unit(s) | measured |
|---|---|---|---|
| P1 CPlayer (item 2 F549-5 + item 1) | 0x004887C0, 0x00488A80, 0x00488AB0, 0x004884D0, 0x006335E0, 0x00636E90 | 004887c0 (+88a80, 88ab0), 004884d0, 006335e0, 00636e90 | +6 |
| P2 CTattooDef | 0x0057FC71, 0x0057FC9C | own | +2 |
| P3 CHitParameters x2, CNavigatorQueueManager | 0x008685A0, 0x00868640, 0x00A15420 | own | +3 |
| P4 COpinionReactionManager, CThingCreatureBase, CV_AssassinAttacksScript | 0x00681500, 0x00661EF0, 0x00E38290 | own | +3 |
| P5 CTCTalk, CQ_OakValeBanditRaidScript | 0x006E3B60, 0x00DC2170 | own | +2 |
| P6 CGamePlayerInterface (item 2 F549-5) | 0x00445BD0 | own | +1 |
| P7 CMiniMapDisplay::CMarkerInfo | 0x0082A270 | own | +1 |
Tracker (EXPECT first: tracker/EXPECT_NF551.txt, EXPECT_NF551_P1.txt): u_P1 v base2 SPLIT_CLOSED 6; u_P2..u_P7 v base3 2 / 3 / 3 / 2 / 1 / 1;
u_ALL v base3 SPLIT_CLOSED 18, 0 NEW_SPLIT, agree_pdb 32,447 -> 32,465, split_fixable 3,872 -> 3,854, T3 18,903 -> 18,885
(tracker/trkdiff_*.tsv / .txt). EXPECTED_MOVES.tsv = the u_ALL diff = the union of the run dirs' EXPECTED_MOVES (checked equal).

## Gates (every row)
- Leaf raw-equal 18 / 18 (objcmp). `.drectve` EQUAL 18 / 18 (P3 after the 0x00A15420 fix below).
- vland plain: PASS HEAD and new on every row (MATCH / RELOCATION_MATCH, same grade). Strict (warncmp537, evidence/vland/warncmp.txt):
  P1 SAME on all 6 (HEADER_POLICY / RELOCATION_MATCH both sides), P6 SAME, P7 SAME; P2..P5 FEWER (HEADER_POLICY -> MATCH / RELOCATION_MATCH PASS).
- pk_all `--leaf --addrs` on every new object: NEQ only at 0x004887C0's GetAllThings stand-in (HP31-1: pk line identical HEAD v new and
  the object differs only in the self's name; DEBT D551-1). No gained copy reads NEQ; P4's pick-any self reads EQ at 0x00681500.
- name_gate: P2..P5 FAIL -> PASS (except 0x008685A0 FAIL 6 -> 4); P1 FAIL with fewer lines on all 6; P6 7 -> 5; P7 5 -> 3 (evidence/name_gate/SUMMARY.txt).
- Definer link (EXPECT first: tracker/EXPECT_LINK_P*.txt, planted control per run): unit added 0 in all 7; control +2 (P1: the self and
  the GetAllThings stand-in) and +1 (P2..P7), as stated.
- calleegate: PASS on all rows (P1 rerun against the u_P1 rec, because the 0x00488A80 callee's self changes in the same unit; the
  base1-rec FAIL log is kept as calleegate_P1_base1rec.log).
- Table lines re-derived (evidence/rederive.txt): every witnessed line REPRODUCES except P1's one `remove`
  (?SetupInitialPlayerMode@CPlayer_Methods@@QAEXXZ 004887c0, witness 00488a80; the PDB self is already tabled under witness 004888c0).
  HAND_TABLE_CHANGES empty in every run.
- Layout (laymove548, clang): every touched member SAME_OFFSET; each header's sizeof asserted (NF531-2).
- Old-spelling census (llvm-nm over the census objects): no other landed object emits an old spelling; the new spellings' census objects
  are UND users (evidence/old_new_spelling_census.txt). P4: HEAD's 0x006D18A0 / 0x00960120 already emit GetAttitudeType pick-any, EQ at
  0x00681500 (evidence/pk_census).
- No hash-keyed oracle line names a row. Every new spelling is in Ego_r + FableWin (DESCRIPTIVE.tsv header-only).
- Catalog (evidence/catalog_labels_18.txt: build_candidates.ps1 Module and auto-re-candidates.tsv label of all 18, byte column omitted;
  rebuild/manifest/functions.tsv module): two relabels, in CATALOG.tsv / CATALOG_FIELDS.tsv / relabel.tsv and the P6 / P7 run dirs:
  0x00445BD0 label CGamePlayerInterface_Methods::IsEventGameAction -> CGamePlayerInterface::IsEventGameAction, module
  CGamePlayerInterface_Methods -> CGamePlayerInterface; 0x0082A270 label CMarkerInfo::IsPulsingOnMap -> CMiniMapDisplay::CMarkerInfo::IsPulsingOnMap,
  module CMarkerInfo -> CMiniMapDisplay::CMarkerInfo (the landed siblings 0x0082A210 / 0x0082A3E0 use that form). The other 16 labels and
  modules already name the PDB class.
- Tracker with catalog lines first: done in the base4 rerun (below): u_P6c / u_P7c / u_ALLc replace 1 / 1 / 2 catalog names and give the
  same result as u_P6 / u_P7 / u_ALL; the u_ALLc rec carries the new labels, both rows agree_pdb.
- 0x00488AB0: the v1 inline-member form of InitialiseIfUninitialised gained a pick-any copy that duplicated 0x00488A80's strong self, so the
  body is spelled in place.
- 0x00A15420: v1 (declared-only list::remove_if) gained an `/alternatename` line (.drectve DIFF, NF531-1; kept in work/00a15420_v1.cpp and
  evidence/v1). v2 uses FABLE_RETAIL_STLP_LIST + FABLE_RETAIL_STLP_LIST_REMOVE_IF_NOINLINE: .drectve EQUAL.
- 0x00681500: row-carried pick-any form (NF543-3 shape, accepted as NF550-1). The reason is the two HEAD emitters 0x006D18A0 / 0x00960120,
  which already emit GetAttitudeType pick-any, EQ at 0x00681500. The header could express a strong self (the FABLE_RETAIL_GREETING_PASS23
  branch, line 91, only declares it), but I did not build or link that strong form for this row, so its link count is unmeasured (NF550-1
  measured +1 for its own strong form). DEBT D551-2, route F551-7.
- 0x006E3B60: CIntelligentPointer<CThing> needs the complete CThing (FABLE_RETAIL_BASE_OBJECT + FABLE_RETAIL_CTHING + engine/CThing.h);
  the callee is respelled to 0x006E3890's agree_pdb self.
- 0x00636E90: the derive names a ??_ECMoveOnCylinder slot pair; it is HEAD's and not added (D551-3, R527-1).

## Includers (coordinator's request)
`grep -rl -F <stem>` (the row file name without .cpp, no --include filter) over rebuild/src and rebuild/tests, then `#include` lines:
none of the 18 edited sources is #included or mentioned by any other file (evidence/includers_final.tsv). Positive control: the same grep on
NF549's landed owner CHandleBasedMemoryPool_PartialDefragment_00a02df0 finds its two thin-row includers (0x00A01F50, 0x00A02020) and one
comment mention (0x00A03A50). Nothing to grade HEAD v new.

## Verdicts
188 lines: ported 18, header_lane 34, held 23, no_time 113. No row is not_naming. Overrides with reasons in screen/overrides.tsv.

## Departures from the rules
- None in the runs. Tool changes only: tools/pr545.sh without its outer `timeout 1800` (inherited from NF549).
- One command I sent at hand-back included a `git log` (read-only); the harness refused it and it did not run. No git command ran.
- The strict vland summaries of P2..P7 were copied into evidence/vland/ at hand-back from work/<b>/g*/done.txt (the chain wrote them to
  work/ only); warncmp537 was run then. No grade was re-run.

## Hand-back housekeeping
- Locks: all 18 released with lock.sh after the orig/ re-check (LOCKS.txt).
- Disk: tracker sandboxes cleared with naming_batch/clean.py (folder 1.2 GB -> 132 MB); work/trk/base3/status and work/trk/u_ALL/status
  (rec.json) are kept for a rediff. The per-package diffs are in tracker/trkdiff_*.tsv / .txt.
- RULINGS_NEEDED.tsv is header-only: 0x004887C0's NEQ copy meets HP31-1 as written (pk line identical, object differs only in the self's
  name), and 0x00681500 follows NF550-1 / NF543-3; both are recorded in DEBT.tsv (D551-1, D551-2). land_check's pk stage will stop on
  0x004887C0 by design (D551-1); witness it by hand as NF538 did.
- FAMILY_YIELD.tsv is generated from VERDICTS.tsv counts (sums 18 / 34 / 23 / 113 = 188).

## Rerun after NF552 (coordinator: HEAD moved to 805490510a, agree_pdb 32,455)
- Marker absent; FullDecomp 805490510a before and after every run (work/head_at_base4.txt / head_after_base4.txt / *_u_ALL4.txt).
- NF552 old spellings (r29/nf552_spellings.tsv column 3, 8 lines): no hit in any rows/ or orig/ file, nor in any of 100 objects
  (new, HEAD, emitter and census objects; llvm-nm).
- `find ... -newer work/base1.done`: NF552's 14 row sources plus build_candidates.ps1 and three oracles (work/newer_base1_805490.txt). None
  of those addresses (or NF552's five table addresses) is in my census lists, EMITTERS, CALLEE / DEFINERS, rederive lines or link sets;
  no include or test changed, so no gate is stale.
- orig/ re-check on 805490510a: 18 rows, 0 stale (work/origcheck_805490.txt). Locks stay released (all 18 owner files read `released`).
- Tracker (EXPECT first: tracker/EXPECT_NF551_base4.txt): base4 REPO_STABLE, agree_pdb 32,455 = the coordinator's figure. u_P1..u_P7
  +6 / +2 / +3 / +3 / +2 / +1 / +1; u_ALL and u_ALLc 32,455 -> 32,473 (+18), split_fixable 3,864 -> 3,846, T3 18,900 -> 18,882;
  trkdiff4_*: SPLIT_CLOSED only, 0 NEW_SPLIT; ALL and ALLc moves equal EXPECTED_MOVES.tsv. The first u_ALL attempt aborted ("sandbox
  exists": the kept base3 u_ALL dir), and trkdiff read the old rec, which showed a false NEW_SPLIT at 0x00993E50 (NF552's table line). I moved the old
  dir aside and reran u_ALL alone on the same HEAD; the failed log is kept as work/trk/u_ALL_base4_failed.log. trkdiff4_ALL.* are from the rerun.
- T3 lines now at 1394 / 1390 (T3_PULL.tsv updated). Sandboxes cleared with clean.py; base4 / u_ALL / u_ALLc status kept.
