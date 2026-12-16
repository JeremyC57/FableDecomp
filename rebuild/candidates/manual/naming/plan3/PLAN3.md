# PLAN3: the remaining naming queue, grouped for throughput (2026-12-15)

Advisor plan. It keeps RULINGS Q6's priorities (truth, identity, proven names, then best guesses) and PLAN2's gates. It changes
**how the work is grouped**, because the measurements below show a faster grouping than "one target-class header per kit". Section 3
says where it departs from Q6 and why.

Every count marked *measured* comes from `NAMING_WORK.tsv` at ec2e9c7464 through the scripts in this folder (`./run.sh` re-runs
them). Yields, kit counts, landing counts and hours are *estimates*, and say so.

Files here:

| file | what |
|---|---|
| `FAMILIES.tsv` | one line per family: id, fix kind, evidence, addresses, binder rows, headers, includers, cost, depends_on, order, and more |
| `out/ADDR_FAMILY.tsv` | one line per open address: family, group (class or shared spelling), kind, owner rows to edit, flags |
| `out/GROUPS.tsv` | family x group (class / template / shared spelling): addresses, rows, shared header, its includer count |
| `out/SWEEP_KITS.tsv`, `kits/S1_*.tsv`, `kits/S2_*.tsv` | the 92 row-range kits with their address lists |
| `kits/K01.tsv` .. `kits/K07.tsv`, `kits/K02b.tsv` | the first table / identity / hand kits |
| `kits/I_identity_screen.tsv`, `kits/S_straddle.tsv`, `kits/H_hub_targets.tsv` | lines held out of the sweeps, and why |
| `out/KIT_QUEUE.tsv` | the first 100 kits in order |
| `out/landfit.txt`, `out/landtimes.txt`, `out/MODEL.txt` | landing-time fit and the estimate model |
| `nwlib.py`, `index_includes.py`, `classify.py`, `kits.py`, `landtimes.py`, `landfit.py`, `run.sh` | the scripts |

Baseline caveats:
- RTTI names are read from `ghidra_out/labels_rtti_port.tsv` and `labels_rtti_port_dtors.tsv`, the files the tracker reads.
- `out/ADDR_FAMILY.tsv` (3.5 MB) and `out/GROUPS.tsv` (0.5 MB) are over the landing path's 400k new-file limit. They and `idx/`
  are regenerable (`./run.sh`) and listed in `.gitignore`; commit the rest.
- K01's counts are at the census commit. The tools01 lander and n12 have landed since; K01's first step is the same diff on HEAD.
- GOTCHAS 586 / 630 are used here as RULINGS Q6 words them (every `??_7` classed as a compiler name; `@std@@` in a template
  argument classed as std). I did not re-read the GOTCHAS lines.
- n09 to n12 landed after the census. They move 3 addresses (n11: 0x0122AAD0; n12: 0x012A803C, 0x012B4E08). n12 also dropped the
  572 duplicate self lines, so "592 addresses with more than one self line" no longer applies.
- Codex Q5: of its 10 recommendations, n08 / n10 / n12 landed 0x00900720, 0x0063A390, 0x012A803C and the 0x006D7550 duplicate.
  n14 verified the other seven from the exe but built none (kit K03).

---

## 1. What the measurements say

**Open addresses (measured): 16,928** = standin 6,626 + split_unknown 6,404 + split_fixable 3,775 + split_pdb_multi 48 +
rtti_conflict 75. Two more groups are in the plan: `rtti_identified` 1,556 (the tracker counts it open: the RTTI name is known and
in a PDB set for all 1,556, the row does not emit it yet) and `agree_unverified` with a same-scope PDB hint, 616. Total classified:
**19,100 addresses in 45 families**. `classify.py` asserts the partition against the census totals.

Six facts decide the grouping:

1. **Binders use row-local models, not the class header.** Of the split_fixable addresses whose PDB class has a shared header,
   the binder rows all include that header for 8% (measured: 184 of 2,240 addresses; 70 more have some binders on it). So a respell
   usually edits a declaration inside the row, and no shared header changes. Header includer counts (up to 22,584 rows for
   `engine/CArray.h`, 17,624 for `engine/CCountedPointer.h`) matter only for the kits that do change a header.
2. **One row often binds several open targets.** 12,436 rows carry the wrong spellings of the respell families; 29% of them bind
   two or more open targets, and 2,872 rows fall in more than one family. Grouping by family or by target class edits the same file
   in several kits and chains them.
3. **An address's binder rows sit close together.** 91% of addresses have all their rows in one 0x10000 address directory. A cut of
   the rows at 0x00800000 leaves 255 of 11,765 respell-family addresses (2%) with rows on both sides.
