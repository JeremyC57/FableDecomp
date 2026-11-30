# Naming-queue plan: the whole queue, to the end (2026-11-29)

Owner request (2026-11-29): "have the advisor make a full comprehensive plan for the naming queue", then "a plan for all the work in the
queue, not just the next couple steps".
- **Authorship:** the advisor's plan (framed as an expert game reverse engineer), written up by the coordinator.
- **Counts:** the tracker after landing nf497 (`453dafb731`, `rebuild/candidates/manual/naming/status/SUMMARY.md`); package sizes
  measured by NF498 (Phase 0).

## 1. Where the queue stands

| Status | Addresses | End state it needs |
|---|---:|---|
| agree_pdb | 31,478 | done |
| agree_std | 5,072 | done |
| agree_descriptive | 2,024 | done for now (a registered best guess); re-opened only by a new source |
| agree_unverified | 4,029 | triage: a PDB name under other letters, Ego_d, the SDK, FSE, Anniversary RTTI; else register |
| standin | 8,590 | open |
| split_fixable | 4,275 | open, target known |
| split_unknown | 6,191 | open, no PDB name |
| rtti_identified | 2,302 | retail RTTI names it; the code does not emit the name yet |
| rtti_conflict | 98 | identity |
| split_pdb_multi | 43 | ruling |
| unmeasured | 102 | landed rows with no usable Leaf line |
| **total** | **64,204** | done 56.93%; named incl. best guess 60.08% |

- **By tier:** T1 1,702 (callers only), T2 27 (letters only), T3 19,727 (units), in 7,624 class batches. That is under three addresses
  per batch: the head of the queue is families, the tail is many small classes.
- **Open:** 21,499 addresses, plus the 4,029 unverified and the 102 unmeasured.

**What the plan has to beat.**
- The seven agent passes landed on 2026-11-29 moved agree_pdb by 55.
- The scripted routes (nf490 / nf491) closed about 80 addresses per pass.
- At 80 per pass, the queue takes about 270 passes.
- So the first effort goes into generators that close whole families. Hand units are kept for cases that unblock many addresses.

## 2. End states
Every open address ends in exactly one of these:
1. **Proven:** agree_pdb or agree_std (two sources, the exact PDB / std spelling).
2. **Registered:** one spelling at every caller and at the self, listed in `rebuild/oracles/descriptive_names.tsv` with its basis (owner
   rule 2026-11-25). A split with no PDB name closes here by unifying its callers on the best-evidence spelling. That needs no identity
   proof.
3. **Research hold:** a recorded reason in one file, `pending/<date>_research/HOLDS.tsv`. It gets no queue line, because a queue line
   reserves the row.

## 3. Work packages (measured by NF498; they partition the 21,499 open addresses)
NF498's twelve streams (`pending/2026-11-29_nf498_handback/STREAMS.md`, `FAMILIES.tsv`) sum to exactly 21,499 and are the partition.
"Ready" is a name-level screen (tracker, T3 queue, locks, PDB type set); a census or objgate can still fail a ready row.

