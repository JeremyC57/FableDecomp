# Naming-queue plan: the whole queue, to the end (2026-11-29)

Owner request (2026-11-29): "have the advisor make a full comprehensive plan for the naming queue", then "a plan for all the work in the
queue, not just the next couple steps".
- **Authorship:** the advisor's plan (framed as an expert game reverse engineer), written up by the coordinator.
- **Counts:** the tracker after landing nf497 (`453dafb731`, `rebuild/candidates/manual/naming/status/SUMMARY.md`).
- **Estimates:** package sizes marked ~ are estimates by subtraction from the largest class groups. NF498's `FAMILIES.tsv` (Phase 0)
  replaces each one with a measured count.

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

## 3. Work packages (they partition the open set)

| # | Package | Open | End | Route | Needs first |
|---|---|---:|---|---|---|
| 1 | Letter-only selfs (T2); rows with no Leaf line | 27 + 102 | 1 | one scripted pass | nothing |
| 2 | Caller respells (T1) | 1,702 | 1 | binder generator, by class | NF498's blocker histogram |
| 3 | Unit respells (split_fixable, T3) | ~2,550 | 1 | unit_fix waves, losers first | copies ported (header lane) |
| 4 | Shared-name groups (485 addresses from 0x01219E90; 227; 132) | ~840 | 1 | one generator per group | what each name is (NF498) |
| 5 | CCountedPointer instances | ~680 | 1 | generated respell | the pointee type per instance |
| 6 | STL instances and helpers (vector, _Rb_tree, list, std algorithms) | ~1,400 | 1 (agree_std) | name derived from the element type | a proof rule for the element type |
| 7 | Invented templates (AutoTinyCountedHandle, CIVCP, PKCTRList, List, Slot, CVectorMap, CRetailTreeIterator) | ~880 | 1 or 2 | one identity each, then generate | two sources per template |
| 8 | RTTI emission (rtti_identified) and conflicts | 2,400 | 1 | inherited slot, one vftable per unit; R496-3 for no-RTTI script tables | regenerated rtti-vtables.tsv; polymorphic class headers |
| 9 | Placeholder `T` and classless | ~4,300 | 1, else 2 | PDB object order and size (the R497-1 method); else unify | FAMILIES.tsv |
| 10 | Small-class tail | ~6,700 | 1 | scripted port of each row's local model onto its header class | header coverage per class |
| 11 | Class rulings: split_pdb_multi, wchar_t | 43 + ~89 | 1 | one policy (folded identical bodies?); one `/Zc:wchar_t` wave | the folded-body check; a full-catalog run |
| 12 | Unverified | 4,029 | 1 or 2 | triage, then respell or register | NF498's triage |
| 13 | libpk / GameCODA | unknown | 2 | match every CODAApi.lib member by order and size | nothing |

**T3 queue.**
- Each of its 3,942 lines ends closed, or tagged with the number of the package that answers it.
- NF498's `T3_AUDIT.tsv` closes the stale lines first.

**Where the current holds go.**
- To package 13: the libpk losers (R494-1) and the SalFrame `sal_round` unit (`pending/2026-11-29_nf497_handback/SAL_ROUND.md`).
- To package 8: nf497 b4 and the 35 no-RTTI script rows (R496-3 / R497-2).
- To package 9: 0x007EA290 IsZTargetable and 0x00919A30 BoughtSomething.
- To the header lane (HP4): the bgtree_private unit (0x00BF8810 has never matched), the friend units, CVolume.h, and the whole-set
  duplicates.

**Outside this plan:** the 28 Codex pass 31 rows still reserved. They need byte-matching work, not naming (section 7).

## 4. Phases

