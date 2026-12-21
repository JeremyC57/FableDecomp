# AUTO1: what of the link-breaking naming work can be automated, measured (2026-12-21, v3)

Written for main and the owner. Two AUTO1 runs produced this. The first (17:15 to 20:17 UTC) built the tools and two pilot kits. The
second (from 20:20) took four pilots through the gate, checked the first run's conclusions and rewrote the plan on census refresh 40.

- Nothing was landed, shipped, queued, committed or claimed. Every build and gate ran in the borrowed `$S/wt_gen4`; kit outputs went to
  `$S/auto1/kits`, never `codex_review/kits`.
- This file holds no PDB-derived names (addresses only). Those stay in `$S/auto1/work` and `ASSIGN.tsv` (scratch only).
- "Measured" means built and graded here, or read first-hand from another agent's gate log (named each time). Everything else is marked
  **estimate** with its source.
- "The gate" is the unmodified `land_check.sh` (through `gd_gate.sh`), including step 6b and the step 8 tracker-move simulation.

## 1. Short answer

- **Where the count stands (census 40, 70ffef6094):** 3,864 open link-breaking addresses (group 1: 2,397, group 2: 1,396, group 3: 71).
  1,105 of them belong to a queued or paused kit. **2,759 are free**; `ASSIGN.tsv` gives each one exactly one method.
- **The free automatic pool is small, and smaller than the first run said.** Tool rows that move the tracker with no ruling and no
  tool change: **45** (generator 16, thin home 29). 31 of the 45 already passed a pilot gate. The first run's plan said 96.
- **The gate is far harder on generator rows than the compile and build rates showed.** The first run's two kits: 61 rows built,
  33 pass the gate (54 %), and 11 (18 %) move the tracker with no ruling. P2 needed five gate runs and P1 five.
- **Every stop was predictable.** I wrote the checks the first run lacked (`probe2.py`, `probe2b.py`, `tier2.py`, `direction.py`,
  `xclass.py`). A third generator pilot (P4) tested them on rows they had not seen: the screens as they stood called 24 rows ready, the
  build proved 7 and the gate passed 5. Fourteen emit a pick-any copy that differs from retail under a new name; that check is now a
  screen too.
- **A second form for the same rows already exists in the tree: the thin home.** The self row becomes an Option S thin row of the
  caller's unit, which already emits the function as an identical pick-any copy (`pl_hthin.py`, `respell_batch --hthin`; about 2,800
  rows in the tree are thin include rows already). It copies no class model. Pilot P3: 33 homes in, 18 built by the stock tool,
  15 pass the gate, and all 15 keep the naming rules. The four rows that the strict header regrade refused as generator rows pass
  it as thin homes.