4. **Half of the standin bucket is 221 shared spellings.** 3,138 of 6,626 standin addresses carry a spelling that is bound at 2 to
   484 addresses (`_$E1` 445, `?Reset@AutoTinyCountedHandle@@` 279, one "CLandscapeBackgroundPatch vector deleting destructor"
   name 208, `?VecDel@T@@` 174, `?Release@CIVCP@@` 157, ...). The row sources read as the same generated body per spelling, so
   each spelling is one generator job, not hundreds of research jobs.
5. **Landing time is a floor plus a small per-row cost** (measured, `landfit.py`, 30 landed kits with rows):
   minutes = 6.1 + 0.073 x owner rows (4.4 s a row). One-row kits took 4.6 to 5.8 minutes; n06 (36 rows, 30 addresses) took 9.7.
   Today's n-kits closed 1 to 3 addresses per landing except n06. A 150-row kit lands in about 17 minutes.
6. **Prep cost** (from commit times): n06's batch tool screened 52 access-letter targets and kept 30 in about 20 minutes. The hand
   kits (n02 to n05, n07 to n11) took 10 to 25 minutes for 1 to 8 addresses, about 2 to 4 minutes per edited row.
7. **Most respells are declaration rewrites, not letter edits** (sample of 40 addresses per family, binder source read by
   script). Free function to member: B5 45%, B3 30%, B4 15%. Target member private or protected: B2 25%, B3 20%, B4 8%.
   Signature lines change parameter types (`CTexture*` to `CTexture&`), so the call site changes too. Only the access family n06
   took was pure letters. PLAN2 section 1 measured the bracket: generators stayed under 15% of their pool, unscreened local-model
   ports 12%, hand ports on pre-screened rows 82%.

**Prep is the bottleneck, not the queue.** Today one agent prepared a kit in 12 to 25 minutes and the queue landed it in 6.7. With
two prep agents the queue runs at most half loaded. So the first lever is fewer, larger, pre-screened kits per agent hour; merging
landings and a cheaper gate (sections 4, 5) matter only when the queue binds, which is during the scripted families.

### The shared-header rule limits the in-place route (n13)
n13 passed its gates and was held: it added row-local subclass models where shared headers exist (CLAUDE.md shared-header rule),
and the gate missed it because the rows are `HDR_AS_HEAD`. The same trap exists for any respell that renames a row-local stand-in
onto a class that has a header. `kits.py` therefore gives every line of the row-range kits ("the sweep": 3,729 addresses,
5,003 owner rows) a route (measured):

| route | sweep addresses | rule |
|---|---:|---|
| `respell_existing_model` | 2,012 | letters / signature of a model the row already has, or the class has no shared header: edit in place; proof is whole-object equality under the map (7c) |
| `header_test_first` | 1,717 | the PDB class has a shared header and the edit would name a row-local class or member onto it. This is a port (PLAN2 P5a): the row is rebuilt on the header and proven by COMDAT equality (7d), since the include changes the rest of the object. If it does not match, the line goes to a header round; **no new row-local model of a headered class** |

The gate must enforce this (G1): an owner row may not gain a HEADER_POLICY warning it does not have at HEAD.

---

## 2. Families (FAMILIES.tsv; all counts measured)

Cost classes, with their basis:
- **S**: a script makes the edit and whole-object equality under a rename map proves it. Basis n06: 0.4 minutes of prep per
  screened target, 58% kept on the first pass (30 of 52). Only letters-only lines qualify.
- **M**: an agent writes the edit per row (declaration rewrite, class-model change, thin row) and objeq or COMDAT equality proves
  it. Basis n02, n03, n08, n09, r15: 2 to 4 minutes per row. Yield unmeasured for most kinds; PLAN2's bracket is 12% to 82%.
- **L**: research, then a best guess, class first. Basis the one-address kits t04 to t11, n04, n05, n08: 10 to 25 minutes each.