| # | Package (stream) | Open | Ready now | End | Route | Needs first |
|---|---|---:|---:|---|---|---|
| 1 | Caller respells (A) | 1,702 | 60 | 1 | binder generator from `T1_READY.tsv`; the rest follows the ports that block it | 901 behind live T3 port lines, 441 binder held, 253 data / vftable targets |
| 2 | Self-access letters (A2) | 27 | 2 | 1 | one scripted pass | 25 behind live T3 lines |
| 3 | RTTI emission (B) | 2,302 | 508 by name screen (not yet pre-screened) | 1 | inherited slot (the full slot list, R498-1), one vftable per unit | 917 deleting destructors whose fix emits a vftable (R487-1 stop; NF499 evidence); 595 T3; 259 class moves (header lane) |
| 4 | CCountedPointer (C1) | 843 | not screened | 1 | generated respell | the pointee type per instance (718 identity) |
| 5 | STL instances (C2) | 2,486 | not screened | 1 (agree_std) | name derived from the element type | a proof rule for the element type (2,212 identity) |
| 6 | Invented templates (C3) | 765 | 0 | 1 or 2 | one identity ruling each, then generate | 645 shared made-up names (AutoTinyCountedHandle::Reset 279, CIVCP::Release 157, ...) |
| 7 | Engine function templates (C4) | 217 | 0 | 1 | the template argument (`??$GetDef` / `Transfer` / `GFSerialise*`) | 209 identity |
| 8 | Placeholder and unclassed (D) | 6,219 | 0 (382 by counting) | 1, else 2 | PDB object order and size (the R497-1 method); else unify | 4,893 identity; 1,114 shared names; `_$E1` / `_$E2` close by the R498-2 tracker rule (78 closed by R498-2, 28 by the R501-1 witness sidecar. NF501: adding table lines closes none of the 253 with no datum line; of them 121 wait on their datum's status, 51 only register their atexit thunk (R501-2's chain rule), 53 bind only file-static datums, 28 closed) |
| 9 | split_fixable units (E) | 2,183 | ~63 by generator (NF499: 1,244 by name screen, 324 by pre-screen, 106 at the generator) | 1 | gen499 (NF499), then sub-shape routes: scope from the PDB spelling, constructor respell, flatten with the order gate | 496 class moves (header lane); 328 T3; 546 shape holds (PILOT.md) |
| 10 | libpk / GameCODA (F) | 2,957 | 0 | 2 | match CODAApi.lib members by order and size | 2,583 identity; 79 SDK matches among the unverified |
| 11 | Class rulings (G) | 141 | 0 | 1 | compile every split_pdb_multi pair; accept equal-grading folds (R498-5) | 13 unchecked pairs; 2 identity conflicts and 0x0052C7E0 to holds |
| 12 | Real class, unknown member (X) | 1,657 | 0 | 1, else 2 | member order and size within the class's PDB object | 1,259 identity; 317 shared names |

**Outside the 21,499, still on the plan:**
- **Unverified (4,029):** NF498's triage (`UNVERIFIED_TRIAGE.tsv`). 442 differ from a PDB name only by access / const / virtual letters
  and 7 by calling convention (respells); 47 are wchar_t (the Phase 6 wave); 79 match the SDK (74 registered 2026-11-29, R498-6; the wchar_t 46 also registered); 56 are stand-ins the
  tracker misses (R498-9). Ego_d gives none.
- **Unmeasured (102):** 18 once the tracker reads toolchain claim symbols (R498-3). The 24 rows that grade DIFFER on the lane are a
  grading-setup check first (R498-10).
- **wchar_t:** one `/Zc:wchar_t` wave in Phase 6.

**Where the old packages went:** the shared-name groups (old 4) are spread over C3, D, F and X as their "shared names" counts; the
small-class tail (old 10) is mostly X, E and D. The `_$E1` group is a correct name at every address and closes by counting (R498-2).

**T3 queue.**
- 3,940 lines at NF498's audit: 408 stale (`T3_AUDIT.tsv`).
  - The 304 `stale:done_binder` lines are closed (R498-8), after a mechanical check that every address they name is absent from
    OPEN.tsv. They are kept in `naming/T3_CLOSED_R498.tsv` so a close can be undone. The queue is now 3,636 lines.
  - The 98 `stale:done_other` lines wait for a per-line check.
  - The rest end closed, or tagged with the package that answers them.

**Where the current holds go.**
- To package 10: the libpk losers (R494-1) and the SalFrame `sal_round` unit (`pending/2026-11-29_nf497_handback/SAL_ROUND.md`).
- To package 3: nf497 b4 and the 35 no-RTTI script rows (R496-3 / R497-2).
- To package 12: 0x007EA290 IsZTargetable and 0x00919A30 BoughtSomething.
- To the header lane (HP4): the bgtree_private unit (0x00BF8810 has never matched), the friend units, CVolume.h, and the whole-set
  duplicates.

