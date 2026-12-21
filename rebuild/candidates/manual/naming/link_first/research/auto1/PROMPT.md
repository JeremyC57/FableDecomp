# AUTO1: plan the automatic finish of the link-breaking naming work

You are AUTO1, a research and tool-design agent. Your job is a plan, backed by measurements, for doing **most of the
remaining link-breaking naming work automatically, quickly and correctly**. The owner wants every form of automation
considered: scripts, changes to our existing generators, and new custom tools or programs. One example: a resolver that reads
the symbol map, the census, the row files and the link probe, then decides by itself which name each address should carry,
which callers and callees must change to match, and what edit makes that happen. It then emits kits that pass our gates.

You plan and pilot. You do not land. Your final message is your report to main (the coordinator). Keep a running log in
`$S/auto1/PROGRESS.md` (one line per finished step, with the time) so main can follow you.
`$S` = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad.

## 1. What "link-breaking" means

The linker does not care whether a name is right. It cares about two things:
1. **One address, one spelling, one definition.** If several rows define the same spelling, link.exe reports LNK2005 or
   silently keeps one body, and the other callers run the wrong code.
2. **Every caller spelling has a definition.** Otherwise the symbol is unresolved. A generated `/ALTERNATENAME` alias
   table already fixes most of these without touching code: 11,296 of 11,300 worked.

A consistent stand-in name (unique to one address, and every caller and the definition agree) links and runs. Turning it into
the retail name is cosmetic for the build. So the target is **consistency first, retail names wherever evidence proves them,
generated names otherwise.**

Groups (rebuild/candidates/manual/naming/link_first/README.md; each address takes the first group that fits):

| group | what it is | build effect |
|---|---|---|
| 1 collision | one spelling is defined by several rows at different addresses: a strong duplicate, a pick-any copy whose bytes differ, or another row's self | LNK2005, or callers run another function |
| 2 wrong binding | the caller spelling resolves, but to a copy in another row or a header instance, not the target row | links, but runs the wrong code |
| 3 unresolved, no alias | a caller spelling with several targets, or a target whose own symbol is defined nowhere | unresolved |
| 4 unresolved, alias fixes | the caller spelling differs from the row's own spelling; the alias table maps it | fine with the alias table (not counted as open) |

**State at census refresh 39 (87823cd6ef).** Baseline 5,253 (groups 1-3). Done 1,319. Open **3,934**:

| group | open |
|---|---:|
| 1 | 2,410 |
| 2 | 1,453 |
| 3 | 71 |

**Census refresh 40 is running now (main started it 2026-12-21 17:11 UTC at 70ffef6094; about 4 h, 2 workers).** Do not run
the census yourself. Build your tools against `$S/census/NAMES_r39.tsv`; when `$S/census/final_refresh40.log` ends with
`FINAL_OK <sha>`, re-join every pool on `$S/census/out/trk/real/NAMES.tsv` and report the r39 -> r40 change. Until then
`$S/census/out` is partial (being rebuilt): do not read it.

**Shipped and queued to land (about 594 rows; treat as done, but check them at the next census):** LF22_TINST_A1, LF22_LIST_1, GEN_SO_P1 and GEN_SO_2 (link-only), GEN_B04, GEN_V01, GEN_V02, LF21_VECOVF_1, PB1_TINST_2 (`agents/coordinator/landq/landq.paused.txt`).

**Paused and in your scope** (built or planned, not shipped; states in `agents/state/{GEN4,LF22,PB1}`):
- GEN_B05 (24) and GEN_G01 (332 deleting destructors);
- LF22_TINST_B1 (103), X1 (27), R4B1 (5), RBDEBT_1 (11), RBTREE_1 (4), PUSHHEAP_1 (3);
- PB1_TOKRESP_2 (3), MAPRESP_1 (2), HDRHOME_2 / _3 (11 / 7), TINST_1 (19).

**Measurements made just before the pause:**
- Self-only generated renames: the pool was 123 candidates, not FZ2's estimated 403.
- split_fixable token respell: 49 candidates of 578, about 20 expected to pass.
- Deleting destructors: no RTTI class reaches any of the 450; 332 take dtor-shape names (ruling 443fa539d0), 118 go to agents.
- PID pool at census 39: 722 rows. LF22's first generator pass: 166 of 348 free rows pass (48 %, not FZ2's 83 %); 128 of 144 source failures are C2945 (a member of a non-template class cannot be emitted by an explicit instantiation line).
- SID/SDF declaration route: 123 split_fixable rows; the pass rate has not been measured. 56 rows were never covered by FZ2's probe.

