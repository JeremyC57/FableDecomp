# PLAN5: the naming queue split between Claude (three agents) and Codex

Owner, 2026-12-17:
- "once the census finishes change plan to use 3 opus 5.5 medium agents. and we will have codex help as well. give me the fastest and
  most efficient plan that takes into account the work being split between you and codex ... so that codex and your work are split
  in a way that they interfere with one another as little as possible".
- "codex is capable, it just needs good directions and prompt".
- "keep in mind we want to split the naming queue work from the naming queue here".
- "the codex is using the full decomp branch, just not pushing to it at all".
- "make the fable advisor carefully go over the plan and how we might need to change it, and make sure all open naming / naming
  consistencies are included" (this revision, 2026-12-17 review).

PLAN5 replaces PLAN4's order and lane setup. PLAN4's rules stay in force: the gate, rulings R1 to R10, EXTRA_RULES, the efficiency budget.
Base: the census at **ef39827c7d** (commit 23d5d0c64d), a from-scratch rebuild in a new container; its grades are unchanged row by row.

**Every count in this file comes from a generated file.** `tools/plan5_assign.py` writes `assign/`, `RESERVED.tsv`, `SHARED_ROWS.tsv`,
`OWNER_UNITS.tsv`, `NOT_APPLIED_DISPOSITION.tsv` and `ASSIGN_SUMMARY.json` (lane, family and check counts). When the census moves, rerun
it and correct this file and the briefs from `ASSIGN_SUMMARY.json`. Do not type counts from memory.

## 0. Scope ledger: every class of naming work, its lane and its exit

### 0.1 Open tracker records (17,884) and the hinted unverified ones (476)

| Tracker status at ef39827c7d | Records |
|---|---:|
| standin | 7,251 |
| split_unknown | 6,076 |
| split_fixable | 3,359 |
| rtti_identified | 1,056 |
| rtti_conflict | 97 |
| split_pdb_multi | 33 |
| unmeasured | 12 |
| **open** | **17,884** |
| agree_unverified with a PDB hint (family F1 and a few hinted lines in other families) | 476 |
| **assigned to lanes A, B, C, CODEX and parked** | **18,360** |

Every open record is in exactly one `assign/<lane>/` file. Exit for all of them: the record reads `agree_pdb`, `agree_std`,
`agree_descriptive` (with its basis line) or `agree_proc` in a census, or it carries one `T3_PORT_QUEUE.tsv` line that names the route it
waits for.

693 assigned stand-ins have no `NAMING_WORK.tsv` line. They are libpk and audio stand-ins with no landed spelling to compare (C8 314,
D8 222, C9 85, D9 50, U0 10, C6 8, R0 3, B6d 1). This is explained, not a gap.

### 0.2 Naming checks outside the open set (lane TRUTH, `assign/truth/`, 4,572 lines)

These records read as agreeing, so the tracker does not show them as open. Each is a consistency item. The coordinator runs them as
table-only kits unless the line says otherwise.

| File | Lines | What it is | Exit |
|---|---:|---|---|
| F2d_needs_basis | 2,342 | agree_unverified, no PDB hint, no descriptive line: one spelling that nothing proves | a PDB proof, or one `descriptive_names.tsv` line with a concrete basis. A lane that lands a unit takes that unit's F2d lines (column `unit`) as DESCRIPTIVE riders in the same kit. The rest: coordinator, in batches by class. |
| F2b_toolchain_c_name | 164 | agree_unverified C names (`_name`, `__name`) from the toolchain or a C library | `lib_verify.py` / library signature proves it (then the tracker should class it agree_std: one `tools:` item), or a basis line |
| X1_descriptive_recheck | 264 | agree_descriptive whose spelling class is a PDB name, a placeholder or unverified | PDB name: delete the line (one-PDB rule: no line). Placeholder: reopen as a stand-in in the unit's lane. Unverified: fix the basis. |
| X2_stale_descriptive_line | 38 | a descriptive line whose symbol is not the landed name, or that sits on an agree_pdb / agree_std record, or on no record | delete or correct the line |
| X3_one_name_many_addresses | 53 | one self name at several addresses, on records outside the other lanes | see 0.4 |
| X4_tracker_object_diff | 81 | tracker and object truth disagree | the census's table fix lines (add / rewitness / delete) in one K kit |
| X5_never_recorded | 52 | spellings landed objects bind that `reloc_bindings.tsv` does not hold, at addresses no lane holds (the other 269 of the 321 such addresses are inside lanes and close with their records) | add the binding line, or respell the binder when the symbol is bound elsewhere |
| X6_multi_target_binding | 164 | 44 symbols bound at more than one target | one ruling per symbol: a PDB shared name (goes to `SHARED_PDB.tsv`), a per-TU name, or a wrong binder to respell |
| X7_queue_line_vs_landed | 603 | a `NAME_FIXES_QUEUE.tsv` line still open or partial although the address now agrees on another spelling | per line: the landed name is right (close the queue line with the reason) or the queue's name is right (reopen in the unit's lane). 390 sit on agree_pdb, 125 on agree_descriptive, 87 on agree_std. |
| X8a_t3_strike_candidate | 408 | `T3_PORT_QUEUE.tsv` lines on addresses that now agree and that `plan4/T3_STRIKE_CANDIDATES.tsv` lists | read the line once, then strike it |
| X8b_t3_debt_on_agreed | 361 | T3 lines on addresses whose **name** agrees while the line records debt that is still there (pick-any copies 80, debt copies 58, shared names 28, definers 17, and others). The tracker agrees by name only, so these are open inconsistencies it does not count. | not struck. Each goes to the lane that owns the unit (column `unit`), or stays a T3 line with its route. It is closed when the debt is gone: the binder is ported onto the real type, or the copy has its home row. Reported apart in every census summary. |
| X9_catalog_standin_on_agreed | 42 | the catalog name is still a stand-in while the code agrees | LABELS lines generated from the self symbol (section 5.1) |

