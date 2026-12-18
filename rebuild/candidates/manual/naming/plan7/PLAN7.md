# PLAN7: the rest of the naming queue, two Claude producers plus Codex

Owner, 2026-12-18: "Once these agents finish, run a new full naming census, give me naming percentages and then replan the fastest
most efficient route for the queue to be done", then "After the plan, continue with 2 agents working through the queue" (normal
agents, not workflows).

Base: FullDecomp 7eefa5473e. The tracker `naming/status/` was regenerated at 0678a6ce2f. The symbol map was refreshed at 7eefa5473e
(scratch only). PLAN7 replaces PLAN6's order, producers and stop rules. PLAN6's route definitions (section 1) still apply, and so do
PLAN5's ownership files (`assign/`, `RESERVED.tsv`, `SHARED_ROWS.tsv`), its gate and its rulings. Counts are measured unless they
are marked *estimate*.

## 1. Where it stands

| Measure | PLAN6 base | Now |
|---|---:|---:|
| done (agree_pdb + agree_std + agree_proc) | 42,818 (65.63 %) at a37790d255 | **42,936 (65.81 %)** |
| named incl. best guesses (+ agree_descriptive) | 45,752 (70.13 %) | **45,961 (70.45 %)** |
| done incl. the 1,742 D4 / D5b / D7 records the owner ruled finished as documented stand-ins | - | **44,678 (68.48 %)** |
| agree_pdb | 36,898 | 36,994 |
| open addresses (tracker tiers) | 17,026 at f48255d228 | 16,420 |

Of 65,242 tracked addresses, 16,887 are open records, including 432 hinted agree_unverified. Their routes (`plan6_classify.py` at
HEAD) and lanes:

| Route | Lane A | Lane B | Lane C | Codex | Parked | All |
|---|---:|---:|---:|---:|---:|---:|
| R binder / token respell (R1 + R2) | 274 | 703 | 586 | 55 | 2 | 1,620 |
| A one-row member port | 481 | 5 | 338 | 51 | 4 | 879 |
| H several-row header port | 47 | 2 | 62 | 13 | 0 | 124 |
| N class has no header yet | 227 | 219 | 51 | 73 | 25 | 595 |
| T template (T1 with a target, T2 STL without one, D5b / D7 closed) | 361 | 4,606 | 226 | 320 | 36 | 5,549 |
| G `??_G` / `??_E` (D4 closed: 542) | 534 | 15 | 48 | 19 | 542 | 1,158 |
| E initializer / atexit pairs | 0 | 1 | 563 | 0 | 0 | 564 |
| L data and vftable names | 67 | 175 | 390 | 280 | 0 | 912 |
| S D6 shared stand-in names | 0 | 0 | 0 | 0 | 1,389 | 1,389 |
| D no name in any source (best guess) | 269 | 100 | 126 | 3,535 | 0 | 4,030 |
| X R0 / U0 | 0 | 0 | 0 | 0 | 67 | 67 |

Records with a proven or candidate target, excluding S, X, D and the closed families: lane A 1,543 (G 532, A 428, N 196, R 151, T 150),
lane B 593, lane C 623, Codex 219, parked 61. Everything else has no target.

## 2. What today measured (the facts the order rests on)

1. **Dense class units pay; scattered batches do not.** Kits that took one class's records together landed 7 to 15 tracker moves each:
   P4A_CWM1 15, P3_NUIFWD 12, P2_VIL_3 10, P2_BF_1 9, P2_HS_2 8, P3_INVFWD 7. The twelve header-port kits on PLAN6's `batch:` R2 / H units
   landed 29 moves in about five agent-hours, roughly 6 moves an agent-hour and 0 to 3 a kit. PLAN6's hand-kit trigger (three kits in a
   row under 5 moves) fired for both producers.
2. **The hport first pass ports little on those units:** 4 of about 550 outcomes ported. The refusals:

   | Reason | Count | What PLAN7 does |
   |---|---:|---|
   | reserved_or_in_flight | 161 | 154 are binder rows owned by another Claude lane: lane A 80 (no producer was running), B and C 51, parked 17. **Two producers now own all three Claude lanes (`FABLE_LANE_ALSO`).** The other 54 are CODEX rows: see section 5 |
   | compile | 56 | hand |
   | touches_several_rows | 40 | hand, in the class unit |
   | name_evidence_too_thin | 37 | stays open until a second source turns up |
   | data_record | 33 | data units (L) |
   | template_T_unproven | 30 | the T2 pilot decides |
   | target is a template, constructor, operator or template class | 98 | hand, in the class unit; constructors by the G pilot's route |

3. **R1 is not a plain respell route** (P1 run s1: binders 0 of 139, tokens 4 of 61). **Route A** surveys 2 of 51.
4. **Initializer pairs are a tail.** EP8 and EP9 landed 5 moves each, against EP1's 177. 556 of the 564 E records have no target, so
   they are best-guess work.