| order | family | addresses | owner rows | fix kind | evidence | cost | screens before building |
|---:|---|---:|---:|---|---|---|---|
| 1 | T0 table truth | 249 | 0 | table-only | census object truth | S | vftable-emitter check before a delete; second-target check before an add |
| 2 | A0 Codex Q5 remainder | 9 | 12 | identity, hand | n14 findings | M | callee identity |
| 2 | A1 rtti_conflict | 75 | 75 | thin row (Option S) or subclass header port | RTTI slot owner + PDB | M | unit emits the COMDAT equal to retail; vtgate2 full slot count |
| 3 | A2 split_pdb_multi | 48 | 2,189 | identity ruling, then respell | 2+ PDB names | L | callee identity; neighbour order v PDB order |
| 4 | B1 access leftovers | 35 | 47 | in-place respell, hand | PDB self | M | objeq; access rule (owner decision 1) |
| 5 | B2 binder signature | 142 | 178 | row-range kit: declaration rewrite | PDB self | M | objeq |
| 5 | B3 binder alias | 344 | 452 | row-range kit | PDB self | M | header-test, objeq / 7d |
| 5 | B4 binder class-move | 335 | 700 | row-range kit | PDB self | M | header-test, objeq / 7d |
| 5 | B5 binder, other name | 639 | 1,751 | row-range kit | PDB self | M | callee identity on flagged lines |
| 5 | B6a self signature | 357 | 499 | row-range kit (self respell) | PDB name the callers bind | M | objeq; full gates (defined symbol) |
| 5 | B6b self alias | 523 | 565 | row-range kit (self respell) | same | M | header-test; 7d; LNK2005 census |
| 5 | B6c self class-move | 268 | 442 | owner / class rename | same | M | header-test; 7d |
| 5 | B6d self, other name | 549 | 760 | self rename | same | M | callee identity (151 flagged) |
| 5 | B7 vftable / datum targets | 400 | 1,048 | emitter respell | PDB + RTTI | M | GOTCHAS 586; vtgate2 |
| 5 | C4 onto a registered descriptive name | 120 | 238 | row-range kit | descriptive_names.tsv | M | objeq |
| 5 | E2 RTTI name, letters only | 256 | 256 | scripted self respell | RTTI slot + PDB | S | objeq; vtgate2; full gates (defined symbol) |
| 6 | E1 RTTI deleting destructors | 763 | 766 | thin row of the vptr-storing unit, else shared header | RTTI slot + PDB | M | unit emits the COMDAT equal to retail; vtgate2 |
| 6 | E3 RTTI members | 537 | 537 | self port onto the RTTI class | RTTI slot + PDB | M | header-test; 7d |
| 6 | D4 shared deleting-destructor spellings | 542 | 542 | slot-owner scan, then the E1 routes | vftable slot scan + RTTI | M | slot owner unique |
| 7 | D1 + C1 `_$E` initialisers and thunks | 815 | 828 | datum naming (no row rename) | PDB initializer order | M | CRT$XCU order v PDB order |
| 8 | D5 + D5b counted-pointer and other template instances | 1,429 | 1,432 | generated self rename | PDB instance names + caller types | M | callee identity (which instance) |
| 9 | B8 + C5 + C6 + D7 STLport unification | 3,457 | 4,012 | STLport unification | STLport 4.6.2 + caller element types | M | std screen 586 / 630; callee identity; header-test |
| 10 | C7 + F1 same-scope PDB hints | 1,025 | 1,235 | research, then respell | PDB hint + second source | M | second source per address |
| 11 | C8 + D8 libpk | 1,447 | 1,854 | SDK / libpk class-first | PKC* strings, SDK, style | L | class before member |
| 11 | C9 + D9 audio / SDK | 500 | 609 | SDK class-first | GameCODA, DXUT, DirectShow, EAX | L | class before member |
| 12 | C2 + D2 unnamed vftables | 280 | 357 | class-first | base, strings, style | L | 586; vtgate2 |
| 13 | C3 + D3 data | 554 | 798 | named with the owner family | PDB data by use; style | L | one address, one name |
| 13 | D6 other shared spellings (188 spellings) | 1,468 | 1,481 | generator per spelling, else best guess | RTTI slot, caller class, style | L | class first |
| 13 | D10 CRT, D11 script area | 106 | 106 | libsig / class-first | VS 2003 CRT; Lua ports, FSE | M / L | lib_verify |
| 14 | C10, C11, D12, D13 game tail | 2,082 | 2,215 | research, then best guess | behaviour + sibling style | L | evidence sweep; class first |

Notes on single families:
- **T0.** `TRACKER_DIFF.tsv` has 249 lines. 56 addresses are open in the tracker only through a table or self line that no landed
  object binds (they close by a table edit); 44 read agree in the tracker and are open by object truth (they become visible).
  `NEVER_RECORDED.tsv`: 37 pairs apply cleanly, 70 are held because the symbol is bound at another target. Those 70 go to the
  identity screen list, not into the table.