### 0.3 Naming work the tracker cannot see

| Class | Measured | Lane | Exit |
|---|---|---|---|
| Source placeholder identifiers that reach object symbols (`tracked`) | 1,599 distinct identifiers in `SOURCE_PLACEHOLDERS.tsv` | the lane of the record they belong to | they go when the record closes |
| Source placeholder identifiers that reach no object symbol (`CUnprovenSlot_*`, `CObject_*`, `field_*`, `UnprovenSlot*`, template parameter names) | 751 distinct identifiers in 320 files (16 shared headers; 178 files have only untracked ones) | phase P (section 6), the unit's lane | `source_placeholders.py` reports 0 untracked for the unit's files |
| Stale `sub_<addr>` comments | about 1,600 files | coordinator, one sweep at the end (section 7) | the sweep kit lands with the queue empty |
| Catalog name differs from the landed self name on an agreed record | upper bound: 1,057 leaf names and 512 scopes differ among agreed rows with a parsed leaf (templates and operators inflate this); 42 by the tracker's own stand-in pattern (X9) | TRUTH, generated (section 5.1) | the export's catalog check lists 0 |
| Ghidra label files against landed names | not measured: 1,016 `ghidra_out/labels_*.tsv` files, no single current one | TRUTH, generated (section 5.1) | one generated labels file from the export; `LabelApply.java` applies it |
| Committed `naming/status/` | stale: it is at ea8141831b, the census is at ef39827c7d | coordinator | regenerated with every census delta commit |
| Pass 33 units that were not applied | 455 lines (RECONCILE.md counts 449 census units on them): 178 are on addresses outside every lane and check list, CODEX 93, PARKED 69, C 40, TRUTH 40, B 21, A 14 (`NOT_APPLIED_DISPOSITION.tsv`) | the lane named there | no refused rename is sent again unchanged; the reason column says what was wrong |
| NAME_FIXES hand-backs whose old spelling is still landed | covered: their addresses are open records in lanes, or X7 lines | lanes / TRUTH | with the record |
| One-PDB names | 10,110 agree_pdb records rest on one PDB set (4,188 with no second row as witness) | none | nothing to do (owner 2026-11-30); the tracker notes them in `ONE_PDB.tsv` |
| Non-PDB member or global names in `rebuild/include/engine/*.h` opt-ins | not measured | phase P | a header check in phase P's tool: every member name of a class with a PDB layout is the PDB's at that offset, or has a descriptive line |
| Source file names with a stand-in in them | upper bound 1,746 agreed rows | **owner decision** (ruling NAME-R1 forbids renaming a source file) | out of PLAN5 unless the owner lifts NAME-R1 |
| Local variable and parameter names | not measured; they reach no object | **owner decision** | out of PLAN5 |
| Quest script (Lua) names | not part of the tracker | none | out of PLAN5 |

### 0.4 One name at several addresses (X3 and D6 are the same problem)

437 self names sit at more than one landed address (3,846 addresses). Not counted: per-TU compiler names, the PDB's own shared names
(`SHARED_PDB.tsv`), and EH funclet thin rows, which carry their parent's Leaf by design (with them the figure would be 1,239 names at
5,997 addresses). The session's earlier figure, 1,018 names at 4,052 addresses, was read from `self_symbols.tsv` and included funclet
rows. By lane: PARKED 2,005, B 988, CODEX 463, C 250, A 70, TRUTH 70 (53 X3 lines plus 17 on F2 and other check lines).
By status: standin 2,642, split_unknown 856, split_fixable 251, and 74 on records that agree.
Most are stand-in names such as `T` members reused across rows. They break "one name, one address", so every one needs its own name or a
ruling that the PDB shares it. Route:
- inside a lane, the lane's unit kit gives each address its own name (the validator's ONE_ADDRESS check, section 5.2, stops new ones);
- parked D6 (1,462) gets one pilot (section 9);
- X3 lines on agreed records are few (53). The coordinator rules on each: a name the PDB shares goes to `SHARED_PDB.tsv`, any other
  gets a respell in the unit's lane.