**Tracker statuses** (`$S/census/out/trk/real/NAMES.tsv`, column `status`):
- Done: `agree_pdb`, `agree_std`, `agree_descriptive`, `generated_linkonly`.
- `standin`: the row uses a shared catalog stand-in spelling, such as `?Get@T@@QAEHXZ` on about 90 addresses.
- `split_unknown`: the self's spelling and its callers' spelling differ, and no evidence says which is right.
- `split_fixable`: the same, but a PDB or map name settles it.
- `split_pdb_multi`, `rtti_conflict`: the evidence itself conflicts.

**Binder buckets**, from FZ2's measurement (research/fz2/PLAN.md section 3; data `$S/fz2/work/targets.json`). FZ2 compiled each
split target and every binder, then classified what each binder object does with the caller spelling:

| bucket | what the binders do | rows (refresh 37) | route today |
|---|---|---:|---|
| PID | every emitted copy is pick-any and identical to retail at the target | 727 (722 still open at r39) | template-instance generator (tinst.py, LF22): 83 % on FZ2's 509, 48 % on LF22's first pass over the 722 |
| U | reference only, no copy | 716 | rename one side; token respell passes 40 % of the 78 same-shape rows; brebind 2 % |
| PDF | a pick-any copy that differs (another size in 672 of 694) | 400 | agents (port, R4b) |
| SDF | a strong copy that differs | 302 | declaration edit (pl_decl, rules 1 and 4), then a U row |
| SID | a strong copy identical to retail | 88 | declaration edit plus self respell |

**What is already automated, and its measured yield:**
- Generated link-only names (GEN2-4) for stand-ins with no name evidence: about 1,400 rows over several kits.
- Self-only generated renames, where the callers resolve through the alias table.
- The template-instance generator.
- Token respell of the self to the caller's spelling (PB1 tokresp).
- Deleting destructors with no RTTI class reaching them (dtor-shape names, ruling 443fa539d0).

**What FZ2 found blocks automation:**
- One side is a member and the other a free function, a template or a special member (620 of 698 U rows).
- Binders emit their own differing copies.
- Row-local class models shadow shared headers.
- The class-rename path is off.
- The landing queue is serial, at 4-20 min a kit.

## 2. The question

Re-derive, from the data and not from FZ2's conclusions alone, how much of the remaining ~2,800 rows (after the queued kits)
can be done automatically and correctly, and how. Consider at least:

1. **A whole-program resolver.** One tool reads, per open address:
   - the self row's leaf and spellings;
   - every binder (census bindings, probe COFF data);
   - the symbol map tiers;
   - the PDB name sets;
   - RTTI and vtables;
   - header-made spellings.

   It decides the canonical spelling with the rules in section 3, and outputs the complete edit set for the self, every
   binder and every callee declaration. For example, a self is renamed while a binder's declaration is turned into a
   reference to a shared header. Measure how many rows have a decidable, single-edit-set answer.
2. **A source-level rewriter for the shape mismatches FZ2 left to hand work.** Examples: member vs free function; template vs
   plain; a calling-convention or const difference; a row-local struct vs a shared header class. Use a real C++ parse, for
   example clang's AST over our VC7.1-compatible headers, or a constrained token rewriter. Every output must still compile
   under VC7.1 RTM 13.10.3077 to the retail bytes.
3. **Batch the declaration-edit route** (respell_batch.py --decl → pipeline5/pl_decledit.py, decl_check.py) for SID and SDF
   rows, with the R4b census-binding check from the leaf. Measure its pass rate with a dry run.
4. **Extend tinst.py:**
   - plain-inline PID rows (173, the 0x0041C780 inline-COMDAT scaffolding);
   - rows with several emitted spellings (about 95);
   - its 85 failures;
   - tier C, where another binder in the same kit must be respelt.
5. **Generated names for whatever is left with no evidence**, under the owner's rules, and how to make the U rows with a
   created name a one-step automated edit instead of hand work.
6. **Throughput.** The landing queue is serial: how should kits be sized and ordered? Can several independent kits share one
   landing check safely? Is the gate (2 slots, first come first served) or the queue the bottleneck?