5. **The D6 pilot has not run as the owner set it.** P3_D6_1 had 3 rows and 5 moves, and the forwarder kits (INVFWD, NUIFWD, DABFWD)
   mined the `_Forward` stand-ins (13 are left). The 1,389 left are names such as `?Get`, `?Run`, `?Clear` with no candidate.
6. **Codex is the largest producer.** Packages 02 to 05 landed 19 of 19 kits, 402 assignments (230 + 172). Package 05 also brought 148
   proposal folders (2,735 proposals, no stage directories yet).

## 3. Producers and the split

- **Q1** (kit prefix `Q1_`): PLAN5 lane A's records, `plan7/queue/Q1.tsv`. Settings `FABLE_LANE=P1 FABLE_LANE_ALSO="P2 P3"`.
- **Q2** (kit prefix `Q2_`): lanes C and B, `plan7/queue/Q2.tsv`. Settings `FABLE_LANE=P2 FABLE_LANE_ALSO="P1 P3"`.
- **Codex:** its own units in the order it chooses (owner 2026-12-18), plus section 5.
- **Coordinator:** the landing queue, kit checks, rulings, census deltas, and section 6.

Both Claude producers may stage any lane A, B or C row. That ends the 154 lane refusals. Three things keep them apart:

- the queues: each producer works only its own queue's units;
- an in-flight file per producer: the addresses of the unit being built, selves and binder rows, written before staging. Each
  producer's `FABLE_PAUSE_FILES` names the other's file;
- the pending scan: a committed but unlanded kit's rows stay refused.

First landed edit wins. A clash means a rebuild, not a wrong landing. CODEX rows, RESERVED lines and parked rows stay refused. The
exception is an explicit queue listing, which is how the D6 pilot's parked addresses become Q2's (PLAN6 P3.tsv `addr:` line form).

Two producers, as the owner asked: the gate has room (2-minute landings), and hand kits are attention-bound, not CPU-bound. Gate
slots stay at two.

## 4. The order (both queues)

`plan7/tools/plan7_queues.py` writes the queues from the classify output.

1. **One dense class unit.** The producer's largest class: Q1 `class:CGameScriptInterface` (37 records), Q2 `class:NCreatureMode` (26).
   Run the hport first pass, then hand ports, in one kit per header.
2. **The pilots, early.** They decide about 6,000 records, more than a third of what is open. Samples are in `plan7/queue/PILOTS.tsv`.
   - Q1, PILOT-G: 40 `??_G` / `??_E` records with a target. Route: the constructor row moves onto the shared header with the
     destructor declared, so the compiler emits `??_G`. Under 10 moves, the family gets one T3 line and no more kits.
   - Q2, PILOT-T2 (queue item 2): 40 STL records, spelt from the STLport header retail compiled (R7d / R7e). Under 10 moves, the
     family becomes documented stand-ins.
   - Q2, PILOT-D6 (item 4): 40 parked D6 records. Continue only at 20 moves or more (owner answer 2).
3. **The remaining dense class units, largest first.** Q1 has 231 records in 50 classes; Q2 has 368 in 71. Each unit takes every
   targeted record of its class across routes R, A, H, N, T and G.
4. **Data units:** route L with a target, by family. Q1 has 54, Q2 has 134.
5. **Sparse targeted batches** (Q1 1,218, of which G is 532 and waits on PILOT-G; Q2 715). Run the hport first pass; hand-port only
   where the port is one edit.
6. **Best guesses last:** records with no target outside the closed and pilot families (Q1 504, Q2 2,307, E among them). Use the
   PLAN6 rule: retail style for the class, one `descriptive_names.tsv` line with a concrete basis, never over a proven name.

Before each unit the producer reruns `naming_status.py --out <scratch>` (8 s) and skips records no longer open. Queue lines are not
edited for that. After each census delta the coordinator reruns `plan6_classify.py` and `plan7_queues.py`.

## 5. Codex

Codex keeps its own order. Four additions, all in `plan7/handoff/` and listed in CODEX.md:

1. **`CODEX_C3D970.md`**: the 0x00C3D970 CCoda3DSource constructor (coordinator ruling: Option S thin row of 0x00C3DFD0). P3's
   proven body, decision lines and evidence are in it. It also covers 0x00C3F660 / 0x00C3F7B0. Their agree_pdb status
   (`??0C3DAnimationUtil@@QAE@XZ`) and the map's P1 vftable names at 0x012B5D40 / 0x012B5DE0 come from a propagated label and are
   wrong at those addresses: they are the CSalMixerLimiter MMX / SSE2 constructor copies. Read vftable slot 0 and the scalar deleting
   body question first.
2. **`CODEX_BINDER_ROWS.tsv`**: 60 Claude records whose binder ports need a CODEX row. Each line gives the binder row, the record and its
   PDB spelling. Codex makes the binder edit in its next kit that touches the row, or releases the row by name in its STATUS.md.