## 1. Lanes

| Lane | Who | Families that define the lane (`LANES.tsv`) | Records |
|---|---|---|---:|
| **A** | Claude agent A (identity) | E1 500, E3 443, F1 385, C7 283, B6a 162, A1 93, B2 67, E2 52, A2 25; moved in with their units: 523 | **2,533** |
| **B** | Claude agent B (STLport) | C6 2,168, D5b 862, C5 568, D5 560, D7 376, B8 141; moved in: 247 | **4,922** |
| **C** | Claude agent C (respell and data) | B5 429, B6d 406, B6b 404, D1 397, C3 343, B4 285, B3 282, B7 264, B6c 222, D3 188, C1 183, B1 21, D10 20, B9 12; moved in: 527 | **3,983** |
| **CODEX** | Codex (pulls `FullDecomp`, never pushes) | C8 1,054, D8 880, D12 695, C10 618, C9 364, D13 286, D9 257, C11 220, D2 151, C2 126, C4 93, D11 83; moved in: 24 | **4,851** |
| parked | nobody yet (section 9) | D6 1,462, D4 542, R0 55, U0 12 | 2,071 |
| | | **open plus hinted unverified** | **18,360** |
| TRUTH | coordinator | section 0.2 | 4,572 lines |

Open records only (without the hinted unverified ones): A 2,144, B 4,914, C 3,909, CODEX 4,846, parked 2,071 = 17,884.

### 1.1 Owner units: one unit, one lane

- A record's **owner unit** is its engine class (a class with `rebuild/include/engine/<Class>.h`) or its specific group (a template
  family or a shared-body group from the plan3 grouping). Classes and groups that share a record are joined into one component.
- **A whole component is in one lane.** The generator sends it to the lane holding most of it (a Claude lane wins a tie).
  `ASSIGN_SUMMARY.json` must show `split_groups`, `split_classes` and `split_components` all 0. They are 0 now.
- This is why each lane's folder holds a few files of families that are not its own ("moved in" above). They are the lane's work.
- **Review finding:** the first regroup reported 0 split units but left 26 groups (549 records) in two lanes, because its class pass undid
  its group pass. The generator now joins groups and classes with union-find. 1,321 records changed lane against the family table.
- `OWNER_UNITS.tsv` lists 5,003 units with their lane and record count. The unit's lane holds the claim on the unit's shared header and
  on its names. Another lane that needs a name from that unit asks the coordinator; it does not respell it.
- **Why units and not "class by class" as the main order** (owner idea 2): only 1,861 of the 17,884 open records belong to an engine
  class with a header, in 677 classes, and only 28 classes have 10 or more records. The large units are template families and shared
  bodies (B: 55 units of 10 or more records hold 2,458 records; the largest is 279). So class by class is the ownership rule and the
  rule for phase P, and the order inside a lane is records per decision (section 8).

### 1.2 Why Codex gets its families
- **Bulk best-guess naming** is the route PLAN4 never piloted, and it is the work Codex did at scale in pass 33 (1,351 respell units,
  905 rows landed, 653 tracker moves in one day of landing).
- **The evidence is in the repo, the exe and public SDKs.** The TPI extracts and the census cache stay with Claude.
- **Rows:** 3,368 landed rows are touched only by Codex's records and are reserved for it (`RESERVED.tsv`, kind `row`). 1,007 rows are
  shared between Codex and a Claude lane. 36 shared headers are Codex's alone (kind `header`).

### 1.3 Shared rows between any two lanes
`SHARED_ROWS.tsv` now lists **every** landed row that two or more lanes touch, with the lanes in column `lanes`: 2,052 rows, of which
1,007 involve Codex and 1,045 are shared only among Claude lanes (B,C 410; A,C 409; A,B 174; A,B,C 52). The earlier file left the
Claude-only ones out. The rule is the same for everyone: before staging a shared row, check the pending kits and the pending decisions
(section 5.2); the first landed edit wins.

## 2. Two work queues, one landing path

1. **Codex works from `FullDecomp` and never pushes** (owner). It pulls `FullDecomp` and works in its own checkout. It returns
   **kit folders** in the PLAN4 kit format (`pending/2026-12-17_codex_plan5/<KIT>/`) as a zip that the owner hands to the coordinator.
   Each kit records its base commit; `FILES.tsv` gives every staged file's `head_sha1`.
