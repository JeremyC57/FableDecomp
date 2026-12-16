# PLAN4: the remaining naming queue for two agents (2026-12-16)

The owner asked for a fully detailed plan of all remaining naming-queue work, built for speed and efficiency with at most two
worker agents plus the coordinator. PLAN4 replaces PLAN3's order. PLAN3's rules, gates and family ids stay.

Every count marked *measured* comes from a file or script named next to it. Yields, hours and moves per hour are **estimates** and
say so. Nothing here was built, gated or landed.

| file | what |
|---|---|
| `INVENTORY.tsv` | family x tracker status at 9f1bd25a85; the sums are asserted equal to the tracker |
| `FAMILY_DETAIL.tsv` | per family: kinds, sweep routes, how many addresses are on T3 / were tried and LEFT / are untried, rows on each side of 0x00840000 |
| `FAMILY_ROUTES.tsv` | per family: decision, order, agent, route, preconditions, pilot and threshold, expected moves (estimate), risk |
| `KIT_QUEUE.tsv` | the ordered kit queue, waves 0 to 4 |
| `E1_SPLIT.tsv` | the 557 open E1 addresses by emitter grade and T3 state |
| `EINIT_SUMMARY.tsv`, `EINIT_DATUMS.tsv` | the `_$E` initializer and atexit rows by the state of the datums they wait on; the 342 open datums behind them, with their rows, stand-in binder rows and type match |
| `T3_CLASSES.tsv`, `T3_STRIKE_CANDIDATES.tsv` | T3 by class, with the open addresses each class names and their families (section 3.8); 461 T3 lines whose addresses all agree now |
| `KIT_STATS.tsv` | every PLAN3 kit: rows, owners, EXPECTED_MOVES lines, landing minutes, T3 lines added |
| `AGENT_A_BRIEF.md`, `AGENT_B_BRIEF.md` | ready-to-paste first-round briefs |
| `tools/inventory.py`, `tools/einit_datums.py`, `tools/kitstats.py` | the scripts (read-only on the repo) |