3. **Blockers:** CODEX C10 0x0055A3D0 blocks 0x0055AC90. 0x0055C4A0 (lane C, now Q2) blocks 0x0055BC30.
4. **The 148 proposal folders from package 05** are Codex's to stage. Kits of up to 40 assignments; send a package once it holds three
   kits or more (START_HERE). The landing queue takes them the hour they arrive.

## 6. Coordinator lane

- Land and check kits as they come. Rerun the census delta and the map after every 10 or so landings. Regenerate `naming/status/`.
- Rulings within the hour. Collect `NAME_FIXES.tsv` hand-backs.
- Backlog: pl_decledit orphan `__declspec(noinline)` / `#pragma optimize` blocks, then rebuild P1_DECL_GAME_1 / PK_1 / CDOP_1 / HLP_1.
  Decl route rule (c) and the hthin route (uncommitted in the P1 worktree, tests first).
- A comment fix rides the next kit that touches CThingBuilding.h: 0x0072F9E0 is a binder, not the self row.
- PLAN6 `queue/coordinator.tsv` lines 1 to 22 stand. Link-only tools (TOOL-10, TOOL-11) come after the naming queue (owner default).

## 7. Stop and replan

| Trigger | Threshold | Action |
|---|---|---|
| Dense units | three kits in a row under 4 moves in one producer | skip to that producer's step 4, then step 5 |
| Pilot | under its threshold | close the family as stated in step 2 |
| Sparse batches | 20 records surveyed with fewer than 2 moves | stop the batch kind and move to the next |
| In-flight clash | the same row staged by both producers twice | coordinator splits the class between Q1 and Q2 by name |
| Gate | median over five kits above 4 minutes | look for orphaned `cl.exe` (GOTCHAS), then one producer pauses |
| Queue depth | more than 10 unlanded kits | producers pause building |
| Codex | a package lands under 70 % of its kits | coordinator returns the failing gate steps; kit size cap 20 |
| Census | tracker moves differ from the kits' EXPECTED_MOVES by more than 5 % over a delta | stop; find the cause first |

## 8. Time (*estimates*)

| Work | Records | Moves | Time |
|---|---:|---:|---|
| Dense class units, both queues | 599 | 250 to 300 (8 to 15 a kit, measured) | 2 to 3 days |
| Pilots G, T2, D6 | 120 | 10 to 60, then by result: up to about 350 more from T2, about 150 from G | half a day each, early |
| Data units | 188 | about 75 | 1 day |
| Sparse targeted batches | 1,933 | 150 to 300 | 2 to 4 days |
| Claude best guesses | 2,811 | 300 to 900 named (best-guess column) | about a week |
| Codex: 2,735 proposals in hand, then the rest of its 4,800 records | | 2,000 to 2,800 | 1 to 2 weeks, set by the package cadence |

Two producers at 12 to 20 moves an hour together give about 250 to 400 moves a day on the targeted work. *Estimate* at the end of the
targeted Claude work (about a week): done about 67.5 to 68 % (70 to 70.5 % with the closed families). With Codex's package of
best-guess names and the Claude best guesses, about 75 to 78 % named including best guesses. The remainder ends as documented stand-ins,
T3 lines with a named route, or held rows.

The two largest speed-ups left: a constructor and initializer-list path in autoport and hport (98 refusals plus route A's
`definition_not_found`), and the T2 recipe if its pilot passes.

## 9. Results so far (appended as they come)

- 2026-12-18 20:24: Q2_NCM_1 landed (15 rows, 11 moves) and Q1_GSI_1 landed (22 rows, 22 moves). The two first dense units gave 33 moves.
- 2026-12-18: **PILOT-T2 passed, 13 of 40** (threshold 10; kit Q2_T2_1). The self rows define the member from the shared STLport
  header (explicit instantiation for template members), and each T is taken from the landed caller's binding spelling. The other
  27 records fall into two groups. Some have a T that is itself a stand-in (it waits for the element's own name). Others have
  row-local list or tree binder models that need rewrites, and a list-find trio that needs the 0x0041E6D3 out-of-line recipe.
  T2 stays open as kits of about 10 moves on self-only and one-binder records, worked when the queue order reaches them.
- 2026-12-18 20:43: Q1_GSI_2 landed (17 binder rows, 2 moves: 0x008ABED0 and 0x004AF3C0). Correction to the Q1_GSI_1 README:
  0x0089AC80 and 0x008A9AE0 call FindAllMessages (0x006178F0), not 0x008ABED0.
- 2026-12-18: **PILOT-G closed, 0 of 40** (threshold 10). The family gets one T3 line (`PILOT-G` in T3_PORT_QUEUE.tsv) with the four
  blockers. (a) Derived destructors missing from the landed constructor models: a bespoke two-row port per class. (b) Pick-any debt
  in emitter units whose optimize pragma differs: a coordinator item. (c) CODEX-claimed callees. (d) STL `_Rb_tree` destructor pairs.
  Route G gets no more kits. Ruling: `??_E` thin rows over a weak-alias emitter are out of scope until a gate proves the grader binds
  the weak alias.