- **A1.** 73 of the 75 are deleting destructors (63 name another class, 10 differ in letters or `_G` / `_E`). The naming agent
  reports 67 share the generated `return new <Base>` shape. Two routes only, by the coordinator's n13 note: an Option S thin row of
  the landed unit that already emits the subclass destructor as a pick-any COMDAT (known: 0x00A3A410 WAD, 0x00A63630 Font,
  0x00B3FF70 StaticMap), else the subclass in a shared header with retail's slot count. Measured: 59 of the 75 have at least
  one landed row that stores the RTTI class's vftable (`kits/K02.tsv`, rows in the flags column; the three known pairs come out
  right), 16 have none (`kits/K02b.tsv`). 59 is an upper bound on thin rows: n13's 0x00A00920 has three such rows and still needs
  the header, because the unit must already emit the destructor as a COMDAT equal to retail.
- **E1 and D4 have n13's shape too** (a deleting destructor on a row-local or free-function model), so they take the same two
  routes and no local class. Measured: 750 of E1's 763 addresses have a landed vptr-storing row of the RTTI class; 13 have none.
  615 of the 763 classes have a shared header. K02 is the pilot that says what share of candidates really become thin rows.
- **B5 / B6d flags.** 289 respell lines carry an identity flag (`kits/I_identity_screen.tsv`): the wrong spelling is the landed
  self of another address (236), or the PDB spelling is bound at 2 or more addresses (56; 3 lines carry both). They are not edited by script.
- **STLport families.** Of 3,885 `compiler_std`-classed spellings in split_unknown (measured): 3,415 are real std names, 347 are
  Lionhead templates over std types (GOTCHAS 630), 79 are `??_7` (GOTCHAS 586), 44 other. The 426 non-std ones are screened out
  before unification. 131 of C5's 662 addresses differ only in `U` / `V` key or access letters and ride in the sweep.
- **`_$E`.** The tracker closes a `_$E` row through its datum, so the work is naming the datum, not the row. Ego_r names 714
  dynamic initializers and 577 atexit destructors; FableWin 2,187 and 588. The method is the one row 0x01219E90 records: retail's
  `.CRT$XCU` table order against both PDBs' order. Yield is unmeasured.
- **D5 / D5b.** 660 of D5b are `CCountedPointer<placeholder>` members. Same job as D5: find the template argument from the callers.
- **Thin rows.** 32 open addresses are thin (Option S) rows; they close with their owner and take no work of their own.

---

## 3. Order, and where it departs from RULINGS Q6

Q6's order stands: truth (0), identity (1), split_fixable (2), STL split_unknown (3), hints (4), libpk / audio (5), the rest (6).
Three measured changes:

1. **Step 2 is batched by owner-row range, not by target-class header.** Facts 1 to 3 above. One row-range kit takes a
   contiguous range of owner rows and fixes every respell line in them, whatever the family. A row is edited once and two agents
   never share a file. Q6's header batching still holds for one part: lines that fail the header-test go to header rounds, one
   header per round.
2. **The same-shaped parts of other buckets join those kits:** C4 (120 split_unknown that only need the registered descriptive
   name), 131 key-letter STL cases, and E2 (256 `rtti_identified` that differ in letters).
3. **RTTI- and PDB-evidenced families move ahead of the STL and libpk steps:** E1 / E3 / D4 (1,842 addresses), the `_$E` datum
   family (815) and the template-instance family (1,429). They end as agree_pdb or agree_std, not as guesses. Q6 did not list
   `rtti_identified` or the shared spellings because the bucket totals do not show them. Their rate depends on K02's pilot
   (thin-row share) and is not yet measured, so this reordering is provisional: if the thin-row share is low, E1 / D4 become
   header rounds and drop behind STLport.

Dependencies:
- G1 and G2 (section 6) before the first row-range kit. K01 (table truth) before any kit computes EXPECTED_MOVES.
- The n13 decision before K02. K02 (thin rows) before K02b (subclass headers).
- The 0x00EF7AB0 pick-any owner port before the remaining CIsThingConscious binders (n14 STEP1-2).
- A header round lands before any row-range kit whose rows include that header, or that kit regenerates its `$L` label maps at
  landing (n10: an in-place respell that pins compiler-local labels must be redone when an included header changes; `lmap.py`).
  With G1 the gate regenerates them, and the order no longer matters.
- Identity screen lines (I list) before their addresses are respelt. STL unification (step 9) after the std screen (G3).
- Class kits (steps 11, 12) before the member and data kits of the same class (steps 13, 14).

### The first kits (`out/KIT_QUEUE.tsv`; address lists in `kits/`)