2. **The coordinator lands Codex kits through the same gate** as the Claude kits (`landq2.sh` -> `land_followon.sh` -> kit
   `land_check.sh`). Codex kits get their own queue lines (`KIT_DIR=rebuild/candidates/manual/pending/2026-12-17_codex_plan5`,
   tag `cx`). They are interleaved with agent kits, Codex kits first when both wait. Landing stays serial because there is one checkout
   and one set of global tables.
3. **Feedback:** the coordinator writes one line per Codex kit to `plan5/codex/FEEDBACK.tsv` on FullDecomp: kit, landed commit or
   `held`, the failing gate step, the log line. Codex reads it after each pull and rebuilds a held kit on the current tip, or drops it
   with a reason.
4. **Staleness:** a kit whose `head_sha1` no longer matches at landing (because another kit landed on the same file first) is held
   with `stale` in FEEDBACK.tsv. Codex rebuilds it on the new tip. The coordinator never rebases Codex's edits by hand.
   **New:** a kit held `stale` twice is not rebuilt a third time. Codex returns it as decisions only (section 5.3).
5. **Reservation:**
   - Claude agents never stage a row, header or address in `RESERVED.tsv`; they list it LEFT.
   - Nobody stages an address in another lane's `assign/` lists.
   - A `SHARED_ROWS.tsv` row is staged only after checking the pending kits on `FullDecomp` and the pending decisions.
6. **Global tables** (`reloc_bindings.tsv`, `self_symbols.tsv`, `descriptive_names.tsv`, the catalog, `T3_PORT_QUEUE.tsv`, labels)
   change only through kit files (TABLE_CHANGES, SELF_SYMBOLS, DESCRIPTIVE, LABELS, T3_ADD), which the gate applies. Nobody hand-edits them.
7. **Shared headers outside `RESERVED.tsv`:** the header of an engine class belongs to the lane that owns the class unit
   (`OWNER_UNITS.tsv`). Any other lane may only add a guarded add-only opt-in (`FABLE_RETAIL_<CLASS>_<WHAT>`, default off), every other
   includer's preprocessed text must stay unchanged, and the claim goes into `COORDINATION_CLAIMS.tsv`. Codex lists such headers in its
   kit README under "Header claims". **One header kit per class at a time:** a second kit on the same header waits for the first to land.

The review found no problem in this landing path. Points 4 and 7 are tightened; the rest is unchanged.

## 3. The TRUTH lane (coordinator)

- The coordinator runs section 0.2 itself, **early**: X4, X5, X6, X2 and X8a first. They are table-only, they cost no compile, and they
  remove false signals before the agents read the tracker (64 stand-ins that are really splits, 44 multi-target symbols).
- Then X1 and X7, per class, as table-only kits. A line that turns out to need a source edit goes to the unit's lane as a reopened record.
- X8b (361) is sorted by unit and handed to the owning lanes with their next brief; lines with no unit stay with the coordinator.
- F2d (2,342) is the largest TRUTH item and is real evidence work. It rides with the lanes' unit kits where a unit exists: a rider
  is a line in the kit's DESCRIPTIVE.tsv only. It changes no name, so it is not a DECISIONS.tsv line and the LANE check does not see it. What is left
  after the lanes' first full round is worked by the coordinator in batches by class. It is last in order, because a basis line changes
  no code and blocks nobody.
- Every TRUTH kit goes through the gate like any other kit. TRUTH never edits a row source.
- After each census delta the coordinator regenerates `naming/status/` and reruns `plan5_assign.py`. A record that left the open set
  drops out of its lane file; nothing else moves, because units keep their lane (the generator is deterministic for a fixed census).

## 4. Rules for names (unchanged, with one clarification)

- CLAUDE.md and EXTRA_RULES bind: exact PDB spelling; one address, one name; a one-PDB name is used as proven with no descriptive line;
  a best-guess name takes one `descriptive_names.tsv` line with its basis; no placeholder in landed code.
- **No prefix or casing rule.** The owner's style-guide idea (`m_` for members, `p` for pointers, `g_` for globals, camelCase locals)
  is **rejected for retail names**: it contradicts the exact-PDB-spelling rule. In `struct_layouts_egor.tsv` the members of `C*` classes
  are `m_*` 131 times, upper-case-start 27,205 times and other 90,295 times. Retail is not Hungarian and has no one prefix style.
