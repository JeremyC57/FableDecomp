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
  and 7 by calling convention (respells); 47 are wchar_t (the Phase 6 wave); 79 match the SDK (registered, R498-6); 56 are stand-ins the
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

## 4. Phases

| Phase | What | Exit test |
|---|---|---|
| 0 | **Measure** (NF498, done): FAMILIES.tsv, the full RTTI slot list, the T1 blocker histogram, the unverified triage, the T3 audit, the shared names, the multi-PDB check | every package has a measured count (done) |
| 1 | **Tooling**, before any wave: one landing wrapper (locks, claims, tests, T3 snapshot / restore, records, table rewitness, tracker compare); a shared symbol cache refreshed at each landing; generators for packages 1, 3, 4-5 and 9 (the member-rename generator first, NF499), built by extending `retype_landed.py`, `flatten_pilot.py` and `unit_fix.py` | each generator lands a 50-row pilot with no hand edits |
| 2 | **Cheap closes:** the tracker rules (R498-2, -3, -4, -9), the T1-ready 60 and A2's 2, the 1,244 member renames (package 9), the 508 RTTI member renames (package 3), the unverified letter respells, package 11, and the stale T3 lines | every ready row landed or held with a reason; the stale lines closed |
| 3 | **Template families:** packages 4, 5, 6 and 7 (identity rules first) | each family at 0 or in state 2 |
| 4 | **Header-gated:** the class moves of packages 3 and 9 (755) and the 917 deleting destructors, once the vftable-unit ruling is made | rtti_identified burns down every pass |
| 5 | **Identity residue:** packages 8, 10 and 12 | every address in state 1, 2 or 3 |
| 6 | **Global:** the wchar_t wave, then libpk, then a full-catalog regrade, link and tracker run. The wchar_t wave is gated on a full-catalog run in which the bytes stay equal and symbols differ only `G` -> `_W` | the queue closed |

## 5. Lanes (two agents at a time)

**Header lane, in this standing order:**
1. HP4's booked items:
   - 0x00BF8810;
   - 0x0042D9E0 and the whole-set duplicates;
   - CVolume.h / CSurface;
   - the friend units;
   - 0x004FE2A0;
   - NF491's header-edit lines.
2. The made-up-class rows of packages 3 and 9: 877 addresses over 445 classes (HP5's CLASS_TABLE), under two per class. This is row
   regeneration by generator wherever the class's header already declares the member (HP5 closed 22 CScriptThing slots that way),
   not header work (RHP5-7). ROADMAP (b) counts 1,165 files that model polymorphic bases locally.
3. The per-family headers each Phase 3 / 4 family asks for.

**Naming lane:** Phases 0 to 6 in order, one pass at a time.
- Done: NF499 built gen499 and landed 42 (9 T1 binders, 33 alloc rows).
- Now: NF500, the deleting-destructor units (R499-6: 3 classes, then 101 by generator), the 30 held alloc rows, the flatten order gate, and a pre-screen of the 508 RTTI renames.
- Next: the scope route (R499-5); the unverified letter respells; package 11.
- The small hand units (owner ctor retypes, OWNERS35, nf497 b4, the SalFrame unit) fall under the 25-address rule. They run only
  where they unblock a family.

**Every brief:**
- the scripted route first;
- a target of 50 rows per batch;
- the hardest item first;
- no hand-back clause after the easy part.

## 6. Stop rules and budget
- **Generators:** if a generator is still under 200 addresses per pass by its second pass, its family drops to state 2 (by unifying).
- **Research:** one research pass per address. With no second source, the name is registered.
- **Hand units:** only when one unblocks 25 or more addresses, or a Codex row.
- **Budget (measured, re-ranked 2026-11-29 after HP6):**
  - **Generators:** four are measured, and none passed 5%: gen499 63 of 1,244, vtunit 4 of ~104, stream B 0 of 275, made-up-class
    15 of 855.
  - **Naming passes:** two closed 42 + 34, about 38 a pass.
  - **Where most of today's yield came from:** tracker rules that needed no row edit (R498: about 150; R500-4: 46) and HP5's
    regeneration onto a header that already declared the slot (22).
  - **Pass count:** not published. Nothing measured supports a pass count for the open queue until the local-model ports are
    measured (HP7).
- **The common blocker:** the generators' hold reasons point at rows that model a class locally instead of including its shared header:
  - NF499: retype, no route, 226;
  - NF500: base-clause / vptr declines, 144;
  - HP6: 258 local models, 204 missing declarations.
  So the header lane's standing order is now **scripted local-model ports** (retype_landed.py onto the class header; add-only
  declarations generated from the PDB with gen_class_headers.py). The naming generators are rerun after each port wave.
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