| Phase | What | Exit test |
|---|---|---|
| 0 | **Measure** (NF498): FAMILIES.tsv, the regenerated RTTI table, the T1 blocker histogram, the unverified triage, the T3 audit, the shared names, the multi-PDB check | every package has a measured count |
| 1 | **Tooling**, before any wave: one landing wrapper (locks, claims, tests, T3 snapshot / restore, records, table rewitness, tracker compare); a shared symbol cache refreshed at each landing; generators for packages 2, 4, 5-6 and 10, built by extending `retype_landed.py`, `flatten_pilot.py` and `unit_fix.py` | each generator lands a 50-row pilot with no hand edits |
| 2 | **Cheap closes:** packages 1, 2, 11 (the multi-PDB policy) and 12, and the stale T3 lines | T1 and T2 at 0; unverified triaged |
| 3 | **Head families:** packages 4, 5, 6 and 7 | each family at 0 or in state 2 |
| 4 | **Header-gated:** packages 8 and 10, with 3 alongside | rtti_identified and the tail burn down every pass |
| 5 | **Residue:** package 9 | every address in state 1, 2 or 3 |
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
2. Polymorphic class headers, which gate packages 8 and 10. ROADMAP (b) counts 1,165 files that model polymorphic bases locally.
3. The per-family headers each Phase 3 / 4 family asks for.

**Naming lane:** Phases 0 to 6 in order, one pass at a time. After NF498 come:
1. the three owner ctor retypes;
2. the nameable OWNERS35 owners;
3. nf497 b4 and the 35 rows, by the slot rule (R497-2);
4. the SalFrame unit;
5. stream A, from NF498's `T1_READY.tsv`.

**Every brief:**
- the scripted route first;
- a target of 50 rows per batch;
- the hardest item first;
- no hand-back clause after the easy part.

## 6. Stop rules and budget
- **Generators:** if a generator is still under 200 addresses per pass by its second pass, its family drops to state 2 (by unifying).
- **Research:** one research pass per address. With no second source, the name is registered.
- **Hand units:** only when one unblocks 25 or more addresses, or a Codex row.
- **Budget (estimate):** on the order of 200 agent passes at these targets; 270 or more at today's rate.
- **Burn-down:** at every landing, record each package's burn-down from `naming/status/HISTORY.tsv` in the table below. Re-rank the
  packages every four passes.

| Pass | Agent | Package | Addresses closed | Note |
|---|---|---|---:|---|
| 2026-11-29 | NF494 | 3 | 3 | + Codex 0x00A19430 |
| 2026-11-29 | NF495 | 3 / 1 | 6 | 23 rows |
| 2026-11-29 | NF496 | 3 / 13 | 5 | 6 rows |
| 2026-11-29 | HP1 / HP2 | header lane | 4 / 3 | 26 + 13 rows, 14 Codex rows |
| 2026-11-29 | HP3 | header lane | 8 | 16 rows |
| 2026-11-29 | NF497 | 3 / 8 | 5 | 8 rows; R496-3 pilot held |

## 7. Outside the plan: the 28 Codex pass 31 rows still reserved
They are listed in `pending/2026-11-28_codex_pass31/RESERVED.tsv`, each with its gate:

0x00BD3070, 0x00500540, 0x00509A20, 0x00590F0B, 0x0099F570, 0x0099F600, 0x00DAADD0, 0x00DC93F0, 0x00DF5000, 0x00E20600, 0x00E93EB0,
0x00EF9280, 0x00F1EED0, 0x0078FD60, 0x00795300, 0x00C0B570, 0x00723E50, 0x00EE91E0, 0x005AC10E, 0x00502E90, 0x0087CFE0, 0x005F59C7,
0x00879900, 0x00A2F740, 0x00BAA870, 0x009A2000, 0x00C461E0, 0x00C72200.

## 8. Coordinator rules this plan relies on
- **Claim lines** are written without `0x` addresses, because land_scripted holds every address an open claim names.
- **Table lines:** land_scripted applies only TABLE_CHANGES.
  - A unit that respells its own binder needs that binder's table lines rewitnessed by hand (GOTCHAS 2026-11-29).
  - A batch's own hand table lines may surface splits on purpose (R495-2).
- **Scripts:** the coordinator scripts are in `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/` (apply_records.py, trkcmp.py,
  cut_oracle.py).