- **The part of a style guide that does apply:** a best-guess name follows the PDB-named siblings of its own class and module (same
  verb forms, same casing, same member style as that class's PDB layout). That is already the rule; `decisions_check.py` cannot test
  style, so the basis line must name the sibling it copies (`style:<Class>::<Sibling>`).
- **No new placeholder convention.** The idea's `Unk_0x14` / `sub_008508b0` / `field_0x18` placeholders are **rejected**: CLAUDE.md bans
  placeholders in landed code, and the matching pass they are meant for is finished (58,523 of 58,625 catalog rows are landed). What is
  left is exactly the removal of the placeholders that pass left behind.

## 5. Source of truth, decisions and the applier (owner idea 1 and the SSOT note)

### 5.1 Single source of truth: adopt as a generated export, reject as a new hand-kept file
- **The address-keyed source of truth exists.** `rebuild/oracles/self_symbols.tsv` (the name each landed row defines),
  `reloc_bindings.tsv` (the name every caller binds at each address), `descriptive_names.tsv` (the basis of each best-guess name), the
  catalog, and the PDB-generated `rebuild/include/engine/<Class>.h`. They change only through the gate. A hand-kept `symbols.json` would
  be a fifth copy that can drift, so it is **rejected**.
- **Adopted: one generated export**, `naming/status/NAMES.tsv` (address, canonical mangled spelling, demangled name, status, PDB sets,
  basis). It is the tracker's record dump in a stable form, written by `naming_status.py` with the other status files. Three uses:
  1. **Catalog and Ghidra sync** (X9 and the label drift line of 0.3): the catalog name and one labels file are generated from it and
     applied with the existing `apply_labels.py` / `LabelApply.java`. Nobody types a label again.
  2. **Context for agents and Codex:** a lane reads names from the export and its `assign/` files, never from prose or memory.
  3. **The audit pass** below.
- **When:** a `tools:` item for the coordinator, **after launch** (nothing in the lanes waits for it). It must be done before the first
  TRUTH X9 kit and before the final label sync.
- **Audit pass: adopted as a gate check, before launch.** `source_placeholders.py` already finds placeholder identifiers. The gate gets
  one step: a kit must not add a placeholder identifier that HEAD lacks in the files it stages (this is pass 33's largest refusal,
  STANDIN_TO_STANDIN 75, caught in seconds instead of at tracker time). The census gets the ledger as a column of its summary.
  A full "every identifier is traceable to the tables or the PDB" linter is phase P's tool (section 6), not a launch item.
- **Per-address context packs: adopted in a small form, after launch.** The `assign/` files already carry each address's spellings,
  binder rows, target and T3 note. What they lack for best-guess naming is the class's PDB-named siblings (the "class residual": PDB
  method names of the class that no landed address binds yet, which are the first candidates for an unnamed member). The coordinator
  generates `plan5/packs/<unit>.tsv` for the units of 10 or more records first (143 units) from the committed PDB name files. Codex needs
  them for its vftable and game-tail families, not for libpk and audio, so its first package does not wait.
- **Two-pass workflow (match first, name second): already the state.** Pass 1 is finished. PLAN5 is pass 2.

### 5.2 Decisions ledger and validator: adopt
- **A decision** is one line: `address  new_symbol  basis  evidence  lane`. Every kit carries its decisions as `DECISIONS.tsv`, written
  **before** the lane edits a row.
- **The pending ledger** is the DECISIONS files of all kits that are queued or returned and not yet landed. `decisions_check.py
  --pending` reads it straight from FullDecomp: every `DECISIONS.tsv` in a kit folder under `pending/2026-12-15_plan3/` or
  `pending/2026-12-17_codex_plan5/` whose kit has no landing batch yet, plus `plan5/decisions/<KIT>.tsv` (where the coordinator puts the
  decisions of a Codex decisions-only return, `CXD_` kits, until a Claude lane applies them). Nothing has to be copied at queue time.
- **`plan5/tools/decisions_check.py`** checks a DECISIONS file against the committed tables and the pending ledger. It needs no
  compiler, so Codex can run it too. Checks: LANE (the address is the lane's), STANDIN (the tracker's own stand-in pattern), ONE_ADDRESS
  (the name is not bound or decided at another address), TWO_NAMES (one address, two decisions), BASIS (a name in no PDB set has a
  concrete basis; a PDB name carries none), COVERAGE (with `--rows`: every landed row that binds the address is in the kit).
- **What it is measured against:** pass 33's 449 refused units. The checks address STANDIN_TO_STANDIN (75), NEW_SPLIT from a missed
  binder (39, by COVERAGE) and missing basis (22): **up to** 136 of 449 could have been refused before any build. This is not yet
  measured; the coordinator measures it on Codex's first package (FAIL lines against gate refusals).
  The rest (gained NEQ copies about 50, changed bytes 21, vtgate 8) need the compile and stay with the gate.
- **Tested so far:** landed kits P4A_R11B1 (31 names) and P4B_STL1 / STL2 (std names with basis `std`) pass every check except LANE
  (their addresses are closed now); built-to-fail lines fail as intended. It has not yet run on a live kit.