How to re-run: `naming_status.py --out X --dump-rec rec.json` at the tip; the PLAN3 scripts `index_includes.py`, `classify.py`,
`kits.py` copied to a scratch folder with `FABLE_ROOT=<checkout>`; then `tools/inventory.py rec.json ADDR_FAMILY.tsv kits/ <checkout>
OUT` and `tools/einit_datums.py rec.json OUT/ADDR_INVENTORY.tsv <checkout> OUT`. `T3_CLASSES.tsv`'s open-address and family columns come from a one-off join of the T3 lines with `rec.json` and
`ADDR_INVENTORY.tsv` (the script text is in section 3.8's method: T3 address column, tracker status, inventory family);
`inventory.py` alone writes the two-column form. `ADDR_INVENTORY.tsv` (1.8 MB, one line per open
address with its family, sweep route, T3 and LEFT state) is regenerable and git-ignored; agents regenerate it to select rows.

---

## 1. State at the tip (9f1bd25a85, census at f2ece792a5)

Tracker (`naming_status.py` run at 9f1bd25a85, *measured*; it equals the census README's newest delta):

| status | records | |
|---|---:|---|
| agree_pdb | 35,842 | done |
| agree_std | 5,404 | done |
| agree_descriptive | 2,387 | done; 2,144 table lines lack the owner's note (section 3, G1) |
| agree_unverified | 3,140 | not open; 607 carry a same-scope PDB hint |
| **split_fixable** | **3,491** | open |
| **split_unknown** | **6,313** | open |
| **standin** | **7,365** | open |
| **rtti_identified** | **1,144** | open |
| **rtti_conflict** | **103** | open |
| **split_pdb_multi** | **33** | open |
| **unmeasured** | **12** | open |
| total | 65,234 | **open: 18,461** |

Landed since the 620c90ea47 census: S1_LV3 (3 moves), S1_NST1 (11), N1_E1EN (6), S1_TBL1 (5), S1_QM1 (0), N1_B1 (3): 28 moves,
exactly the kits' EXPECTED_MOVES; grades unchanged (58,633 rows, 1 DIFFER on owner hold). The queue is idle and no agent runs.

### The inventory (`INVENTORY.tsv`; sums asserted against the tracker)

Grouped here; the per-family lines are in the file. "Records" are tracker records. The census counts addresses, which is why
standin reads 7,365 here and 6,621 there: 685 standin records are funclet slices at 0x0121xxxx that carry their parent row's
stand-in self (libpk 536, audio 135, others 14). They close with the parent and are filed in the parent's family.

| group | families | open records | what it is |
|---|---|---:|---|
| Identity and RTTI | A1 102, A2 38, E1 557, E2 58, E3 531 | 1,286 | the name is known from RTTI or the PDBs; the row does not emit it |
| Respells with a known PDB target | B1 24, B2 103, B3 332, B4 330, B5 596, B6a 214, B6b 511, B6c 257, B6d 518, B9 13 | 2,898 | split_fixable binder and self respells |
| Data and static initializers | B7 data lines 167, C3 366, D3 188, C1 302, D1 508 | 1,531 | datums and the `_$E` rows that close through them |
| Vftables | B7 vftable lines 226, C2 128, D2 151 | 505 | vftable spellings |
| STLport | B8 177, C5 653, C6 2,233, D7 377 | 3,440 | std names in several spellings, or stand-in container models |
| Shared stand-in spellings | D4 542, D5 560, D5b 869, D6 1,464 | 3,435 | one stand-in name at 2 to 279 addresses |
| PDB hints | C7 398 (plus F1, 607 agree_unverified) | 398 | a same-scope PDB name exists; needs a second source |
| libpk and audio / SDK | C8 1,100, D8 880, C9 378, D9 257 | 2,615 | no PDB; SDK strings and style |
| Game tail | C4 108, C10 843, C11 238, D10 21, D11 85, D12 695, D13 293 | 2,283 | research, then best guess |
| Residuals | R0 57, U0 12, F1 1 | 70 | moved since the census; unmeasured rows |
| **total** | | **18,461** | |

What has already been tried (`FAMILY_DETAIL.tsv` column `state`, *measured*: an address is `t3_booked` if a T3 line names it,
`left_tried` if a PLAN3 kit's LEFT.tsv names it, else `untried`):
- **The cheap respell pool is spent.** Of N3's 396 in-scope `respell_existing_model` lines below 0x00840000
  (`$S/sweep2/pool_rem.tsv`), 132 closed, 92 are on T3, 91 were LEFT and 81 are untouched (40 `other`, 18 `classmove`, 15
  `signature`). Of the coordinator's 369 cheap lines at or above 0x00840000 (`$S/triage/s2_open_cheap.tsv`), 39 closed, 20 are on
  T3, 62 were LEFT and 248 are untouched, and N2 round 15 read those kinds as not cheap (libpk / audio stand-in bodies, `??_G`
  free stand-ins, nested quest classes, STLport).
- **T3 holds 3,217 lines** (`T3_CLASSES.tsv`): ports 1,475, copy and debt bookings 303, header ports 245, shared-name clusters
  210, identity research 208, stand-in alias ports 134, held 114, self respells 101, others. **461 of the port, respell, header
  and identity lines name only addresses that agree now** (`T3_STRIKE_CANDIDATES.tsv`). Many are header-debt lines that never
  were tracker work; some are done. They are a coordinator hygiene list, read by content, never struck by address alone.
- **E1** (`E1_SPLIT.tsv`): 199 thin rows landed. 557 addresses remain: 99 whose emitter graded NOHOME_EQ at 110a0fe10b (27 of
  them on T3), 142 NOHOME_NEQ, 117 with an emitter that pk_all did not list, 199 with no landed emitter (27 on T3). N1's screen
  of the EQ set left 91 rows: the 39-row ranking, 36 rows whose parents carry NEQ copies, K02b and the action family.
- **Untried and large:** data and `_$E` (1,531), STLport (3,440), shared spellings (3,435). None has a PLAN3 pilot. The `_$E`
  rows turn out to be the cheapest of the three (section 3.1).

---

## 2. What today taught

### 2.1 Throughput (measured: `$S/landq.log`, `KIT_STATS.tsv`)

2026-12-16, 00:07 to 10:54 (647 minutes): **46 landings, 451 tracker moves**. The queue was busy 335 minutes (52 %). The mean
landing took 7.3 minutes; the range was 4.5 to 14.6.

| lane | landings | moves | moves per landing |
|---|---:|---:|---:|
| N1 (units, identity, E1) | 14 | 225 | 16.1 |
| N3 (S1 sweep) | 14 | 131 | 9.4 |
| N2 (S2 sweep, to 05:02) | 16 | 94 | 5.9 |
| N4 (tools) | 2 | 1 | 0.5 |

The queue was never the limit. Prep was, as PLAN3's addendum said.

### 2.2 Routes: pass rates and cost (measured from kit files and FINDINGS; prep time from stage-commit times, so approximate)

Rows and moves are counted from each kit's `rows.txt` and `EXPECTED_MOVES.tsv` (`KIT_STATS.tsv`). Pass rates are the ones FINDINGS
and the PLAN3 addenda record; the kit READMEs were not re-read line by line.

| route | kits | rows | moves | what it cost | verdict |
|---|---|---:|---:|---|---|
| E1 thin rows from the screen and generator | N1_E1A, E1B, E1C, E1M | 199 | 203 | pilot 38 of 40 in one round; E1B and E1C were staged 50 and 18 minutes apart; landings 10 to 15 min | **best route of the day, about 150 moves per agent-hour once the tools existed**; the easy share is used up |
| E1 follow-ons: parents-first, callee selves, repairs | N1_E1FIX, MZB, E1SP, E1P0, E1EN, N1_B1 | 22 | 13 | six kits in 2.5 hours, up to three gate runs each | about 5 to 8 moves per agent-hour |
| Letters-only by script | S1_SW1, S2_SW1 | 58 | 58 | S1_SW1 closed 18 of 26 screened | spent |
| E2 RTTI letters batches | S2_E2T..E2Y | 96 | 97 | six kits, 7 to 8 min landings | spent (58 left, 48 on T3 or LEFT) |
| Signature respell batches (respell_batch) | S1_SIG1..5, S2_SIG1..2 | 113 | 107 | 25 to 100 minutes of prep a kit; gates 13 minutes at 24 rows (step 3d 330 s, 6b 375 s) | about 23 moves per agent-hour; 70 untried lines left |
| Range kits by hand | S1_01, S2_01..S2_12 | 73 | 76 | S1_01: 15 of 39 in scope (respell_existing_model 11 of 17, header_test_first 4 of 22); S2_01: 10 of 16 | replaced by route-first |
| Alloc / alias / virtual-letter batches | S1_ALC1, ALI1, LV3, S2_LV1 | 31 | 32 | one round each | small pools, spent |
| Nesting (whole type moves) | S1_NST1 | 8 | 11 | one kit; 16 nest lines LEFT | works when every user of the type is in reach |
| Header round | S2_HDRA; S1_QM1 probe | 22; 1 | 21; 0 | QM1: header opt-in plus one row, two gate runs | works per header; cost is the probe and the includer regrade |
| K02 thin rows (rtti_conflict) | K02 | 21 | 21 | 21 of 59 candidates (36 %) | the rest is on T3 |
| Table-only | K01, K01b, K01c, S2_PAX, S1_TBL1 | 1 | 9 | minutes; S1_TBL1 closed 5 from one copied-TU resync and three deletes | cheap, small |
| Identity kits | N1_IDA..IDD, N1_INV1 | 24 | 14 | one ruling each | slow, needed for truth |
| Copy-family kits (GetDef / GetSubDef) | S2_FC*, SELFIX*, SIZE*, CF*, TBD1, MBC, CFG1, SILENT7 | about 220 | 0 | 29 landings | link truth, no tracker moves by design; **not continued in PLAN4** except where a kit's gate demands it |
| Failed or parked | N1_K6O (36 rows, 7 copy shapes), S2_PGC (stopped mid-gate), n13 (held) | | | | each cost several rounds before the budget rule |

Gate cost (measured, `steps (s)` lines of the lane logs): a 1 to 9 row kit gates in 95 to 105 seconds; S1_SIG4's 24 self respells
took 817 seconds. Steps 3d and 6b grow with the number of new selves and with uncached candidates; everything else is small.

### 2.3 Gate traps that cost rounds (all in EXTRA_RULES or FINDINGS; agents check these before the first gate)

| trap | what happened | the check now |
|---|---|---|
| The 6b blind spot | a new self that landed objects outside the kit already emit: 6b did not read definer-census-only copies; N1_MZB, S1_CSM1, N1_E1EN, N1_B1 passed on hand checks | N4_TOOLS3b (wave 1); until applied, `orphan_check.py --symbols` and comdat_cmp by hand |
| Verbatim TU copies | 0x01229DE0 carries 0x007E5FF0's TU as text; an owner respell left the copy stale and a table line looked stale | grep "owner TU (from the landed row" when respelling an owner; carry each copy; 24 drifted copies wait (P4B_CPY1) |
| Case-changed includes | N1_E1C renamed two sources by case only; two dependents went DIFFER and no gate saw it | never rename a source; include_gate (applied) stops it |
| Optimisation-mode copies | a /Os unit's reached `??_G?$CIntelligentPointer` copy differs from the /O2 home | no booking, no flag tuning: one T3 line, move on |
| Debt-carrying parents | a parent with pick-any debt copies loses HEAD-debt standing as a kit row | parents-first in its own kit with temporary `addr:` bookings |
| STLport coupling | a class move renames STLport instance selves (CProng, CThemeChannel) | whole-type rule: LEFT for the STLport lane |
| `_$E` pairs | a table delete of a static's spelling moved its initializer and atexit rows (step 8 UNEXPECTED) | expect the pair in EXPECTED_MOVES; EINIT_DATUMS.tsv lists them |
| Census-cache misses | rows a recent kit changed have no `$S/census/cache` entry; respell_batch misreads | lane copy of drv.py plus a symlink mirror (`$S/sweep4/cfake`, `cache`) |
| Bare `// Leaf:` lines | strict leaf fails on prefixes (N1_B1 run 2) | complete every Leaf line of rows and owners before gating |
| Table conflicts at HEAD | N1_FWD1 stopped on a CConsole::ProcessInput line the kit does not touch | run the owner's strict regrade at HEAD first |
| EXPECTED_MOVES by guess | N1_E1EN missed 0x00BC7B20 | tracker dry run (`$S/names14/dry/dry_check.sh`) |
| A message to a handed-back agent resumes it | twice | the coordinator addresses only the live agent's id |
| Overlapping gates | an N4 replay overlapped another gate and was invalid; a census slows 6b | one replay at a time; no census during a landing (ruling R9) |

---

## 3. Routes by family

`FAMILY_ROUTES.tsv` has one line per family (47, every inventory family) with its decision, route, preconditions, pilot threshold,
expected moves and risk. The families that carry the plan:

### 3.1 Static initializer pairs and their datums (new first priority; B7 data 167, C3 366, D3 188, C1 302, D1 508)

How the tracker closes these (read from `naming_status.py`, rule R498-2): a row whose only spelling is `_$E<n>` closes when every
datum it binds is agree_pdb. A datum is agree_pdb when every row that binds it uses the one PDB name.

Measured (`EINIT_SUMMARY.tsv`, `EINIT_DATUMS.tsv`): 885 rows carry a `_$E` spelling; 71 are done and **810 are open**.
- **510 are standin**: initializer rows whose only spelling is `_$E1`. 281 wait on open datums; 227 bind no datum in the table.
- **300 are split_unknown**: atexit thunk rows. Their initializer binds them as `_$E2`, but their own row is a stand-in: 268 are
  `?GlobalMethodTailThunk_<addr>@@YIXXZ`, a hand-written row that reaches the datum through a stand-in type
  (`extern AutoTinyThunkTarget g_AutoTinyThunkObject_<addr>`) and calls a stand-in destructor (`Invoke_<addr>`). That stand-in
  reference is also the datum's second spelling. So the thunk row is what keeps the datum, the initializer and itself open.
- The landed fix has a precedent (0x0121A2DC / 0x01228AF1, NF234 and NF502, EXTRA_RULES "static initializer / atexit pairs"):
  **the thunk row compiles the initializer's TU**, which defines the static under its PDB name and type, so VC7.1 emits `_$E2`
  itself. 71 `_$E` rows are closed that way.

The pools, by what the initializer row already has:

| pool | datums | standin initializer rows | stand-in thunk rows | moves if all close | what the kit does |
|---|---:|---:|---:|---:|---|
| (1) the datum is split_fixable and the initializer already defines it under the PDB name | 73 | 73 | 71 | up to 217 | replace each thunk row's source with the initializer's TU (the pair unit); 69 of the 73 datums have at most two rows on the stand-in spellings |
| (2) split_fixable, the initializer binds a stand-in too | 34 | 8 | 29 | up to 71 | respell the datum in the initializer TU (a type change in 97 of the 107 split_fixable datums, so a small port per row), then the pair unit |
| (3) the datum has no PDB name among its spellings (C3) | 209 | 179 | 187 | up to 575 | identity first: the PDB proc `dynamic initializer for 'X'` names X; retail `.CRT$XCU` order against both PDBs' object order places the row (the anchor502 method), then (2) |
| (4) no datum in the table (file-static, or witnessed elsewhere) | - | 227 | 14 | up to 241 | the `einit_anchors.tsv` route (15 anchors and 29 thunk lines exist) |

Pool (1) is a generator-shaped route like the E1 thin rows: one file replaced per pair, about three tracker moves each, proven
by the regrade of both rows, LEAFEQ and the tracker dry run. It has landed precedents and no pilot at this scale.
- Preconditions: ruling R1 (the static-pair rule's known LNK2005 between the two rows of a pair, and whether the thunk row is an
  Option S thin row that `#include`s the initializer's file or a second copy of the TU); the includer and copy census per row.
- Risks: the initializer TU may emit a thunk that differs from retail's (destructor inlined or not); a stand-in destructor
  spelling (`Invoke_<addr>`) may be the last binder of a stand-in at the destructor's address, which adds moves or needs a
  table line; a template static member that gains a COMDAT is LEFT plus T3.
- Pilot P4B_EP1: 40 pairs of pool (1). Threshold: 50 % of pairs close with all three addresses. Then P4B_EP2 (the rest of pool
  1), P4B_EP3 (pool 2, pilot of 20), P4B_EP4 (pool 3, a no-build identity table first, then 30 pairs), P4B_ANC1 (pool 4).
- The B7 data lines with no `_$E` row (about 60) are plain reference respells and ride in the respell batches.
- A descriptive datum name does not close its `_$E` rows (the rule wants agree_pdb), so pool (3) pays only where the PDB proc
  name is found.

### 3.2 E1, D4 and the unit lane (E1 557, D4 542, A1 102, E3 531)

- **E1 ranked rows** (`$S/names14/e1_rank_final.tsv`): tier 2, seven parent-only rows with the map target present; tier 3, N3's
  ten destructor binders; tier 5, twelve no-callee rows to re-screen with live selves; tier 4, seven vft-coupled parents (class
  kits); tier 1, two rows behind N1_B2. Estimate 35 to 60 moves.
- **E1 NEQ parents** (`$S/names14/neq_syms.tsv`, 36 rows): three engine primitive-manager destructor symbols cover about 11 rows
  and parent 0x006F5C10 covers 8 (STLport `_Rb_global`): header rounds on the N1_E1P0 pattern for the first, the STLport lane for
  the second. The single-row causes are one T3 family line.
- **E1 without a verdict (117) and without an emitter (199):** one no-build read says why pk_all lists nothing for the 117
  (P4A_E1U). The 199 need their constructor unit landed as an emitter; that is port work, parked on one T3 family line.
- **D4** is E1 with one more step: 11 stand-in spellings cover 542 deleting destructors whose class the RTTI labels do not give.
  A no-build slot-owner scan (retail vftable slot to RTTI class) names the class; then the E1 screen and thin rows. Ruling R4:
  only an address in the destructor slot of exactly one RTTI class is named; vector deleting bodies are told apart by shape, not
  by slot symbol (N4: the N1_E1B vftables reach copies through a `??_E` weak alias), and stay out. Pilot P4A_D4A; threshold 40 %.
- **A1:** 50 of the 102 are `??_7` vftables whose class spelling drops the RTTI scope (census README, newest delta): a class-move
  respell of every emitter, under an extended VT_ACCEPT (ruling R3). 42 of the 51 destructor lines are on T3 from K02.
- **E3:** 384 of 531 are on T3 as ports. A 20-row pilot over the 141 untried decides the rest.
- **K02b, the action family, K6O, nf293's `_Retail` stream family, 0x00A62960:** stay parked on their T3 lines.

### 3.3 STLport (B8 177, C5 653, C6 2,233, D7 377)

Retail links STLport 4.6.2 and its spellings stand over the Dinkumware PDB names (EXTRA_RULES). Earlier kits show the route
batches: NF58 landed 121 tree rows, nfb14 15 rows, nf189 18 rows (the commits named in `$S/tools4/copies/DRIFTED_24.tsv`).
- **C5 first:** every spelling at the address is already a std name; they differ in scope, key letters or variant. Pilot
  P4B_STL1 on `_Rb_tree<>` / `_Rb_global<bool>` (the largest shared component: 1,185 addresses and 2,487 rows hang together).
- **C6 / D7 second:** stand-in container models become the STLport instance through `stlport/fable_containers.h` opt-ins, one
  template family per kit (vector 512, `_Rb_tree` 271, the algorithms). The element type per instance comes from the callers.
- Preconditions: the std screen (PLAN3 G3: std, Lionhead-over-std, `??_7`), as a no-build list per kit; every verbatim copy
  carried (17 of the 24 drifted copies come from STLport kits); ruling R7.
- K04-K06 group F1 (`CArray<T>` v `std::vector<T>`) and the 0x006F5C10 E1 cluster follow the pilot.

### 3.4 Shared stand-in spellings (D5 560, D5b 869, D6 1,464)

Measured: D5's top spellings are `?Reset@AutoTinyCountedHandle@@QAEXXZ` (279), `?Release@CIVCP@@QAEXXZ` (157),
`?Adopt@CIVCP@@` (36); 660 of D5b are `CCountedPointer<placeholder>`; D6 has 186 spellings and its top ten cover 699
(`?Get@T@@QAEHXZ` 133, `?CTCCarryable_OnKill@@` 130, `_Compare@8` 85, `?Clear@List@@` 69, `?Run@T@@` 66 and 61).
Each address is one instance of a template member or one class's accessor; the work is identity (which instance), then a self
respell and its binders. Binders carry local handle models, so each is a port with a COMDAT proof. One pilot (P4B_CP1) after an
identity table; D6 waits for it and for the class tables. This is the least certain large family.

### 3.5 Header rounds and the respell tail (B2..B6, B9; 2,898)

1,461 untried lines are `header_test_first` (measured pass: 4 of 9 attempted in S1_01, 0 of 2 in S2_01) and 1,064 are on T3.
The route is one header per kit: a no-build list, a one-row probe, then the batch. Order by `$S/triage/header_ranking.txt`
(CUserProfileManager 21 lines, CTCHeroStats 18, CQuestManager 13, CPlayer 13, CThing 12, CWorld 12, CBankFile 11). S1_QM2 is the
round in flight. The 70 untried signature lines go in one batch. Header rounds come after the pilots of 3.1 and 3.3, because
their measured yield per agent-hour is the lowest of the routes that still have a pool.

### 3.6 Research and best-guess families (C7 / F1, C2 / D2, libpk, audio, game tail; about 5,800)

Unchanged from PLAN3 section 7: a class table per module first, a member-verb table, class before members, one class family per
kit, and a `descriptive_names.tsv` line per name with its basis and the note "no PDB / RTTI name found; insufficient naming
evidence". They start after the evidence families' pilots are decided. The owner's standing instruction already allows them ("name them based on what they do and how similar rows are named", with the note), so they are the default continuation; section 8 item 8 only reports their cost and order.

### 3.7 Small and table-only items

- **G1:** `descriptive_names.tsv` has 2,593 lines; 449 carry the insufficient-evidence wording and 2,144 do not (*measured* by a
  grep for `insufficient` / `no PDB`). One scripted table-only change (P4B_DN1) adds the note where the symbol is in no PDB set and
  the address has no RTTI label, and lists the exceptions. Gate step 3 only adds DESCRIPTIVE lines and wants the same symbol
  on an existing address, so rewriting notes is a coordinator table edit: B delivers the script and the changed file as a
  docs kit, and the coordinator applies it (ruling R6). No tracker move; it meets the owner's standing requirement.
- **U0:** 12 unmeasured rows (0x006F3530, 0x0085B840, ten funclet slices at 0x012139xx): one read by the coordinator.
- **F2:** 2,518 agree_unverified with no hint are not open; they are reviewed with the module class tables.
- **The one-name-several-addresses family:** N4's list (`$S/tools2/item3/one_name_multi.tsv`, 1,218 rows) is 816 standin and 260
  split_unknown by tracker status, so it is the shared-spelling and STLport families under another name, plus 18 agree_pdb rows
  and the tracker's `SHARED_PDB.tsv` (142 PDB names at two or more addresses, mostly compiler `??_G` thunks). The 18 and the
  non-thunk SHARED_PDB lines are identity work for agent A's idle rounds; step 3c (1,026) keeps the count from rising.

### 3.8 T3_PORT_QUEUE.tsv: what is worked and what stays parked

3,217 lines (`T3_CLASSES.tsv`, *measured*). By source: nf300-349 holds 1,644 lines (the 2026-11 port census), nf250-299 393,
nf350-399 253, nf400-449 176, the flatten shared-name clusters 220, route4-identity 100, PLAN3 kits about 250. A T3 line is
naming work only when it names an address that is still open; 2,270 lines do.

| class | lines | naming an open address | decision | absorbed by |
|---|---:|---:|---|---|
| port, port (census) | 1,475 | 1,195 | **Parked as lines.** They are row ports onto headers. Worked only through a header round of their class (B, wave 4) or an E3 kit (428 of the addresses are E3) | B header rounds; A's E3 pilot |
| copy / debt bookings, scaffolding | 303 | 127 | **Parked.** Link truth, struck when a home's last pair goes IDENTICAL; no kit is built for them | - |
| header port / round | 245 | 143 | **Worked by ranking**, one header per kit | B header rounds |
| shared-name clusters | 210 | 182 | **Parked behind D6.** 141 are D6 addresses (`CTCCarryable_OnKill` and friends) | D6 after the D5 pilot |
| identity research | 208 | 128 | **Worked in A's idle rounds**, 10 to 25 a kit; A1 (42) and E1 (30) addresses first | A |
| stand-in alias ports | 134 | 105 | **Parked**; they need the binder's port (STLport or a class header) | STLport kits, header rounds |
| held | 114 | 75 | **Held** until their ruling or owner hold lifts (68 are E3 behind nf293 / nf297 style holds) | - |
| self / binder respells | 101 | 71 | **Worked** where a line is a plain respell: one batch (P4B_SIG6) after a no-build read | B |
| unit / thin row | 35 | 19 | **Worked**: these are A's E1 lines | A |
| other, notes, tools, tables, strong-definer lines | 393 | 225 | read once by the coordinator with the strike list; no kit planned | coordinator |

T3_STRIKE_CANDIDATES.tsv (461 lines whose addresses all agree) goes to the coordinator's idle gaps.

---

## 4. The plan for two agents

### 4.1 Lanes: by route, not by row range

PLAN3 split the sweep at 0x00840000 so two agents never edited one file. That reason is gone: the range pools hold 81 and 248
untouched lines, none cheap (section 1). What remains clusters by route, and a route shares its tools, its screen and its traps.
Measured row sides (`FAMILY_DETAIL.tsv` column `range`): the data and `_$E` families sit almost wholly at or above 0x00840000,
STLport has 2,914 binder rows below and 1,812 above, E1 194 below and 363 above. A range cut would give each agent half of every
toolchain.

| | Agent A: units and identity | Agent B: batches, data and STLport |
|---|---|---|
| Families | E1, D4, A1, E3, A2 / K04-K07, forwarders, class and vft-coupled kits, B7 vftable lines, C2 / D2, C7 / F1 hints | data and `_$E` (B7 data, C3, D3, C1, D1), STLport (B8, C5, C6, D7), D5 / D5b, header rounds and the respell tail (B2..B6, B9), D10, C4 |
| Tools in the lane | E1 screen and build (`$S/names13`, `names14`), slot-owner scan, vtgate2 | respell_batch, the header-round scripts (`$S/sweep4`, `sweep5`), std screen |
| In-flight work it inherits | N1_FWD1, N1_B2, the E1 ranking | S1_QM2, N4_TOOLS3b, N4_FIX2, the drifted copies |
| Later | class-first kits of game classes | libpk and audio class-first kits |

Conflict rules, since rows are no longer disjoint by range:
1. **Headers.** A kit that stages a shared header claims it with one line in its first message to the coordinator, and greps
   every pending kit's FILES.tsv for it. One kit in flight per header. `stlport/*` belongs to B; a unit kit of A that needs an
   STLport opt-in asks first.
2. **Rows.** Before staging a row, grep the pending kits' FILES.tsv and OWNERS.tsv for it. A row both lanes need goes to the
   lane whose kit is built first; the other lists it LEFT.
3. **Crossings.** A `??_G` free stand-in that B meets is A's; a datum or STLport instance that A meets is B's. Each hands the
   other a TSV in its lane, through the coordinator.

### 4.2 Tools work without a third agent

| item | state | decision |
|---|---|---|
| N4_TOOLS3b | patch written, one of three tests clean | **B, first.** About an hour. B tells the coordinator when a replay starts and ends; until ruling R9 says otherwise A runs no gate in that window and does its no-build reads (N1_B2, the E1 screens) then. Every self-respell kit of both agents stops needing the hand definer check, and B's first kits are not built yet while A's are staged, so the queue stays fed |
| N4_FIX2 | built, not gated | **B, straight after 3b.** One gate, 0 rows |
| Copied owner TUs (DRIFTED_24) | list made on the shared checkout | **B, wave 2** (P4B_CPY1): recheck with `git show` at the tip, then one resync kit under ruling R5. It is naming truth (stale spellings in landed text) and may free table lines as S1_TBL1 did |
| N4_AUDIT2 (269 historical 6b candidates) | script and candidate list ready | **Coordinator**, as an idle-gap run like a census (`$S/tools4/audit2/audit2.py`, two workers, niced), not during a landing. Its table is a docs commit. If the coordinator has no gap in the first six hours it is dropped to the next plan; nothing waits on it |
| N4_TOOLS4 (step 5 compares a thin row's copies with its parent's HEAD object) | proposed, unsized | **Parked.** Trigger: 20 or more E1 / D4 rows blocked only by that step-5 shape. Then A sizes it |
| Historical thin-row sweep (3 rows include a thin row and have no orphan-cache entry) | counted | **Coordinator**, one line in the next census README |

### 4.3 Kit sizes and the queue

- Sizes follow PLAN3 section 4: 40 for a route's first kit, 60 to 100 once a kit of that shape has landed; unit, table-only and
  header-round kits stay single.
- Two agents feed at most one kit each per 30 to 60 minutes; landings take 5 to 14 minutes. Expected queue load is under 35 %,
  so no pile-up rule is needed. The risk is the other way: single 0-to-3-move kits. Rule: **a kit expected to move fewer than
  five addresses is not built alone** unless it unblocks a larger kit, is already staged, or is a tools or truth fix. Small unit
  kits of one route with disjoint files are staged as one kit.
- Order in the queue is free between A and B except where a header claim says otherwise.

### 4.4 Census and the coordinator's idle gaps

- **Census:** after every 8 landings, or straight after a kit that stages a header with more than 500 includers, in an idle gap,
  never during a landing or a tools replay. Each census README delta states kits' EXPECTED_MOVES against the tracker.
- **Idle-gap duties, in order:** (1) T3 strikes and rewords each kit's README asks for; (2) table fixes the census hands out;
  (3) rulings batch R1 to R9; (4) T3_STRIKE_CANDIDATES, about 50 lines a gap; (5) N4_AUDIT2; (6) the 12 unmeasured rows;
  (7) HANDOFF and ROADMAP status.
- Messages go only to a live agent's id.

---

## 5. The ordered kit queue (`KIT_QUEUE.tsv`)

Expected moves are estimates. Each kit has one build round unless the table says otherwise.

**Wave 0 (coordinator, now):** rulings R1 to R9 in one batch; T3 hygiene from T3_STRIKE_CANDIDATES.

**Wave 1 (first two to three hours): finish what is built, start the two measured new routes.**

| # | agent | kit | what | expected moves |
|---|---|---|---|---:|
| A1 | A | N1_FWD1 | staged forwarders; resolve the 0x00687FD0 table conflict or drop the CPlayerGui pair | 3 to 5 |
| A2 | A | N1_B2 | virtual ~CResourceList / ~CDefinitionManager, implicit ~CStartupDefinitionManager, thin row 0x00433D19 | 3 to 4 |
| A3 | A | P4A_E1R1 | E1 ranking tier 2: seven parent-only rows | 10 to 14 |
| A4 | A | P4A_E1R2 | E1 tiers 3 and 5: ten destructor binders, twelve no-callee rows; 0x00A996D0 first | 15 to 30 |
| B1 | B | N4_TOOLS3b | the 6b definer-census patch | 0 |
| B2 | B | P4B_EP0 | no-build screen of the 73 pool (1) thunks in the landed initializer objects, then 5 pairs through one gate | about 15 |
| B3 | B | N4_FIX2 | the dual-path test driver fix | 0 |
| B4 | B | S1_QM2 | CQuestManager.h round: two rows ready, three more one round each, three to T3 | 3 to 5 |
| B5 | B | P4B_EP1 | initializer-pair pilot, sized from P4B_EP0's EQ count: up to 40 pairs whose initializer already defines the datum under its PDB name; the stand-in thunk row takes the initializer's TU | 60 to 100 |

**Wave 2 (hours three to six): pilots that decide the large families.**

| # | agent | kit | what | expected moves |
|---|---|---|---|---:|
| A5 | A | P4A_VFT1 | ten rtti_conflict vftables of two classes | 5 to 10 |
| A6 | A | P4A_D4S | no-build slot-owner scan over D4 | 0 |
| A7 | A | P4A_D4A | D4 pilot, 40 thin rows of one spelling | 15 to 25 |
| A8 | A | P4A_E1N1 | E1 NEQ cluster (a): engine primitive-manager parents | 8 to 11 |
| B5 | B | P4B_EP2, P4B_EP3 | the other 33 pairs of pool (1); a 20-pair pilot of pool (2) | 60 to 110 |
| B6 | B | P4B_STL1 | STLport pilot on C5 `_Rb_tree` variants | 20 to 30 |
| B7 | B | P4B_CPY1 | resync of the drifted verbatim copies | 0 to 10 |
| B8 | B | P4B_DN1 | the insufficient-evidence note on 2,144 descriptive lines | 0 |

**Wave 3:** A: P4A_E3A (E3 pilot), D4 follow-on kits, P4A_E1U (the 117 unlisted emitters). B: P4B_EP4 (pool 3: datum identity
from the PDB initializer procs, then 30 pairs), P4B_STL2 (stand-in vector models), P4B_CP1 (counted-pointer instances), P4B_ANC1
(file-static anchors).

**Wave 4:** A: class and vft-coupled kits, K04-K06 group F. B: header rounds by ranking; follow-on kits of the pilots that passed.

**Expected rate (estimate, until P4B_EP0's screen is in).** Wave 1 totals 95 to 155 moves in two to three hours if P4B_EP1 holds, about 30 to 50 moves an
hour for the pair; without it, about 15. Today's three-to-four-agent mean was 42 an hour, carried by the E1 generator kits.
Wave 2 is 110 to 190 if the pair route holds and the D4 and STLport pilots pass. Past that the rate depends on which pilots
pass; section 6 says what to do in each case.

---

## 6. Decision rules for the long tail

### 6.1 Budget, pilots, parking

1. **Budget (EXTRA_RULES, unchanged):** one ruling and one build round per row or unit; then a T3 line, a FINDINGS note with the
   measured evidence, and on.
2. **Every new route starts with one pilot kit of about 40** (20 for unit routes), with the threshold in KIT_QUEUE. Under the
   threshold: the family gets one T3 family line naming the measured cause, and the agent takes the next pilot. No second pilot
   of a failed route without a ruling.
3. **A route continues while its last two kits each meet the pilot threshold.** Two kits in a row under it: park the rest.
4. **Floor:** when an agent's last two kits moved fewer than five addresses each and its lane's next item is estimated under
   five, it reports to the coordinator and takes the next family pilot in KIT_QUEUE order rather than the next leftover.
5. **Park on T3 without a build** when the route needs a port of a unit that is not landed, a hub header edit that is not an
   add-only opt-in, a ruling that was refused, or an identity that two sources cannot settle.
6. **Never trade:** no row-local model of a headered class, no booking for an optimisation-mode copy, no looser 6b, no rename of
   a source file, no asm in a row or test, no name without its evidence line.

### 6.2 Branches after the pilots

| result | then |
|---|---|
| P4B_EP1 passes | B stays on initializer pairs through pools (1) and (2), then the pool (3) identity table and ANC1; the STLport pilot runs in between |
| P4B_EP1 fails | B goes to P4B_STL1; the pair family gets a ruling request with the measured cause |
| P4B_STL1 passes | STLport becomes B's main line after data: C5 in 60-address kits, then C6 by template family |
| P4B_STL1 fails | B takes header rounds by ranking and P4B_CP1 |
| P4A_D4A passes | A runs D4 kits of 60 to 100 by spelling |
| P4A_D4A fails | A takes E3A, then class kits and the hint families (C7 / F1) |
| every pilot fails | both agents are on header rounds and identity at about 8 to 15 moves an agent-hour, then the best-guess class families; the coordinator reports the rate and the remaining cost to the owner |

### 6.3 Rulings to get up front, in one batch

| id | question | who waits |
|---|---|---|
| R1 | Initializer / atexit pairs: may the stand-in thunk row (`GlobalMethodTailThunk_<addr>`) be replaced by the initializer's TU, as 0x01228AF1 was, in batches? Is the thunk row an Option S thin row that includes the initializer's file, or a second copy of the TU? Is the pair's LNK2005 on the static still booked debt under the static-pair rule, and how does gate step 7 read it for 40 pairs? | P4B_EP1 |
| R2 | When the initializer TU must change the datum's type to define it under the PDB name (97 of the 107 split_fixable datums have a stand-in type on some binder), is that row port inside the pair kit, under the header-test rule, or a kit of its own first (parents-first)? | P4B_EP3 |
| R3 | rtti_conflict vftables: may a kit carry a `??_7` in its rename map when the new class spelling is the RTTI class, every emitter of the vftable is in the kit, and vtgate2 changes by removals only? | P4A_VFT1 |
| R4 | D4: is a retail vftable slot plus the RTTI class enough to name a scalar deleting destructor whose class the labels do not give, and do `??_E` vector deleting destructors stay out? | P4A_D4S |
| R5 | Verbatim TU copies: is a resync kit proven by the copy's graded leaf alone (LEAFEQ unchanged) plus the owner's text equality, and should the gate stop a kit that changes an owner without its copies? | P4B_CPY1 |
| R6 | The scripted note for existing descriptive lines: is the short form "no PDB / RTTI name found; insufficient naming evidence" enough for old lines, with the full "Searched / Does / Named after" form only for new ones? | P4B_DN1 |
| R7 | STLport C5: the canonical spelling where landed rows differ only in the std scope or key letters, and whether such lines batch as letters respells | P4B_STL1 |
| R8 | N1_FWD1: the `?ProcessInput@CConsole@@QAE_NABVCInputEvent@@@Z` line bound at 0x009EA530 while 0x00687FD0 reaches 0x009EA540. Is it HEAD debt the coordinator fixes table-only? | N1_FWD1 |
| R9 | Machine sharing: may an agent's gate run while another agent's tools replay or a census runs, or was N4's invalid replay caused by its own overlap only? | both |

### 6.4 Rulings given (advisor, 2026-12-16; also in EXTRA_RULES "PLAN4 rulings R1 to R9")

| id | ruling |
|---|---|
| R1 | Batches allowed. The thunk row becomes an Option S thin row that `#include`s the initializer's file, never a text copy of the TU (24 of 276 copies drifted on 2026-12-16). The pair's LNK2005 on the static is read under the existing static-pair rule and "accept if mapped"; no new acceptance. Read 0x01228AF1 first. P4B_EP0 screens the 73 thunks in the landed initializer objects and gates 5 pairs before P4B_EP1. |
| R2 | The datum's type change goes inside the pair kit only when the initializer TU has no other includers or copies; otherwise parents-first in its own kit. One round. |
| R3 | Allowed under the existing improvement-only VT_ACCEPT, and only where the PDB type-record scope agrees with the RTTI class; disagreements stay on the rtti_conflict routes. |
| R4 | Name an address only when it sits in the destructor slot of exactly one RTTI class; multi-owner addresses go to an identity list. Vector deleting bodies are told apart by shape, not by slot symbol, and stay out. |
| R5 | Proof is text equality with the owner at the tip plus the copy row's regrade unchanged. Gate enforcement deferred; the hand grep stays. |
| R6 | The short note form is fine for existing lines; append it after the basis, never replace the basis. |
| R7 | STLport C5 (agent B's list, 139 addresses): canonical is what VC7.1 emits from the repo's stlport headers (a probe TU wins over a source reading). STL1 is the 29 pure-letter addresses (V2, V5 and their mixes), in place, no `stlport/*` edits; the 26 self-row ports are a later pilot started on non-CCharString keys (K6O); V6 (the `_M_lower_bound` / `_M_upper_bound` return type) is held with one T3 line; V3b and the 50 port-class rows take whatever the ported caller relocates to through the public wrapper, never a member made public; 25 identity addresses stay out; K6O rows stay parked; the hub deletes go in STL1's TABLE_CHANGES after the drifted-copy check. |
| R8 | Settled by agent A (N1_FWD1, landed ff71d1466c): the table line `?ProcessInput@CConsole@@...` at 0x009EA530 is right; retail 0x009EA530 and 0x009EA540 are the same 5-byte stub, and both PDBs' CInputProcessMain::ProcessInput call CConsole::ProcessBindKeyInput (0x009EA540). The HEAD debt was the binder 0x00687FD0's callee spelling, fixed in the kit. |
| R1b | Thin thunk rows close through `rebuild/oracles/datum_witnesses.tsv` lines (the 0x01228AF1 precedent). Kits carry them as lines the gate measures: kit row, thin row including the initializer, recomputed row_sha1, the row's own object's `_$E2` relocation to the symbol at datum_target, the table name there after TABLE_CHANGES, add-only (sha1 refresh allowed for rows the kit changes), applied before step 8 and by the same landing hook as T3_ADD. Tools kit P4B_TOOLS_DW first; P4B_EP0 lands once, in the 3-move form. |
| B2-R1 | N1_B2 cluster (0x00450BE3, 0x00450BFF, 0x009B02E0, 0x009B9270): no kit as proposed (2 to 3 moves, needs the parked N4_TOOLS4 step-5 shape; no booking of the framed `??_G` copy). One probe: close 0x0044C6C2's `optimize("y",off)` straight after the ctor if it stays open; if both emitted bodies then equal retail, the four fold into P4A_E1R1; otherwise one T3 line. The CStartup pair (0x00433693, 0x00433D19) folds into P4A_E1R1. |
| A-R2 | TransferableVector vftables stay on T3 (the 3 whose argument both PDBs and RTTI agree on need a real std::vector<T> in their emitters: agent B's P4B_STL2). The VFT route passed its pilot (6 of 5); P4A_VFT2 (up to 40 scope-drop vftables, compile plus vtgate2 pre-screen) goes before P4A_E3A. D4 parked (7 of 542 owned). |
| R1c | Step 7d alignment: an alignment-only section difference is a measured, improvement-only accept when size, bytes, relocations and every other characteristic bit are equal, the retail address is a multiple of the new alignment and not of HEAD's, and the step-4 grade is unchanged; the gate prints its own verdict line. Sized first (count stand-in thunks at retail addresses not divisible by 16); one pair alone takes a T3 line, no patch. |
| R7b | Agent B: `fable_map.h`'s `_Rb_tree_node_base*` return for `_M_lower_bound` / `_M_upper_bound` has no byte reason (byte-neutral; it came with the initial import c94bf3563e; stock 4.6.2 returns `_Link_type`). V6 stays parked on one T3 line; the header changes once later with the 43 lines in one batch. |
| CPY1 | Retired: at the tip no drifted verbatim TU copy remains (23 of DRIFTED_24 are template-instance siblings or same-TU co-residents, 0 spelling differences against their owners). The per-row "owner TU" grep stays. Static-pair LNK2005 of the pair route: no DEBT line (precedent 0x0121A2DC / 0x01228AF1; unit link 0; one definer per static). |
| R10 | Pool (3) datum identity: a `dynamic initializer for 'X'` proc in both PDBs at the same object and ordinal with a pinned place is two-PDB evidence for X. Only placements made without the row's own current name count as proven (agent B's 82 name-assisted placements are rerun with the name withheld). The closing mechanism is not chosen: no asserted anonymous hash (retail RTTI hashes differ from the PDBs' TPI hashes), measured lines a script regenerates and the gate re-checks, counted apart in the tracker like ONE_PDB, preferably by extending einit_anchors; sized by dry run, then a tools: kit with a full dump diff. PLAN4's pool (3) estimate (up to 575 moves) does not hold: about 10 rows close under today's rule. Descriptive lines of proven rows retire in the commit that lands the mechanism. |
| R10b | agree_proc (TOOLS_PROC 40f2a809a0, step 4p) counts as done, listed apart in AGREE_PROC.tsv beside ONE_PDB.tsv. Thin atexit thunks of P-anchored initializers close through measured EINIT_THUNKS lines (TOOLS_PROC2 6230625ce2, not a structural tracker rule). P4B_EP7 landed the first 17 (51 moves). TOOLS_PROC's diff 3 overstated the thunk moves (apply_table rejects hash-variant adds); recorded in FINDINGS. |
| E3 | E3 route results on the screened basis: E3A 12/20 (60 %, a header-and-PDB-named subset), E3B 19/68 (28 %), E3C 8/10 (80 %), E3D 15/23 (65 %), E3E 8/17 (47 %); 73 moves. The pool left is mostly T3-parked or needs header rounds. E1U: the 117 unlisted emitters were a grading gap (5 EQ / 112 NEQ). |
| R11 | PDB-hint families (C7 / F1): a name in both PDB sets proves the spelling, not the address. Tier A (both PDBs' object order place it, name-blind) is two-source. Tier B (one PDB's order) needs one independent placement check: a vftable slot of the hint's RTTI class, or a caller match (an agree_pdb caller's proc in the other PDB calls the hint at the same call position). Size or `ret N` fit is a filter, not a source. Tier B without either is the owner's one-source layout-predictor class (descriptive line, counted apart). A 'contradicts' row goes to the identity list. |
| R6b | DN1's 87 held lines (basis cites a PDB name that misses the name sets for a mechanical reason: 44 wchar re-mangled, 25 per-TU `?A0x` initializers, 8 PDB locals, 10 others) keep their basis with no note and are not retired in DN1. The R6 note would be false; one uniform alternative note is wrong for the two-source lines; retiring them would drop them to an unproven bucket. Closing route: a later tracker-normalization tools kit. Applied as 41897b5eba (corrects 83c0917605, which ran revision 1). |
| C5-R1 | STL C5 self-row pilot: port each row onto the unmodified `stlport/fable_map.h` (shared-header rule, R7: the header's emitted spelling is canonical); one probe TU per tree instance decides the bytes. No `stlport/*` edit in the pilot: an instance needing one is parked with a T3 line (as V6 under R7b). In-place widening of the row-local model only where the header port is measured NEQ and the widened model EQ, said per row in the kit. Threshold denominator = rows attempted; parked rows (K6O, CCharString key) reported apart. |
| C7-H1 | C7 header-claim rows: claim CGameEventPackageSet.h, CEnginePrimitiveManagerRepeatedZSprites.h, CEnginePrimitiveRenderer2D.h, CAIStateGroup_ApprenticeHero.h, CThingDeadCreature.h for one kit P4A_C7H (7 rows, 91 includers), after C7B and F1A (fold C7B into C7H if it gates under 5). Each header independently droppable (4b includer change or a NEQ row: drop it with a T3 line, no in-kit fix). Declarations exactly the PDB's (signature, const, access; overload chosen by mangled name); private / protected callees from another class get a friend line only with PDB access proof. Header spelling rests on both PDBs; the address still follows R11 (tier B alone = agree_descriptive with a descriptive line). Deferred with a T3 line each: CDataOutputStream.h (503 includers for one row; binder models a 16-byte SPixelFormat v the 4-byte CPixelFormat: identity first), CTCActivationReceptorBase.h (a new virtual is not add-only: vftable unit kit), CNavQuadTree.h and CLandscapeBackgroundTreeNode.h (one row each; the latter needs a model port). |
| C5 | C5 self-row pilot P4B_STL3 (C5-R1): 21 attempted, 15 EQ (71 %, threshold 9). Per kind V1 8/13, V1+V8 4/4, V4 2/2, V5 1/1, V1+V2 0/1. 13 on the unmodified stlport/fable_map.h, 2 widened row-local models (header port measured NEQ first); 6 to T3 with measured causes; 5 parked (4 K6O, 0x008AE380), 0x00B2F130 unopened (R7 identity callee). |
| 6B-R1 | No step 6b change for a thin row whose parent is in the same kit: parents-first stays (one case so far, 0x0122A9F0, which rode in STL3 at no landing cost). If it recurs, the sound rule excuses a thin row's hit only where the kit's staged parent object emits the same symbol and the parent's own 6b verdict on it is HEAD debt, with a negative fast test (a thin row gaining a symbol its parent does not emit still CLASHes). B counts the remaining same-kit pairs; revisit only if they cannot ride planned kits. |
| C6-R1 | C6 vector pilot P4B_STL2: first pass on the unmodified stlport/fable_containers.h (as C5, under C5-R1); the header is claimed, but any edit comes to the coordinator as a question with its includer count. GAME_REG_KEY stays on its T3 line (one row does not justify a fable_string.h opt-in, unless an existing guard needs no header edit). STL3 follow-ons fold into B's next kit on a tip containing STL3. |
| F1-H1 | F1's 5 shared-header vptr rows: option (a). 0x007E8460 (onto CTCOwnedEntity.h + CTCBase.h retail branch, existing opt-ins only; a CThing.h edit drops it to T3) and 0x007D8140 (onto CTCTavernGameSpotTheAddition.h / CTCTavernGame.h retail slot 34) need no claim. 0x0077B0D0: claim CTCActivationTrigger.h for a guarded opt-in, allowed only if the declaration overrides an existing base slot (no new slot, proven from PDB + retail vftable), the vftable-emitting row is an owner in the kit, vtgate2 is unchanged or improves (VT_ACCEPT improvement only), and 4b covers transitive includers (CIsTriggerActivated.h is a header); else T3. 0x0075D8F0: T3 unit/identity (the header puts slot 29 on CTCCameraPointGeneralCase, the PDB on CTCCameraPointShapeActivationBase: a naming finding). 0x00661FC0: T3 (1,796 includers + retail-chain port for one row). Rows fold into A's F1B T3-unit kit after C7H, each droppable; one probe of 0x007327B0 on CTCBase.h's retail branch. **Amends C7-H1:** a guarded opt-in that overrides an existing virtual slot is not a vtable change for includers; CTCActivationReceptorBase.h (0x007F77C0) may ride under the same test. |
| R11b | An RTTI vftable slot is a structural placement source (retail itself names the owning class and the slot), not a predictor like object order. A PDB-hint name in both PDB sets plus a sole RTTI slot owner is two-source placement (agree_pdb, no descriptive line) when all hold: (1) the address sits only in that slot, only in vftables of that class or classes whose RTTI hierarchy contains it (R4); (2) every RTTI base has a different body in that slot; (3) what the slot is (the virtual's name and signature) rests on a row outside the unit that was agree_pdb before the kit; (4) the proof table lists the row as silent / tier C, not contradicts. First case: 0x00759900 CTCPhysicsRigidBody::ConstructFromParams in P4A_F1C (vftable 0x0126996C slot 3; bases 0x006AF700 CTCPhysicsBase and 0x00686840 CTCBase, the latter agree_pdb). A fails on (1), (2) or (4) is an identity question (T3); only (3) unshown means agree_descriptive. |
| R11c | R11b test 3 accepts a non-base anchor (derived or sibling override, agree_pdb at the same slot) when: (1) slot N exists in the nearest common base's own vftable (`_purecall` there is fine; a slot introduced below it is a different virtual); (2) that base is at offset 0 in both hierarchies (`rtti_bases.tsv` @0) and both vftables have col_offset 0; (3) every agree_pdb body at that slot across the base's hierarchy names the same method with the same parameters, this-qualifier and return (any disagreement, or a landed base body under another method name: identity T3); (4) the anchor was not itself placed by R11b and is outside the kit. An anchor may differ from the hint in the access letter only (both virtual: E / M / U). Calibration before the sibling-anchored kit: count every (common base, slot) with two or more agree_pdb bodies; zero unexplained disagreements, or the sibling rows fall back to agree_descriptive and the disagreements are FINDINGS. Every R11b kit carries a proof TSV (address, vftable, slot, anchor kind, anchor address). R11b count at 0d90d0cb08: 90 new rows pass (49 base-anchored exact, 4 access-letter, 2 derived, 35 sibling). |
| R11d | (a) R11c calibration at 0d90d0cb08: 1,006 slot families with two or more agree_pdb bodies; 1,000 agree, 2 table / normalizer artifacts, 2 real disagreements (CTCBase slot 2 OnRemove v FinalCleanup; NPlayerGui::CDrawAbilityButtonsPC slots 5 / 6 reversed). The 37 sibling-anchored rows land as agree_pdb once the PC swap is explained from both PDBs' introducing slots (then a respell unit, 0 moves, name correction). (b) Amends R11c: an anchor's name must be virtual in both PDBs; a non-virtual name in a slot is never an anchor. (c) Before any sibling kit, every (class, slot, func_va) a proof uses must be a function start in .text (landed row, _purecall or known function), listed in the proof TSV: rtti.tsv over-read a string as CTCBase slot 28. (d) A TPI introducing slot anchors test 3 when the method is introduced at slot N in the hint class or an offset-0 base with the same N in Ego_r and FableWin, AND zero shift is shown independently: an agree_pdb row not placed by R11b in the same col-0 chain at a slot >= N has TPI slot = retail slot (the row's own match is a consistency check, not proof), with no shifted witness at or below N. Shifted (editor-build) chains such as CTC: no TPI anchor. The proof TSV carries both PDBs' slots and the witness. (e) CTCBase slot 2: identity T3 until checked (both PDBs' virtual OnRemove override per class; direct non-vtable callers decide respell v fold). |
| STL-R2 | C5 caller batch P4B_STL4: 30 binder units attempted, 10 closed (33 %; V1 8/15, V1+V3+V8 1/1, V2 1/4, V4 0/2, others 0); failures: R7b `_M_lower_bound` return (5), members the header lacks (C6), fastcall __default_constructed, gained NEQ map::insert, a tool limit. 0x006F5C10 (DECREMENT_SIZE_BODY opt-in, 30 Option S includers) is its own truth-fix kit after C6's first gate, never folded; measured now by compiling all 30 includers (pass: leaf EQ and only the `_M_decrement` COMDAT differs, now EQ), LEAFEQ lines generated per includer naming the changed COMDAT (no tool downgrade of 0-pair owners). Two-callee LEAFEQ (0x00991350): find whether the composer or gate 7d refuses it; if a landed kit already carries a two-entry callee map, no tools change; else a small tools kit (position-by-position relocation compare under the map; fast test fails a swapped pair and an unmapped callee; three or more pairs stay OBJEQ). R7b (`fable_map.h` `_M_lower_bound` return spelling) is now a family of about 11 rows: B sizes the header batch, no build. |
| NAME-R1 | A row whose self changes method (a proven swap, a misnamed override) keeps its source file name during PLAN4: paths are bound in tests, the catalog, Option S includes and pending kits, and names are still moving. Its catalog / manifest / label text follows the self in the kit that respells it (CATALOG_EDITS / MANIFEST_RELABEL / LABELS.tsv). Not a T3 line. A swap leaves both symbols in the tables, so its kit greps reloc_bindings and landed sources for both names and carries the vftable emitter as an owner (vtgate2 unchanged or improved). Closing step: one mechanical basename kit after the queue ends, sized from LANDED_STATE.tsv (basename method v self method). Count at d08e568148 (no build): of 26,552 landed agree_pdb / agree_std rows, 527 have a basename that does not contain the self's method name (469 agree_pdb, 58 agree_std; e.g. 0x00402130 `global_FableCheckMyDocumentsWritePermissions` for TestDirForValidFilePermissions, 0x0040FB60 `..._vfunc0` for Size). Rows still on stand-in selves are excluded: their names change first. |
| C6-R2 | C6 vector pilot, first pass (round 8): of 29 drafted self-row `_M_clear` ports, 10 pass (LEAFEQ, 0 gained NEQ), 2 fail LEAFEQ, 7 emit no self, 10 do not compile yet; 18 undrafted. Not a pilot result yet: gate the 10 passes now as P4B_STL2 (with 0x00991350's two LEAFEQ lines written by script; gate 7d already takes several lines per address, so no tools kit). Compile failures get one fix attempt per error cause, then count as failed. The 7 non-emitters take one T3 class line naming the emitting row (a caller emitter moves them to the C5 caller route). Threshold = passes over all drafted rows; under 30 % the 18 undrafted park on one T3 line. C6-R1 (no header edit) stands. |
| R7c | R7b family sized: reloc_bindings has 52 `_M_lower_bound` / `_M_upper_bound` lines with the node-base return (48 targets) v 2 with `_Link_type`; 94 rows bind the node-base form; stlport/fable_map.h has 1,513 direct includers plus 160 headers; 11 rows wait. No header claim until the direction is settled from the PDBs (both return forms counted in each PDB name set) and the vendor STLport declaration. PDBs say node pointer: flat header fix in its own kit (all 94 rows owners under OBJEQ_RENAME, table-only tracker dry run first, queued alone). PDBs say node-base: fix the 2 `_Link_type` lines and R7's canon for this member, reprobe the 11, no header edit. Split or silent: parked. |
| R7d | STLport names cannot come from the PDBs (Ego_r / FableWin / Ego_d hold 0 `_Rb_tree` names: Dinkumware builds), so R7c's PDB test never fires. Evidence for an STLport spelling is the vendor header retail compiled (as for toolchain_library rows); the Dinkumware `_Lbound` analogue counts for nothing. Version measured by B (round 9): 4.6.x, not 5.x (5.2.1 embeds the header node by value, retail rows use the 4.6 pointer form; 5.2.1 makes the bound / find members templates, the table has 0 `??$_M_lower_bound`). |
| R7e | `fable_map.h` departs from 4.6.2 `_tree.h` in three members: `_M_lower_bound` / `_M_upper_bound` return (node-base v `_Link_type`), non-template `find` (v template), non-template `_M_find` (v template). Provenance of the node-base return is unknown (it predates the repo's shallow root commit), so that test is retired. Scope is per departure (bound return first), never one combined kit. The bound-return fix is cleared only if no pointer-header STLport release (4.5.x through 5.0) spells the header's three forms together; if one does, all three park on one T3 class line unless bytes pin the release (PASS29 row probed with and without its opt-in; a landed find whose argument is not the key type; ChangeLog body changes v landed rows). If cleared: flat fix to `_Link_type`, PASS29 opt-in removed, own kit sized by emitters, census after it lands; find / _M_find one T3 class line. **Cleared (B round 9 release check):** every pointer-header release (4.5.1, 4.5.3, 4.6, 4.6.1, 4.6.2) declares `_Link_type _M_lower_bound` / `_M_upper_bound` and a typed `_M_find`; only 5.0.x spells `_Base_ptr`, and 5.0.x embeds the header node (ruled out by the byte-probed pointer layout). `find` / `_M_find` template-ness is one `#if _STLP_MEMBER_TEMPLATES && !_STLP_NO_EXTENSIONS` in every release, so it is a configuration question, not a version signal: one T3 class line. The fix kit's own gate (PASS29 removed, every emitter an owner) replaces a separate PASS29 probe. |
| F1-H2 | R11B4's 7 forwarders whose header lacks OnRemove (CTCBulletTime 26 includers, CTCWillLightning 16, CTCBattleCharge 11, CTCFireballSpell 6, CTCHealLife 5, CTCCreatureTintEffect 2, CTCBurntEffect 1): claim all 7 (eb44b16efa) for kit P4A_R11B4H, a guarded `virtual void OnRemove();` override of CTCBase slot 2 each; carry each class's vftable emitter as an owner with its slot-2 vtgate2 verdict in the README (define the guard in the emitter where that turns slot 2 OK with bytes EQ, VT_ACCEPT improvement only; else one T3 class line); each header droppable; 4b transitive; relabel rides in the kit; gate on a tip with R11B4. |
| R7f | P4B_R7FIX goes first in B's lane, as a pure rename kit: the header (both members to `_Link_type` in every branch, PASS29 removed, vendor citation), its emitters (about 77 header-route rows by the --headers pass), the 18 local node-base respells that share a target with a header route, and their linking tests; no ports. Control group: rows already on `_Link_type` must be object-identical to HEAD with an empty rename map. First report before any build: compile timing on a quiet container, table-only tracker dry run (no row backwards), the --headers emitter set, and which declaration feeds the 12 'other' rows (any other header declaring the members is covered or R7FIX parks). Follow-on P4B_R7FIX2: the 11 waiting rows, the 26 local-only node-base rows, the 3 pair thunks. T3 class lines meanwhile for the 26 and for find / _M_find. Resumable build (per-row verdict file; edited sources under r7fix/port/). Over about 90 minutes of build: run it in the background and stage C6 leftovers ungated. 0x006F5C10 last. fable_map.h claimed; coordination log heads-up for account B. |
| R9 | Gates in different lanes may overlap (N4's invalid replay was two of its own gates overlapping). One gate at a time per lane; no census during a landing or a tools replay. |

---

## 7. What changed from PLAN3, and why

| PLAN3 | PLAN4 | why (measured) |
|---|---|---|
| Three agents: two range sweeps and tools | Two agents by route; tools folded into B's first hour and the coordinator's gaps | the limit is two agents; the range pools are spent (81 and 248 untouched lines) |
| Row-range kits S1_01..46, S2_01..46 | retired | S1_01 passed 15 of 39; route-first replaced it on 2026-12-16 |
| `_$E` at order 7, data at order 13 | initializer pairs first | 73 pairs need one file each for up to 217 moves; 342 open datums gate 569 open `_$E` rows |
| E1 ahead of everything | E1's ranked remainder first for A, then D4 on the same tools | 199 thin rows landed; 99 EQ rows remain, 458 need parents, verdicts or emitters |
| STLport at order 9, behind E1 / D4 / `_$E` / D5 | STLport pilot in wave 2 | earlier kits batched 15 to 121 rows; 3,440 records; it blocks nest moves, K04-K06 group F and an E1 cluster |
| Header rounds inside the sweep | header rounds after the pilots | 4 of 9 and 0 of 2 attempted lines passed |
| Copy-family kits (29 landings, 0 moves) | not continued | link truth, but no naming move; they return only where a gate demands them |
| G4 thin-row generator | not built; the E1 tools are reused for D4 | 0 rows were ready for it after E1B / E1C |

---

## 8. Risks and open questions

1. **The initializer-pair route is unpiloted at scale.** Its leverage is measured from the tables and from two landed
   precedents, not from a batch build. The initializer TU may emit a thunk that differs from retail's, and gate step 7 will see
   one LNK2005 per pair on the static. P4B_EP1 measures both. If under half the pairs close, section 5's estimate falls to the
   leftover rate.
2. **`reloc_bindings.tsv` keeps one witness per (symbol, target),** so the datum list per `_$E` row is a lower bound; some of the
   241 "no table datum" rows may bind a datum another row witnesses. The census pairs give the full list; B checks them per kit.
3. **`untried` overstates.** It counts T3 lines and kit LEFT files, not the agents' lane pools. The header_test_first lines in
   particular include rows N2 and N3 opened and dropped without a LEFT line.
4. **E1's 117 unlisted emitters are unexplained** since the E1 measurement. They may be a tool gap and worth up to 117 rows, or
   nothing.
5. **STLport touches hub headers** (`CArray.h` 22,589 includers, `CVectorMap.h` 15,441). Only add-only opt-ins; a kit that
   stages one is followed by a census.
6. **Disk:** 15 GB free (`df`), shared by two agents, the queue and the census. Agents delete run directories as they go.
7. **PLAN4 kit folder.** The queue reads `pending/2026-12-15_plan3/<KIT>/`. PLAN4 keeps that path so no queue script changes;
   the coordinator may prefer a new dated folder.
8. **The best-guess tail (cost, not a question).** About 5,800 open records (libpk, audio, the game tail) and most of D6 have
   no PDB or RTTI name. The owner's standing instruction is to name them by what they do and how similar rows are named, with
   the insufficient-evidence note, so they follow the evidence families class by class. At two agents that is weeks of
   class-first kits; the coordinator reports that cost and the order to the owner after the wave 2 pilots.
9. **Estimates.** Every "expected moves" figure is an estimate from the measured rates of section 2 applied to unpiloted pools.
   The first census after wave 1 replaces them.