- **Two tool changes and two answers would raise the pool** (sections 5 and 8):
  - F6 (the thin-home proof takes callee name pairs): +44 tracker-moving rows;
  - F1 (the strict header regrade honours the owner's cleanup exception): +5 free rows, and 57 rows inside LF22's two paused kits
    (53 of the 57 can be rebuilt as thin homes instead);
  - Q1 (link-fix rows whose tracker status does not move): +106 link-fix rows; Q2 (made-up scopes): +7.
- **Hand or blocked:** about 2,290 hand rows, 169 blocked, 29 waiting on the class-rename path. A resolver can decide the name for
  81 % of the free rows from the evidence, but a tool can write a gate-passing edit for about 3 % (11 % with the rulings, the tool changes
  and the methods that have no gate pilot yet). The barrier is the edit, not the decision (section 7).
- **Honest rate for two agents:** about 470 tracker moves from landing the 8 queued kits; about 125 to 165 plus GEN_G01 (at most about
  220) from the paused kits (**estimate**); about 43 from new tool rows; then the tool lane is empty. Hand work adds 40 to 80 a day (**estimate**). Section 9.

## 2. Counts at census 40

| | g1 | g2 | g3 | all |
|---|---:|---:|---:|---:|
| open at census 40 | 2,397 | 1,396 | 71 | 3,864 |
| queued kits (GEN_V01 199, GEN_B04 180, GEN_V02 76, GEN_SO_P1 53, GEN_SO_2 16, PB1_TINST_2 10, LF22_LIST_1 7, LF21_VECOVF_1 4) | 531 | 14 | 0 | 545 |
| paused kits (GEN_G01 332, LF22_TINST_B1 105, LF22_TINST_X1 30, GEN_B05 24, PB1_TINST_1 20, PB1_HDRHOME_2 11, LF22_RBDEBT_1 11, PB1_HDRHOME_3 8, LF22_RBTREE_1 6, LF22_TINST_R4B1 5, PB1_TOKRESP_2 3, LF22_PUSHHEAP_1 3, PB1_MAPRESP_1 2) | 413 | 147 | 0 | 560 |
| free | 1,453 | 1,235 | 71 | 2,759 |

- Free rows by status: split_unknown 1,422, standin 708, split_fixable 523, agree_unverified 38, rtti_conflict 34, split_pdb_multi 19,
  rtti_identified 13, catalog_standin 2.
- Free rows by binder bucket: PID 503, U 642, PDF 396, SDF 322, SID 84, no bucket (stand-ins and unprobed) 812.
- GEN_G01 was planned, never built. GEN4's own note expects fewer than 332 rows: rows with a real class token are held, 112 in its
  example.
- The r39 to r40 change is in section 10.

## 3. Ranked methods

Columns:
- **free rows**: rows `ASSIGN.tsv` gives the method at census 40, after every screen and every pilot stop.
- **compile**: MATCH or RELOCATION_MATCH, and the emitted COMDAT is identical to the caller's copy.
- **build**: `respell_batch` prep and build prove the row.
- **gate**: rows in the passing run of the unmodified gate.
- **allowed**: gate-passing rows that also keep the naming rules the gate does not check (direction, one name per address).

| rank | method | free rows | compile | build | gate | allowed | cost | failure modes |
|---:|---|---:|---|---|---|---|---|---|
| 1 | Generated and self-only renames (GEN4's tools, unchanged) | 32 self-only | rename only | 524 of about 570 candidates (92 %) | **524 of 524 built rows, 5 kits of 5 at the first gate** (GEN4's logs, read first-hand) | 524 | 8 to 23 min a gate | pools used up; vendor rows need the SDK check first |
| 2 | **Thin home** with the stock tool (Option S thin row of the caller's unit, `--hthin`, edit `none`) | 29 | 94 of 544 pass every screen; the stock tool can prove 43 of them | **P3: 18 of 33 (55 %)**; the two screens added afterwards reproduce the build row for row | **15 of the 18 built (83 %), 15 of the 33 homes in (45 %)**, three gate runs | 15 | 3 to 5 min a build, 14.5 min a gate at 15 rows (step 6b 8 min) | the caller's unit defines other strong functions or data (62 rows); a landed row includes the home (25); the unit's vftable has a BAD slot; the landed test prototypes the old self |
| 2a | Thin home where the HEAD row and the caller's copy name a callee differently | 44 | same | 0 of 14 in P3: the `--hthin` proof reads no callee pairs | none | - | - | needs tool change F6; after F6 the rate is an **estimate** (rank 2's) |
| 3 | Generator (tinst3), **screened** rows of tiers A, A_local and B | 16 | 383 of 471 (81 %) | **P4 (rows the screens had not seen): 7 of 24 (29 %)**; with the pick-any debt screen added afterwards, 7 of 9 | in-sample (P1, P2): 18 of 18 screened rows passed; **prospective (P4): 5 of 24 (21 %)**, 5 of the 7 built | 16 with no ruling (11 in P1 and P2, 5 in P4), 7 with Q2 | 1.5 to 5 s a row to generate, 6 to 40 s a row to screen, 15 to 18 min a gate at 17 rows | a new differing pick-any copy (14 of 24); callee outside the kit; a differing copy in a landed non-binder; a landed includer; wrong direction |
| 3a | The same generator **unscreened** (the first run's kits P1 and P2) | - | same | 61 of about 69 eligible | **33 of 61 (54 %)**, five gate runs a kit | 28; **11 (18 %) move the tracker with no ruling** | P2: 59 min of gate time for 17 rows | steps 3c, 4, 5, 6, 6b, 8 (section 4) |
| 4 | Generator rows that gain a cleanup-marked model on a row clean at HEAD, where no thin home is possible | 8 (5 tier B, 3 with Q1) | same as 3 | 13 built in P1 and P2 | **0 of 13: refused at step 4** | 0 | - | needs tool fix F1; after F1 the rate is an **estimate** (rank 3's) |
| 5 | Generator or thin home, a third made-up caller spelling stays (tier C) | 92 (9 of them need F6) | same | 7 in P1 | **5 of 7** | owner Q1; 0 tracker moves | same | link-fix only; steps 4 and 5 stopped one each |
| 6 | Generator, the caller spelling carries a stand-in token (tier D) | 14 | same | 11 in P1 | **5 of 11**: the 5 with no vftable passed | owner Q1; tracker reads `standin` | same | 92 of the 109 tier D rows define a vftable under a made-up class: step 6 stops them (5 of 5 in P1) |
| 7 | Token respell of the self (PB1's tool, unchanged) | 7 (stopped by the header policy: need F1) | 40 % of eligible (FZ2) | 12 | **9 of 12** (PB1's state file: TOKRESP_1 6 of 7, TOKRESP_2 3 of 5) | 9 | small | a vftable renamed to a made-up class; strong against pick-any home |
| 8 | Thin home with the `inline` edit, for strong copies identical to retail (SID) | 10 tracker-moving, 7 more with Q1 | 23 of 84 targets pass the compile-level dry run | not built | none, **estimate** | - | small | the unit defines other strong functions (36 lines); the edit changes other functions (25 lines); strong data not checked |
| 9 | SID move-body plus declaration edit (first run) | 6 | 61 of 99 copy lines move identically | not built | none, **estimate** | - | small | 44 of 50 movable targets fail the binder's declaration edit |
| 10 | Strong-copy declaration edit alone (`pl_decledit` + `decl_check`) | 31 targets pass, each still needs a shape respell | **9 %** (51 of 553 copy lines) | - | none | - | - | deleting the copy changes other functions of the binder (308 lines) |
| 11 | U rows: instantiate the caller's std spelling | 0 | **3 %** (8 of 208); 0 of 69 from the shared headers | - | none | - | - | the caller only declares the member |
| 12 | Source rewriter for shape mismatches | not built | clang parses 59 of 60 sampled row sources in MSVC mode | - | none | - | days | section 7 |

- **Ranking rule:** methods with a gated pilot or first-hand gate logs first (ranks 1 to 7), ordered by the gate-surviving rate on rows
  the method had not been tuned on, then by pool. The thin home (15 of 33 in P3) ranks above the generator (5 of 24 in P4), and it has
  the only tool rows that no pilot has built yet. Ranks 8 to 12 have no gated pilot and rank below, as the brief requires; their pools
  (17, 6, 31, 0, 0) could not change the order.
- **Rank 3's pool is used up by the pilots.** All 16 free rows that pass every screen were built in P1, P2 or P4. There is no
  further generator kit to cut until other landings turn more rows into this shape.
- **The first run used GEN4's and PB1's own gate logs for ranks 1 and 7 instead of a pilot. That is sound.** I read the logs myself:
  `KIT_GEN_B04_GATES_PASS` (180 rows, 180 moves), `GEN_V01` (199, 198), `GEN_V02` (76, 73), `GEN_SO_P1` (53, 0), `GEN_SO_2` (16, 0);
  PB1's state file records TOKRESP_1 (6 of 7) and TOKRESP_2 (3 of 5). They ran the same stock gate, the tools are unchanged, and no
  free row is assigned to a method whose pool differs in kind from what those kits held.
- **Helper-form rows keep the first run's precondition** (the LF17_RFTRAITS ruling: home linkage follows where retail put the body):
  read the member's Ego_r line-record source file before a helper row lands.

## 4. Gate pilots (scratch, never shipped)

### P2: generator tiers A and B, unscreened, 35 rows first built

55 rows were sampled. Dropped before the first build: 16 that LF22_TINST_A1 landed after census 39, 1 whose landed test prototypes the
old self, 2 that emit a differing helper copy. Refresh 40 was still running, so 5 rows had no census entry yet.

| gate run | rows in | result | rows dropped | why |
|---:|---:|---|---:|---|
| 1 | 35 | stop at step 3c | 1 | the caller spelling is already another address's self |
| 2 | 34 | stop at step 4 | 11 | strict regrade: HEADER_POLICY on rows that gain a cleanup-marked model and are clean at HEAD |
| 3 | 23 | stop at step 6b | 3 | a landed row that is not a binder emits a differing, referenced pick-any copy of the new self |
| 4 | 20 | stop at step 8 | 3 | all 22 expected moves happen, but two addresses outside the kit gain a second spelling |
| 5 | 17 | **GATES_PASS**, 878 s | - | 17 moves to agree_descriptive / agree_pdb, plus 2 relabel-only moves |

- Build rate: 35 of 38 eligible rows (92 %). Gate-surviving rate: **17 of 35 (49 %)**, 59 min of gate time.
- Naming rules the gate does not check: 3 of the 17 replace a PDB-set self with an unproven caller spelling (0x00527C10, 0x00819320,
  0x00A6B000). FZ2 had already sent the last two to agents. **Allowed: 14 of 35 (40 %).**
- Of the 14, four take a caller spelling that sits in an address-named namespace the binder invented (owner Q2). Ten are clean.

### P1: generator, mixed sample (seed 20261221), unscreened, 26 rows first built

46 rows were sampled. Dropped before the first build: 15 that LF22_TINST_A1 landed, 1 with no census entry, 2 whose callee is an
agreed name that the respell would split, 2 with a differing helper copy.

| gate run | rows in | result | rows dropped | why |
|---:|---:|---|---:|---|
| - | 26 | tool rule | 1 | a binder still spells the old self (tier O) |
| 1 | 25 | stop at step 4 | 2 | HEADER_POLICY, as in P2 |
| 2 | 23 | stop at step 5 | 1 | an unbooked no-home deleting-destructor copy, reached through a vftable slot |
| 3 | 22 | stop at step 6 | 5 | vtgate2: the object defines a vftable under a made-up class ("retail vftable not found"). The gate named one row; I ran `vtgate2.py` on the gate's own objects for the other four |
| 4 | 17 | stop at step 8 | 1 | all 14 expected moves happen; one address outside the kit gains a spelling |
| 5 | 16 | **GATES_PASS**, 1,029 s | - | 11 moves (6 to agree_descriptive, 5 to standin), plus 2 relabel-only moves; 5 tier C rows do not move by design |

- Gate-surviving rate: **16 of 26 (62 %)**.
- Naming rules the gate does not check: 0x0085D680 replaces a PDB-set self that a second open row also carries (one of the two is the
  home; an agent decides). 0x007A91A0 takes a spelling that is already the self of 0x008258D0; the gate did not stop it because that
  self is not in `self_symbols.tsv`. So 14 rows are allowed.
- Of the 14: **1 moves the tracker with no ruling**, 3 rest on a made-up scope (Q2), 5 are tier C and 5 are tier D (Q1, link-fix only).
- Gate run 2 first lost all 23 rows to a bug in my drop script (it read every "stopping 0" line as a stop). Fixed in `gate_drops.py`;
  the run above is the repeat. This cost time, not data.

### P4: generator, the 24 screened-ready rows that were in neither P1 nor P2

This is the only prospective test of the screens: I wrote them from P1 and P2.

| stage | rows in | result | rows dropped | why |
|---|---:|---|---:|---|
| build (three passes) | 24 | 7 proven | 17 | 14 emit a pick-any copy that differs from retail under a name HEAD did not have (`pk_all`); 1 "no kit pair is respelt"; 2 fail leaf equality with no callee difference |
| gate 1 | 7 | stop at step 4 | 1 | regrade 7 of 8: 0x00C17850 has a landed thin includer (0x01211EC0). My queued runner removed the gate folder before I read the verifier log, so the failing line is inferred from `include_gate` ("1 includer line") and the includer index |
| gate 2 | 6 | stop at step 4 | 1 | regrade 5 of 6: LINK_FAIL, the landed test prototypes the old self (the build chain's `testchk.py` did not catch it) |
| gate 3 | 5 | **GATES_PASS**, 467 s | - | 5 rows: 4 reach a done status (3 agree_pdb, 1 agree_descriptive); 0x0065D639 reaches catalog_standin (its self is the PDB spelling, the manifest label is still a stand-in, and the relabel step writes no line for a free function); one callee address moves to agree_std; plus the 2 relabel-only moves |

- **The screens as they stood were wrong for 19 of 24 rows (79 %): 17 at the build, 2 at the gate.** `probe2b.py` now makes the pick-any debt check before the build;
  it flags all 14 and no gate-passing row of P1 or P2. The includer check is in `tier2.py` too.
- **Prospective gate-surviving rate: 5 of 24 (21 %).** All 5 are allowed by the naming rules.

### P3: thin home, 33 rows the generator cannot take or that need F1

35 free rows passed the compile-level thin checks. The definer screen removed 2 before the build (the same check that reproduces
P2's three 6b stops).

| stage | rows in | result | rows dropped | why |
|---|---:|---|---:|---|
| build (stock `--hthin`) | 33 | 18 proven, 247 s | 15 | 14 fail the proof's leaf equality: the HEAD row and the binder's copy name a callee differently, and that code path reads no callee pairs (a second build with 22 HAND lines proved the same 18). 1 would inherit a strong data definition from the binder's unit |
| gate 1 | 18 | stop at step 4 | 1 | regrade 17 of 18: LINK_FAIL, the landed test prototypes the old self |
| gate 2 | 17 | stop at step 6 | 2 | vtgate2: both are homes of one binder whose unit has a vftable with a BAD slot. Step 4 passed 17 of 17 with strict headers, step 5 passed with 44 debt copies identical to the binder's |
| gate 3 | 15 | **GATES_PASS**, 868 s | - | 15 moves (5 to agree_pdb, 10 to agree_descriptive), plus 2 relabel-only moves; step 6b 0 clashes; no outside address gains a spelling; 20 debt lines booked |

- **Build rate with the stock tool: 18 of 33 (55 %).** Two new screens (`probe3b.py`, `probe3c.py`) reproduce the build exactly
  (18 built, 13 need callee pairs, 2 strong data), so they are in `thin_tier.py` now.
- **The strict header regrade does not refuse thin homes.** Four of P3's rows were refused at step 4 as generator rows in P2
  (0x006856C0, 0x006F8AA0, 0x00B31A30, 0x00B85EC0). As thin homes all four passed step 4.
- **A thin home books its binder's pick-any debt.** The 18-row kit carries 55 PK_DEBT lines (copies object-identical to the binder's
  own). The gate accepts them; each is one more line in the debt table.
- **Gate-surviving rate: 15 of the 18 built rows (83 %), 15 of the 33 homes that went in (45 %).** All 15 keep the naming rules and move
  the tracker (direction checked against the tracker's PDB spelling; none of the 15 spellings rests on a made-up scope, `xclass_thin.py`). Four of them were rows that need F1 as generator rows; the generator cannot take the other 11 at all.

### What the pilots say about each generator tier (P1 and P2)

| tier | first built | gate-passing | allowed by the naming rules | stops |
|---|---:|---:|---:|---|
| A and A_local (declarations only) | 28 | 22 | 18: 11 with no ruling, 7 with Q2 | step 6b 2, step 8 4; 4 gate-passing rows are the wrong direction |
| B (cleanup-marked model) | 12 | 0 | 0 | step 4 11, step 6b 1 |
| C (third caller spelling stays) | 7 | 5 | 5 with Q1 | step 4 1, step 5 1 |
| D (stand-in token in the spelling) | 11 | 5 | 5 with Q1 | step 6 5 (vftable under a made-up class), step 4 1 |
| other self (X2), old-self binder (O) | 3 | 1 | 0 | step 3c 1, tool rule 1; 1 passes with one name at two addresses |

## 5. What stops rows, how to predict it, and the tool changes that fix it

None of these weakens a gate. Each one moves a check the gate or the build already makes to the kit builder, or makes a tool honour a
rule the owner already gave.

| where | what stops | P2 | P1 | P4 | P3 (thin) | predicted by | generator rows whose first failing check this is (375 probed) |
|---|---|---:|---:|---:|---:|---|---:|
| build | a new pick-any copy that differs from retail (`pk_all`) | 2 before the first build | 2 before the first build | 14 | 0 (booked as the binder's debt) | `probe2b.py` | 28 |
| build | thin proof: callee names differ | - | - | - | 14 | `probe3c.py` | 88 of 197 thin candidates |
| step 3c | the caller spelling is another address's self in `self_symbols.tsv` | 1 | 0 | 0 | 0 | census selves (`tier.py` X2) | 3 |
| step 4 | strict regrade refuses a cleanup-marked model on a row clean at HEAD | 11 | 2 | 0 | 0 | header warnings of the HEAD text and the new text | 39 |
| step 4 | a landed row includes the changed row; the landed test prototypes the old self | 1 before the first build | 0 | 2 | 1 | includer index; `testchk.py` (it missed two) | 25 with an includer |
| step 5 | an unbooked no-home copy reached through a vftable slot | 0 | 1 | 0 | 0 | flagged as a risk only (one row with the same shape passed) | - |
| step 6 | vtgate2: a vftable under a made-up class, or a binder unit with a BAD slot | 0 | 5 | 0 | 2 | a `??_7` symbol with an address token (the BAD slot is not screened) | 76 (92 of the 109 tier D rows define such a vftable) |
| step 6b | a landed non-binder row emits a differing, referenced copy | 3 | 0 | 0 | 2 screened out | symbol census of the orphan cache, then compile and compare | 5 |
| step 8 | a callee outside the kit gains a spelling | 3 | 1 | 0 | 0 | the new leaf's relocation targets against the census | 17 |
| rules | wrong direction (the gate passes it) | 3 | 1 | 0 | 0 | the tracker's PDB spelling against the new self | 10 |
| rules | one name at two addresses, the other self not in the table (the gate passes it) | 0 | 1 | 0 | 0 | census selves | counted in 3c |

**F1. The strict header regrade ignores the owner's cleanup exception.** Confirmed in the source and at the gate.
- `verify_and_land.py` line 735 turns any shared-header warning into HEADER_POLICY under `LANDVERIFY_STRICT_HEADERS=1`. It reads no
  `LOCAL_MODEL_CLEANUP.tsv`. Commit 63758a70be taught `hdr_gate.py` (step 1e) and `respell_batch` step 1 the exception, not step 4.
- Step 4 regrades with plain headers only the rows in `HDR_AS_HEAD.txt`, which lists rows that already warn at HEAD. So the exact
  predicate is "the row has a cleanup line and does not warn at HEAD", not "every tier B row". Tier B rows that already warn pass
  (PB1_TOKRESP_2 passed with two of them).
- Measured: P2 11 of 11 such rows refused, P1 2 of 2. Predicted with the same predicate: **LF22_TINST_B1 46 of 103 rows,
  LF22_TINST_X1 11 of 30**, 39 free generator rows, PB1's 7 token-respell rows. PB1 hit it once (0x0063EC80) and main answered "not
  patched unless at least 5 rows hit it". **At least 70 rows hit it.**
- Fix (main's change): step 4 passes the kit's `LOCAL_MODEL_CLEANUP.tsv` to the verifier, which skips exactly the (address, class)
  pairs `hdr_gate.cleanup_exception` accepts and still refuses every other warning. One implementation, as in step 1e.
- I did not patch the gate or list rows in `HDR_AS_HEAD.txt` to get a pass. So survival of these rows past step 4 is an **estimate**.
- **The thin home avoids the exception, measured on four rows** (P3). By the thin screens, 53 of LF22's 57 refused rows and 11 of the
  39 free rows can be thin homes with the stock tool; 20 more of the 39 with F6. The 53 is an **upper bound**: for LF22's rows I ran
  the compile-level checks only (no definer screen, no test check, no vtgate2 on the binder). P3 lost 3 of 18 built rows at the gate.

**F2. A respelt callee gives an address outside the kit a second spelling.** Confirmed at the gate (P2 3 rows, P1 1).
- When the self becomes the caller's instance, its own callees take the spellings that instance uses. The census then binds the
  callee's address under a spelling it did not have.
- The tracker dump lists one witness per spelling, so the screen must use the census reverse index: the old spelling stays if any
  other row binds it. My first version of the rule missed that and P1's fourth gate caught it.
- Size: it is the first failing check of 17 of the 375 probed generator rows and of 17 of the 544 rows in the thin form; none in
  the paused kits.
- Fix (kit builder): read the new leaf's relocations before the build. If a callee spelling is new to its target, put the callee row in
  the same kit when it is itself a ready row with that spelling; otherwise hold the owner until the callee lands. Padding
  `EXPECTED_MOVES.tsv` is not a fix: the callee really gains a split.

**F3. Run the screens before the build.** `probe2.py` and `probe2b.py` do what the build's `pk_all` check and gate steps 4, 6, 6b and
8 do, per row, before any kit exists. A screened kit should need one or two gate runs; P1 and P2 needed five each.

**F4. Two naming checks the gate does not make.**
- Direction: if the tracker names a PDB spelling for the address (the self's or any caller's), the new self must be that spelling,
  unless that PDB spelling has a proven home at another address (then the label here was propagated: PB1_TOKRESP_2 and main's ruling
  b8b2bf130d). 10 free generator rows fail it, two of them because a third caller spells the PDB name.
- One name, one address: compare the new self with every census self, not only `self_symbols.tsv`. P1's 0x007A91A0 passed the gate
  while 0x008258D0 carries the same self.

**F5. Rows that end as `catalog_standin`.** The self is the PDB spelling, the manifest label is still a stand-in, and the tracker keeps
the row open. LF22_TINST_A1 left two (0x0074D120, 0x00CDB960): one MANIFEST_RELABEL line each moves them to agree_pdb (both moves
were in every passing pilot gate). P4 left one more (0x0065D639): the relabel step writes no line for a free function.

**F6. The thin-home proof reads no callee pairs.** In `respell_batch build --hthin` the leaf map of a home holds the leaf pair and the
`$L` labels only; `--hand` lines are used on the ordinary respell path, not here. So a home whose HEAD row names a callee by a
stand-in while the binder's copy names it properly fails leaf equality (14 of P3's 32 homes, 88 of the 197 thin candidates).
- Fix (`respell_batch`): the `--hthin` branch takes the owner's HAND pairs into its leaf map and records them like the ordinary
  path does (rename lines, table changes, the second-target refusal). Then F2's closure check applies to them as well.
- Yield: 44 free tracker-moving rows and 9 link-fix rows (Q1). Their gate rate is an **estimate** (rank 2's).

**F7. The thin chain needs the generator chain's pre-checks, and the screens have two blind spots.** `testchk.py` (a landed test that prototypes the old self) and the
strong-data check were missing from my pilot build; each cost P3 one row. The binder unit's vftable verdict is not screened yet
(2 rows): run `vtgate2.py` on the binder's HEAD object before the build. `testchk.py` itself missed two rows in P4. The definer
screen reads the newest orphan-cache entry of each row, and 7,795 of the 58,953 rows have none: step 6b can still find a definer the
screen did not see.

## 6. What the data says, class by class (free rows, census 40)

- **PID (a caller emits an identical pick-any copy): 503 free.** 544 were run through both forms (some are claimed rows).
  - Generator: 419 compile clean. After every screen: 27 ready, 7 ready on a made-up scope, 39 need F1, 72 alias (Q1), 14 stand-in
    (Q1). The rest: 76 vftable under a made-up class, 37 old-self binders, 28 new differing pick-any copy, 25 landed includer, 17
    callee outside the pool, 15 third spelling with several targets, 10 wrong direction, 5 differing definer, 3 other self, 44 done.
  - Thin home, all 544: 43 ready with the stock tool, 51 ready after F6, 7 on a made-up scope, 84 alias (37 after F6), 12 stand-in.
    Refused by the `--hthin` proof: 62 inherit a strong definition from the caller's unit, 25 have a landed includer, 7 parents
    already have a thin child, 12 not emitted, 6 differ.
  - 68 free rows fail both forms.
  - **Homes that share a binder must land in one kit.** The proof refuses a parent that already has a thin child at HEAD. Eight
    binders in the free pool carry 2 to 6 homes each (21 homes). Five hold homes of one class; three mix classes (a stock-ready or
    Q1 home with an F6 home, 6 homes), so the earlier class must wait for the later one or its siblings are stranded. That moves at
    most one stock-ready row. **No binder with two homes has passed the gate yet**: the one pair in P3 stopped at step 6.
- **U (no copy anywhere): 642 free.** Unchanged from the first run, which I checked against its data files:
  - 32 are ready for a self-only generated rename;
  - 110 need the self respelt to the PDB name, 71 the callers respelt to it, 46 take a symbol-map name;
  - 73 need the body rehosted under the caller's std spelling;
  - about 250 have no name evidence on either side and differ in shape (section 7).
- **SDF and SID (a caller carries a strong copy): 406 free.** The declaration edit passes 9 % of copy lines. The thin home with the
  `inline` edit passes 23 of the 84 SID targets at compile level.
- **PDF (a caller emits a differing pick-any copy): 396 free.** All R4b or port work.
- **Stand-ins: 708 free.** None is left for GEN without a ruling: real_name_possible 154, deleting destructors with a named vftable
  class 118, main's hold 95, name evidence 81, a callee fixes the type 67, GEN4's agent routes about 105, the class-rename path 29.

## 7. Brief items 2.1, 2.2 and 6

**2.1 Whole-program resolver.** `assign.py` with `tier2.py`, `thin_tier.py` and `direction.py` is that resolver's deciding half.
For each free address it reads the self, every census binder, the binder probes, the tracker's PDB spelling, the symbol map and the
header-made spellings, and it names the method and the reason. `resolver_table.py` counts the result:

| the name is decided by | mechanical now (a gated method) | mechanical after a ruling or a tool change, or by an ungated method | needs a port | blocked | all |
|---|---:|---:|---:|---:|---:|
| the tracker's PDB spelling | 12 | 37 | 451 | 0 | 500 |
| the symbol map (P1 to P3) | 0 | 0 | 47 | 0 | 47 |
| RTTI or a vftable class | 0 | 0 | 187 | 0 | 187 |
| the one caller spelling whose copy is identical to retail | 33 | 137 | 862 | 0 | 1,032 |
| nothing: a created name is allowed | 32 | 50 | 285 | 113 | 480 |
| evidence an agent must weigh (twins, a callee fixes the type, hints) | 0 | 0 | 457 | 0 | 457 |
| conflicting evidence | 0 | 0 | 0 | 56 | 56 |
| all | **77** | **224** | 2,289 | 169 | 2,759 |

- **The name is decidable by rule for 2,246 of the 2,759 free rows (81 %).**
- **The complete edit set is mechanical and passes the screens for 77 (3 %), and for 224 (11 % in all) more with the rulings and the tool
  changes.**
- So a bigger resolver would not move more rows. What is missing is an edit tool for the port column.

**2.2 Source rewriter.** Not built. What I measured:
- A real C++ parse is available: clang 18 in MSVC mode (`--target=i686-pc-windows-msvc -fms-compatibility-version=13.10
  -fdelayed-template-parsing`) parses **59 of 60** randomly sampled free U-row sources against our headers and the VC7.1 include tree.
- The shape census (`ushape.tsv`) of the free U rows with no name evidence on either side: one side is a constructor, destructor,
  operator or template in 107; the two spellings differ in kind (free function, member, C name) in about 55; the same kind with another
  scope, name or signature in about 85.
- The same-kind rows are what the token respell takes (PB1: 9 of 12 at the gate). The kind-change rows need a rewrite of the
  definition (a member becomes a free function, `this` becomes a parameter). An AST rewriter could try them; **estimate** of its
  ceiling: 55 rows times an unknown pass rate. FZ1's backtest stands against optimism: 12 landed rows that looked like a respell were
  all hand ports, median 59 changed lines.
- Recommendation: do not build it now. The pool is too small to pay for days of tool work.

**6 Throughput.**
- **Gate time by step** (seconds; GEN4's logs and mine):

  | kit | rows | total | 3d orphan census | 5 pick-any | 6b definers | other |
  |---|---:|---:|---:|---:|---:|---:|
  | GEN_SO_2 (rename) | 16 | 504 | 318 | 39 | 60 | 87 |
  | GEN_SO_P1 (rename) | 53 | 580 | 135 | 114 | 177 | 154 |
  | GEN_V02 (rename) | 76 | 844 | 292 | 175 | 143 | 234 |
  | GEN_B04 (rename) | 180 | 1,354 | 38 | 505 | 321 | 490 |
  | GEN_V01 (rename) | 199 | 1,273 | 32 | 447 | 245 | 549 |
  | AUTO1_TINST_P2 (generator) | 17 | 878 | 222 | 43 | 497 | 116 |
  | AUTO1_TINST_P1 (generator) | 16 | 1,029 | 177 | 44 | 688 | 120 |
  | AUTO1_TINST_P4 (generator) | 5 | 467 | 41 | 11 | 350 | 65 |
  | AUTO1_HTHIN_P3 (thin home) | 15 | 868 | 229 | 44 | 489 | 106 |

  - Rename kits cost about 5 to 6 s a row plus a fixed 150 to 450 s (the orphan census runs 30 to 320 s, by cache warmth). So rename
    kits of 150 to 200 rows are right, as the first run said.
  - **Generator and thin-home kits cost 29 to 70 s a row at step 6b alone**, because every landed object that defines the new
    template instance is compiled and compared. A 100-row kit of this kind gates in about an hour, and any stop throws the run
    away. So: screens first, then kits of 30 to 60 rows.
- **Landing** (`landq.log`, 274 landings): median 274 s, 5 failures that passed on a retry. Outliers: GEN_B03 1,961 s, and
  LF22_TINST_A1 15,940 s, whose step 6b ran on a partly stale census cache.
- **The bottleneck is neither the two gate slots nor the queue. It is the pool, then the census cache.** All the remaining automatic
  work is about 12 kits. A refresh at 2 workers reads about 1.1 rows a second, and a hot-header edit stales thousands of rows: land
  header-free kits first, then the header-editing kits in one batch, then one refresh.
- **Several disjoint kits under one landing check:** the supported form is one merged kit, because the gate checks the union of its
  files, new selves and expected moves. It would save the fixed cost once per merged kit (150 to 450 s), and one bad row would stop
  them all. **Estimate, not tested**: there is no merge tool for kits of different generators, and I did not build one. Kits of one
  generator are simply built as one kit.

## 8. Decisions needed

Each question is stated once, with the yield under each answer. I did not decide any of them.

1. **Q1: link-fix rows whose tracker status does not move (106 free rows; 9 of them also need F6).**
   - **Question:** may a generated or thin self take its caller's spelling X in these two cases?
     - (C) another caller keeps a made-up spelling that has exactly one target, and the alias table maps it to the self;
     - (D) X itself carries a stand-in token.
   - **Precedent:** the self-only ruling ("Allow, link-fix only").
   - **Yes to both:** +106 link-fixed rows (C 92, D 14), 0 tracker moves. P1 gated 10 such rows to its last run: 10 of 10 passed.
   - **C only:** +92. **No:** they stay hand work (the callers' made-up models must be retyped).
   - **Note on D:** it writes a stand-in token into a self, and CLAUDE.md forbids `Unproven` placeholders in landed code.
2. **Q2: caller spellings that rest on a made-up scope (7 free rows; all 7 passed the gate in P1 and P2).**
   - **Question:** may a self take a caller spelling whose scope the binder invented (an address-named namespace such as `N<address>`,
     or an invented class), recorded as a best-guess descriptive name?
   - **Background:** the tracker has 54 addresses with such a spelling today and none is counted as agreed. The first run's kit
     listed them in `DESCRIPTIVE.tsv`, which makes the tracker read agree_descriptive whatever the spelling is.
   - **Yes:** +7 tracker moves. **No:** they are link-fix rows like tier D (add them to Q1), and the binder's namespace goes to an agent.
3. **Q3: the thin home at scale.**
   - **Question:** may a tool make PID rows thin homes of their caller's unit, in kits of 30 to 60 rows? The form is approved
     (EXTRA_RULES 2026-12-19 night, "the Option S thin home"), with "each producer's first three kits of those forms go to main for a
     look before queueing".
   - **What the owner should know:**
     - A thin home adds no copy of a class model, so it needs no cleanup line. But the row is then compiled from the binder's unit,
       including any row-local model that unit carries.
     - It books the binder's pick-any debt copies as its own lines (55 lines for 18 homes in P3).
     - It makes the binder an included parent. A later port of that binder must carry the thin child in the same kit; P4 lost a
       row to exactly that, and 25 generator rows are held for it today. So each thin home adds a step to the hand lane's later work
       on its binder.
   - **Yes:** +29 free rows now, +44 after F6, and 53 of the 57 rows LF22's two kits would lose at step 4.
   - **No:** 20 of the tracker-moving thin rows could go through the generator after F1; the rest stay hand work.
4. **Q4: tool fix F1** (main's call, section 5).
   - **Yes:** +5 free generator rows where no thin home is possible (3 more with Q1), about 5 token-respell rows (**estimate**, PB1's
     9 of 12), and LF22_TINST_B1 and X1 keep their 57 rows as built.
   - **No:** those two kits land 57 and 19 rows instead of 103 and 30, unless the 57 are rebuilt as thin homes (Q3).
   - **With F1 and without Q3:** 26 tracker-moving free rows and 13 with Q1 go through the generator instead.
5. **Q5: tool change F6** (main's call). **Yes:** +44 tracker-moving thin homes and 9 link-fix ones. **No:** they stay hand work,
   apart from the 15 that F1 would let through the generator.
6. **Q6: class-rename path** (29 U rows here, 31 GEN-held constructor and destructor stand-ins, 37 self-only rejects; the 92 vendor
   rows of tier D whose vftable class is made up also depend on class names).
   - **Question:** may it run as a pilot on 1:1 renames of a HEAD struct with an identical body?
   - **Yes:** up to about 97 rows become GEN-able (**estimate**, GEN4's counts). **No:** they stay held.
7. **Q7: real_name_possible stand-ins (154).**
   - **Question:** is "a PDB-named function of another class has this body" a weak hint or name evidence?
   - **Weak hint:** up to 154 GEN rows (**estimate**). **Evidence:** they stay hand work.
8. **Q8: TU-flag copies** (part of PDF: 148 header-made copies of another size).
   - **Question:** may the LF8 end-of-TU restore pilot scale? **Yield:** unmeasured, at most 148 (**estimate**).
9. **main_hold families (95) and claims (49 automatic rows carry a paused-lane claim, mostly LF22's):** main's call.

## 9. Two-agent plan

**Agent A: tool lane.** One kit in flight. In this order:
1. Land the 8 queued kits (545 rows; about 470 tracker moves, 69 link-only rows by design).
2. Finish the paused kits through their own chains. Run `kitscreen.py` on each first.
   - GEN_G01 (332 planned; GEN4's own note holds 112 of them) and GEN_B05 (24): rename kits, 150 to 200 rows a kit.
   - LF22_TINST_B1 and X1: without F1 drop the 57 strict-header rows first (57 and 19 rows left), then rebuild 53 of them as thin homes.
   - The small LF22 and PB1 kits (66 rows in 9 kits).
3. New tool rows, after the claims are released and the pilots' rows are rebuilt at HEAD:
   - generator: the 16 rows that passed in P1, P2 and P4, one kit;
   - thin homes with the stock tool: 29 free rows and LF22's 53, in kits of about 30; homes of one binder in one kit; the
     first three kits go to main for a look;
   - self-only renames: 32 rows, one kit.
4. After every FINAL_OK: `bprobe.py`, `tinst3.py`, `tier.py`, `probe2.py`, `probe2b.py`, `probe3.py`, `probe3b.py`, `probe3c.py`,
   `tier2.py`, `thin_tier.py`, `assign.py`. Rows become PID as other kits land, and LF22_TINST_A1's landing moved 16 rows into
   "already done".
5. With F6: 44 more thin homes. With Q1: 106 link-fix rows in two or three kits. With Q2: 7.

**Agent B: hand lane.** Kits of 8 to 15 rows. In this order:
1. PDB-named rows: self to the PDB name 110, callers to the PDB name 71, symbol-map names 46, names to verify 51.
2. The tool rows' near misses, which have a known single cause: callee outside the pool 16 (respell the callee, then the row is
   mechanical), wrong direction 10, old-self binders 37, a landed includer 25.
3. Family ports of differing copies (PDF 393, strong copies about 350), by container family.

**Rows a day (all estimates except where a pilot is named):**

| source | tracker moves | basis |
|---|---:|---|
| the 8 queued kits | about 470, once | their gates passed; landing 4 to 33 min a kit |
| paused kits | about 125, up to about 165 with F1 or the thin form, plus GEN_G01 (at most about 220), over one to two days | **estimate**. LF22_TINST_B1 and X1 are unscreened generator kits: 57 and 19 rows are left after the strict-header rows, and such kits kept about 70 % of their built rows at the gate (LF22_TINST_A1 48 of 74, P2 17 of 24 past step 4, P1 16 of 23). The same 70 % for the never-gated PB1_TINST_1, LF22_RBDEBT_1 and LF22_TINST_R4B1. GEN4 holds 112 of GEN_G01's 332 rows |
| generator, 16 rows | 16 (one reads catalog_standin until its relabel line is added) | they passed the gate in P1, P2 and P4 |
| thin home, 29 free rows | about 27 (15 passed in P3; the other 14 at P3's 15 of 18) | P3 |
| thin home after F6 | about 35 of 44 | **estimate**: P3's 15 of 18 on built rows |
| hand lane | 40 to 80 a day | 2 to 4 rows an hour; FZ1 measured 5 on easier rows |
| link-fix only (no tracker move) | 32, and 106 more with Q1 | GEN_SO_P1 and SO_2 passed 69 of 69; P1 10 of 10 |

- **After the first two days the tool lane has nothing left** but re-probing, unless Q6 or Q7 opens the stand-ins.
- **About 2,290 rows stay hand work.** At 3 to 5 rows an agent-hour that is 460 to 760 agent-hours (**estimate**): weeks for two agents.

## 10. Census 40 re-join (refresh 40, FINAL_OK 18:55 UTC at 70ffef6094)

I recounted from `NAMES.tsv` myself; the first run's numbers hold.

| | g1 | g2 | g3 | all |
|---|---:|---:|---:|---:|
| open at census 39 | 2,410 | 1,453 | 71 | 3,934 |
| fixed between 39 and 40 | 13 | 57 | 0 | 70 |
| reopened | 0 | 0 | 0 | 0 |
| open at census 40 | 2,397 | 1,396 | 71 | 3,864 |

- The 70 fixed: 48 split_unknown to agree_descriptive, 18 split_fixable to agree_pdb, 2 split_unknown to agree_std, 2 standin to
  agree_descriptive. They are the kits that landed after census 39 (LF22_TINST_A1 and four small ones).
- Those landings edited 85 rows. Four are still open: 0x0057F5E1 (standin), 0x007449B0 (split_fixable), and 0x0074D120 and 0x00CDB960
  (catalog_standin: fix F5).
- Status changes inside the open set: 2 split_fixable to catalog_standin (the same two rows), 1 split_unknown to standin.
- Pools, r39 to r40: free 2,761 to 2,759. Kit rows 1,105 to 1,105. The 68 rows the first run listed as "edited by a landing after
  the census" are resolved: 64 fixed, 4 still open and now assigned.
- The generator pool lost 16 rows that LF22_TINST_A1 landed (they read "already done" now) and one row that became "another
  address's self" (0x007A91A0).
- Every count in sections 1 to 9 is on census 40.

## 11. What changed from v2 (the first run's plan)

- "96 generator rows move the tracker" becomes 16 generator rows plus 29 thin homes. The 46 tier B rows are not
  available without F1 or the thin form, and the rest fail a check the first run did not make.
- "Tier A is a header-made caller spelling": 14 of the 43 tier A spellings sit in an address-named namespace (`xclass.py`).
- "Tier D, 109 rows, link-fix with Q1": 92 of them define a vftable under a made-up class and stop at step 6. 14 are left.
- "Tool kits pass their first gate; merge to 150 to 200 rows": true for rename kits only.
- "The strict header path refuses all tier B rows": it refuses the rows that are clean at HEAD (section 5, F1).
- "Clean" in the first run's tiers did not cover a new differing pick-any copy, a landed includer, the naming direction or the
  callee's census.
- The 2,218 hand rows become about 2,290.

## 12. Files

- `$S/auto1/ASSIGN.tsv`: 3,864 addresses at census 40, one method each (address, group, status, bucket, method, reason).
  Scratch only: the reasons carry spellings.
- `$S/auto1/MEASUREMENTS.tsv`, `$S/auto1/PROGRESS.md`.
- `$S/auto1/work/pilot_fate.tsv`: every pilot row, its build or gate fate and whether the naming rules allow it.
- Gate logs: `$S/auto1/work/saved/` and `$S/auto1/work/gate_AUTO1_*`; summary `work/gate_summary.txt`.
- Tools in `$S/auto1/tools`:
  - First run: `openset.py`, `idx3.py`, `idxmerge.py`, `tinst3.py`, `tier.py`, `bprobe.py`, `decl_probe.py`, `ushape.py`, `icf.py`,
    `assign.py`, `rejoin.sh`, and the pilot chain (`tinst_kit_a1.py`, `mk_auto1.sh`, `build_a1.sh`, `chain_a1.sh`, `gate_a1.sh` to
    `gate_a3.sh`, `gate_drops.py`, `relpair.py`, `testchk.py`, `POST_BUILD2.sh`).
  - Second run:
    - `direction.py`: naming direction of every generator row.
    - `xclass.py`: what the caller spelling rests on (PDB, header, a row-local model of a real class, a made-up scope).
    - `probe2.py`, `probe2b.py`: the pre-gate screens for generator rows (strict headers, vftable, differing definers, callee
      spellings; new differing pick-any copies).
    - `tier2.py`: the final class of every generator row.
    - `probe3.py`, `probe3b.py`, `probe3c.py`, `thin_tier.py`: the thin-home checks and class.
    - `sid_thin_probe.py`, `sid_thin_tier.py`: the thin home with the `inline` edit, dry run.
    - `kitscreen.py`: the no-compile screens on a built kit.
    - `resolver_table.py`, `pilot_fate.py`.
    - `hthin_a1.sh`, `relpair_h.py`, `chain_a4.sh`, `gate_a4.sh`, `gate_a5.sh`: the thin-home pilot build and the later gate runners.
  - The tools carry no PDB data, but they hard-code `$S` paths. For `research/auto1/tools`, keep `tinst3.py`, `tier.py`, `bprobe.py`,
    `probe2.py`, `probe2b.py`, `probe3.py`, `probe3b.py`, `probe3c.py`, `tier2.py`, `thin_tier.py`, `direction.py`, `xclass.py`,
    `kitscreen.py`, `assign.py`, `decl_probe.py`, `sid_thin_probe.py`, `ushape.py` and `gate_drops.py`.
- Work data, PDB-derived and scratch only: `$S/auto1/work`.