- **Pilots and parked addresses:** an A / B / C / CODEX file wins over `parked` and `truth` in the LANE check. When a pilot of
  section 9 starts, the coordinator writes its address list as `assign/<lane>/PILOT_<family>.tsv`; until then a parked address fails.
- **Rule:** a lane runs the validator before it edits; the coordinator runs it again when it queues the kit. A failing line is fixed
  or left out. It is a pre-check; the gate stays the only proof.

### 5.3 Decisions-only delivery from Codex: adopt for shared rows that are busy, not as the default
- Codex still returns full kits for its 3,368 reserved rows. Its toolchain proves them, and that is where its volume is.
- For a unit that touches a **shared row held by a pending Claude kit**, or a kit that was held `stale` twice, Codex returns the
  DECISIONS.tsv with its evidence and no `stage/`. The coordinator gives it to the Claude lane named in `SHARED_ROWS.tsv`, which applies
  it with the applier and `respell_batch.py` on the current tip. This removes the stale-rebuild loop for the 1,007 shared rows.
- Not the default, because applying costs Claude gate time, and Codex's own proof is what made 67 % of pass 33 land.

### 5.4 Deterministic applier: adopt for unique tokens now; clang-rename as a measured pilot only
- **What exists:** `respell_batch.py` already makes the letters-only edits itself (`--auto`) and proves every edited row
  (objeq_rename, or leafeq for a self respell whose class model changes). No agent hand-proves a rename.
- **What is new and adopted:** the token rename itself. Most placeholder identifiers are unique tokens by construction, because they
  contain the address (`CVar_0040abcd`, `CObject_...`, `g_Unproven..._013D2E38`). For those, a whole-word replace over the files that
  contain the token is exact and needs no AST. The applier is `plan5/tools/apply_tokens.py` (built 2026-12-17): a map of
  `old_token new_token` in, whole-word edits in the worktree out (code only; `//` history notes are kept), then `respell_batch.py build`
  proves each row. It refuses an old token with no address in it (UNIQUE), a new token that already exists (COLLIDE) or is itself a
  placeholder (STANDIN), chained renames, and absent tokens; on any refusal it writes nothing. The agent decides names; the script renames.
- **Where an AST is needed:** names that are not unique tokens (`T`, `Host`, `field_10`, a member name reused across classes). These
  are row-local in most rows (each of the about 58k rows is its own TU with its own models), so the scope is one file.
  **Pilot:** clang-rename (clang 18.1.3 is installed) on 40 such rows of one unit, in MSVC-compatibility mode. Measure the parse rate
  of the rows, and the share of the unit's edits it makes with no hand edit. **Threshold:** parse rate under 90 %, or rename share
  under 70 %, and the pilot is dropped with one FINDINGS line. Lane C runs it after its tools round.
  **Result (2026-12-17, agent C): dropped.** Parse 73/78 TUs (94 %), rename share 26/39 rows (67 %); every clang edit equalled a
  whole-word code-only replace. Non-unique renames use `apply_tokens.py --allow-short --files` (FINDINGS_LOG 2026-12-17).
- **What an applier cannot do:** access, virtual and signature respells (`QAE` to `UAE`, a changed parameter type) change the code the
  compiler emits. They are not renames. They stay agent work with a proof per row.
- **LSP / clangd across the tree: rejected.** There is no single compilation database: rows are independent VC7.1-dialect TUs with
  per-row flags and local models of the same class, so a tree-wide semantic rename has nothing sound to resolve against.
- **Locked headers: already so.** `rebuild/include/engine/<Class>.h` is generated from the PDB; the gate's header steps (1e, 4b)
  reject a local model where a shared header exists and re-prove every includer of a changed header.
- **Sync back to Ghidra: already so**, through `ghidra_out/labels_*.tsv` and `LabelApply.java`. Section 5.1 makes the labels file
  generated instead of typed.

## 6. Phase P: source identifiers, class by class (owner idea 2)

- **What:** the 751 untracked placeholder identifiers of section 0.3, the header member check, and whatever tracked identifiers a
  unit's record kits left in comments or local models.
- **When:** per unit, right after the unit's tracker records close, by the same lane, while the unit is still in the agent's context.
  A unit with no open records (178 files have only untracked placeholders) is assigned by the coordinator from `SOURCE_PLACEHOLDERS.tsv`
  once the lanes' first round is done.
- **How:** one P kit per class or unit.
  - Members: a `field_<offset>` in a class with a PDB layout is renamed to the PDB member at that offset
    (`ghidra_out/struct_layouts_egor.tsv`), by script. A class with no PDB layout gets best-guess member names with descriptive lines,
    or keeps its model local and is listed.
  - Types and slots (`CUnprovenSlot_*`, `CObject_*`): the applier of 5.4.
  - Proof: the row's object equals HEAD's under an empty rename map (the identifiers reach no symbol), every includer of a changed
    header re-proves.
