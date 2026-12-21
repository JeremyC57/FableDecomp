# AUTO1: what of the link-breaking naming work can be automated, measured (2026-12-21)

Written for main and the owner. Nothing was landed, shipped, queued, committed or claimed. Every build and gate ran in the borrowed
`$S/wt_gen4` (detached at origin tip 79e6e0b7b4, which is 70ffef6094 plus one docs commit). Kit outputs went to `$S/auto1/kits`, never
`codex_review/kits`. This file holds no PDB-derived names; those stay in `$S/auto1/work` and ASSIGN.tsv (scratch only). Numbers I did
not measure are marked **estimate** with their source. Rates for GEN and tokresp come from those agents' own gate logs, not from my
pilots. This departs from brief section 6; the gated pilots cover the methods that changed (the generator).

## 1. Short answer

- **Pool.** Of the 3,934 open link-breaking addresses (census 39):
  - 1,105 belong to a queued or paused kit;
  - 68 were edited by kits that landed after the census (LF22_TINST_A1 and others);
  - **2,761 are free.** ASSIGN.tsv gives each one a method.
- **Automatic methods take 455 of the free rows at compile and build level:**
  - **96 move the tracker.** These are template-instance generator (tinst3) rows: 34 with a header-made caller spelling, 46 that
    carry a cleanup-marked binder model (owner-approved), and 16 whose spelling rests on a row-local model (best-guess descriptive).
    There are 42 claim notes among the 96: rows from LF22's paused B2 / X1 lists need a release.
  - **212 fix the link while the tracker stays open.**
    - 103 rows: a third caller spelling the alias table maps (tier C).
    - 109 rows: the caller spelling is itself a stand-in (tier D).
    - Both need owner Q1.
  - 32 self-only generated renames (PB1's hand-back, GEN4's tool), link-fix only.
  - 6 SID rows by move-body plus declaration edit (no gate pilot).
  - 15 tier C rows whose third spelling has several targets go to hand.
- **Generator changes made and measured here:**
  - **helper emit form**: PB1's HDRHOME inline-plus-scaffolding form (the 0x0041C780 form), automated for members of
    non-template classes. 104 of 105 C2945 rows compile byte-identical.
  - **specialization drop**: 28 of 31 rows that kept a binder's strong specialization become clean.
  - **re-probe** of 173 rows FZ2 never covered: 69 more PID rows found, 67 compile byte-identical.
- **Hand or blocked: 2,218 hand rows, 168 blocked, 29 waiting on the class-rename path.**
  - The largest hand classes are binders that emit a differing copy (pick-any 389, strong 353).
  - The approved strong-copy declaration edit passes only 9 % of copy lines. In the rest, deleting the copy changes other functions in
    the binder that had inlined it.
- **Honest rate:**
  - The free automatic pool is small: LF22_TINST_A1 and the GEN kits already took the easy rows.
  - Two agents can expect about 100 to 200 tracker moves a day from the 96-row generator pool plus hand work, on top of landing the
    1,105 kit rows. With Q1 granted, add 212 link-only rows (section 8).

## 2. Where the count stands

| | g1 | g2 | g3 | all |
|---|---:|---:|---:|---:|
| open at census 39 (87823cd6ef) | 2,410 | 1,453 | 71 | 3,934 |
| queued kits (8: GEN_V01 199, B04 180, V02 76, SO_P1 53, SO_2 16, PB1_TINST_2 10, LF22_LIST_1 7, LF21_VECOVF_1 4) | 531 | 14 | 0 | 545 |
| paused kits (GEN_G01 332, LF22_TINST_B1 105, X1 30, GEN_B05 24, PB1_TINST_1 20, HDRHOME_2 11, RBDEBT_1 11, HDRHOME_3 8, RBTREE_1 6, R4B1 5, TOKRESP_2 3, PUSHHEAP_1 3, MAPRESP_1 2) | 413 | 147 | 0 | 560 |
| edited by a landing after census 39 (re-check at refresh 40) | 14 | 54 | 0 | 68 |
| free | | | | 2,761 |

Refresh 40 re-join: section 9.

## 3. Ranked methods

Column definitions:
- **pool**: free rows the method takes (ASSIGN.tsv).
- **compile**: MATCH or RELOCATION_MATCH, and the COMDAT is identical to the binder's copy.
- **build**: respell_batch prep and build prove the row.
- **gate**: the full, unmodified land_check.sh, including 6b and the step-8 tracker-move simulation.

