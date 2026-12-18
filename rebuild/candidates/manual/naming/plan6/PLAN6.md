# PLAN6: the remaining naming work on the new pipeline

Owner, 2026-12-18: "have the remaining naming work / queue be done via the new pipeline (symbol map, tools, research, etc) make sure
you replan the remaining work to ensure we are doing it in the fastest most efficient order based on this new pipeline. include the
same instructions for codex". And: "codex can figure out the order for its own assigned work".

Base: FullDecomp 8ab1461a9d, tracker `naming/status/` at f48255d228 (65,242 tracked; open 17,026), symbol map refreshed at 8ab1461a9d.
PLAN6 replaces PLAN5's **order and routes** (PLAN5 section 8.2 and the three agent briefs). PLAN5's **ownership layer stays**:
`plan5/assign/`, `OWNER_UNITS.tsv`, `RESERVED.tsv`, `SHARED_ROWS.tsv`, the gate, the rulings and the stop rules are unchanged.
Every count below is measured from those files unless it is marked *estimate*.

## One page

**What changed.** Names are no longer researched per record. The symbol map gives a proven-tier name for 3,240 of the 17,452 records below (5,167 have a target from the map or the tracker)
(99.3 % agreement where the tracker already had an evidence target), `map_to_decisions.py` turns them into checked decision lines
with their edit shape, and `pipeline.py` routes, pre-proves, packs and gates them. A landing now costs about 2 minutes whatever the
kit size, so **the gate is no longer the limit**: at 2 minutes the queue can take about 30 kits an hour and no measured supply
comes near that. The limits are pre-proof CPU (one core, 8 to 13 s a row), agent attention on hand ports, and for Codex the owner
hand-off. So the order is by moves per hour of producer time, tool routes first.

**Remaining work by route** (17,452 records: the 17,026 open ones plus 426 hinted `agree_unverified`):

| Route | Records | Hit rate | Est. moves | Est. time to finish |
|---|---:|---|---:|---|
| R1 plain respell (binder / token, no T3 flag) | 827 | 85 % *estimate*, pilot first | 700 | half a day after TOOL-1 |
| A autoport member port (class with a header, one row) | 854 | pilot 26 % (36 % in scope); **live sample on the rows left in lane A: 1 of 40** | 20 to 250 | 3 core-hours of survey, after TOOL-5a |
| R2 + H + N hand ports in class-unit kits (binder ports 846, header opt-in ports 129, class has no header yet 611) | 1,586 | 35 to 50 % *estimate* | 620 | 3 to 4 days, three producers |
| L data and vftable names + E initializer pairs | 929 + 564 | 50 to 60 % *estimate* (EP kits measured 51 to 177 moves) | 800 | 2 to 3 days (P2 mostly) |
| T1 template rows with a proven target | 837 | 40 % *estimate* (10 to 28 moves a kit measured) | 335 | 2 to 3 days (P3 mostly) |
| D best-guess / descriptive fill | 4,384 (Codex 3,886) + 2,271 F2d basis lines | 65 % (Codex pass 33: 67 % of units landed) | 2,850 + 1,500 lines | 1 to 2 weeks elapsed (Codex packages) |
| T2 STL / template instances with no target | 3,544 | 10 % *estimate*; pilot decides | 0 to 350 | 2 to 3 days if the pilot passes |
| G compiler-generated (`??_G` / `??_E`) | 623 | about 5 % (0 of 148 outside CCombatAction) | 30 | one pilot, then closed |
| Closed: documented stand-ins (D4 542, placeholder-T D5b / D7 1,200) | 1,742 | none: never guess a T | 0 | done |
| S parked D6 shared stand-in names | 1,392 | pilot not yet run | 0 to 500 | owner question 2 |
| Held (a T3 line marks the address held) | 103 | leave held | 0 | not in PLAN6 |
| X (R0 / U0) | 67 | coordinator | - | hours |