- **Exit:** `source_placeholders.py` shows 0 untracked identifiers in the unit's files, and `SOURCE_PLACEHOLDERS.tsv` is regenerated.
- A P kit moves no tracker record, so the "under five moves" rule does not apply to it. Its size rule is one unit per kit.

## 7. The sweep hazard

- A byte-neutral edit still changes a file's sha1. That makes every pending kit that stages the file stale (`head_sha1`), and it
  empties the census cache line of every row that includes it.
- So: **one kit per class or header at a time** (section 2, point 7); phase P kits are small and per unit; no tree-wide sweep while
  kits are pending.
- The comment sweep (stale `sub_<addr>` comments, about 1,600 files) runs **once, at the end, with the queue empty and no Codex
  package outstanding**, as one coordinator kit, followed by one full census.
- A shared-header change is followed by a census delta before the next kit on an includer is built.

## 8. Capacity and order

### 8.1 Capacity (the container has 4 cores)
- **Gate time, measured** (31 landed kits): minutes = 6.1 + 0.072 x rows, about 4.3 s a row. A 60-row kit takes about 10.5 minutes; a
  header kit with 300 includers about 28.
- **Landing is serial.** At about 10 minutes a kit the queue lands at most about 140 kits in 24 hours with nothing else running. With
  census deltas and agent gates sharing the cores, plan on **about 40 kits a day**.
- **Production:** PLAN4 landed 40 kits from two agents in about a day and a half; three agents can fill most of the queue alone.
  Codex's 4,851 records at 20 to 60 records a kit would be 80 to 240 kits, which is 2 to 6 days of the whole queue.
- **Kit size is a trade, and the coordinator's choice:** a kit lands whole or is held, so a small kit loses less when one row fails,
  and a large kit costs fewer queue slots. Start Codex at 20 to 60 records as in pass 33. If its first package lands at 80 % or more
  of its kits, raise reserved-row kits to 40 to 80 records (one unit, up to about 100 rows); keep shared-row kits small.
- **Claude:** at most **two agent gates at once**. Every agent gate and tools replay runs under `$S/gate_slot.sh` (two flock slots).
- **Census delta** after every 6 Claude landings, after any shared-header change, and after each landed Codex package.
- **Agents:** three, model opus, effort medium (owner). Briefs `AGENT_A_BRIEF.md`, `AGENT_B_BRIEF.md`, `AGENT_C_BRIEF.md`.

### 8.2 Order
General rule inside a lane: resume queues first, then **units by records per decision**, largest first (`OWNER_UNITS.tsv` filtered to
the lane). One decision that names a template family or a class closes many records; a single-record unit comes last.

**Built before launch (2026-12-17, commit 59b96f14a7):** the gate's no-new-placeholder step (`coordinator/kit/placeholder_gate.py`,
land_check after the include graph; six landed kits replay with 0 new identifiers), the token applier (`tools/apply_tokens.py`) and the
pending ledger (`decisions_check.py --pending`).
**First coordinator items after launch** (table-only, while the agents work their resume queues): TRUTH X4, X5, X6, X2, X8a.

**Codex** (details in `codex/START_HERE.md`):
1. D8 and D9 (libpk / audio stand-ins, nearly all reserved rows), then C9 and C8. Start with the largest units (`PKCTRList<>` 149).
2. C2 and D2 (vftables, class first).
3. D12, D13, C11, C10, D11, C4 (game tail), and the 24 records of other families that sit in its folder with their units.

**Agent A:**
1. Round-15 queue from `plan4_lane/p4a/PAUSE_STATE.md` (0x007F77C0; 0x008CFF60; 0x00857F30 with binder 0x0066A690; 0x006AF700 after
   a claim ruling; the 0x00B21630 kit, then 0x00B06060; 0x008ED2B0 with the granted CTCContainer.h claim).
2. Rerun r12 pass_kinds at the current tip, then the R11b letter and signature rows.
3. The large units first (`Transfer<>()` 103, `CPersistTraits<>` 79), then E1 (500), E3 (443), F1 (385) and C7 (283) with TPI
   witnesses, and the B2 / B6a signature batches (229).

**Agent B:**
1. Round-13 queue from `plan4_lane/p4b/PAUSE_STATE.md` (0x005B3167 with 0x01229B40; the 0x00ACA830 / 0x00AD6740 pair; the 0x00A609C0
   model; the `_M_create_node` route; the 0x006F5C10 truth fix; the C6 leftovers).