| kit | agent | family | addresses | owner rows | expected moves | landing (est.) |
|---|---|---|---:|---:|---|---:|
| K01 | coordinator | T0 table truth | 249 | 0 | 56 close; 44 become visible; 37 pairs added | 6 min |
| K02 | N1 | A1 thin-row candidates | 59 | 59 | up to 59 to agree_pdb (3 proven by n13) | 10 min |
| K02b | N1 | A1 subclass headers | 16 + K02's failures | | to agree_pdb | header round |
| K03 | N2 | A0 Codex Q5 | 9 | 12 | about 7 | 7 min |
| K04 | N2 | A2 `CArray<>` | 12 | up to 104 | 12 rulings | 10 min |
| K05 | N2 | A2 `CCountedPointer<>`, `vector<>`, `pair<>` | 10 | up to 170 | 10 rulings | 10 min |
| K06 | N2 | A2 rest | 26 | | 26 rulings | 10 min |
| K07 | N1 | B1 access leftovers | 35 | 47 | about 20 | 9 min |
| S1_01 .. S1_46 | N1 | row-range kits, rows 0x00401296 to 0x0083FFFF | 1,759 | 2,482 | est. 30% to 60% first pass | 7 to 11 min each |
| S2_01 .. S2_46 | N2 | row-range kits, rows 0x00840000 up | 1,508 | 2,521 | est. 30% to 60% first pass | 7 to 11 min each |

The row-range kits wholly contain 3,267 addresses; 462 more straddle two kits and close in the later one
(`kits/S_straddle.tsv`). Per kit: up to 74 addresses and 13 to 72 rows (`out/SWEEP_KITS.tsv`); 1,717 of the 3,729 lines are
`header_test_first`. Inside a kit, work the lines in this order: letters and signature on an existing model, then local renames
where the class has no header, then the header tests. The 30% to 60% is an estimate: 58% is n06's measured rate for access
letters; PLAN2 measured 12% for unscreened local-model ports and 82% for pre-screened ones. **S1_01 and S2_01 are the pilots:
record the pass rate per kind and per route, then re-plan before preparing the rest.**

When a respelt row is the table's witness for the old spelling and other binders remain (straddlers, leftovers), the kit re-points
that table line's witness to a remaining binder; it never leaves a line whose witness no longer binds it.

After the row-range kits, in order: their leftovers (identity-flagged lines, hub targets, header rounds), E1 / D4 / E3, `_$E`,
D5 / D5b, STLport, hints, libpk, audio, vftables, data, shared spellings, game tail. `FAMILIES.tsv` column `family_kits_est`
gives the count per family and `plan2_package` the PLAN2 package each family continues.

**Totals (estimates):** about 520 prep kits (92 row-range + about 425 family kits + 2); about 350 landings once small kits are
merged. Queue time at today's rates: about 26,000 owner-row edits x 4.3 s (31 h) plus 350 floors x 6 min (35 h), about 65 hours.
Prep is larger: 26,000 row edits at 2 to 4 minutes is 900 to 1,700 agent hours unless generators carry the mechanical families,
which is why the tools in section 6 come first and why each family starts with a measured pilot.

---

## 4. Kit sizing and parallelism

**Largest safe kit, by fix kind**

| fix kind | size | why |
|---|---|---|
| table-only | no limit | no object changes; the tracker and the residual-binder census are the proof |
| letters-only respell by script (access, E2, key letters) | 150 owner rows | every row is proven alone by objeq_rename, so a bad row is dropped at prep, not found at landing |
| row-range kit (agent-written respells) | 60 owner rows | RULINGS Q6's 30 to 50, raised a little because rows are contiguous and proven one by one; `header_test_first` lines inside it count against the 40 below |
| port onto a header, or a self rename that changes the class model (7d) | 40 rows | COMDAT-only proof; LNK2005 census per new name |
| thin-row and generator families (A1, E1, D4, D5, `_$E`) | 40 addresses, one shape per kit; 60 to 100 once a pilot kit of that shape has landed | a shape error repeats in every row |
| STLport unification | 60 addresses, one template family per kit (`vector`, `_Rb_tree`, `list`, the algorithms) | the element-type decision is per instance |
| header round | one header per kit, one in flight per header | includer regrade: `engine/CArray.h` 22,584 rows, `CCountedPointer.h` 17,624, `CTCBase.h` 7,888, `CThing.h` 5,689 (`idx/hdr_includers.tsv`) |
| class-first best guess | one class family (class, vftable, members, data, binders) | no address left half-renamed |
| identity ruling | 10 to 25 addresses | each needs two sources written down |

**Two prep agents, no shared files**
- **Row-range kits:** N1 owns owner rows below 0x00840000, N2 the rows at or above it (2,482 v 2,521 rows, measured). A kit edits only
  rows in its own range. An address with rows on both sides is edited by each agent in its own kit; the kit that lands last deletes
  the table line and lists the move. Until then EXPECTED_MOVES lists it as unchanged.
