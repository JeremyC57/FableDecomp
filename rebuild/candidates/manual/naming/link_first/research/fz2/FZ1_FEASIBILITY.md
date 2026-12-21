# FZ1 feasibility review: the link-breaking naming plan (2026-12-21)

Read-only review. Nothing compiled, nothing edited in the repo. Inputs: tracker at refresh 34 (and 35 for the totals), the
12-19 b link probe (`$S/link_probe2/coffonly`), RP1's evidence table (`$S/gen1/EVIDENCE_ALL.tsv`, covers all rows), HEAD
`rebuild/oracles/reloc_bindings.tsv`, the 802 landed link-first kits, LB1's `$S/lb1/TASK_A.md`. Work files: `$S/fz1`.

## 1. Verdict

**The plan is viable as measurement, but it does not make the work faster. Three of its four steps aim at the slow part.**

- Step 2 (caller-respelling pass) is close to empty as specified: a pure caller declaration respell fits about 0.5 to 2 % of the
  429 rows. The tool it asks to design already exists (`pipeline5/hport/brebind.py`, `respell_batch.py prep --auto`).
- Step 3 (one name per address for the 996) is useful as a work list, not as something a tool applies. About 13 % of the rows
  have a real name by the rules' standard (PDB, map, or one clean spelling compiled from a shared header); the rest are best
  guesses or need an agent to choose.
- Step 1 (probe) is worth one run, after GEN_B03, not now and not twice.
- The plan misses the cheap volume: about 1,270 open collision stand-ins outside the generated-names lane, about 960 of them
  generatable in principle (section 5).

## 2. Where the count stands

| | baseline | fixed at refresh 34 | fixed at refresh 35 (HEAD 56dee04e95) | open at 35 |
|---|---:|---:|---:|---:|
| 1 collision | 3,518 | 687 | 903 | 2,615 |
| 2 wrong binding | 1,651 | 197 | 197 | 1,454 |
| 3 unresolved | 84 | 13 | 13 | 71 |
| total | 5,253 | 897 | 1,113 | 4,140 |

GEN_B03 (about 170) takes the open count to about 3,970.

## 3. The 429 wrong-binding split_fixable rows

Whole population, from the evidence table, HEAD bindings and the probe. A stratified sample of 33 was drawn and 21 of them were
read by hand (row source and binder sources) to check the table. The hand reading agreed with the table's side in 21 of 21 and
found its "respell only" label too optimistic in 8 of 8: each of those needs a type or class change in the row, not a rename.

**Which side is canonical**

| side | rows | share |
|---|---:|---:|
| The callers already spell the PDB name; the target row's own spelling is wrong (self side) | 263 | 61 % |
| The target row is right; one or more callers are wrong (caller side) | 164 | 38 % |
| RTTI deleting destructor | 2 | 0.5 % |

The landed fixes agree: of 190 fixed group-2 addresses with kit data, 173 (91 %) moved the self and 17 (9 %) edited callers only.
So a caller-respelling pass addresses the minority side.

**What the edit is**

| what differs between the wrong and the right spelling | rows | share | what it needs |
|---|---:|---:|---|
| access / const letters only | 8 | 2 % | letters-only respell: the one case `respell_batch --auto` does today |
| class scope only (same name, same signature) | 14 | 3 % | local class rename or re-scope; mechanical, but 6b must still pass |
| argument or return types | about 100 | 23 % | retype the row-local model, or move onto the shared header |
| name differs (stand-in or free helper against the real member / template) | about 170 | 40 % | model port or explicit instantiation from a header |
| scope and signature, often template against non-template | about 135 | 31 % | header port |

- Pure extern-declaration caller respell: 2 rows in the table (0.5 %); 0 of the 7 caller-side sample rows read. In each of
  them the caller uses a made-up local container or class (`CLightVector`, `CIntelligentPointerVector`, `CItemVector`). In
  59 % of the 164 caller-side rows the caller also carries its own strong copy of the callee.
- The copy the callers bind today (probe): pick-any only in about 270 rows, **a strong copy in about 156 rows (36 %)**. A
  strong copy means the rename alone gives LNK2005; the copy must become a declaration (rule 1 / R4b). About 50 rows have a
  pick-any copy the probe already reads as differing, which stops at 6b.
- Other measured complications: 73 rows sit in size-optimised TUs (differing pick-any copies when moved onto headers), 60 have a
  byte twin, 79 have 10 or more call sites, a target has 1.9 caller rows to edit on average.
- Catalog relabel and test replacement are rare in what landed: of 77 kits that fixed group-2 addresses, 2 had catalog edits,
  7 carried a test file, 19 (25 %) a header edit.