**Order (every Claude producer, top to bottom):** resume the near-done paused kit, then the R1 sweep, then data and initializer
pairs, then hand class-unit kits largest first (they open the shared headers the next units reuse), then T1, then D, then the
pilot-gated tails. The A sweep runs in the background beside these once its sample clears 20 % (it costs CPU, no attention); its
queue lines sit after R1. Two tool items come first because the sweeps wait on them: TOOL-2 (reservation check reads the plan6
queues, 1 hour) and TOOL-1 (route R in the pipeline; the live pipeline agent has started it: run s1 routes 200 rows to R, none
proven yet).

**Producers.** Three Claude pipeline producers plus Codex plus the coordinator's table lane:
P1 = PLAN5 lane A units, the pipeline agent that is live now (2,347 records, est. 770 moves at the pilot's A rate, about 640 at the sample's), P2 = lane C units (2,708, est. 1,220), P3 = lane B units (6,027, est. 1,140),
Codex = its own units (4,762, est. 2,810), parked 1,608. At most **two pre-proof or agent-gate runs at once** (`gate_slot.sh`);
the landing queue keeps one core and one core stays free. Codex costs no CPU here.

**Estimate.** The tool routes (R1, A) are done in about a day and a half and bring 700 to 950 moves. The Claude queues are worked
through in **6 to 9 working days** (*estimate*; 2,900 to 3,100 moves), Codex in 1 to 2 weeks (about 2,800). That closes roughly
6,000 of the 17,452. The rest ends as documented stand-ins, T3 lines with a named route, or held rows; PLAN6 does not promise
those as names.

**Stop and replan** when: a route's 40-row pilot is under its threshold; the gate median over five kits passes 4 minutes; a kit
is held twice; the queue holds more than 10 unlanded kits or sits empty for 30 minutes with producers running; the map's check on
open records drops under 99 %.

---

## 1. Routes in detail

Classification rule (script: `plan6/tools/plan6_classify.py` then `plan6_queues.py`; their paths point at the lane scratch and the uncommitted map; inputs `plan5/assign/*`, `status/NAMES.tsv`,
`status/OPEN.tsv`, the map's `map_part*.tsv.gz`, `T3_PORT_QUEUE.tsv`). A record's target is the map's proven-tier name (P3, P2, P1,
LIB), else the tracker's `pdb_spelling` or `rtti` field. Shape is `binders` (the self already has the name), `token` (only the
name part differs) or `signature` (the code after the name differs).

| Route | Rule | P1 | P2 | P3 | Codex | Parked | All |
|---|---|---:|---:|---:|---:|---:|---:|
| R1 | target known, shape binders / token, no `t3` flag | 153 | 263 | 358 | 51 | 2 | 827 |
| R2 | same shape, `t3` flag set: a binder models the callee on a stand-in type, so the respell is a binder port | 132 | 346 | 362 | 6 | 0 | 846 |
| A | signature, target class has `engine/<Class>.h`, one row touched | 458 | 335 | 5 | 52 | 4 | 854 |
| H | signature, class has a header, several rows touched | 46 | 69 | 1 | 13 | 0 | 129 |
| N | signature, the target's class has no shared header yet | 227 | 50 | 226 | 83 | 25 | 611 |
| T1 | template unit or `?$` name, target known | 209 | 201 | 360 | 35 | 32 | 837 |
| T2 | template / STL family (C5, C6, D5, B8 and others), no target | 148 | 28 | 3,044 | 320 | 4 | 3,544 |
| E | `_$E` initializer / atexit pairs (C1, D1) | 0 | 563 | 1 | 0 | 0 | 564 |
| L | data, vftable names (C3, D3, B7, C2, D2) | 68 | 402 | 179 | 280 | 0 | 929 |
| D | no target anywhere: best-guess name with a basis line | 269 | 127 | 102 | 3,886 | 0 | 4,384 |
| G | `??_G` / `??_E` target, or family E1 | 539 | 49 | 16 | 19 | 0 | 623 |
| S | family D6 | 8 | 34 | 158 | 8 | 1,184 | 1,392 |
| CLOSED | D4, D5b, D7 | 26 | 217 | 1,198 | 0 | 301 | 1,742 |
| HELD | a `T3_PORT_QUEUE.tsv` line with unit `held` or a reason that says held or object mode | 62 | 21 | 16 | 3 | 1 | 103 |
| X | R0, U0 | 3 | 3 | 0 | 6 | 55 | 67 |
| | | 2,348 | 2,708 | 6,026 | 4,762 | 1,608 | 17,452 |