- **Non-sweep families** split by the same line on the *edited* row, with three exceptions that go to one agent whole: libpk
  (0x00C0 to 0x00C4) and audio / SDK (0x00C4 to 0x00CB) to N2; the STLport families to N1 (they share `stlport/fable_containers.h`
  opt-ins); header rounds to whichever agent is named in a one-line claim in `HEADER_QUEUE.tsv`.
- **Tables:** agents never edit `reloc_bindings.tsv` / `self_symbols.tsv` / `descriptive_names.tsv` in the shared tree; kits carry
  TABLE_CHANGES / DESCRIPTIVE lines and the landing applies them (GOTCHAS 2026-12-15, the r11 stray lines).

**The serial queue**
- Alternate N1 and N2 kits; their rows are disjoint, so order between them is free.
- Merge small kits. Eight landings today (n01 to n05, n07 to n09) made 22 tracker moves in 54 minutes of queue; merged
  into two landings they cost about 15. Rule: hand kits with disjoint FILES / OWNERS / TABLE_CHANGES are concatenated into one
  landing of up to 60 rows (G4 tool); on a stop the merged kit is bisected.
- Keep one landing in flight; the floor is in the fixed steps (tracker twice, HEAD owner compile, link, booking, `fin.sh`), not
  in the rows. I could not split the floor from the logs: the gate prints no step times (G1 adds them).

---

## 5. A cheaper gate path, with the byte proof kept

PLAN2 already rules on this, and PLAN3 does not widen it:
- **R521-2:** reduced gates apply only to rows whose HEAD and new objects are equal under a map over **undefined** symbols
  (callee-only respells), and only after ten rename-only calibration rows have passed both paths. PLAN2 counted 3 of 10; n06's 36
  rows and t04 to t10 are candidates to count, which is a coordinator call.
- **RP-3:** reduced gates for a **defined**-symbol rename (a self respell: B6, E2) are deferred. The row's test links against the
  renamed symbol, so the test must be rebuilt and run. Full gates until the calibration set includes such rows.

For a callee-only row that passes objeq_rename, the reduced path skips the regrade's second compile, the behaviour test and
vtgate2 (unless a `??_7` is in the map). Kept for every kit: objeq_rename or COMDAT equality (7c / 7d), pk_all `--leaf` on the new
objects (a renamed pick-any copy is compared at a different retail address), the /FORCE link census for every new name (no new
LNK2005), the residual-binder census, tracker == EXPECTED_MOVES, the no-new-HEADER_POLICY check.

What it buys is unmeasured, and it helps only while the queue is the bottleneck. The measured lever on the queue is merging: the
floor is 6.1 minutes a landing and the rows cost 4.3 s each.

---

## 6. Gate and tool changes to make first

| id | change | buys |
|---|---|---|
| **G1** | One shared `land_check` (the `land_check.py` in `coordinator/`): steps 7c (RENAME.tsv column 3 = owner) and 7d (COMDAT equality under the map), `$L` label maps regenerated at landing (`lmap.py`), a per-step timestamp, and a stop when an owner row gains a HEADER_POLICY warning it lacks at HEAD or when a kit-local `land_check.sh` differs from the shared one | removes the fork per kit (RULINGS A4.0); closes the n13 hole; makes kits independent of header landings; gives the floor's breakdown |
| **G2** | `respell_batch.py`, the general form of `n06/access_batch.py`. Input: a row-range kit file plus the agent's edited rows. It applies letters-only edits itself; for every edited row it compiles HEAD and new, builds the rename map (with `lmap.py` for `$L` labels), runs objeq_rename or the 7d COMDAT compare, and writes the kit (FILES, OWNERS, RENAME, TABLE_CHANGES with witness re-points, EXPECTED_MOVES) and `LEFT.tsv` with the reason for each dropped line | the agent writes source edits only; kit assembly and proof are by tool. n06 did this for one kind in 20 minutes; hand kits spent most of their 10 to 25 minutes on assembly |
| **G3** | `std_screen.py`: classes each `compiler_std` spelling as std / Lionhead-over-std / `??_7` (`nwlib.std_owner` is the start) and lists, per address, the element types its landed callers pass | the precondition of 3,457 addresses; stops unification on a propagated label |
| **G4** | `slot_owner.py` + `kit_merge.py` + a thin-row generator. The first scans retail vftables for each address and names the class whose table holds it (RTTI or the class kit's name); it drives D4, E3 and part of D6. The second concatenates disjoint kits for one landing. The third writes the Option S thin row for a destructor whose vptr-storing unit emits it (K02's method) | E1 / D4's 1,305 addresses become generated kits if K02 shows the route holds; about 100 fewer landings |
| **G5** | The reduced path of section 5 inside G1, for callee-only maps, once R521-2's ten calibration rows are counted | unmeasured; only matters when the queue binds |
| **G6** | Callee-identity batch screen: for a list of (binder, symbol, target), report whether the symbol is the landed self or a PDB name of another address, and the retail call target. `classify.py` already computes the flag from the census | 289 flagged lines today; required again before vector (100), standin_alias (72), GetSubDef (51) |
| **G7** | Census delta after every 8 landings (`final.sh`, 385 rows recompiled last time) and `./run.sh` here | the only counts that include unrecorded binders |