2. The counted-pointer units (`?Reset@AutoTinyCountedHandle` 279, `?Release@CIVCP` 157; D5 560 in all: it unblocks agent A's
   0x0054E4F0), then C6 by container class, largest unit first (2,168), with one shared model per kit.
3. D5b (862), C5 (568), D7 (376), B8 (141).

**Agent C** (new lane):
1. **Tools first (one round):** replay landed kit P4B_R7FIX (a `--headers` kit) through the patched `respell_batch.py` (46a7df2bfa);
   its kit files must reproduce, or any difference must be explained. Then the clang-rename pilot of 5.4.
2. Data and initializer pairs: C3 / D3 data lines first (531), then the `_$E` / atexit rows that close through them (C1 / D1, 580),
   and B7 (264). Route: P4B_EP1..EP9.
3. Header rounds by unit, largest first (`CDefinitionManager` 69), one header per kit: B3 / B4 / B6b / B6c (1,193), then B5 / B6d (835).

**Phase P** follows each unit (section 6). **The comment sweep and the final label sync** come last (sections 7 and 5.1).

## 9. Parked families: each has a pilot or a stated end

| Family | Records | Route | Threshold |
|---|---:|---|---|
| D6 shared stand-in names | 1,462 | The same problem as X3 (0.4). Pilot: one kit of about 40 addresses from the largest shared-name group, each address given its own name (PDB where a hint exists, else best-guess with a basis). Run by Codex after its first vftable package, because it is class-first best-guess work. | 20 or more moves from the pilot kit: D6 joins the CODEX lane by unit. Fewer: one T3 family line, and the family is reported to the owner as outside PLAN5. |
| D4 shared deleting destructors | 542 | 7 have an RTTI owner (PLAN4 ruling); the coordinator lists them in `assign/a/PILOT_D4.tsv` and they go to agent A with its E1 rows. The other 535 share one body among classes; pilot by agent A after its E1 units: 40 rows through the E1 thin-row emitter route. | 15 or more moves: joins lane A. Fewer: one T3 family line, reported as outside PLAN5. |
| R0 not in the census partition | 55 | Coordinator: rerun the partition at the next census; each record gets a family or a reason. | none: a TRUTH item |
| U0 unmeasured | 12 | Coordinator: give the row a readable `// Leaf:` line, or record why it has none. | none: a TRUTH item |

Parked records are re-measured after the first census of PLAN5.

## 10. Estimates (from measured rates; replace after the first round of each lane)

| Lane | Measured basis | Expected |
|---|---|---|
| Codex | pass 33 naming: 67 % of units landed; 653 moves on the landing day. With the validator, about a third of the refusals are caught before building. | about 3,000 to 3,500 of its 4,851 records in its first two passes, about 1 to 2 weeks |
| Claude, three agents | PLAN4: about 37 moves an hour for two agents early, about 17 late. Kit yields: EP1 177, EP3 63, EP7 51; STL1 28, STL3 19, STL4 18, STL2 12, R7FIX2 10. | about 25 to 40 moves an hour for three, about 300 to 500 a day; the queue caps near 40 kits a day |
| TRUTH | table-only kits, no compile | X2 to X9 except X8b within the first week; X8b with the lanes; F2d last |
| Everything open | 17,884 records | about **3 to 5 weeks** with both sides running. The parked 2,071 and phase P are not in this figure. |

The STLport kits moved 10 to 28 records each, which is the weakest measured yield and B's lane is the largest. If B's first three unit
kits stay under 30 moves, the coordinator reports it and the owner decides whether B's large units go to a different route.

## 11. Stop rules

- **Budget:** one build round per row or unit. A failure gets a T3_ADD line plus a FINDINGS note, then move on.
- **Kit size:** a kit under five moves is not built alone (phase P and TRUTH kits excepted).
- **Pilots:** a new route starts with a pilot kit of about 40 rows. Below its threshold, park the family with one T3 family line.
- **Validator:** a decision that fails `decisions_check.py` is not built.
- **Refused before:** a rename listed in `NOT_APPLIED_DISPOSITION.tsv` is not sent again unchanged.
- **Stale:** a Codex kit held `stale` twice comes back as decisions only.
- **Codex** applies the same budget to its own kits (`codex/RULES.md`).

## 12. Owner decisions (answered 2026-12-17)

1. **Source file names:** keep ruling NAME-R1. Source files are never renamed; the name inside the file is what counts.
2. **Local variable and parameter names:** outside the naming work. They change no retail byte or symbol.
3. **Parked D6 and D4:** if a pilot fails, the family is closed as documented stand-ins, each with a basis note. No new route is funded.
4. **Style guide:** no prefix or casing rule. Exact PDB spelling everywhere; a best-guess name copies the PDB naming of its class's
   sibling members (section 4).