The columns are by PLAN5 lane; the queue files move one A record to P3 with its unit (P1 2,347, P3 6,027).

R1's 827 by tracker tier: T1 `other` 382, T1 `standin_alias` 160, T1 `signature` 34, T1 `access` 2, **T3 246** (the tracker expects
a unit change there although self and target differ only in the name part). The 85 % is a guess from the T1 rows; the pilot takes
20 T1 and 20 T3 rows and reports each rate.

Known weakness of the split: `rows_touched` in the assign files is incomplete (Review-18), so some A records are really H, and
the A sweep will hand those back with `several rows touched`. That costs 13 s a row and loses nothing.

**Per route: rows a kit, kits an hour, tool work.** Gate cost is flat at about 2 minutes (measured 64 to 105 s gate plus about
20 s finish on kits of 5 to 7 rows). **Estimate** for larger kits and for header kits, whose step 4b re-proves every includer.

| Route | Rows a kit | Producer time a kit | Kits an hour (one producer) | Moves a gate-minute | Tool work it needs |
|---|---|---|---|---|---|
| R1 | 30 to 40 | 5 to 6 min pre-proof (8 s a row) | 6 to 8 | about 15 *estimate* | TOOL-1 (not wired, untested: pilot of 40 rows, threshold 70 % proven) |
| A | 20 to 40 survivors, from 70 to 130 surveyed rows | 15 to 30 min of survey (13 s a row) | 2 to 3 | 10 to 15 (17 of 17 gated rows passed) | TOOL-2, then TOOL-3, TOOL-5 |
| R2 / H / N | 5 to 12 | 30 to 60 min of agent work | 1 to 2 | 3 to 5 (PLAN4: 17 to 37 moves an hour for two to three agents) | TOOL-6 for N; autoport's reason codes and field maps as input |
| L / E | 20 to 60 | 30 to 60 min | 1 to 2 | 10 to 40 (EP1 177, EP3 63, EP7 51 moves) | none new: the P4B_EP recipe and `respell_batch --headers` |
| T1 | 10 to 28 | 45 to 90 min | about 1 | 5 to 10 | TOOL-8 (explicit-instantiation recipe) would make part of it a sweep |
| D | 20 to 60 | names 10 min a unit at most, then apply_tokens + respell_batch | 2 to 4 | 10 to 15 (Codex kits: 20 to 36 moves in 122 to 272 s) | TOOL-7 (the pipeline in the repo for Codex), sibling-name packs |
| T2 | 5 to 15 moves a kit measured (C6) | - | - | 3 to 7 | pilot PILOT-T2 first: 40 rows, 10 or more moves, else documented stand-ins |
| G | 5 to 7 | - | - | about 3 | none funded; one constructor-port pilot (PILOT-G), then a T3 family line |

**Template families (owner rule).** A template instance whose T no source ties to its address stays a documented stand-in. D5b
and D7 are closed that way (lane B round 22), D4 too (P4A_D4S: 7 of 542, the E1 thin-row route ran out at 5 of 290). PLAN6 gives
them no kit. T1 is only the 837 instances with a proven target. T2 instances take their spelling from the STLport header retail
compiled (rulings R7d / R7e); C6 measured 5 to 15 moves a kit and is paused, so T2 is last and pilot-gated.

**Compiler-generated.** The `??_G` thin-row recipe works only where a landed emitter of the class exists and compares equal
(CCombatAction style: AP_GD_1, 7 moves). Run a1: 0 new of 148; reasons emitter leaf differs 56, no landed emitter 31, different
copy 21, callee claimed 19. The 623 G records wait for one pilot of the constructor-port route (the constructor row moves onto the
shared header with the destructor declared, so the compiler emits `??_G`); under 10 moves from 40 rows it becomes one T3 family line.