Do G1, G2 and G6 before S1_01. G4's thin-row generator follows K02. G3 can wait for step 9.

---

## 7. The best-guess endgame (about 6,600 standin and the split_unknown tail)

**Shrink it first.** Of the 6,626 standin addresses, the plan aims to close these with evidence, not guesses: `_$E` 514, deleting
destructors 542, template instances 1,429, std-shaped 377, CRT 21. That is 2,883 (measured membership; yield estimated). What
remains for guessing is about 3,700 standin plus the split_unknown tail: libpk 1,447, audio / SDK 500, vftables 280, data 554,
other shared spellings 1,468, game tail 2,082.

**Order: class, then vftable, then members, then data, then binders, in one kit.**
1. **A class table per module first** (one small docs kit each, no row edits): `naming/style/<module>.tsv` with a line per
   placeholder class: vftable address, base class, size, the strings and callers that identify it, the proposed name, the basis.
   Modules: libpk (`PKC<Name>`, `PKCTR*`; the ten assert file names), GameCODA (`CSal*`, `CCoda*`, `CEAX*`; SDK symbols), DXUT /
   DirectShow / EAX (vendor source), NScript (`CQ_`, `CV_`, `CBH_`), engine and game classes (`C<Class>`, `CTC<Component>`,
   `CAIStateGroup_<X>`, `CCreatureAction_<X>`, `<X>Def`). D8 has 362 groups, D12 690: the table is where consistency is decided,
   once, before any row is touched.
2. **A member-verb table per module**, taken from the proven siblings in the PDB sets: which verbs the module uses for the same
   behaviour (`Get` / `Peek` / `Is` / `Has` / `Set`, `Transfer`, `FrameUpdate`, `GetSizeofClass`, `Clone`), and their access and
   const letters. A guess for "returns the member at +N" takes the module's verb, never a new one.