**What landed says about automation.** In those 77 kits (193 fixes) no kit was rename-like. The median is 56 changed lines per
source row, 3 rows and 2 fixes per kit, and 1.5 rows edited per fix. Backtest of the table's cheapest label: 12 landed rows
it called "R2, respell only" were all hand ports, median 59 changed lines per row, minimum 47. So the 107 open rows with that
label are not a tool bucket either.

**Existing tools.** `brebind.py` (caller declaration port), `pl_redit.py` (self-side token rename) and
`respell_batch --auto` (letters only) already cover the mechanical cases, and the LF and plan-7 briefs told agents to run hport
first. What is still open is largely what those passes left. I did not find their refusal output for these rows, so the yield
of another pass is unmeasured; the 22 letters-only and scope-only rows are the realistic size.

**Claims.** 76 of the 429 are claimed (B's band 72, CX1 2, holds 2). Unclaimed: 228 of the 263 self-side rows, 125 of the 164
caller-side rows.

**Reuse on the group-1 split rows.** The 837 open group-1 split rows (132 split_fixable, 705 split_unknown) have the same
shape: 78 are "respell only" in the table (67 of them take the callers' made-up spelling, which is the generated-names lane),
the rest need a port.

## 4. The 996 wrong-binding split_unknown rows

Population classified by script on HEAD spellings. 35 sampled rows were classified by hand from their self and binder
spellings, twins and probe lines (sources not opened). The hand tally matches within sampling error (sample: PDB 6 %,
STLport 69 %, agent-review 17 %, no evidence 9 %).

| evidence | rows | share | outcome |
|---|---:|---:|---|
| PDB or symbol-map name (R4, R12, R1) | 33 | 3 % | real name |
| STLport instance, one clean `std` spelling, compiled from a shared header (R8a, R3c) | 93 | 9 % | real name by caller binding (descriptive, one source) |
| STLport instance, one clean `std` spelling, but it comes from a row-local model that imitates `std` (R8c, R3b) | 216 | 22 % | best guess in STLport style; the element type still needs evidence |
| STLport instance, two or more `std` spellings that disagree (element type, const, allocator arity); 111 header-made on one side | 377 | 38 % | name known in kind, an agent picks the instance |
| STLport spelling, but the body has a byte twin | 100 | 10 % | agent-review (element-run rule) |
| vendor band (0x00C00000 and up), no `std` spelling | 92 | 9 % | SDK name or best guess |
| non-STL member, no PDB name | 50 | 5 % | best guess / agent-review |
| every spelling made-up | 22 | 2 % | unify; the only rows where a generated name applies |
| symbol-map candidate only | 3 | 0 % | agent-review |

- **Real name with enough evidence for a tool-built proposal: about 13 %** (33 + 93). The rules count a binder compiled from
  shared headers as evidence and a row-local model as none, which is why the 216 clean-looking rows drop to best guess.
  Best guess: about 30 %. An agent must choose or review: about 57 %.
- Unclaimed today: 258 of the 319 clean rows, 272 of the 377 disagreeing rows; 336 of the 996 are claimed (B's band 188, CX1 147).
- **"Generated" hardly applies.** The 996 contain no R9 row. The caller already spells something, so the fix is to make both
  sides agree, not to invent a name. At most 22 rows (2 %), plus 8 same-form R8c rows the GEN lane already covers.
- **Direction is the risk in a name table.** 358 rows are "unify to self" where neither side comes from a header. RP1 checked
  six by hand: 2 right, 2 wrong direction, 2 undecidable. These must be marked agent-review, whatever the precedence says.
- The edit is again a port: about 80 % are STLport helpers (`__uninitialized_copy`, `__copy`, `__destroy_aux`,
  `_M_insert_overflow`, tree erase) where the row becomes an explicit instantiation from `stlport/fable_containers.h`, as in
  B_CIVCPHELP_1 and B_BONEVEC_1. 148 rows are in size-optimised TUs and 131 have twins.

## 5. The efficiency point the plan misses

Open collision stand-ins at refresh 34: 1,920. The GEN lane classified only 834 of them and calls B03 its last batch. The other
**about 1,270 are outside the generated-names lane**:

| why GEN skipped them | rows |
|---|---:|
| vendor code (GameCODA audio SDK / libpk, DirectShow, vorbis), 304 of them on CX1's owned list | about 640 |
| account B's band (0x00900000 to 0x00BFFFFF); B is paused since 12-20 23:05 | about 320 |
| a PDB object-order or callee hint exists | about 110 |
| main's hold | about 60 |
| a real name is thought possible, or other | about 140 |

RP1 put all of them in R9 (no name evidence at the address). B is paused. The CX1 lane's last kit landed 12-20 22:50 and its
owned list (`CX1_owned.txt`, 952 addresses, written 12-19) still reserves 304 of these rows; main knows whether a CX1 successor
is live. The rows with a PDB hint, main's hold or a possible real name stay agent work by rule, so the pool a generator could
take is the vendor and B-band rows: **about 960**. GEN3 generated about 70 % of what it classified (588 of 834; the rest went
to agents or holds), and the vendor rows need an SDK-name check first, which is unmeasured. A fair yield is 450 to 670 rows.

## 6. The link probe

- Cost (LB1, measured from the 12-19 logs): no object set survives, so it is a full build: 70 to 90 minutes at 2 workers on a
  4-core machine whose load average is 10, plus 3.5 minutes of analysis, about 1.0 GB of the 1.7 GB of disk that may be spent.
- A delta is not safe yet: `build_objs.py` skips any row whose object exists and checks no source, header or flag. LB1 has a
  staleness rule but it is not in the driver.
- A base built now does not make the later run cheap by itself. Any kit that edits a hot header
  (`stlport/fable_containers.h` has 27,335 includer rows) turns the delta into a near-full rebuild. Since 12-19, 58 % of objects
  went stale that way.
- **Recommendation: one full run, after GEN_B03 lands and a refresh is FINAL_OK, at a pinned sha, when the gate slots are
  idle. Do not run it now, and do not hold any kit for it.**
- **The tracker is a good enough proxy meanwhile**, with two known errors of a few percent:
  - it over-counts: 139 done-status addresses sat in groups 1-3 at the baseline, and eight shipped kits left differing
    unreferenced copies;
  - it under-counts: some kits clear a link item with no tracker move (0x00A6B700 in B_CIVCPHELP_1).
  - A check made here, at refresh 35: of the 1,113 fixed addresses, 2 share their tracker spelling with another address (0x006A75D0,
    0x00C89BE0). Both should be looked at.
  - Every kit already passes gate step 6b (copies identical, link of the owner objects without `/FORCE`), which is the per-kit
    form of the same test.

## 7. Measured throughput (from kit commit times)

| lane | kits | addresses fixed | wall span | fixed per hour | rows per kit |
|---|---:|---:|---:|---:|---:|
| GEN (tool) | 3 | 419 moves | 3.2 h | about 200 per cycle of about 1 h | 140 |
| B (three producers) | 67 | 163 | 9.7 h | 16.9 (about 5.6 per agent) | 3.4 |
| LF21 | 17 | 41 | 4.0 h | 10.3 | 5.9 |
| LF5 (family kits) | 18 | 60 | 4.5 h | 13.5 | 14.1 |
| LF6 (group 2) | 29 | 51 | 8.4 h | 6.1 | 2.7 |
| LF4 (group 2) | 8 | 30 | 19.6 h | 1.5 | 4.2 |
| CX1 and successors (Codex-released items, by hand) | 53 | 161 | 39 h | 4.1 | 7.5 |

- Gate time for a 200-row generated kit: 18 minutes (GEN_B02, 05:53 to 06:11).
- A hand agent sustains about 5 fixed addresses an hour, 10 with family kits on an easy shape. Group 2 alone runs at 3 to 6.
- The tool lane is 20 to 40 times faster per agent than the hand lanes.
- The hand rates come from rows the agents picked first (clear families, proven callees). The rows left are harder, so these
  rates are a ceiling and the time estimates below are a floor.

## 8. Fastest efficient path

**Decisions needed from the owner or main (these set the ceiling):**
1. Extend generated names to vendor rows that have no SDK name (about 640), or state that the SDK name search comes first.
2. Release account B's band to A while B is paused (about 320 stand-ins, 260 group-2 rows).
3. Confirm whether a CX1 successor is live; if not, release `CX1_owned.txt` (952 addresses, last CX1 kit 12-20 22:50).

**Lanes (3 Opus agents):**

| agent | lane | kit size | notes |
|---|---|---|---|
| 1 | GEN: finish B03, then re-run the classifier over the about 960 vendor and B-band stand-ins as decisions 1-3 allow | 200 rows | one kit in flight, 18 min gate, about 1 h per cycle; the template-member and callee checks stay on. Mostly waiting, so this agent also runs the probe and the name table |
| 2 | STLport helper ports, group 2 and group 1 together, by container family (one element type per kit) | 8 to 15 rows | start with the 93 header-made clean rows, then the 216 model-made ones (258 of the 319 are unclaimed); LF5's rate shows family kits are 2 to 3 times faster than 3-row kits |
| 3 | PDB-named rows: the self-side split_fixable rows first (name is certain; 228 unclaimed), then caller-side rows by caller compiland (125 unclaimed) | 8 to 15 rows | one `brebind.py` / hport pass over the caller-side rows first, counted, before hand work |

**What to automate, in order of return:**
1. Nothing new for step 2. Run the existing `brebind.py` over the caller-side rows as a dry run (it proves object equality
   under the rename, so it cannot change bytes) and report PORTED / LEFT by reason. Expect a low yield (section 3).
2. A 30-row pilot of a generator for STLport helper rows: write the explicit instantiation from the demangled caller
   spelling, try the header's existing opt-ins, keep the row only if it grades MATCH and every shared COMDAT is identical.
   This is unmeasured. If the pilot passes 40 % or more, it is worth up to about 280 of the 696 STLport rows; if not, drop it.
3. The name table of plan step 3 as an agent work list (evidence, both spellings, twins, claims), built from the existing
   evidence tool in under a minute. Not a new research effort.

**Cadence.** Census refresh after each GEN kit lands (GEN needs FINAL_OK between batches) and otherwise about hourly or every
10 port kits; the delta refresh takes about 7 minutes. Header-editing kits are batched and land last, so one includer re-proof
covers several.

**Honest estimate.**

| case | fixed in the next 24 h of wall time | of 4,140 open |
|---|---:|---:|
| plan as written (no decisions 1-3, three hand agents) | GEN_B03 170 + about 360 by hand = about 530 | 13 % |
| with decisions 1-3 | 170 + 450 to 670 generated + about 240 by hand (two agents) = about 860 to 1,080 | 21 to 26 % |

- The generated figure is pool times yield (960 rows, 47 to 70 %), not kits per hour. It also assumes main approves the new
  vendor stems without a stall; four to five kits fit in a day easily.
- The remaining port work (about 1,450 wrong bindings, about 840 group-1 split rows) is about 2,300 rows at 5 per agent-hour:
  about 460 agent-hours, or six to seven days of three agents working around the clock, as a floor. A working STLport
  generator could cut that by up to a quarter.
- Likely to stay open whatever is done: about 400 to 600 addresses (byte twins about 190, the 102 held deleting destructors,
  split_pdb_multi 20, rtti_conflict 34, rows whose element type nothing fixes, TU-flag copies).
- Running totals against the 5,253: 21 % fixed now; about 37 to 42 % after one day with the decisions (31 % without); about
  45 to 50 % after two days; 85 to 90 % as the end state, in a week or more.

## 9. Risks

1. **Wasted effort.** A new caller-respell tool for 2 to 8 rows; a name table treated as appliable; a probe run twice.
2. **Wrong direction.** Applying "respell callers to the self" by rule on the 358 undecidable rows lands wrong names as if
   proven. A dry-run diff that lists them is fine; applying it is not.
3. **Byte matching.** Renames cannot change bytes, but ports can:
   - a self that becomes a header instance next to a differing caller copy fails 6b (about 50 rows already read as differing);
   - size-optimised TUs (221 rows across the two sets) and `/Oy-` TUs emit differing pick-any copies;
   - a strong caller copy (36 % of the 429) needs the declaration edit with a census binding from the leaf (R4b ruling).
   The gates catch all three; the cost is rows that revert, not bad landings.
4. **Wrong names.** Twins (191 rows), Dinkumware spellings from FableWin / Ego_d on STLport code, element types taken from a
   propagated catalog label (B_CIVCPHELP_1 found one). Caller-binding names are one source and must stay descriptive.
5. **Hot headers.** Each header edit re-proves thousands of includer rows and makes any probe delta a full rebuild.
6. **Machine.** 4 cores at load 10 and 5.8 GB free. A full worktree is 2.9 to 4.1 GB, so new agents must reuse existing
   worktrees or a sparse tree (LB1's 424 MB list). The gate slots, not the agents, bound the kit rate.
7. **Counting.** Generated names count as fixed for the link but are not names; the tracker keeps them apart and the summary
   should too.

## 10. Files
- `$S/fz1/open_g123.tsv`: the baseline groups 1-3 joined with refresh 34 (address, group, tags, status, symbol).
- `$S/fz1/sample_split_fixable.txt`, `sample_split_unknown.txt`: the samples (seed 20261221), `dossier.json`: their evidence.
- `$S/fz1/pop.json`: side, spelling difference and copy kind for all 1,425 rows. `cat996.json`: the evidence class of each of the 996.
- `$S/fz1/kits.json`: the 802 kits (moves, files, routes, patch sizes). Scripts: `mk.py`, `dos.py`, `view.py`, `pop.py`, `oracle.py`.
- These files carry PDB-derived names and stay in scratch.