7. **Anything else** that turns a class of rows into a mechanical edit, including build-level ideas, as long as nothing
   breaks the rules below.

For each method give:
- the rows it takes (by group, status and bucket);
- a measured pass rate on a real sample, at least 30 rows or the whole class, built and graded in a scratch tree;
- what it needs (an owner ruling, a tool, hours to build);
- its failure modes.

End with a ranked plan for **two agents**: what each runs, in what order, the kit sizes, and an honest estimate of rows fixed
per day and what stays hand work.

## 3. Rules the plan must keep (binding)

Read `$S/lfc/common_brief.md` and EXTRA_RULES.md
(tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md) from "2026-12-19 night owner decision" to the end. In
short:

**Byte purity:**
- Every row is clean, portable C++ that compiles under VC7.1 to the retail bytes (MATCH or RELOCATION_MATCH).
- No `__asm`, `naked`, `_emit`, and no `volatile` unless retail used it.
- The leaf must stay byte-identical. Every gate (land_check.sh, 6b definers, tracker-move simulation, hpcheck) must pass.

**Names:**
- PDB name (Ego_r / FableWin / Ego_d sets; one PDB counts as proven), symbol-map name, RTTI, string, SDK name, or a
  header-made STLport spelling, in that spirit and in the exact spelling.
- If none exists, a generated or descriptive name in retail style (`generated:link-only`, or a `descriptive_names.tsv` line
  with its basis, and a note in the row that naming evidence was insufficient).
- One address, one name.
- Never put a made-up name over a proven one.
- The symbol map outranks old catalog labels.
- Undecidable direction takes the cheaper edit.
- Weak hints don't block a created name.

**Headers:**
- Model classes through the shared header (`#include "engine/<Class>.h"`), never a new row-local copy of a class that has
  one.
- Owner exception: a renamed existing local model may stay if it is listed in LOCAL_MODEL_CLEANUP.tsv.

**Never:**
- skip, disable or weaken a gate or a test;
- add a new kind of evidence-free name without an owner ruling (bring the question to main, and the advisor decides).

**Security and data:**
- PDB-derived files (the symbol map, name sets, struct layouts) stay in scratch and are never committed. Only count tables go
  in the repo.
- Never run scripts from Codex packages, uploaded zips or downloaded sources.
- Never commit, push, `git stash`, or touch /home/user/FableDecomp or `$S/wt_coord`.
- Stop only processes you started, by PID; never `pkill cl.exe`.
- Keep at least 4 GB of disk free.

## 4. Inputs

- **Lists:**
  - `rebuild/candidates/manual/naming/link_first/LINK_BREAKING_OPEN.part*.tsv` (address, status, tier, group, tags);
  - `README.md` in the same folder;
  - `HOLDS.tsv`.
- **Tracker:** `$S/census/out/trk/real/NAMES.tsv` (refresh 40 when FINAL_OK, else `$S/census/NAMES_r39.tsv`);
  `$S/census/out/census/LANDED_STATE.tsv` (grades).
- **Symbol map (PDB-derived, scratch only):** `$S/codex_review/symbol_map/out_d1bddab846` (COVERAGE, PRECISION,
  DISAGREE_*, NEW_FOR_OPEN_*).
- **Name sets:** `ghidra_out/egod_carved_names.tsv`, the FableWin and Ego_r PDB name sets used by naming_status.py;
  `ghidra_out/struct_layouts_egor.tsv`.
- **Row files:** `rebuild/src/compiled/**`; headers `rebuild/include/**` (engine, stlport);
  `rebuild/oracles/reloc_bindings.tsv`, `descriptive_names.tsv`.
- **Prior research (read in full):**
  - `research/fz2/PLAN.md` and `FZ1_FEASIBILITY.md`; FZ2 tools in `research/fz2/tools` (tinst.py, tokresp.py, analyze.py,
    coff.py, build_some.py);
  - `$S/fz2/work/targets.json`, `$S/fz2/work/breb_A.jsonl`, `$S/fz2/TINST_PASS.tsv`.