3. **Shared spellings are named by rule.** One rule per spelling in `naming/style/SHARED_SPELLINGS.tsv` (for example: "body =
   release of a counted pointer: `?ReleaseData@?$CCountedPointer@V<T>@@@@QAEXXZ`, T from the caller's member type"), then a
   generator applies it to every address of the spelling. 188 spellings cover 1,468 addresses.
4. **Then one class family per kit**: class name, vftable, every member, its data, every binder. Merge five small class kits per
   landing.
5. **Data last within the kit**, named from the class that initialises or owns it.

**descriptive_names.tsv wording** (one line per address; the columns are address, symbol, basis, note):
- basis, one of: `one-source:gamecoda-sdk`, `one-source:<pdb-less source>`, `style:<module>` (sibling style), `behaviour`,
  `slot-position` (vftable slot of a named base).
- note, fixed form: `no PDB / RTTI name found; insufficient naming evidence. Searched: <sources>. Does: <one line from the
  bytes>. Named after: <the sibling or rule>.`
- The row's `// Identity:` comment repeats the "Does" line. A name in one PDB set is proven and takes no line. A later source
  replaces the guess through NAME_FIXES.

**Consistency checks at landing** (in G1): no placeholder shape in a new name (RULINGS Q6 rule 5 list); the class of a new member
name has a line in the module's class table; no new spelling is bound at a second address; `descriptive_check.py` clean.

---

## 8. Owner decisions (kept apart; none blocks K01 or the tools)

1. **n08 F1: a `friend` with no PDB support.** `CGroundNavigatorExternalInterface` calls the protected `CThing::PeekWorldMap`.
   PDBs carry no friend records, so a friend can never be proven. Closes 3 addresses. The same question decides 8 of n06's
   leftovers (private member called from a non-member model). Recommendation: allow a friend when the access letter is PDB-proven
   and the retail call is shown, with a comment that says so; otherwise these stay split for good.
2. **n08 F2: a respell that moves an existing LNK2005** from 0x0063A5F0 to 0x0063A7E0. Recommendation: accept when the link
   census is compared under the rename map (same count, right owner), and queue the owner port.
3. **The 0x00EF7AB0 pick-any owner port.** It unblocks the last four CIsThingConscious binders (n09 T3 lines).
4. **Two HEAD LNK2005 debts:** ConvertVector (owner 0x0052E580) and the C3DAnimationInterpolator constructor (owner 0x00550A20).
5. **The 13 compile-order rows and 0x007E2A60:** on hold; no naming kit touches them.
6. **n13 (new).** Confirm the two routes for rtti_conflict: thin row where a landed unit emits the subclass destructor, subclass in
   a shared header otherwise, and never a row-local subclass. Recommendation: yes; it is the shared-header rule as written.
7. **In-place respell on a row-local model (new).** The row-range kits edit declarations in models that rows already carry
   (`HDR_AS_HEAD`), as n06 did. That fixes the name and leaves the row's header debt as it was. The alternative is to port every
   such row onto its header in the same kit, which is cleaner and several times slower (header rounds, includer regrades).
   Recommendation: respell now, never add a new local model, and keep the header ports as their own queue (`T3_PORT_QUEUE.tsv`).
8. **`rtti_identified` (1,556) in scope (new).** The brief's list left it out; the tracker counts it open and the names are
   proven. Recommendation: include it (families E1 to E3).
9. **0x012B4E08 (n14 OPEN-1).** It reads agree_std under `??_7CMemoryStream@@6B@`, a name in no PDB set, because the tracker
   classes every `??_7` as a compiler name (GOTCHAS 586). Recommendation: the tracker should class a `??_7` by its class name
   (PDB, RTTI, descriptive, or stand-in); expect agree_std to drop and the vftable families to grow.

---

## Addendum 2026-12-16: efficiency review (owner-approved, advisor ruling)

Measured after 99 PLAN3 landings (open total 19,175 -> about 18,850; agree_pdb +445):
- **The queue is not the bottleneck; prep is.** Four landings ran in about 25 minutes between 01:12 and 03:37, and those kits made
  7 tracker moves, against 13 to 26 per kit for the batched E2 kits S2_E2T/U/V. Both agents had drifted onto single hard leftovers.
- **Pilot rates:** S2_01 passed 10 / 16 (62.5 %; respell_existing_model 9 / 13, header_test_first 0 / 2). S1_SW1 (letters-only over
  S1_01..S1_46) closed 18 / 26 (69 %). The S1_01..S1_46 hand range kits had not started; S2_02..S2_07 have landed.
- **K02 thin-row share: 21 of 59 (36 %).** Per section 3, that is low: E1 / D4 become header rounds and drop behind STLport, and
  the thin-row generator and `slot_owner` (G4) are not built now. `kit_merge` (G4) is deferred until kits wait behind each other.

Changes:
1. N2 works S2_08..S2_46 in order, batching respells per family up to section 4's sizes; straddle and E2 leftovers are taken only
   inside the range being worked.
2. A third agent runs the S1 row-range sweep with the existing tools, starting with the S1_01 pilot. It records the pass rate per
   kind and route and comes back before sweeping. If the pilot passes under 30 %, it is brought back before more sweep work starts.
3. Budget rule: one ruling and one build round per row or unit, then T3 + FINDINGS (EXTRA_RULES, 2026-12-16).
4. N1 finishes the N1_DIS set and hands back; its successor takes K04-K06 groups O / F / W / T, then the remaining section 3 order
   (E1 / D4 now behind STLport).
5. Every handback reports tracker moves per kit.

### Addendum amendment 2026-12-16 (E1 measurement, advisor ruling)
The addendum deferred E1 / D4 on K02's thin-row share (21 of 59). K02 measured a different family (A1 rtti_conflict), and PLAN3
set no threshold, so E1 was measured directly. Of 762 E1 addresses (rtti_identified, RTTI name `??_G` / `??_E`): 27 excluded
(T3, K02b, TWO_HOMES), 172 have no landed emitter in the orphan cache, 563 have one (560 also store the class vptr). One emitter
per address was compiled at 110a0fe10b and its `??_G` graded against retail at the E1 address with pk_all `--nohome addr:`
(relocation targets checked): **304 NOHOME_EQ** (298 distinct emitter rows), 142 NOHOME_NEQ, 117 not listed by pk_all
(unexplained). Table: `out/E1_EMITTER_GRADES.tsv`.

So E1 thin rows (Option S of the grading emitter, parents unchanged) move ahead of K04-K06 groups F / W / T and the STLport
families. First one hand-made kit of about 40 on K02's route (N1); a generator (G4) only after it lands and its pass rate is
known. D4 stays deferred until the E1 pilot (it needs the slot-owner scan).