**Outside this plan:** the 28 Codex pass 31 rows still reserved. They need byte-matching work, not naming (section 7).

## 4. Phases (rewritten 2026-11-29 after HP7: what has been measured, and what runs next)

**What the measurements say.**
- **Generators:** five are measured, and none passed 15% of its targets:

  | Generator | Landed | Targets |
  |---|---:|---:|
  | gen499 member renames | 63 | 1,244 |
  | vtunit deleting destructors | 4 | ~104 |
  | stream-B RTTI renames | 0 | 275 |
  | made-up-class regeneration | 15 | 855 |
  | local-model ports | ~30 (ceiling) | 252 |

  HP7's add-only declarations gave 10 of 204.
- **Yield by route:** most of today's yield needed no row edit.
  - tracker rules: R498 about 150, R500-4 46, R501-1 28, plus a fold;
  - HP5's regeneration onto a header that already declared the slot: 22.
- **Done is overstated:** the R501 witness sample shows the done count is overstated, by up to about 1,500 addresses (an upper bound).

So the phases are no longer generator waves. They are, in order of measured yield per pass:

| Phase | What | Exit test |
|---|---|---|
| A | **Tracker-side closes.** Rules that read evidence the table does not hold: sidecars, fold lists, aliases, chains (R501-2). Each lands alone, with a per-address compare and planted controls | each rule moves exactly its predicted addresses |
| B | **Header health** (HP8). Engine headers that do not compile alone block the ports ("HEADER_ALONE_FAILS"), so fix those that block the most debt rows first, then rerun the port and declaration generators | the header-alone failure count falls; the port generator's ready set grows |
| C | **Identity routes with an anchor.** The scope route, the initializer anchor by PDB object order, the fold tool, the vtunit route for classes whose vftable is fully named (NF502, HP8 item 2) | each route lands its pilot or goes to holds by sub-shape |
| D | **The witness pass** over all landed rows (about 23 compile-hours), once BLINDSPOT.md's 85 sample rows say what predicts a miss. It lowers the done count to its true value before it raises it | every landed row's leaf relocations are in the table or the sidecar |
| E | **Global:** the `/Zc:wchar_t` and `/GR` waves, libpk, then a full-catalog regrade, link and tracker run | the queue closed |

## 5. Lanes (two agents at a time)

**Header lane:** HP8, header health first (Phase B), then the named virtuals and the CScriptThing census probe. The debt file
`naming/DEBT_BY_CLASS.tsv` is its backlog, ranked by the rows each class blocks.

**Naming lane:** NF502 (Phase C), then a pass that pre-screens NF498's 442 letter-only unverified names (owned by no pass for six
passes) and the T1 targets the header ports surfaced.

**Every brief:**
- the hardest item first;
- 50 rows per batch, or 500 lines for a table-only batch;
- an item carried twice runs first or goes to holds;
- no hand-back clause after the easy part.

## 6. Stop rules and budget
- **Generators:** if a generator is still under 200 addresses per pass by its second pass, it stops; its family is split by sub-shape (below), never sent to state 2 over a known PDB name.
- **Research:** one research pass per address. With no second source, the name is registered.
- **Hand units:** only when one unblocks 25 or more addresses, or a Codex row.
- **Rate (measured, today):** five landing passes closed 42, 24, 34, 17 and 45 addresses, about 30 a pass. At that rate the open
  queue is about 700 passes. That is today's rate, not a forecast: Phases A-C exist to change it.
- **The common blocker:** the generators' hold reasons point at rows that model a class locally instead of including its shared header.
  The local-model ports themselves measured 12% (HP7). The deeper cause is engine headers that do not compile alone, so header health
  (Phase B) comes before more ports.