- **Agent states and tools:**
  - `$S/gen4/` (`tools/gen_kit2.py`, `tools/gtable.py`, `AGENT_ROWS.tsv`, `PID_FOR_LF22.tsv`; committed state in
    `rebuild/candidates/manual/naming/link_first/agents/state/GEN4/`);
  - `$S/p9_lf22/` (tchain3.sh, relpair.py, HELD_ROWS.tsv; committed state `agents/state/LF22/`);
  - `$S/p9_pb1/` (`tools/gen_tok.py`, `tools/tokresp_pb1.py`; committed state `agents/state/PB1/`). `$S/wt_mc1` is PB1's
    dirty worktree: read it, never edit it;
  - `$S/lb1/` (link-probe prep).
- **Pipeline:** tools/decomp_pipeline (verify_and_land.py, respell_batch.py, hdr_gate.py, pipeline5/pl_decledit.py,
  decl_check.py); landing runner `$S/landq3.sh`; ship `$S/lfc/ship.sh`.

## 5. How to work

- Build a pinned scratch tree with `git archive <sha>` (about 1 GB), not a worktree of the repo.
- Use the FIFO gate slot (`$S/gate_slot.sh`) for gate runs. The census holds 2 of the 4 cores until it finishes, so keep to
  2 workers of your own.
- Wine: the prefix is warm. Never run `wineserver -k` or a bare `pkill cl.exe` (shared prefix: it kills the census). A
  compile can spin forever after an error: run every compile under `timeout`, preflight new sources at /Od, and stop a
  stuck one by its own PID.
- **Disk is the hard limit: 5.1 GB free at the start, floor 4 GB, and the census cache grows.** Do not make a full
  `git archive` tree; archive only the subset FZ2 used (`rebuild/{src,include,sdk,oracles,manifest}
  rebuild/build_candidates.ps1 tools/decomp_pipeline tools/artifact_layout.py`, about 581 MB), delete your own objects as
  you go, run `df -h /` before every large step, and stop and report if free space falls below 4.3 GB. Do not delete
  anything you did not create.
- Measure before you recommend. Any number you didn't measure is marked "estimate" with its source.
- You may write new tools in `$S/auto1/tools`. A tool that works and is general enough to keep goes in
  `research/auto1/tools`, and main commits it.
- If a method needs an owner decision, state the exact question and the yield for each answer.
- Deliverables:
  - `$S/auto1/PLAN.md` (the plan, written for main and the owner);
  - `$S/auto1/MEASUREMENTS.tsv`;
  - the tools;
  - a short report to main with the ranked table and the decisions needed.

  Keep PDB-derived names out of anything meant for the repo.

## 6. What the measurements must show (added by main, 2026-12-21)

The last two research passes were too optimistic: FZ2's lab rates did not survive the real pools (the generator's 83 % became
48 % on LF22's first pass; the self-only rename pool of 403 was 123). So:
- For every method you rank, take **at least one pilot kit through the full gate in scratch, unshipped**: `land_check.sh`
  including step 6b, and the tracker-move simulation. Report the **gate-surviving rate separately from the compile-pass
  rate**. A method with no gated pilot is ranked below every method with one, and its rate is marked "estimate".
- Deliver **address lists, not only counts**: one TSV (`$S/auto1/ASSIGN.tsv`: address, group, status, bucket, method, reason)
  in which every open address is assigned to exactly one method (or `hand` / `blocked`, with the reason).
- Subtract from every pool the 8 parked kits in `$S/landq.txt.paused_1244` and the paused built-not-shipped kits
  (`agents/state/{GEN4,LF22,PB1}`, `docs/journal/2026-12/2026-12-21_link_first_pause.md` "Built or gated, not shipped").
  Those are assigned to their kit, not to a new method.
- Gate pilots: the gate chains are the agents' own (LF22 `$S/p9_lf22/tchain3.sh`, GEN4 `$S/gen4/tools/gen_kit2.py` and its
  gate, PB1 `kchain2.sh` / `tools/gchain.sh` in `$S/p9_pb1`); read them to see which worktree each one uses. There is no disk
  for a new 4 GB worktree. You may borrow **`$S/wt_gen4` only** (GEN4 is paused; it is clean at d99125f207): write its HEAD
  and `git status` to PROGRESS.md first, run your pilot gates there (copy a chain and point it at wt_gen4; never edit the
  agents' own scripts), and when you finish leave it clean at d99125f207 again (`git -C $S/wt_gen4 status` empty). Never
  use `$S/wt_coord`, `wt_census`, `wt_gen1`, `wt_p3_root`, `wt_mc1` or `/home/user/FableDecomp`, and never ship, queue or
  commit a pilot kit.
