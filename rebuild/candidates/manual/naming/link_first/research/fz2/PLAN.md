# FZ2: the fastest automatic route for the link-breaking naming work (2026-12-21)

Nothing landed, committed or edited in any worktree. Everything was built in a pinned scratch tree (`git archive a38d5a54ac`,
the refresh 37 sha, since deleted to get back above the 4 GB floor). Work files: `$S/fz2` (section 9).

## 1. Short answer

- **One new tool is worth building now: a template-instance generator.** It writes the self row as an explicit instantiation
  from a caller's own declarations. Measured on all 509 eligible rows: 424 (83 %) compile, grade MATCH / RELOCATION_MATCH and
  are bit-identical to the caller's copy. 97 are ready to kit in the landed hand-kit shape; 186 more need one ruling.
- **The generated-names lane stays the largest volume** (about 1,350 unclassified stand-ins, GEN3's work). No new tool needed.
  I did not pilot it; its numbers below are FZ1's and GEN3's.
- **A third lever needs an owner decision:** a self-only generated rename for 403 collision rows whose own label is a shared
  catalog label. It removes the collision at once and leaves the callers to the alias table (group 4). The tracker does not
  count it as fixed.
- **Caller-side tools are a dead end.** `brebind.py` ported 1 of 54 sampled binders (2 %). A plain token respell of the self
  passed 31 of 78 eligible rows, about 30 to 40 rows in all.
- **About 2,000 rows stay agent work.** Created names make them faster (no direction research), not automatic.
- Honest rate: about 900 to 1,250 tracker-fixed addresses in the next 24 h with today's rules, about 1,200 to 1,500 with the
  rulings in section 7, plus 403 link-fixed by the rename.

## 2. Where the count stands (refresh 37, a38d5a54ac)

Baseline 5,253 (groups 1-3, 12-19 b probe). Open now: **4,090** (this counts 36 `agree_unverified` addresses as fixed).

| status | group 1 | group 2 | group 3 | all |
|---|---:|---:|---:|---:|
| standin | 1,696 | 10 | 2 | 1,708 |
| split_unknown | 704 | 996 | 37 | 1,737 |
| split_fixable | 131 | 428 | 19 | 578 |
| split_pdb_multi, rtti | 50 | 17 | 0 | 67 |

- Stand-ins: 158 are in GEN_B03, 89 on AGENT_ROWS, 102 are held deleting destructors (class G), and **1,352 are unclassified**
  (vendor 706, B's band 328, game 318).
- Split rows are 57 % of what is left (2,335), and no tool covers them today.

## 3. The measurement that sizes everything: what each caller does with its spelling

I compiled the 2,277 split targets with 20 or fewer binders and all their binders (5,925 objects, 14 min at 2 workers,
52 MB) and read every object. For each binder: does it only reference the spelling, or emit its own copy, and is that copy
byte-identical to retail at the target address (relocations masked)? 2,235 targets analysed (58 have more than 20 binders,
42 have an anonymous-namespace self).

| bucket | what the binders do | targets | route |
|---|---|---:|---|
| PID | every emitted copy is pick-any and identical to retail at the target | 727 | generator (section 4) |
| U | reference only, no copy emitted | 716 | rename one side (section 5) |
| PDF | a pick-any copy that differs | 400 | agent (port, R4b) |
| SDF | a strong copy that differs | 302 | declaration edit, then it is a U row |
| SID | a strong copy identical to retail | 88 | declaration edit plus self respell |

- In PDF and SDF the copy almost always has another size (672 of 694), so it is a different body, not a flags artefact. Only
  104 sit in TUs with other flags.
- In U the binder's spelling is declared row-locally in nearly every case, and the self's label is shared with other addresses
  in 459 of the 507 group-1 rows (a propagated catalog label).
- **Where a created name is safe:** only U rows, and only where neither spelling is a PDB, map or header-made name. That is
  **427 rows, 10 % of the 4,090 open** (split_unknown, every differing binder spelling declared row-locally; 357 in group 1,
  58 in group 2, 12 in group 3). In 339 of them the self's label is shared, so the self needs a new name anyway.
- **Where it is not:** any row where a binder emits a copy (PID, PDF, SID, SDF: 1,517 rows). A created name on the self
  leaves those callers bound to their own copies. The self has to take the header-made spelling, or the copy has to go.
- Disagreeing `std` spellings need no naming judgement for the link: the spelling whose copy is identical to retail is the
  one the self takes. That is what the generator tests.

## 4. Method 2, the template-instance generator: measured

Tool: `$S/fz2/tools/tinst.py`. For a target whose binder emits an identical pick-any copy of spelling X, the new self is the
binder's declarations (directives, forward declarations, type definitions, no function bodies) plus one
`template ...;` line built from the demangled X. Compiled with the target's catalog flags. 1.5 s a row.

All 509 PID / SID rows with one emitted template spelling, not in flight:

| result | rows |
|---|---:|
| MATCH or RELOCATION_MATCH, COMDAT identical to the binder's (bytes and relocation names), every shared COMDAT identical, no strong definition | **424 (83 %)** |
| symbol not emitted (calling-convention overload picked wrongly) | 30 |
| identical bytes but a strong definition or a differing shared COMDAT | 27 |
| compile error (one of them a compiler hang, stopped by hand) | 20 |
| bytes differ | 7 |
| spelling not parsed | 1 |

The 424 by what else they need:

| tier | rows | state |
|---|---:|---|
| A | **97** | declarations only: directives, forward declarations and the one instantiation line over shared headers (the B_CIVCPHELP_1 shape); no differing copy in the 12-19 probe: kit now |
| B | **186** | the generated self carries a row-local template or class model copied from its binder (130 of them redefine a shared-header class, as their binder does today): needs ruling 1 |
| C | 87 | passes, but another binder references a second spelling: needs that binder respelt in the same kit |
| D | 35 | the caller's spelling is itself a stand-in |
| - | 19 | a differing copy elsewhere (8), an old-self binder (6), X bound to a second address (3), caller spelling is not the tracker's PDB name (2) |

- Tier A by tracker status: split_unknown 77, split_fixable 20. Group 2: 83, group 1: 14.
- Checks made on the 293 clean passes after the first run:
  - **Callee targets.** For every relocation in the new COMDAT I computed its retail target at the row's address and compared
    it with the address that spelling is bound to elsewhere (census bindings and row selves): 270 agree, 0 disagree, 68
    spellings are bound nowhere else, 112 rows have no relocation. So no pass introduces a new wrong binding that the data can see.
  - **PDB names.** In 38 of the 40 split_fixable passes the caller's spelling is the tracker's PDB spelling. Two are not
    (0x00819320, 0x00A6B000: the PDB names another element type for the same bytes) and go to agents.
  - Six passes emit a COMDAT their binder does not (five in tier B, one in the 6b group); tier A has none.
- Names: split_fixable rows take the PDB name. Tier A rows take the caller's header-made STLport spelling as
  `one-source:caller-binding` (descriptive), as the hand kits do. Tier B spellings come from a row-local model, so they are
  best guesses, not caller-binding evidence. Twins do not break the link (the census binding is per address) but stay a
  naming risk for the element type.
- Not measured: 173 PID rows whose spelling is a plain inline member (needs the 0x0041C780 inline-COMDAT scaffolding) and
  about 95 with several emitted spellings.
- **Gate steps not run:** `land_check.sh` itself, 6b over every definer in the tree (I checked the target's binders and the
  12-19 probe list), the tracker-move simulation, the owner link, hpcheck. Expect some loss at 6b: plan on 85 to 90 % of
  tier A landing.

## 5. Methods 1 and 3 on the U rows: measured

| pilot | sample | result |
|---|---|---|
| `brebind.py` binder port to the self's spelling | 54 binders of 45 targets | **1 PORTED (2 %)**. Refusals: no stand-in declaration found 15, target is a constructor / operator / template 17, static against non-static 5, no call site 4, others 12 |
| token respell of the self to the caller's spelling (the `pl_redit` rule, widened to renamed types) | 78 eligible of 698 | **31 pass (40 %)**; 39 emit another symbol (access, class key or parameter differences), 7 compile errors |
| self-only rename to a unique name (the GEN edit) | 459 group-1 U rows with a shared self label | 403 would leave group 1 and become group 4: the caller spelling is undefined, has one target, and the alias table maps it |

- Only 78 of 698 U rows have spellings of the same shape. In the rest one side is a member and the other a free function, a
  template or a special member, so one side must be rewritten. No tool does that, and I did not build one.
- So a created name removes the research ("which side is right") but not the edit. That is worth a higher hand rate, not a tool.

## 6. Ranked methods

| rank | method | rows it can take | measured pass | speed | needs |
|---:|---|---:|---|---|---|
| 1 | GEN on the unclassified stand-ins (vendor after the SDK check, B's band, game) | 1,352 pool; FZ1 expects 450 to 670 | **not piloted here** (GEN3: 70 % of classified rows generatable; the vendor SDK check is unmeasured) | 200 rows a kit, about 1 h a cycle | stems reviewed quickly; ruling 3 for the 318 game rows |
| 2 | Template-instance generator | 97 now, 283 with ruling 1, up to about 370 with tier C | **83 % byte-pass, measured on all 509** | 100 to 150 rows a kit, 2 to 3 kits | 3 to 5 agent-hours to add kit output (README, DESCRIPTIVE, ORACLE_EDITS, moves) |
| 3 | Self-only generated rename, callers left to the alias table | 403 | **not piloted** (the edit is GEN's rename; the count is from the binder table and the 12-19 probe) | 2 kits | ruling 2 |
| 4 | Declaration edit for strong copies (`pl_decl`, rules 1 and 4) | 390 SID / SDF rows as a first step | **not piloted** (719 copies proved on 12-18, prove-only) | tool exists | each row still needs the self respell afterwards |
| 5 | Token respell of the self | 30 to 40 | 40 % of eligible | one small kit | nothing |
| 6 | `brebind` / caller respell | about 10 | 2 % | - | drop it |
| 7 | Shared-header ports of row-local models, differing pick-any copies | PDF 400 and most of U | not automatable here | 5 to 10 rows an agent-hour | agents |

- **Build-level (method 6 in the brief):** nothing legitimate removes group 1-3 breakage without source edits. An alias
  cannot fix a duplicate or a wrong binding. The retail-object-grouping build mode (EXTRA_RULES 2026-11-24) addresses compile
  order, not names. Rank 3 is the nearest thing: a source rename that turns a collision into an alias case.
- **Throughput.** The landing queue is serial: median 4 to 5 min a hand kit, 18 to 20 min a 200-row GEN kit (256 kits, 2
  failures). The fixed cost per kit dominates, so tool kits should be 100 to 200 rows and hand kits 10 or more. The binder
  probe (section 3) costs 15 min and 52 MB, so it can be rerun after each large landing as the work list. Disk is the real
  limit: 4.4 GB free, and it fell below 4 GB during this run.

## 7. Decisions needed

1. **Tier B (186 rows).** May a generated self carry a copy of its binder's row-local template or class model? It adds no new
   kind of model (the old self had its own), bytes and link are proven, but 130 rows redefine a shared-header class. If no,
   they go to agents as header ports.
2. **Self-only rename (403 rows).** May a row take a generated name on the self while its callers keep their spelling and
   the alias table carries them? The generated-names rule says one name everywhere, so this needs the owner. It fixes the
   link, not the tracker status.
3. **Game stand-ins GEN skipped (318).** The owner's "if not then it creates a name": does a PDB object-order or callee
   hint that proves nothing still block a generated name? If not, about 110 more rows are generatable (FZ1's count of hint
   rows), with the hint kept in the note.
4. **Undecidable direction (FZ1's 358 "unify to self").** Confirm agents may take the cheaper edit with a generated or
   descriptive name where neither spelling is PDB, map or header-made.

## 8. Recommended pipeline and estimate

| agent | lane | kit size |
|---|---|---|
| GEN3 (Opus) | B03, then the 1,352 unclassified stand-ins; with ruling 2 also the 403 self-only renames | 200 |
| LF21 (Opus) | productionise `tinst.py`, land tier A, then B and C; afterwards its failures (85) and the plain-inline PID rows | 100 to 150, then 10 to 15 by hand |
| PB1 (Opus) | PDB-named rows; SID / SDF through the declaration tool, then the self respell | 10 to 15 |
| Fable helper | rerun the binder probe after each big landing; keep the bucket table as the shared work list | - |

| lane, next 24 h | today's rules | with rulings 1 to 3 |
|---|---:|---:|
| GEN_B03 | 158 | 158 |
| GEN on stand-ins (FZ1's range; ruling 3 adds about 100) | 450 to 670 | 550 to 770 |
| template-instance generator (85 to 90 % of the tier surviving the gate) | about 85 | about 240 |
| token respell | about 30 | about 30 |
| two hand agents (5 to 8 an hour) | 200 to 300 | 200 to 300 |
| **tracker-fixed** | **about 900 to 1,250 (22 to 31 % of open)** | **about 1,200 to 1,500 (29 to 37 %)** |
| link-fixed only (self-only rename) | 0 | 403 |

- After that, about 2,000 rows remain for agents: U about 640, PDF / SDF / SID about 790, generator leftovers about 430, and
  the stand-ins GEN cannot take. At 5 to 10 rows an agent-hour that is 200 to 400 agent-hours, four to six days for three agents.
- The 400 to 600 rows FZ1 expected to stay open (held deleting destructors, split_pdb_multi, rtti_conflict, TU-flag copies)
  are unchanged by anything here.

## 9. Files (PDB-derived names inside; scratch only)

- `$S/fz2/TINST_PASS.tsv`: the 293 clean generator passes; column `tier2` is the final tier (A 97, B 186, X6b 8, X 2), with the
  declaration-only, callee-target, PDB-spelling and probe columns.
- `$S/fz2/work/tinst_all.jsonl`, `tinst_pure.jsonl`: every generator result. `tinst_work/`, `tinst_pure/`: the generated sources.
- `$S/fz2/work/targets.json`: the bucket of each of the 2,235 targets with every binder (kind, identical or not).
- `$S/fz2/work/breb_A.jsonl`: the brebind refusals. `open37.tsv`: the 4,090 open addresses.
- Tools: `$S/fz2/tools/build_some.py` (subset object build), `coff.py`, `analyze.py`, `tinst.py`, `tokresp.py`; `env.sh`.
  They need the tree back: `git archive a38d5a54ac rebuild/{src,include,sdk,oracles,manifest} rebuild/build_candidates.ps1
  tools/decomp_pipeline tools/artifact_layout.py | tar -x -C $S/fz2/tree` (581 MB).