- **The stop rule never sends a split_fixable or rtti_identified family to state 2:** a best guess never goes over a known PDB name.
  A failing generator there splits its family by sub-shape (NF499's `SUBSHAPE.tsv`), each with a route or a header-lane item.
- **Burn-down:** at every landing, record each package's burn-down from `naming/status/HISTORY.tsv` in the table below. Re-rank the
  packages every four passes.

| Pass | Agent | Package | Addresses closed | Note |
|---|---|---|---:|---|
| 2026-11-29 | NF494 | 9 | 3 | + Codex 0x00A19430 |
| 2026-11-29 | NF495 | 9 / 1 | 6 | 23 rows |
| 2026-11-29 | NF496 | 9 / 10 | 5 | 6 rows |
| 2026-11-29 | HP1 / HP2 | header lane | 4 / 3 | 26 + 13 rows, 14 Codex rows |
| 2026-11-29 | HP3 | header lane | 8 | 16 rows |
| 2026-11-29 | NF497 | 9 / 3 | 5 | 8 rows; R496-3 pilot held |
| 2026-11-29 | NF498 | measure | 0 | Phase 0; 1 Leaf row (0x00C6BE60) |
| 2026-11-29 | tracker | 8 / 1 | 78 + 85 | R498 rules: 78 `_$E` done, unmeasured 102 -> 17 |
| 2026-11-29 | HP4 | header lane | 2 | 12 rows; 0 link duplicates |
| 2026-11-29 | NF499 | 9 / 1 | 42 | 9 T1 + 33 alloc rows; 30 held (R499-2) |
| 2026-11-29 | HP5 | header lane / 3 | 24 | 34 rows; 22 CScriptThing slots by generator |
| 2026-11-29 | tracker | 3 | 46 | R500-4: PDB `??_E` counts as `??_G` |
| 2026-11-29 | NF500 | 3 / 9 | 34 | 4 vtunit classes, 30 alloc rows |
| 2026-11-29 | HP6 | 3 / 9 | 17 | 15 generator rows, CSurface duplicates; generator exhausted at 15 of 855 |
| 2026-11-29 | tracker | 11 / 8 | 1 + 28 | R501-3 fold list (0x00A01C10), R501-1 datum sidecar |
| 2026-11-29 | NF501 table lines | - | -42 | 79 witnessed lines surface 42 hidden splits (17 agree_pdb) |
| 2026-11-29 | HP7 | 3 / 9 | 38 + 4 narrowed | 74 rows; port pilot 12%, ceiling ~30 of 252 |
| 2026-11-29 | NF502 | 9 | 8 | scope route pilot 9 of 19 gated (8 land, 1 held); the route is not briefed again |
| 2026-11-29 | tracker | 8 | 15 + 2 | initializer anchor (R502-4), chain rule (R502-5) |
| 2026-11-29 | records | unverified | 120 to agree_descriptive | GameCODA SDK (74) and wchar_t `G` (46) best guesses |
| 2026-11-29 | HP8 | header lane / 3 | 14 + 3 narrowed | 41 headers compile alone with contract defaults; probe rows 0 -> 50 of 69; 16 rows |
| 2026-11-29 | NF503 | 8 / 9 | 9 + 20 | 5 thunk units (3 thunks, 3 initializers, 3 datums); scope route 20 of 34; fold tool 0 of 44 (spent) |
| 2026-11-29 | HP9 | header lane / 3 | 9 | pool ceiling 30 -> 53 of 252 with HP8's headers; header-alone work stops as a stream (RHP9-1) |
| 2026-11-29 | NF504 | 8 / 9 / 12 | 12 - 1 | thunk binders (d1 +6), CParticleEmitter scope (+4), CheckForRod identity (+2); 0x013CA818 surfaced (-1); access route spent (0 of 64) |
| 2026-11-29 | HP10 | header lane / 3 | 4 + 2 descriptive | override list on CEngineLandscapeRenderer (probe vftable proof), the two RHP9-2 headers, Swizzle twins by object order; base lists already in the tree (RHP10-1); gen_port item 3 spent |
| 2026-11-29 | witness pass | table | -25 agree_pdb (77 to splits) | 139 lines over 4,092 predicted rows; hit rate 9.8% v 39% predicted, so the pass stops (not extended to the pool) |
| 2026-11-29 | NF505 | 8 / 9 / 12 | 98 (46 letters, 15 thunks, 3 datum unit, 4 table, 2 scope, 1 rename proof) | virtual-letter route 92% on its pilot, scaling (NF506); thunk rule anch_th landed |
| 2026-11-29 | HP11 | header lane / 3 | 28 | derived-class override lists by script (3 headers, all slots retail); CGST pilot 27 of 38 (3 held R502-2, 8 out of shape); MsgIsHitBy unit closes 0x004AAB30 |
| 2026-11-29 | NF506 | 8 / 9 / 12 | 76 (84 letters - 12 pk holds + 3 datum unit + 1 thin - 3 table splits + 3 table) | letter route 94% at scale; R502-2 retro-check held 12 of 133 letter rows; tp datum binders by unit |
| 2026-11-29 | HP12 | header lane / 3 | 6 + 1 narrowed | 5 CGST out-of-shape rows, CSurface operator= Option S unit, CEngineLandscapeRenderer::Render; MiniMap and CCombatSequenceDef blocked on headers (HP13) |
| 2026-11-29 | NF507 | 8 / 9 / 12 | 9 (Q1 3, V5 2, P3 4) | Q -> U caller units incl. a two-self unit (R507-1); class census too slow (9,429 rows), grouped census R507-3; destructor letters are class units (R507-2) |
| 2026-11-29 | HP13 | header lane / 3 | 14 (+0 header commit) | engine/CCombatSequenceDef.h generated + 7 local-model rows; CCSG 7, MiniMap 4, 0x0082CD00 closes 0x009F2E70 + Swizzle twins, celr definers; items 3-4 to HP14 |
| 2026-11-29 | HP14 | header lane / 3 | 9 | CTCPhysicsBase flat-view slot list (body change, equiv 0 of 782); 4 V3_hold letters + 0x00724010; MiniMap unit 3 (4 of 11, stop rule); GetScriptThing route held (R502-2 stand-in copy, component-map collisions) |
| 2026-11-29 | NF508 | 8 / 9 / 12 | 2 | sound-list census R508-2 (9,429 -> 293 rows, control exact); tavern Q -> U unit + CModeStrafe letter; CDriveManager datum reader (0, rewitness); destructor pilot holds on D-e (Option S, R508-4) |
| 2026-11-29 | HP15 | header lane / 3 | 8 | last 4 CCombatSequenceDef local models ported (debt line closed); IS_THING_ALIVE copies EQ (2); MiniMap unit 4 (5); 0x007232E0 direct base call; GetSubDef family needs route 2 (HP16 pilot) |
| 2026-11-29 | NF509 | 8 / 9 / 12 | 2 (+2 thin) | 0x00B751F0 resize copy EQ + 0x00B7F3B0 thin row; CLoadingMemoryFailureHandler dtor Option S unit; 0 CTCPhysicsBase letters left; vorbis_ftoi lsp.c side stays external (R509-1); one-set audit to the owner |
| 2026-11-29 | HP16 | header lane / 3 | 3 | 0x00724010 qualified base OnCreate closes 0x006B0780; MiniMap unit 2 (0x00437930 closes, 0x00437800 narrows); GetSubDef route-2 pilot holds on an unsigned loop bound (one retry, RHP16-3) |
| 2026-11-29 | NF510 | 8 / 9 / 12 | 1 (+0 narrowing x2) | P5 datum binders (0x013CAA28 3 -> 2); C3 ctor joins the dtor unit (retail ??_7); F3V vorbisfile vorbis_ftoi static + thin row; s_unit_check extern "C" block read |
| 2026-11-29 | HP17 | header lane / 3 | 1 (+4 rows no move) | GetSubDef pilot lands (0x007086F0 closes); NPlayerGui_CDrawStatUpdates.h + 3 rows; TransferIn held on shared-header debt (RHP17-2, HP18) |
| 2026-11-30 | NF511 | 8 / 9 / 12 | 0 (6 rows landed) | 0x0049E740 datum read; lsp.c vorbis_ftoi Option S unit (4 thin rows, driver retired); destructor census: no no-header class, destructor letters move to the header lane |
| 2026-11-30 | HP18 | header lane / 3 | 3 (+1 narrowing) | TransferIn<float> on shared headers with the owner respell (3 close); CDrawStatUpdates 0x00439070 + 0x0064DD4D slot; AddRenownChange narrows (binder held, RHP18-4); CCreatureDef owner waits on 34 NEQ copies |
| 2026-11-30 | NF512 | 8 / 9 / 12 | 1 | 0x00CA3EF0 lsp.c thin row; 0x0049E740 respelled to CWorld (scoped census R512-1); 0x00693EF0 identity: ~CCreatureActionBase, not a fold (header-lane family) |
| 2026-11-30 | HP19 | header lane / 3 | 2 | 0x00686240 TransferIn copy pick-any EQ (nf420); 0x0057D8BE LowerBound EQ closes 0x00437920; CDrawStatUpdates dtor pair; 0x0043B570 waits on 11 sibling drawers |
| 2026-11-30 | NF513 | 8 / 9 / 12 | 0 (+1 narrowing) | GetAirResistance QAE -> QBE with two binders (0x00724010 to HP21); CCreatureAction family census; r449d mapping would hold 10 of 68 |
| 2026-11-30 | HP20 | header lane / 3 | 2 | Stamina + STC dtor pairs on CDrawBase retail branch; 0x0056FAD7 LowerBound EQ; DRAWERS.tsv 11-drawer table; 0x00444050 DeleteData copy NEQ (HP21) |
| 2026-11-30 | NF514 | 8 / 9 / 12 | 5 (+1 narrowing) | CCreatureActionBase slots SetHitDirection / SetHitPosition / GetActionStartRunningTimeSeconds / UpdateActionRunningTime (+ binder 0x008579D0); 0x004437C0 DeleteData<CDrawStatUpdates> (R514-1); AddToRenderList identity table |
| 2026-11-30 | HP21 | header lane / 3 | 3 | GetAirResistance opt-in (0x006AFDE0 closes); CDrawHealth pair + 0x00444050 copy EQ; CDrawPerceivers pair on a new header (+2 identical rows) |
| 2026-11-30 | NF515 | 8 / 9 / 12 | 11 (net, after the R495-2 split) | drawer DeleteData/Reset rows (0x004437C0, 0x00442190 close); CCreatureActionBase rest (+0x006627F0); F514-1 letters + 0x0056FAD7; 0x008C74F0 held |
| 2026-11-30 | HP22 | header lane / 3 | 5 (net, after the R495-2 split) | CDraw2DText pair on a new header (+DeleteData, ClearPrimitivesIfNecessary); CDrawQuickAccessIcons pair; F514-5 mapping proven (port to HP23) |
| 2026-11-30 | NF516 | 8 / 9 / 12 | 3 (+1 narrowing) | Health/Perceivers DeleteData + Reset; 0x00644644 ClearEffects duplicate closed; 0x00856240 PDB self; 0x008C74F0 held (route b) |
| 2026-11-30 | HP23 | header lane / 3 | 3 (net, after two R495-2 splits) | CTCPhysicsStandard force helpers (F514-5); AbilityButtons + GuildSeal pairs on implicit-dtor opt-ins; row-local ~deque declaration (RHP23-2) |
| 2026-11-30 | NF517 | 8 / 9 / 12 | 9 | 0x008C74F0 GetTrollBattle copy EQ (route b) + Option S letters (RHP18-4 lifted, R517-1 debt); CDraw2DText ctor on its header; 2DText / QAI DeleteData + Reset |
| 2026-11-30 | HP24 | header lane / 3 | 3 (net, after the R495-2 repairs) | CDrawMeleeActionButtonEffects pair (HP24 opt-in); MiniMap pair on CDrawMiniMap.h _TYPED_PASS26 (RHP24-2), 0x00442610 closes; `??_7` census partial (1,200 rows) |
| 2026-11-30 | NF518 | 8 / 9 / 12 | 6 (+1 agree_std, +1 narrowing) | AbilityButtons / GuildSeal DeleteData + Reset (both drawer `??1` close); 0x00440770 std self (R518-1 / R518-2); 0x00655B4E agree_std; 0x0043E420 Option S thin row of 0x00438230 |
| 2026-11-30 | HP25 | header lane / 3 | 1 (net 0 after the R495-2 split) | 0x0043B570 on all twelve drawer headers (VSLOTS, COUNTREF dropped; 13 DEBT lines and HOLDS 68 close); QuestInfo pair; slot-derive pilot (count only, RHP25-5) |
| 2026-11-30 | NF519 | 8 / 9 / 12 | 3 | Melee / MiniMap DeleteData + Reset (0x00443CF0 split closes, T3 nf334 / 0x004420D0 closes); 0x006541D1 on the 2DText header (0x00440770 4 -> 3 spellings); item 2 moved to HP26 |
| 2026-11-30 | HP26 | header lane / 3 | 3 | witness501 slot reader (adopted as witness501s.py); MiniMap overrides + ctor 0x0064E83F (v00 hand line goes, T3 nf378 / nf303 close); Damage / HTC probed (EQ 76), port to HP27 |
| 2026-11-30 | HP27 | header lane / 3 | 0 (copy-equality) | Damage / HTC drawers in 0x0043B570 on their headers (DeleteData / ??_G / dtor copies EQ); stat-bar copies held (RHP27-1, naming lane first); bulk slot derive 2,400 of 3,551 (SLOT_SELF_SAME 1,842 to apply, RHP27-3; SLOT_OTHER sandbox 31,996 -> 30,477) |
| 2026-11-30 | NF520 | 8 / 9 / 12 | 8 | QuestInfo DeleteData / Reset 0x00445370 / 0x00445470 (0x00443D70 split closes); five same_scope slot respells on row-local models (R520-2); 0x00477288 held (port_onto_header); ctor 0x0064F659 to HP28 (R520-1); 63 same_scope pairs in SLOT_QUEUE.tsv |
| 2026-11-30 | NF521 | recipe T1 | 0 | recipe round 1: lines 1-50 gave 0 respells (11 held, 40 not rename-only); yield stop on batch 1; T1 retired as a file-order recipe (R521-2), kept as a census; Xfer_ count: 14 rows / 14 stand-ins, three groups |
| 2026-11-30 | HP28 | header lane / 3 | 6 (+2 agree_std) | QuestInfo ctor + list-base ctor (0x0064F659 / 0x00655B33, GuiMode opt-in RHP28-4); Def slot selves 0x00431E30 / 0x0046C294; Damage / HTC ctors (0x0064D3DA + 0x00655B18, 0x006542A4); singleton and CTCHaste opt-ins for NF524; 1,283 pdb_name slot pairs classified (SLOT_PDB_CLASSES) |
| 2026-11-30 | NF523 | 8 / 9 / 12 | 4 (+1 agree_std) | stat-bar list selves 0x004407B0 / 0x0043FD40 / 0x0043FD80; DeleteData / Reset for CMultiStatBar / CAutoPickupBar; new NPlayerGui_CAutoPickupBar.h + implicit-dtor opt-ins (includer proof by the coordinator, R523-2); 11 self-target verdicts |
| 2026-11-30 | HP29 | header lane / 3 | 18 | 15 CIntelligentPointer ??_G rows (header already emits them; label was a heuristic miss); Def GetSizeofClass 0x0045853A / 0x00677350; 0x0082A460 on CFadeInFadeOutBase inline-ctor opt-in; 0x00BE8920 virtual CTemporaryBuffer dtor (landed by hand, DIFFER both sides; 0x00A98910 split closes) |
| 2026-11-30 | HP30 | header lane / 3 | 5 | stat-bar binders 0x00443190..0x00443CA0 + four 0x0043B570 copies EQ (CCrimeStatBar implicit-dtor opt-in); header_lane screen: yes 56 / opt-in 161 -> naming, no 12 + 10 hand-read -> HEADER_QUEUE |
| running | NF526 | naming (second) | - | HP30 screen yes (41 new ??_G) + opt-in (161, by macro); 0x004431C0 / 0x00443BD0 / 0x00443C10; 0x00454F7C |
| 2026-11-30 | NF525 | naming / 3 | 9 | I2 + I3 (NF524) and P1 (port_onto_header calibration, 4 of 4); PORT_SCREEN: 532 pairs -> 322 candidates, 118 T3, 64 inherited_slot; R525-1..3 |
| running | NF527 | naming (second) | - | NF525 PORT_SCREEN candidates by header; 0x004B6AA0 / 0x009A6B70; 0x0043B570 singleton opt-in; ??_E rows; namespace rows |
| 2026-11-30 | NF524 | 8 / 9 / 12 | - | I1 14 port_onto_header rows gated (to land; 7 ALL_EQ, 7 by R524-1); I2 / I3 partly gated (NF525 finishes); 0x00548790 needs 14 accessors; 0x0052EEC0 held |
| rule | agents | - | - | owner 2026-11-30: back to two agents (one naming, one header) when the next of NF522 / NF523 / HP28 finishes; that finisher is not replaced |
| 2026-11-30 | NF522 | 8 / 9 / 12 | 1 (+1 narrowing) | T1 census finished (955 needs_port lines under 361 headers; T1 yielded 3 rows over two rounds); T1 batch 0x00646010 / 0x00BDE860 / 0x008E6940 (rename-only, full gates; calibration 3 of 10); R522-1..8; not replaced (owner: back to two agents) |
| later | slot apply | tools | - | after the slot reader: SELF_SAME + alias pairs (0 NEW_SPLIT proof incl. alias-only targets), then group (a) / base-name pairs from a full witness pass with before / after in HANDOFF (pilot: -1,230); classify the 235 unassigned (b) pairs |

## 7. Outside the plan: the 28 Codex pass 31 rows still reserved
They are listed in `pending/2026-11-28_codex_pass31/RESERVED.tsv`, each with its gate:

0x00BD3070, 0x00500540, 0x00509A20, 0x00590F0B, 0x0099F570, 0x0099F600, 0x00DAADD0, 0x00DC93F0, 0x00DF5000, 0x00E20600, 0x00E93EB0,
0x00EF9280, 0x00F1EED0, 0x0078FD60, 0x00795300, 0x00C0B570, 0x00723E50, 0x00EE91E0, 0x005AC10E, 0x00502E90, 0x0087CFE0, 0x005F59C7,
0x00879900, 0x00A2F740, 0x00BAA870, 0x009A2000, 0x00C461E0, 0x00C72200.

**Also outside naming (byte-matching or link work):**
- **0x00BF8810** CLandscapeBackgroundTreeNode::UpdateStaticLOD: a landed row that has never matched. HP4 found four retail blocks the
  row lacks; its best source reaches equal length (912 B) but differs in register choice (`pending/2026-11-29_hp4_handback/`). It holds
  the 4-row bgtree_private unit.
- **The MakeOne scaffolding family:** 539 landed rows define a strong `?MakeOne@@YAPAXXZ` helper (test scaffolding, not a retail
  function), so any two in one link set duplicate. HP4 moved three into an anonymous namespace. The rest is a scripted Phase 6
  link-hygiene pass, not naming yield, and gets no T3 lines (a T3 line would reserve 539 rows).

## 8. Coordinator rules this plan relies on
- **Claim lines** are written without `0x` addresses, because land_scripted holds every address an open claim names.
- **Table lines:** land_scripted applies only TABLE_CHANGES.
  - A unit that respells its own binder needs that binder's table lines rewitnessed by hand (GOTCHAS 2026-11-29).
  - A batch's own hand table lines may surface splits on purpose (R495-2).
- **Scripts:** the coordinator scripts are in `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/` (apply_records.py, trkcmp.py,
  cut_oracle.py).