**Best-guess fill.** 4,384 records have no name in any source (PDB sets, map candidates aside, RTTI, vendor signatures). Rule as
before: a name in the PDB style of the class's siblings, one `descriptive_names.tsv` line with a concrete basis, never over a
proven name. 3,886 of them are Codex's (libpk, audio SDK, game tail). The 2,271 F2d lines are names already landed that lack a
basis line: they ride as DESCRIPTIVE riders in the unit kits and the coordinator finishes the rest last.

**Link-consistency items** (link probe, 7d81a86893; only what the tracker does not already count: the 8,756 naming splits of the
probe are the tracker's `split_*` records and close with the routes above):

| Item | Size | Plan | Tracker moves |
|---|---:|---|---|
| vftable slot placeholders and vftable / RTTI COMDAT references left after alias v2 | 1,311 + 798 | TOOL-10: extend `vft_alias.py` (366 carry the address in the class name) | none (build input) |
| references from deleting destructors, TU helpers, static initializers | 1,327 | TOOL-10: the census records every relocation of the object | none |
| data globals no row defines | 1,641 + 77 | TOOL-11: generated data TU; names come from the L route where tracked | with L |
| strong duplicates, one spelling at several addresses | 385 | naming: the X3 / D6 set as the linker sees it | with S / X3 |
| strong duplicates, local copies and helpers | 2,976 + 175 | TU grouping (Option S) or declaration-only: not naming | none |
| wrong bindings (resolve to the wrong code) | 2,458 pairs | close when the target row takes the caller's spelling; list regenerated per census delta | with R1 / R2 |
| code targets with no catalog row | 109 | landing lane | none |

They are lines 9 to 14 of `queue/coordinator.tsv`.

**Held rows.** 103 open records carry a T3 line that marks them held: 67 lines of T3 unit `held`, 45 whose reason says held, 1
that names object mode (113 lines on 103 addresses; no line names compile order). The match is a text search, so read the line
before treating a record as blocked. They are listed per producer as `closed:<P>:HELD:<family>` lines and get no kit. Rows held
for object mode or compile order in the landing lanes (owner 2026-11-24) are mostly not naming records and are not counted here.

## 2. The order and why

Rank is moves per hour of the scarce resource. With a 2-minute gate that resource is producer time (CPU for the sweeps, agent
attention for hand kits), so:

1. **TOOL-2 and TOOL-1** (coordinator or the live pipeline agent, 3 to 5 hours together). Without TOOL-2 the pipeline refuses
   every address outside `assign/a`; without TOOL-1 the 827 cheapest records are handed back as `plain_respell_route_not_wired`.
2. **Resume kits**: P4A_CWM1 (15 moves, one LEAFEQ map line missing), P5C_HS_2 (surveyed, about 8 moves), P4B_R24A (2 to 3 moves,
   bundle). These are paid for already.
3. **R1 sweep** in every producer: 827 records, about 1.8 core-hours of pre-proof, about 24 kits.
4. **A sweep**: 854 records, about 3.1 core-hours, 1 to 13 kits depending on TOOL-5a; background work. Its hand-back lines (reason codes, measured field maps,
   opt-ins it added) are the input of step 6, which is why it runs before the hand kits. Run s1 (lane A, 1,590 decisions: A 546,
   R 200, handed back at triage 844) is in flight at the time of writing; its 40-row A sample proved 1.
5. **L then E** (P2): data names first, because an initializer pair closes through its datum's name.
6. **Hand class-unit kits**, largest first, one header per kit. A unit's header port pays back in every later kit that includes
   the header, so the big units come first inside this step. N units wait for TOOL-6.
7. **T1**, by template family, largest first; one shared model per kit.
8. **D** in the Claude lanes (498 records), with the F2d riders of the same units.
9. **Pilots**, one kit each, in a quiet hour: PILOT-T2, PILOT-G, and D6 if the owner funds it. A pass appends the family's lines
   (already listed at the end of each queue file) to the live order.
10. **Coordinator table lane** runs beside all of this (no compile): X4, X5, X6, X2 first, the map's 124 best-guess-v-PDB
    disagreements, then X8a, X9, X1, X7; F2d and the comment sweep last.

The symbol map is rebuilt after each census delta (32 s warm). New proven-tier names move records from D, N or T2 into R1 or A;
the coordinator reruns `plan6/tools/plan6_classify.py` and `plan6_queues.py` and only appends lines.

## 3. Producers and the split

- **Why three Claude producers and not more.** Four cores: the landing queue uses one while a kit lands, each pre-proof stream is
  one core and one process, hand probes are short `cl.exe` runs. Two heavy runs at a time (`gate_slot.sh` has two slots) plus the
  queue leaves one core, which is what kept gate times at 64 to 105 s in the pilot. A fourth producer would only stretch every
  compile. The gate has room for all of them: three producers at 2 to 6 kits an hour are 12 to 36 gate-minutes an hour.
- **Why not fewer.** Hand kits are attention-bound, not CPU-bound. While P1 and P2 run sweeps, P3's work is mostly reading and
  short probes.
- **Split = PLAN5 lanes.** P1 owns lane A's units, P2 lane C's, P3 lane B's, Codex its own. PLAN5's generator already joins
  classes and groups that share a record into one component and puts a whole component in one lane (`split_components` 0), and
  the lane owns the unit's shared header. One unit is split between non-parked lanes in today's data
  (`group:NUISystem::CFrontEndScreen`, one record each in A and B): P3 takes both (checked: no unit name is in two queue files). Parked D4 / D6 records that sit inside a
  producer's class unit are listed in that producer's file as closed or waiting for the pilot (CLandscapeBackgroundPatch 221,
  CTCCarryable 130), so the unit has one owner.
- **Shared rows and headers.** `SHARED_ROWS.tsv` (2,052 rows) and `RESERVED.tsv` keep their PLAN5 meaning: check pending kits and
  pending decisions before staging a shared row, first landed edit wins, never stage a RESERVED item of another lane. One header
  kit per class at a time. A producer that needs another producer's header sends decisions, not edits.
- **Queue files** (`plan6/queue/`): `P1.tsv` 83 lines, `P2.tsv` 106, `P3.tsv` 138, each ordered; `codex.tsv` 2,542 unit lines,
  **unordered by the owner's wish**; `coordinator.tsv` 22 lines. Rows of the three resume kits are left out of the sweep batches. A `batch:` line lists its addresses; a unit line gives the count
  and the route mix, and its addresses are the unit's lines in `plan5/assign/<lane>/`. `est_moves` is records times the route's
  rate: an estimate for sizing, not a target. No file holds a name.
- **What happens to PLAN5.** `assign/` and RESERVED stay and are regenerated by `plan5_assign.py` after a census, as before.
  The order in PLAN5 section 8.2, the briefs' round lists and the three PAUSE_STATE queues are superseded by the queue files,
  except the three resume kits. The pilot autoport kits already took lane A rows (AP_CIE_1, AP_NBQ_1, AP_EIPB_1, AP_GD_1,
  PL_A2_1); they are landed and out of the open set.
- **Stale lists.** Before each kit a producer reruns `naming_status.py --out <its scratch>` (8 to 11 s) and skips records no
  longer open. Queue lines are not edited for that.

## 4. Stop and replan triggers

| Trigger | Threshold | Action |
|---|---|---|
| R1 pilot | under 70 % of 40 rows proven by respell_batch | fix TOOL-1 before the sweep; do not hand-respell |
| A sweep | under 20 % ported over the first 100 rows (**the s1 sample is at 1 of 40**: reasons definition not found 18, compile 16, other 5) | stop the sweep, do TOOL-5a first, sample again |
| Hand kits | three kits in a row under 5 moves in one producer | that producer moves to its next route; units get T3 lines |
| T1 | first three kits under 10 moves each | TOOL-8 before more T1 |
| PILOT-T2 / PILOT-G | under 10 moves from 40 rows | family closed: documented stand-ins / one T3 family line |
| Gate | median over five kits above 4 minutes, or a header kit above 10 | check orphaned `cl.exe` (GOTCHAS), then cut to two producers |
| Queue depth | more than 10 unlanded kits | producers pause building (kits go stale); below 3, resume |
| Queue idle | 30 minutes empty with all producers running | supply-bound: do the next tool item, not a fourth producer |
| Held kits | the same kit held twice | decisions only (PLAN5 5.3) |
| Map check | proven-tier agreement on open records under 99 % after a refresh | stop map-driven decisions until the disagreeing source is demoted |
| Census | tracker moves differ from the kits' EXPECTED_MOVES by more than 5 % over a delta | stop sweeps; find the cause first |
| Codex | a package lands under 70 % of its kits | coordinator sends the failing gate steps; the size cap drops to 20 records |

## 5. Time estimates (the owner's wish for ever-faster renaming)

All *estimates*, from the measured costs: 8 s a row to prove, 13 s a row to survey, about 2 minutes a landing, PLAN4's 17 to 37
agent moves an hour, Codex's 653 moves on its best landing day.

| Route | Work | Finish |
|---|---|---|
| TOOL-2, TOOL-1 | 3 to 5 hours of tool work | day 1, morning |
| R1 (827) | 1.8 core-hours pre-proof, about 24 landings (50 minutes of gate) | day 1 |
| A (854) | 3.1 core-hours survey, 1 to 12 landings; after TOOL-5a | day 2 |
| L + E (1,493) | about 25 to 40 kits, mostly P2 | day 2 to 4 |
| R2 / H / N (1,586) | about 80 to 120 hand kits over three producers | day 2 to 6 |
| T1 (837) | about 15 to 30 kits, mostly P3 | day 3 to 6 |
| D, Claude lanes (498) + F2d riders | about 15 kits | day 6 to 8 |
| Pilots T2, G (and D6) | one kit each; a T2 pass adds 2 to 3 days | day 4, then by result |
| D, Codex (3,886) and its other units | 80 to 200 kits in packages through the owner | 1 to 2 weeks |
| Coordinator tables (X lines 1,700, F2d 2,271) | no compile | X in week 1, F2d last |

Rate over the plan: day 1 to 2 about 400 to 500 moves a day from the sweeps (against 300 to 500 a day for three agents in PLAN5's
estimate, which the hand routes then return to). What would make it faster again is in section 6: the larger steps are TOOL-5
(more of A lands by tool) and TOOL-8 (T1 becomes a sweep).

## 6. Tool improvements by yield

Yield = estimated moves unlocked per hour of tool work. All *estimates* except the measured inputs named.

| # | Tool item | Tool hours | Unlocks | Yield |
|---|---|---:|---|---|
| TOOL-1 | (started by the live agent) Route R in `pipeline.py`: triage emits the KIT line, `apply_tokens.py` for token shapes, throwaway prep + build as pre-proof, `pl_kit.sh` R.tsv path tested | 2 to 4 | 827 records, about 700 moves | about 200 an hour |
| TOOL-2 | `reserved.py` reads `plan6/queue/<producer>.tsv` (own file allowed; other producers, RESERVED and pending kits refused) in place of the hard-wired `assign/a` and the PAUSE_STATE lists | 1 | P2 and P3 on the pipeline: 598 A + R1 records now refused | about 250 an hour |
| TOOL-5a | Autoport `definition_not_found` and prelude compile failures on the rows the pilot classes left (34 of the 40 sampled) | 2 to 3 | decides whether route A is 20 or 250 moves | first, before the A sweep |
| TOOL-3 | Gate step 4 (recheck + strict vland regrade) inside `build()`: a row whose behaviour test no longer links drops before the gate | 2 | one gate round and one rebuild per affected kit (PL_A2_1 lost 1 of 9 rows this way) | saves time, about 30 moves an hour equivalent |
| TOOL-4 | Symbol map refresh and `map_to_decisions` for every lane in the census-delta step; Codex leads regenerated to `plan5/codex/MAP_LEADS/` | 1 | keeps R1 / A supply current; about 70 new anchors a refresh | about 50 an hour |
| TOOL-5 | Autoport: accessor rewrites for smart-pointer members (`CDefPointer<>`, `std::list<>`), prelude chosen by measured layout, local text the header supplies dropped, refuse non-override virtuals | 4 to 6 | in-scope rate 36 % towards 50 %: about 100 to 150 more moves from the 854 | about 25 an hour |
| TOOL-6 | Generate the missing `engine/<Class>.h` for N targets (`gen_class_headers.py`), then feed N to the A sweep | 3 to 4 | 611 records become A / H candidates, about 100 to 150 moves | about 35 an hour |
| TOOL-7 | The pipeline stages Codex can run, committed under `tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/` (in progress by another agent) | - | Codex's 4,762 records on the same route | large, already funded |
| TOOL-8 | Template recipe: explicit instantiation on the STLport / engine template header, proof by leafeq, kits by family | 8 | T1 837: about 150 moves more than by hand; decides whether T2 is worth a pilot | about 20 an hour |
| TOOL-9 | Two-worker prove (one worktree per worker, shared object cache) | 2 | halves survey wall time (3.1 hours to 1.6) | time only |
| TOOL-10 | Link generators: `vft_alias.py` for address-suffixed classes, census of every relocation | 8 | 3,436 unresolved externals, no tracker move | link only |
| TOOL-11 | Data TU generator (types from the PDB layouts, bytes from retail) | days | 1,718 unowned globals | link only |
| TOOL-12 | `pk_all` batch mode (70 times faster step 5) | 3 | little now that a gate is 2 minutes | low |

## 7. Open questions for the owner

1. **Best-guess over closed families.** D4, D5b and D7 (1,742 records) end as documented stand-ins under the "never guess a T"
   rule. Confirm that they count as finished, or say that a style name is wanted there.
2. **D6 (1,392 shared stand-in names).** PLAN5's pilot (about 40 addresses, 20 or more moves to continue) was never run. Run it
   after the sweeps (by Codex, as PLAN5 said, or by P3), or close D6 as documented stand-ins now?
3. **T2 (3,544 STL instances without a target).** One 40-row pilot, then stop under 10 moves: agreed?
4. **Link-only tool work** (TOOL-10, TOOL-11) moves no tracker record. Do it now beside the naming queue, or after it?
5. **Codex hand-off cadence.** Codex's route is bounded by how often a package reaches the coordinator. One package a day, or
   one as soon as three kits are ready?

### Owner answers (2026-12-18)
1. D4, D5b and D7 count as finished as documented stand-ins.
2. D6: run the 40-row pilot after the sweeps (Codex or P3); continue only at 20 or more moves.
3. T2: one 40-row pilot, stop under 10 moves.
6. Route A: fund TOOL-5a (2 to 3 hours) first, then sample again.
Questions 4 and 5 keep their defaults: link-only work after the naming queue; Codex sends a package once it holds three kits (START_HERE).

### First measurements after PLAN6 (P1, 2026-12-18)
- **R1 is not a plain-respell route.** All 200 lane A token and binder decisions were run. Binders (139): 0 proven; they need a
  declaration port in the binder row (free-function stand-in 52, special member / template stand-in 57, signature 12, class 10,
  member name 7). Tokens (61): 4 proven by respell_batch; 45 refused by the header policy (all 37 `??_G` class respells among them),
  so tokens go by autoport. The R1 trigger fired: R1 records move to the R2 binder-port and A routes; the R1 estimate of 700 moves is withdrawn.
- **TOOL-5a, first pass.** `definition_not_found` is constructors and destructors (64 of 546 A rows): autoport has no path for
  initializer lists and base constructors. The compile failures are a long tail (19 error mixes in 23 rows). A survey: 51 rows run, 2 ported.