| rank | method | pool | compile pass (sample) | build pass | gate | cost | failure modes |
|---:|---|---:|---|---|---|---|---|
| 1 | GEN generated and self-only renames (GEN4 tools, unchanged) | 32 self-only; stand-in pools used up | rename-only | 90 to 100 %: B04 180/200, V01 199/199, V02 76/102, SO_P1 53/53 (GEN4) | 100 % of built rows over 5 kits (GEN4's gates) | 8 to 22 min a gate | pools exhausted; vendor SDK check first |
| 2 | **tinst3**, tiers A, B, A_local: the FZ2 / LF22 generator at HEAD, plus the helper form and the specialization drop | 96 | 81 % of 471 compile; 60 % of 540 are clean | **P2: 35 of 38 eligible (92 %)**, P1: 25 of 30 (83 %); the other drops were stale census rows, not the method | GATE_P2 | 1.5 to 5 s a row to generate; 4 to 8 min a build pass | pk_all NEQ helper copies (GetSubDef, _Rb_global); landed test prototypes the old self; callee HAND pairs needed |
| 3 | tinst3 tier C (third made-up caller spelling, single target) | 103 | same | P1 carries 13 | GATE_P1 | same | owner Q1; the tracker does not move |
| 4 | tinst3 tier D (caller spelling has a stand-in token) | 109 | same | in P1: 5 predicted moves to `standin` | GATE_P1 | same | owner Q1; writes stand-in tokens into a self |
| 5 | token respell of the self (PB1 tokresp, unchanged) | rows are in PB1's paused kits | 40 % of eligible (FZ2) | - | 9 of 12 (TOKRESP_1 6/7, TOKRESP_2 3/5; PB1) | small | vtable renamed to a made-up class; strong v pick-any home |
| 6 | SID move-body + declaration edit | 6 | 61 of 99 copy lines move identically | not built | none, **estimate** | small | 44 of 50 movable targets fail the binder's declaration edit |
| 7 | strong-copy declaration edit alone (rule 1: pl_decledit + decl_check) | 31 targets pass, each still needs a shape respell | **9 %** (51 of 553 copy lines) | - | none | - | 308 lines: other functions of the binder change (they inlined the copy); 129 skipped (in-class body 52, not in the row source 43, template 18) |
| 8 | U rows: instantiate the caller's std spelling | 0 | **3 %** from binder declarations (7 of 208); **0 of 69** with a naive shared-header filter | - | none | - | the caller only declares the member; the body is in the shared header (fable_deque.h), but each row needs its own assembly (LF22 gen.py style) |
| 9 | source rewriter for shape mismatches | not built | **estimate**: about 30 of 601 U rows have the same shape; 237 have a special member or a template on one side (ushape.tsv) | - | none | days | FZ1 backtest: rows labelled "respell only" were all hand ports (median 59 changed lines) |

Methods 6 to 9 have no gated pilot, so they rank below every gated method.

**Helper-form precondition (LF17_RFTRAITS ruling: home linkage follows where retail put the body).**
- A helper row makes a pick-any home. Before it lands, read the member's Ego_r line-record source file:
  - a header means the form is right;
  - a .cpp means a strong home, a recorded divergence.
- `$S/p9_pb1/tools/pdblines.py` / `c13lines.py` read those records. The generator does not run the check yet.
- Only 10 helper rows are in the tracker-moving tiers (A 5, A_local 4, B 1); 95 are tier D.

## 4. Gate pilots (scratch, never shipped)

| kit | first built rows | composition | result |
|---|---:|---|---|
| AUTO1_TINST_P2 | 35 | tier A 23 and B 12, including 9 specialization-drop rows; 33 predicted tracker moves | GATE_P2_DETAIL |
| AUTO1_TINST_P1 | 25 | sampled by seed 20261221: tier A 7 (1 helper), tier D 5, tier C 13 (7 helper); 7 predicted moves | GATE_P1_DETAIL |

- **Runner.** `gate_a2.sh` waits for refresh 40 FINAL_OK and re-joins every pool on the r40 tracker. It then gates P2 and P1 through
  the shared gate (gd_gate.sh, gate slot). On a stop it drops the kit rows the log names, rebuilds, and re-gates, at most 3 gates
  per kit.
- **Surviving rate** = rows in the final passing gate ÷ first-built rows.
- **Build-stage drops before the gate:**
  - **P1:** 46 sampled rows. Dropped:
    - 15 that LF22_TINST_A1 landed after census 39 (stale census, not the method);
    - 1 with no census entry or a residual text hit;
    - 2 #AGREE (relpair);
    - 2 with a pk_all NEQ GetSubDef copy (PB1's known pattern);
    - 1 tier O row, which the exact-spelling-binder rule would stop at step 8.
  - **P2:** 55 rows. Dropped:
    - 16 that A1 landed;
    - 1 whose landed test prototypes the old self;
    - 5 with no census entry (refresh 40 running);
    - 2 pk_all NEQ.

## 5. What the data says, class by class (free rows)

- **PID (the generator), 540 at HEAD, 325 clean.** Clean rows by tier:
  - A 61 and A_local 18: declarations only; A_local means the spelling's scope is declared in the binder's own text;
  - B 51: a cleanup-marked model;
  - C 103 and C_multi 15: a third caller spelling;
  - D 109: X has a stand-in token;
  - O 35: a binder still spells the old self;
  - S 23: already done.
  - The remaining 116 are not clean: NOT_EMITTED 27, DIFFER 30, SRC_FAIL 20, strong / extra 31 (the rest after the fixes).
- **U (no copy anywhere: 601, plus 39 re-probed).** Neither side has a PDB name in 408.
  - **Group 1 with a shared stand-in self: 294.** Only 32 of these are self-only-ready. The others:
    - the caller's std spelling fixes T, so the body must be rehosted: 74;
    - a symbol-map name exists: 52;
    - a special-member self needs the class rename: 37;
    - the caller spelling is header-made: 53.
  - The caller spells the PDB name in 114 rows: the self respells to the PDB name (hand).
  - The self is the PDB name in 67 rows: the callers respell (hand).
  - Both are PDB names in 2 rows: two retail functions at one address.
- **SDF / SID (385).** The declaration edit fails on 91 % of copy lines. Only 6 targets are fully mechanical.
- **PDF (383).** The differing copy comes from:
  - a row-local model of another size: 212;
  - a header-made copy of another size (TU flags or another instance): 148;
  - 63 targets also have an identical binder.
  - All of them are R4b or port work.
- **Stand-ins (709 free).** None is left for GEN without a ruling:
  - deleting destructors with a named vtable class: 118 (agents, ruling 443fa539d0);
  - real_name_possible: 154;
  - name evidence: 81;
  - a callee fixes T: 67;
  - main hold: 95;
  - GEN4 agent routes: 105.

## 6. Throughput

- **Gate time** (GEN4 logs): about 430 s fixed plus 4.7 s a row (16 rows 504 s, 53 rows 580 s, 199 rows 1,273 s). A 200-row kit costs
  21 min; four 50-row kits cost 40 min. **Merge tool kits to 150 to 200 rows.** A failure then blocks more rows, but tool kits passed
  their first gate (GEN: 5 of 5).
- **Landing** re-runs the gate. It took 6 to 14 min a hand kit with a full census cache (landq.log 12-21). LF22_TINST_A1 took 4.5 h on
  a partial cache.
- **The bottleneck is the census cache and the automatic pool, not the queue or the two gate slots.**
  - A refresh at 2 workers reads about 1.1 rows/s (refresh 40: about 7.5 h for 59k rows), and a hot-header edit stales thousands of
    rows.
  - So land header-free kits first, then the header-editing kits in one batch, then one refresh.
- **Several disjoint kits under one landing check** (disjoint rows, no shared header) should work, because the gate checks the
  union. **Estimate, not tested.**

## 7. Decisions needed (owner or advisor)

1. **Q1: tinst tiers C and D (212 rows).**
   - **Question:** may a generated self take its caller's evidenced spelling X in these two cases?
     - (C) another caller keeps a made-up spelling with exactly one target, and the alias table maps that spelling to the self;
     - (D) X itself carries a stand-in token, for example `Unproven_<addr>` element types.
   - **Precedent:** the self-only ruling, "link-fix only".
   - **Yes to both:** +212 link-fixed rows, 0 tracker moves.
   - **C only:** +103.
   - **No:** they become hand work (caller retypes of made-up models).
   - **Note on D:** it writes stand-in tokens into a self, and CLAUDE.md forbids `Unproven` placeholders in landed code. The
     alternative is for GEN to name the element types first.
2. **Q2: class-rename path** (29 U rows here, 31 GEN-held ctor / dtor stand-ins, 37 self-only rejects).
   - **Question:** may it run as a pilot on 1:1 renames of a HEAD struct with an identical body (the owner's 12-21 form; "stays off
     until it has run on real rows")?
   - **Yes:** up to about 97 rows become GEN-able (**estimate**, GEN4 counts).
   - **No:** they stay held.
3. **Q3: real_name_possible stand-ins (154).**
   - **Question:** is "a PDB-named function of another class has this body (+N similar)" a weak hint (owner: weak hints don't block
     a created name) or name evidence?
   - **Weak hint:** up to 154 GEN rows (**estimate**).
   - **Evidence:** they stay hand work.
4. **Q4: TU-flag copies** (part of PDF: 148 header-made copies of another size).
   - **Question:** may the LF8 end-of-TU restore pilot scale?
   - **Yield:** unmeasured, at most 148 (**estimate**).
5. **main_hold families (95):** main's call.
6. **Claims (124 free rows carry a paused-lane claim, mostly LF22's B2 / X1 drop lists):** main releases them to the lane that takes
   them.

## 8. Two-agent plan

**Agent A: generator lane** (Opus). Kits of 150 to 200 rows, one kit in flight. Runs, in order:
1. Landing the 8 parked kits (545 rows) and finishing the paused ones through their own chains: G01 332, B05 24, LF22 B1 105, X1 30,
   RBDEBT 11, RBTREE 6, R4B1 5, PUSHHEAP 3, and PB1 TINST_1 20, HDRHOME_2 11, HDRHOME_3 8, TOKRESP_2 3, MAPRESP 2.
2. tinst3 tiers A, B and A_local (96, once claims are released) in one kit, built with `chain_a1.sh` and gated with the stock gate.
3. GEN self-only (32).
4. After every FINAL_OK: `bprobe.py`, `tinst3.py`, `tier.py`, `assign.py` (rows become PID as other kits land).
5. Tiers C and D, if Q1 allows.

Rows a day:
- The kits: about 6 to 8 landings for the 1,105 kit rows.
- New tool rows: about 60 to 90 tracker moves (**estimate**: 96 × P2's build rate × gate rate).
- With Q1: plus 212 link-only rows.

**Agent B: hand lane** (Opus, takes PB1's released work). Kits of 8 to 15 rows. Runs, in order:
1. PDB-named rows: self_to_pdb 112, callers_to_pdb 65, map_name 47, verify_name 51, decl_then_respell 31.
2. Family ports of differing copies (PDF and strong copies), by container family.

Rows a day: 40 to 80, at 2 to 4 an hour (FZ1 measured 5 an hour on rows the agents chose first; the rows left are harder).

- **Honest total:**
  - about 100 to 170 tracker-fixed addresses a day from new work;
  - plus the 1,105 kit rows as they land. GEN kits move about 100 %; tinst kits about 54 % in P1's prediction (C and D rows do not
    move) and 94 % in P2's.
- **Stays hand work: about 2,200 rows** (section 5). At 3 to 5 an agent-hour that is 450 to 700 agent-hours (**estimate**), so weeks
  for two agents unless the rulings in section 7 move rows to tools.

## 9. Census 40 re-join

R40_DETAIL

## 10. Files

- `$S/auto1/ASSIGN.tsv`: every open address, exactly one method each.
- `$S/auto1/MEASUREMENTS.tsv`, `$S/auto1/PROGRESS.md`.
- Tools in `$S/auto1/tools`:
  - `openset.py`: open set and kit assignment.
  - `idx3.py` / `idxmerge.py`: census binding index at a tree.
  - `tinst3.py`: generator in tmpl / helper / hdr forms, with the specialization drop; fresh binder and self compiles.
  - `tier.py`: tiers A, A_local, B, C, C_multi, D, O, S.
  - `bprobe.py`: binder probe.
  - `decl_probe.py`: declaration-edit and move-body dry run.
  - `ushape.py`: shape classes.
  - `icf.py`: both-PDB check.
  - `assign.py`: the router.
  - `rejoin.sh`: re-join on a new tracker.
  - Pilot chain on wt_gen4: `tinst_kit_a1.py`, `mk_auto1.sh`, `build_a1.sh`, `chain_a1.sh`, `gate_a2.sh`, `gate_drops.py`, `relpair.py`,
    `testchk.py`, `POST_BUILD2.sh`, `env.sh`, `pilot.env`.
  - The tools carry no PDB data, but they hard-code `$S` paths. For `research/auto1/tools`, keep `tinst3.py`, `tier.py`, `bprobe.py`,
    `decl_probe.py`, `ushape.py`, `assign.py` and `gate_drops.py`.
- Work data, PDB-derived and scratch only: `$S/auto1/work`.
