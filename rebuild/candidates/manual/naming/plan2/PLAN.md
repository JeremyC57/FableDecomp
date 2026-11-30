# PLAN2: the whole naming queue, fastest fixes first (2026-11-30)

Replaces sections 3 to 6 of `docs/pipeline/NAMING_QUEUE_PLAN.md`. Counts are pinned to commit `0b668bb5c9` (agree_pdb 32,040, open
21,087; HP30 has since landed, agree_pdb 32,045); `INVENTORY.md` has the arithmetic, `SAMPLES.md` the measurements. Every open address has one `package` value in
`INVENTORY.tsv`; the package table below sums to 21,087.

## 1. What the measurements say

1. **Row throughput is the limit, not pool size.** Recent rounds gated 14 (NF524) and 19 (HP29) rows. Every generator stayed
   under 15% of its pool, while hand ports on rows pre-screened from slot evidence reach 82% (NF524 14 of 18, NF525 4 of 4). Unscreened local-model
   ports measured 12% (HP7 pilot; HP9 ceiling 53 of 252). So the plan sizes work in rows per round.
2. **The work is spread thin.** 6,193 edit rows close the PDB-target addresses and only 742 of them close two or more. The 4,688
   PDB-target addresses that have a header sit under 1,542 headers.
3. **Missing declarations are rare.** HP30 compiled 240 header_lane pairs: 56 declared, 161 declared under an existing opt-in macro,
   12 missing. The header lane is a short queue. Naming agents define opt-ins row-side (R522-1).
4. **Tracker rules are cheap but the funclet rule is not the windfall it looked.** 731 open addresses and 601 unverified ones are EH
   funclet thin rows with no name of their own (source grep). Under RP-1 a funclet closes only when its parent is closed: that is 92
   unverified rows today. The 731 open ones hang off 510 open parents, 712 of them in libpk / CODA (P14), so they close with P14.
5. **The cheapest agree_pdb outside the in-flight pools is not in OPEN.tsv.** 1,023 agree_unverified addresses have a PDB name one
   respell away and 312 more are named by a vftable slot.
6. **Done is overstated by at least 1,519.** HP27's sandbox: 1,553 agree_pdb addresses leave and 34 arrive when its slot pairs are
   recorded (net -1,519 on its HEAD); on today's rec dump 1,585 agree_pdb targets are in those pairs (gross). 694 emitter rows carry all of them; four NUISystem rows carry 305 pairs.
7. **14,655 open addresses have no PDB name.** About 5,060 can end as agree_std (STL instances, compiler-generated code). The rest end
   as registered best guesses unless a derivation finds a name.

## 2. Packages (they partition the 21,087 open addresses)

| package | open addresses | with a PDB target | T3 on the address | edit rows |
|---|---:|---:|---:|---:|
| P0_tracker_rules | 1461 | 0 | 0 | 1461 |
| P1_hp30_screened_pairs (NF526, in flight) | 92 | 91 | 6 | 92 |
| P2_port_onto_header_pairs (NF527, in flight) | 192 | 149 | 0 | 192 |
| P3_fold_proofs | 120 | 120 | 89 | 120 |
| P4_included_header_respell | 501 | 501 | 235 | 501 |
| P5a_port_onto_existing_header | 2121 | 2121 | 461 | 2121 |
| P5b_port_needs_new_header | 439 | 439 | 57 | 439 |
| P6_self_retype_rename | 611 | 611 | 111 | 611 |
| P7_vftable_emitters | 225 | 225 | 0 | 245 |
| P8_caller_ports | 1508 | 1508 | 1230 | 1773 |
| P9_self_letters | 27 | 27 | 25 | 27 |
| P10_stl_instances | 3605 | 0 | 59 | 3605 |
| P11_template_instances | 1342 | 623 | 103 | 1342 |
| P12_shared_made_up_templates | 978 | 0 | 10 | 979 |
| P13_research_then_register | 4882 | 0 | 262 | 5106 |
| P14_libpk_coda | 2966 | 0 | 22 | 2965 |
| H_header_queue | 17 | 17 | 6 | 17 |
| **total** | **21087** | **6432** | **2676** | |

Selector for every package: `awk -F'\t' '$3=="<package>"' INVENTORY.tsv` (column 3 is `package`). The finer filters below name other
columns of the same file. "Round" means one agent hand-back of at most 50 rows. Yields are agree_pdb per agent round unless stated.

**Gates:** every package that edits a row uses the full gates of RULES_DIGEST.md. The reduced gates apply only after R521-2's ten
rename-only rows (3 of 10 today), and only to rows whose HEAD and new objects are equal under a map over undefined symbols.

**The 1,031 unlanded addresses** (`landed == n`: P13 711, P7 225, P8 85, P14 9, P12 1). None needs a new row. Each is a vftable, a
datum or an unlanded function whose spellings come only from the landed rows that reference it; `edit_rows` lists the ones to change, and every
binder row is landed (1,002 + 403 + 246 + 21 + 2 per package, checked against the rec dump). The address closes when those rows agree. Each package says how below.

### P0. Tracker rules, records and queue hygiene (coordinator; no agent slot, no row edit)
| Item | Selector | Recipe | Yield | Basis | Stop | Byte risk |
|---|---|---|---|---|---|---|
| P0a funclet rule (RP-1: yes, with the parent condition) | category `D1c_eh_unwind_funclet` (731); `OUTSIDE.tsv` `group == funclet_block` (601) | The tracker gives a thin row whose text starts `// EH unwind funclet @` (or is an `__ehhandler` thin row) and that only includes its parent's source the status `agree_std` (kind `funclet`), instead of the parent's self | **92 unverified closed now** (parent already done). The other 1,240 close with their parents: 731 open funclets under 510 open parents (P14 712, P13 18, P5a 1); 509 unverified funclets under parents that are unverified 332, split_unknown 174, standin 3 (`FUNCLET_PARENTS.tsv`). 0 agree_pdb | Source grep of every row in the block (`funclet_kind.json`): 731 open and 569 unverified rows carry the funclet line and are thin; 32 unverified are `__ehhandler` thin rows; the 37 open rows that miss are dynamic initializers and went to D1a. A funclet has no public symbol in any PDB | The rule moves exactly its predicted addresses (planted control: one non-funclet row in the range) | None: no source changes |
| P0b `_$E`, initializer and thunk residue | categories `D1a` (461), `D1b` (269) | Rerun the R498-2 / R501-1 / R502-4 / R502-5 / anch_th rules after each landing; hand the 53 file-static datum cases and the thunk units to P12 | 0 to 60 per rerun, agree_std | R498-2 78, R501-1 28, R502-4 15, NF505 15 thunks; NF501: 121 of 253 wait on their datum's status | Two reruns with 0 moves | None |
| P0c stale T3 lines | `T3_STALE_CANDIDATES.tsv` | Close the 145 lines of kind port / standin_alias port / self respell / catalog after checking each address is absent from OPEN.tsv and is no wrong binder; keep them in a T3_CLOSED file. The other 279 (debt, pick-any, cluster, identity) get a per-line check | 0 agree_pdb; frees rows from the lander's hold | R498-8 closed 304 the same way; NF498 found 2 of 20 false in the "other" kinds | Any closed line that reappears as a binder is reopened | None |
| P0d records for unverified with no hint | `OUTSIDE.tsv` `group == no_hint` (1,085) | One scripted search (three PDB sets, FSE manifest, SDK, Anniversary RTTI) then a `descriptive_names.tsv` line with basis `best-evidence:no-second-source` | up to 1,085 agree_unverified to agree_descriptive; 0 agree_pdb. A guess | 120 were registered on 2026-11-29, but those had one source (SDK, wchar_t); these have none, so RP-4 decides | Rows whose name carries a marker the tracker misses (R498-9) go to P13 | None |
| P0e slot-honest count | - | The tracker reads SLOT_OTHER as a sidecar and prints a second line, "agree_pdb with slots recorded"; the table is not changed (RHP25-5 stands) | 0; makes P7's work visible | HP27 sandbox: 31,996 to 30,477 | - | None |

- **P0 depends on:** P0a on RP-1 (given) and, per funclet, on its parent's package; P0b on the datum rows landing (P12 / P13); P0c,
  P0e on nothing; P0d on RP-4 (given, with the name screen).
- **P0a before the rule runs:** (1) the PDB grep is done: `__ehhandler$` and `__unwindfunclet$` occur 0 times in each of the three
  name sets (egor, fablewin, egod carved), so no PDB name exists for a funclet. (2) The expected address list is
  `FUNCLET_PARENTS.tsv` (funclet, its status, parent, parent status, parent package): the rule must move exactly the rows whose
  parent status is agree_pdb / agree_std / agree_descriptive (92 today) and no other. (3) Planted control: one initializer row in the
  block (0x01219E90, `_$E1`, not a funclet) must not move, and one funclet whose parent is open (take the first `standin` line of the
  file) must not move. The funclets get their own SUMMARY line (kind `funclet`).
- **P0d name screen (RP-4):** before the bulk write, drop every name matching a placeholder pattern (`vfunc_N`, `_<8 hex>` suffix,
  `Slot<N>`, `v<NN>`, `_Methods`, `_Calls`, `Unknown`, `Stub`, `CVtable_`, `CElement<N>`, one-letter classes) to P13, then read a
  random 30 of what is left; any miss in the 30 widens the pattern list and the 30 are redrawn.

### P1. HP30-screened pairs (NF526, in flight) — naming lane
- **Selector:** `in_flight == NF526` (92 open); the screen file's `declared in (yes, opt-in)` rows, 217 pairs in all: 41 new "yes"
  (deleting destructors), 161 "opt-in" (100 under another header's macro: FABLE_RETAIL_CTCBASE 23, FABLE_RETAIL_DEF_CLASS_BASE 21).
- **Targets by today's status:** rtti_identified 90, agree_unverified 103, agree_pdb 19 (15 landed by HP29), other 5. So the pool is
  worth about 195 agree_pdb, of which 92 from OPEN.
- **Recipe:** "yes": the HP29 form (the row includes the header; the header already emits `??_G`). "opt-in": define the existing
  macro row-side (R522-1), compare the signature with the PDB spelling first. Batch by macro family, 50 rows.
- **Yield:** "yes" 15 to 18 a round (HP29: 15 of 15 rows, +18). "opt-in" is unmeasured: plan on 10 to 20 a round, and treat the first
  batch as the measurement.
- **Depends on:** nothing. **Stop:** two batches under 8 landed rows: the rest goes to the header queue with the failing macro named.
- **Byte risk:** a base macro defined row-side can change inlining of header inlines in that TU (HP24's TU-wide define). Leaf
  raw-equal and pk `--leaf` catch it; a gained `reach y` copy must read EQ (R524-1).

### P2. port_onto_header candidates (NF527, in flight) — naming lane
- **Selector:** `in_flight == NF527` (192 open addresses); NF525's `PORT_SCREEN.tsv` `verdict == candidate` (322 pairs of the 532;
  317 same class). The other 210 pairs are screened out: t3 118, inherited_slot 64 (R525-3), folded 12, fixed 11, header_lane 3,
  stay-off 2. They keep their category's package (`in_flight == NF525screen:*`; mostly P5a and P4 after their T3 line is read).
- **Recipe:** NF524's: probe the leaf first (`probe524.sh`), port the row onto the header with the landed sibling's preamble, slot
  lines by `witness501s.py`, hand table lines for the slots. Batches of 30 to 50 by header (NF527's brief).
- **Yield:** 14 to 20 a round today; 30 to 40 with the batch chain tool (section 5, T1). Basis: 18 of 22 probed rows ported (NF524
  14 of 18, +15; NF525 4 of 4, +4). Whole pool: about 260 agree_pdb if the 82% holds.
- **Depends on:** headers in edit by a header round. **Stop:** fewer than 15 rows in a batch (NF527's rule).
- **Byte risk:** sizeof moves from a truncated stand-in to the PDB-sized class (R515-2); implicit operator= / copy ctor expanding
  through header members (NF524: 56 v 27 bytes on 0x0052E7A0). Probe before batching. Never make a symbol two-target (R525-2).

### P3. Fold proofs — naming lane, compile-light
- **Selector:** categories `G2_rtti_conflict_fold_proof` (75) and `G1_pdb_multi_ruling` (45).
- **Recipe:** R498-5: compile both PDB-named bodies with the row's flags; if both grade at the address with equal bytes and
  relocations, add a `fold_list.tsv` line. For G2 the derived class's `??_G` must fold onto the base's. Pull the 71 `route4-identity`
  T3 lines with the batch.
- **Yield:** unknown. One landed by hand (0x00A01C10); the fold tool gave 0 of 44 on another shape (NF503). NF498 judged 26 of 43
  multi-PDB pairs plausible folds. **Sampling step:** five G2 pairs first (10 compiles, one round). Three or more equal: run all 120
  (expect 55 to 65). Fewer: G2 goes to P5a as class units, G1 stays a per-pair ruling.
- **Depends on:** RP-8 (given: yes after the five-pair sample; **each folded name must be in a PDB set**, checked per line). No header
  work.
- **Stop:** the sample gives fewer than three equal pairs; after that, two consecutive batches of 20 pairs under 5 equal.
- **Byte risk:** none to landed rows (no row changes); the risk is a wrong fold line, covered by the two-body grade.

### P4. Respell on a header the row already includes — naming lane (also the R521-2 calibration pool)
- **Selector:** `package == P4_included_header_respell` (501); start with `t3 == "" && hold == "" && hdr_declares == y` (about
  225). The unverified `pdb_scope` rows do not belong here (3 of 241 include their class header); they go with P5a.
- **Recipe:** replace the row's stand-in scope (`X_Methods`, a free function taking `X*`) by the header's member; where the object is
  equal under an undefined-symbol map, record the row as a rename-only calibration row (R521-1).
- **Yield:** 3 to 16 a round at 20 rows gated, a guess between two bases: 12% (HP7's unscreened local-model ports) and 82% (the
  slot-screened pools). My text screen is weak (calibration: of 15 "declared", 6 plain, 8 opt-in, 1 missing). The first batch of 30
  is the measurement.
- **Depends on:** nothing for the 225; the 203 T3 rows need their line read first. **Stop:** a batch under 40%.
- **Byte risk:** a member call replacing a free call can change register use only if the stand-in differed in convention; leaf
  raw-equal decides.

### P5. Ports onto a header the row does not include — naming lane, then header rounds
- **Selector P5a:** `package == P5a_port_onto_existing_header` (target class has an engine header, `row_includes_header != y`, not
  in flight); feed order: `in_flight` starts with `NF525screen:` and T8-screened rows first. Plus `OUTSIDE.tsv` `group == pdb_scope`.
- **Selector P5b:** `package == P5b_port_needs_new_header` (`header == ""` for every scope component), grouped by `target_class`.
- **Depends on:** P5a on T8's screen (ranking only) and on no header round except for rows the screen calls "no" (to HEADER_QUEUE);
  P5b on a header round per class group. The header agent and a naming agent never hold the same header in one round.
- **P5a (2,121 open addresses, plus the 241 unverified `pdb_scope` rows):** the P2 recipe. Order: rows whose header already has a landed
  includer of the same class (a sibling form to copy), then by opt-in macro family, then the rest. 380 carry T3 lines.
  - **Yield:** 3 to 16 a round today (12% to 82% of 20 rows), double with the chain tool. First pass over the package: between about
    250 (12%) and 1,480 (70%); a guess until T8's screen has run on it. Screening first (T8, then NF525's screen script) is what
    moves a row from the 12% base to the 82% base, so P5a is always fed from a screened list.
- **P5b (439 addresses in 288 classes with no engine header on any scope component):** the header lane generates the header from Ego_r
  (`gen_class_headers.py`), with the includer proof (R523-2), in groups of 20 to 30 classes (about 12 header rounds, each unblocking about 37 rows). Then the rows are P5a rows.
  - Row-local respell stays allowed where the class is small and the model is already row-local (R520-2 i / iii, with a DEBT line).
- **Stop:** a header group whose first five rows all fail goes to holds with the failing gate named.
- **Byte risk:** the largest in the plan: vfptr placement, base-class layout, inline special members. Guarded by the size and offset
  asserts in both branches (RHP29-2), pk `--leaf`, the definer link, and equiv_check for any header edit.

### P6. Self retype and rename in place — naming lane
- **Selector:** `package == P6_self_retype_rename` (611: retype 561, rename 50); plus `OUTSIDE.tsv` `package == P6` (pdb_sig 493, pdb_letters 278, pdb_cc / pdb_classkey 11).
- **Recipe:** nf491's self-retype units (self and callers together), by family: pointer to reference of the same type, const,
  integer, enum first; class-type positions are ports (R491-4) and move to P5a.
- **Yield:** 20 to 40 a round on the easy families (nf491: 87 rows, +60), falling to about 5 on the residue (gen499: 63 of 1,244).
  Virtual-only letters are spent (NF505 / NF506 took them); the access route gave 0 of 64 (NF504), so the 278 letter rows are class
  units with their callers, about 5 a round.
- **Depends on:** RP-6 (given: yes) for the unverified rows; nothing else. Class-type retypes depend on P5a's header for that class.
- **Stop:** under 10 a round twice; the residue is re-filed under P5a by header.
- **Byte risk:** a by-value class parameter or return changes the call sequence; those are excluded by family.

### P7. Vftable emitters and the hidden slot exposure — naming lane, started by a compile-only derive
- **Selector:** category `A1v_vftable_binder_models` (225 unlanded `??_7` targets, 245 emitter rows); `HIDDEN_SLOT_EXPOSURE.tsv`
  grouped by `witness` (694 emitter rows, 1,966 pairs on 1,585 agree_pdb targets; 685 unverified targets get a name the same way).
- **Recipe:** port the emitter (a ctor or dtor row) onto its header so every slot of the vftable it emits carries the retail name;
  the landing records the row's slot pairs (RHP26-1). Order: emitters by pairs fixed per row. The four NUISystem emitters
  (0x0055A9C0, 0x0053B7F0, 0x00545720, 0x005483C0; 305 pairs) need a real NUISystem class branch on their flat generated headers:
  **RP-9 is no** (a local-model respell breaks the shared-headers rule), so they are HEADER_QUEUE items and leave this package until
  that header round lands.
- **Yield in today's count:** about 0.3 agree_pdb per emitter row (225 open targets over 694 + 245 rows), 3 to 6 a round (HP25 to
  HP28 units). **Yield in the slot-honest count (P0e):** about 2.8 addresses per emitter row.
- **Sampling step that sizes it:** finish the derive on the 1,151 remaining prefilter rows (batches 012 to 017, compile-only, no
  locks, about half the compile time HP27 spent on 2,400 rows; run it in the coordinator's idle compile slot). Then decide on the
  18,041 `virtual`-text rows from the pair rate of those batches.
- **Unlanded targets (225 `??_7`):** nothing is landed for a vftable; the rows edited are its 403 landed binder rows (the emitters:
  ctors, dtors and rows that store the vfptr), all landed. The target closes when every emitter spells the PDB `??_7`.
- **Depends on:** RP-2 (given: record at landing; the slot-honest line is labelled a lower bound); the NUISystem header round. **Stop:** none; it ends when the slot-honest count equals the plain count.
- **Byte risk:** as P5a; an override list changes vftable order (RHP10-7 probe, RHP25-4 control).

### P8. Caller ports (T1) — naming lane
- **Selector:** `package == P8_caller_ports` (1,507 targets, 1,772 caller rows). Census verdict of the worst caller: needs_port 571,
  held_t3 323, other 355, hdr_unincluded 72, not in the census 152.
- **Recipe:** group the callers by the header of the callee's class (the census' `thdr522`); port the caller's model of that class
  onto the header (P2 recipe). The T3 line sits on the target, not on the caller: only about 420 targets have a T3-listed caller. Pull
  the target's line at landing (R521-3).
- **Yield:** 8 to 15 a round. Rename-only gave 3 rows over two rounds, so this is priced as ports with a 50% rate: a caller often
  models several classes locally.
- **Unlanded targets (85: 78 datums, 6 functions, 1 RTTI datum):** they close **without a callee row**. T1 means the PDB spelling
  is already known from a caller; the fix is in the 246 landed binder rows that spell it otherwise (every one is landed). A datum
  never gets a row; the 6 functions are not in the landed catalog, and landing them is byte-matching work outside naming: the
  address closes on the callers alone, and the tracker measures the self when a row lands later.
- **Depends on:** P5a for the same header (a caller port is cheaper once the header has landed includers). **Stop:** under 5 twice.
- **Byte risk:** as P5a, on a row that is otherwise done; the HEAD = new vland and leaf raw-equal are the guard.

### P9. Self letters (T2) — naming lane, run with P6
- **Selector:** `package == P9_self_letters` (27; 25 carry a T3 line, 26 have a class header).
- **Recipe:** a class unit per address: respell the self's access / const letters to the PDB spelling and, in the same unit, every
  caller's model of that member (R507-1 two-self units, R507-3 census of rows naming the class); where the class has a header, the
  unit is a port onto it (P5a recipe). Pull the T3 line at landing.
- **Yield:** 2 to 5 a round. Basis: the access route by generator gave 0 of 64 (NF504); hand units gave 2 to 3 a round (NF507 Q -> U
  units, NF508).
- **Depends on:** the T3 line of each address read first (25 lines); P5a's header for the class.
- **Stop:** two rounds with no landed unit: the rest waits for its class's P5a batch.
- **Byte risk:** none in the function (letters do not change code); the risk is a caller model that must gain a friend or a base to
  reach a private member, which is a model change: leaf raw-equal and the strict check decide.

### P10. STL instances — naming lane, ends as agree_std
- **Selector:** `package == P10_stl_instances` (3,605: `C2_stl_instance` 2,260, `C2s_stl_standin` 1,345).
- **Recipe:**
  - 1,939 addresses already have a marker-free std self; only the callers disagree. Port each caller's stand-in container onto the
    STLport type (the element type is proven by the self). Batch by caller row.
  - The rest need the element type first: derive it from the caller's field type in the PDB layout, with NF518's guard (the FableWin
    spelling and a retail call-site census), then respell self and callers as a unit.
- **Yield:** agree_std, not agree_pdb. Unmeasured as a batch; single units closed 1 to 3 a round (HP19, HP20, NF518). Plan on 10 to
  20 a round once a caller-port batch has run; the first batch of 50 is the measurement.
- **Depends on:** T5 for the generated part; no header round (STLport headers exist). 59 addresses have T3 lines to read first.
- **Stop:** under 8 a round twice: the residue is registered (state 2) per element-type family.
- **Byte risk:** STLport out-of-line helpers (`_M_insert_overflow`, `clear`) appear as pick-any copies; RHP23-2 / RHP26-3 forms.

### P11. Template instances — naming lane
- **Selector:** `package == P11_template_instances` (1,342: E3 623 with a PDB target, C1 719 CCountedPointer instances without).
- **Recipe:** E3: respell the stand-in self as the PDB instance (CCountedPointer / CArray / GetDef), the drawer DeleteData / Reset
  form. C1: derive the pointee from the owner's field in the PDB layout; a one-PDB instance name is proven (owner 2026-11-30),
  otherwise register.
- **Yield:** 4 to 10 a round by hand (NF515 to NF523: 2 to 9). A generated respell per template is the tool that changes this
  (section 5, T5).
- **Depends on:** T5; for C1, the owner class's layout in Ego_r (the pointee type); P5a where the owner's header is needed.
- **Stop:** per template family, under 5 twice. **Byte risk:** folded addresses (several element types at one address): apply the
  NF520 rule and list them instead of respelling.

### P12. Shared made-up templates — one ruling each, then generated
- **Selector:** `package == P12_shared_made_up_templates` (978: C3 760, C4 218). 645 of C3 share six names (AutoTinyCountedHandle::Reset
  279, CIVCP::Release 157, List::Clear 74, ...).
- **Recipe:** one identity ruling per shared name (RP-5), then a generated respell with the template argument from the caller. C4:
  187 already have a `??$` self, so only the callers change.
- **Yield:** 0 until the rulings; then 20 to 40 a round for the generated part (guess). Mostly agree_descriptive.
- **Depends on:** RP-5 (**deferred to phase 6**: the per-name evidence from NF498's SHARED_NAMES.md is brought then); T5. Until then
  nothing in P12 is briefed.
- **Unlanded target (1 `??_7`):** closed by its two landed binder rows, as in P7.
- **Stop:** a shared name whose ruling finds two or more real identities is split by caller class and each part re-filed (P11 or
  P13); a generated batch under 10 landed rows stops that name.
- **Byte risk:** a self rename changes a defined symbol and every referrer: full gates, with the old-spelling census (R522-6 / 8).
  Template identity changes can add pick-any copies (R524-1 reach rule).

### P13. Research once, then register — naming lane, last
- **Selector:** `package == P13_research_then_register` (4,882: D2 placeholders, X, and the 711 D0 unlanded vftables and datums,
  less the in-flight rows).
- **Recipe:** one research pass per class group: PDB object order and size (R497-1), the caller's use, the RTTI class of an unlanded
  vftable (21 have one with a PDB `??_7`). No second source: a registered best guess in retail's style, renamed away from
  placeholder spellings, with its `descriptive_names.tsv` line.
- **Yield:** agree_pdb about 5% (2 to 15 a round was the measured range of the order method). The rest is agree_descriptive at the
  rate the rename gates allow: 15 to 20 a round at full gates, 40 to 50 if RP-3 lets a defined-symbol rename use reduced gates.
- **Unlanded targets (711: 387 datums, 307 `??_7`, 17 functions):** none gets a row. Each is closed in its 1,002 binder rows, all
  landed: the vftable or datum name follows the class model of the rows that emit or reference it, so the address closes when those
  rows are ported or respelled (a vftable with its class's P5a / P13 work, in the same unit). Where the binder itself is open
  (standin 338, split_unknown 179, split_fixable 69 of the 1,002), the two close together as one unit. No emitter row is unlanded.
  The 17 functions close on their callers alone, as P8's.
- **Depends on:** phases 1 to 6 (it reads what they landed); **RP-3 is deferred until phase 7**, and the ten calibration rows must
  include defined-symbol renames first; until then every rename here takes the full gates. P0d's screened-out names arrive here.
- **Stop:** one pass per address (plan section 6 rule kept).
- **Byte risk:** renames only, so the function bytes cannot change; the risks are a missed referrer (old-spelling census) and two
  addresses given one name (name_gate, the tracker's new-split check).

### P14. libpk / GameCODA — naming lane, last
- **Selector:** `package == P14_libpk_coda` (2,966; plus 388 unverified in the same range).
- **Recipe:** match CODAApi.lib members by order and size; rows the linker took from a library become `toolchain_library` rows by
  `lib_verify.py`, which needs no name work. Else registered.
- **Yield:** about 3% by name (the SDK matched 79 names); the rest as P13. Each closed parent also closes its funclets under RP-1:
  712 open funclet rows hang off P14 parents, so P14 is worth 2,966 + 712 open addresses.
- **Unlanded targets (9 functions):** closed on their 21 landed caller rows, as P8's.
- **Depends on:** `FABLE_THIRDPARTY` holding CODAApi.lib and the libpk objects for `lib_verify.py`; RP-3 (deferred to phase 7).
- **Stop:** one order / size matching pass per object file; an object with no member match after it is registered whole.
- **Byte risk:** renames only for registered rows; a row re-graded `toolchain_library` must reproduce under `lib_verify.py` or it
  keeps its current grade.

### H. Header rounds (one header agent replaces one naming agent for a round)
- **Selector:** `naming/HEADER_QUEUE.tsv` (24 items today: 0x00436560, 0x00548790's 14 accessors, 12 "no" pairs, 10 inconclusive).
- **Trigger:** 30 queued items, or a P5b group of 20 to 30 classes ready. Expected every 6 to 8 naming rounds.
- **What each unblocks:** today's queue 17 open addresses plus 0x00548790; each P5b group about 25 classes and 37 rows; the 156
  unscreened generated-header pairs (sampling step: HP30's screen on them, one round of clang compiles, before any is queued).
- **NUISystem branch (RP-9: no local respell):** a real class branch for the four flat generated NUISystem headers (CDraggable,
  CList, CSpellContainer, CMovie; RHP28-2's 155 slots) is queued here; it unblocks 305 hidden slot pairs and three CHoverable rows.
- **Yield:** a header round lands few addresses itself (HP28 +6, HP29 +18, HP30 about +5). Its yield is what it unblocks: today's
  queue 17 open addresses; about 37 rows per P5b group; 305 pairs for the NUISystem branch.
- **Depends on:** the naming lane's hold reasons (each item names the row and the declaration); no ruling.
- **Stop:** an item that fails its includer proof twice goes to HOLDS.tsv with the failing includer named.
- **Byte risk:** the widest reach in the plan: one header line recompiles every includer. Guard: add-only opt-ins with the default
  branch HEAD's text, asserts pinned (RHP29-3), equiv_check 0 differing with a planted token flagging.
- **Recipe and gates:** one add-only opt-in per item (the default branch is HEAD's text), or a header generated from Ego_r for a
  P5b class; equiv_check on a per-entry mirror (RHP26-4); every includer compiled before and after; the first definer row lands with
  the opt-in (RHP25-1).

## 3. Schedule (two slots, N1 and N2; header groups disjoint)

**Split rule for disjoint work.** N1 takes target-class headers that sort below `CF` (case-insensitive: `C3D*` to `CE*`); N2 takes
`CF*` and above, the `N*` namespaces and classes with no header. Measured on P4 + P5a: 1,308 against 1,314 rows. A row whose headers
fall in both halves goes to the agent that owns the row's own class. Each brief names its package and its header list.

**Unit of the table:** a round-pair is both slots doing one round. Each span is edit rows / (rows per round x 2), for 40 rows a
round (the chain tool and reduced gates in place) and for 20 (today). The no-PDB phases use 50 and 20.

| Phase | N1 | N2 | Edit rows | Round-pairs (fast to slow) | Cumulative | Expected in the phase |
|---|---|---|---:|---|---|---|
| 1 (running) | P2 (NF527), then the P3 five-pair sample | P1 (NF526) | 322 + about 200 | 7 to 13 | 7 to 13 | agree_pdb +360 to +430 (P2 about 260 at 82%; P1 "yes" about 38, "opt-in" 64 to 129). Coordinator: P0a (92 unverified funclets closed now; the rest follow their parents), P0c, P0e (labelled a lower bound), slot derive batches 012-017. NF526 and NF527 keep their current pools |
| 2 (the `CF` split starts here, RP-7) | P4, lower half; P3 if the sample passed | P4, upper half | 501 + 120 | 8 to 16 | 15 to 29 | agree_pdb +60 to +390 (12% to 78%) plus 0 to 65 folds; the ten R521-2 calibration rows; coordinator: P0d, P0b rerun |
| 3 | P6 (open rows) with P9 | P6 (unverified pdb_sig / letters) | 611 + 27 + 782 | 18 to 36 | 33 to 65 | agree_pdb +200 to +550 (a guess: easy families first, then units) |
| 4 | P5a, lower half | P5a, upper half; a header round every 6 to 8 rounds (12 in all: HEADER_QUEUE, then P5b groups) | 2,121 + 241 + 439 | 35 to 76 | 68 to 141 | agree_pdb +340 to +1,950 (12% to 70%); the T8 screen decides which |
| 5 | P7 emitters (694 hidden + 245); the four NUISystem emitters wait for their header round | P8 caller ports (1,773) | 2,712 | 34 to 68 | 102 to 209 | agree_pdb +600 to +900 in today's count (a guess); the slot-honest count gains about 1,900 more |
| 6 | P11, then P12 once RP-5 is ruled (brought with per-name evidence at the start of this phase) | P10 | 1,342 + 979 + 3,605 | 59 to 148 | 161 to 357 | agree_pdb about +400; agree_std up to +3,605 |
| 7 | P13 | P14, then P13 | 5,106 + 2,965 | 81 to 202 (the fast end needs RP-3, ruled at the start of this phase) | 242 to 559 | mostly agree_descriptive; agree_pdb about +330; 731 open funclets close with their parents (712 in P14) |

- **Second passes:** the holds of each phase (INVENTORY: about 5,100 addresses on the first-pass rates) are re-filed at the phase's
  end: a hold that names a header item goes to HEADER_QUEUE, the rest runs first in the next phase's batches (an item carried twice
  runs first or goes to HOLDS.tsv, as today). The cumulative column does not include them; at the first-pass rates they add about a
  quarter to phases 2 to 5.
- **Re-rank:** rerun `inventory_refresh` every four round-pairs and move a package up when its last batch beat the package ahead.

**Rounds to the end, as arithmetic, not a forecast.**
- PDB side (phases 1 to 5): about 7,840 row edits, 102 to 209 round-pairs.
- No-PDB side (phases 6 and 7): about 14,000 row edits, 140 to 350 round-pairs.
- So the queue is about 240 to 560 round-pairs before second passes. The levers that decide which end: the chain tool (T1), the
  screen (T8), and in phase 7 the reduced gates for renames (R521-2, RP-3).

**How the no-PDB packages end.**

| End state | Addresses (estimate) | From |
|---|---:|---|
| agree_std | about 5,060 | P10 3,605, P0 1,461 (the 731 funclets only as their parents close) |
| agree_pdb by derivation | about 700 | P11 C1 about 180, P13 about 240, P14 about 90, P12 about 190 |
| registered best guess (agree_descriptive) | about 8,900 | the rest of P11 C1, P12, P13, P14 |
| permanent debt | 0 by rule; 19 holds today | a best guess is always available (owner 2026-11-25) |

If RP-3 is refused and the tail is not worth full gates, the fallback is to leave the 8,900 as `standin` / `split_unknown` debt and
say so in SUMMARY.md. These estimates are guesses from the first-pass rates in INVENTORY.md; no batch has measured them.

## 4. What is kept and what is dropped from the 2026-11-29 plan
- **Kept:** the three end states (section 2); the stop rule that a PDB-target family never goes to a best guess; one research pass
  per address; the burn-down table; section 7 (Codex rows, 0x00BF8810, MakeOne) and section 8 (coordinator rules).
- **Dropped:** the twelve NF498 streams as work packages (the `stream498` column keeps them for comparison); the generator phases;
  Phase B header health as a gate (RHP9-1 stopped it; HP30 shows declarations are mostly there); Phase D's full witness pass (hit
  rate 9.8%; replaced by the slot derive in P7); T1 as a recipe (R521-2), now P8 by header.
- **Changed:** G (rulings) is split into fold proofs (P3) and class units (P5a); D is split into compiler-generated (P0), STL
  stand-ins (P10) and research (P13); B and E are regrouped by what the row already includes (P4 / P5a / P5b).

## 5. Tooling the plan needs, ranked by time saved
Rank: T1, T8, T2, T3, T4, T5, T6, T7, T9 (T8 moved to second after NF525's screen showed what screening is worth).

| # | Tool | Spec | Saves |
|---|---|---|---|
| T1 | `batch_chain.py` | One command for a 50-row batch: vland HEAD and new, leaf raw-equal, `.drectve`, strict r449d, pk `--leaf`, objgate with R524-1's reach rule, slot reader, table re-derive, definer link with a planted control, tracker dry run with the expected moves read from a file. Unattended, one compile at a time, resumable, writes the land_scripted run dir. NF524's `chain524.sh` is the base | Doubles rows per round; every row-editing package |
| T2 | Tracker funclet rule and slot sidecar | P0a and P0e in `naming_status.py`, each behind a flag with a per-address compare | 1,372 addresses, no compile |
| T3 | `inventory_refresh.sh` | Tracker with `--dump-rec`, then `classify.py`, `package.py`, `report.py`, `mkinv.py` (this folder's `tools/`, moved into the lane tools); diff the package counts against the last run for the burn-down table | The selector for every brief |
| T4 | `sibling_form.py` | For a row and a target header: the landed rows that include the header with their opt-in preamble lines, ranked by same class, then same macro family | The probe step of P2 / P4 / P5a (NF524 reused a landed form on all 14 rows) |
| T5 | `gen_instance_respell.py` | For a template family (CCountedPointer, CArray, STLport vector / list / tree): self and caller respell from an element type, with the NF518 guard (FableWin spelling, call-site census) | P10, P11, P12 |
| T6 | `mapeq` as a gate | NF522's `mapeq522.py` made a lane tool: decides rename-only by the object test and counts calibration rows | The reduced gates |
| T7 | `t3_pull.py` | For a batch: the T3 lines on its targets and callers, written as T3_PULL.tsv; and the P0c stale check | Removes the most common lander hold |
| T8 | `hdr_screen.sh` | HP30's clang MS-ABI screen and NF525's PORT_SCREEN as one tool: declared plainly, under which opt-in, or missing; T3, inherited-slot and folded verdicts | Moves P4 / P5a rows from the 12% base to the 82% base; sizes the 156 generated-header pairs |
| T9 | `fold_pair.sh` | Compile two bodies with one row's flags, compare bytes and relocations, emit a fold_list line | P3 |

## 6. Rulings (coordinator via the advisor, 2026-11-30)
| # | Question | Ruling |
|---|---|---|
| RP-1 | May a funclet thin row count as done by a tracker rule? | **Yes, with a parent condition.** A funclet closes as agree_std (kind `funclet`, its own SUMMARY line) only when its parent is closed; otherwise it closes with the parent. Done before the rule runs: the PDB grep (`__ehhandler$` 0, `__unwindfunclet$` 0 in each of the three sets); the expected list `FUNCLET_PARENTS.tsv` (92 rows move today); the planted controls in P0 |
| RP-2 | Hidden slot pairs: record first or fix first? | **Yes to the default:** RHP25-5 stays, a row's pairs are recorded at its landing, and the slot-honest line is printed beside the plain one, **labelled a lower bound** |
| RP-3 | Reduced gates for a defined-symbol rename? | **Deferred until phase 7.** The ten calibration rows must include defined-symbol renames first; until then full gates |
| RP-4 | Register the 1,085 no-hint unverified names on a scripted search? | **Yes, with a name screen:** placeholder patterns (`vfunc_N`, address suffixes, stand-in markers) go to P13; a random 30 are read before the bulk write |
| RP-5 | Identity rulings for the six shared made-up template names | **Deferred to phase 6;** the per-name evidence is brought then |
| RP-6 | Do the 1,023 near-PDB unverified addresses join the queue? | **Yes** |
| RP-7 | The `CF` header split for two naming agents | **Yes, from phase 2.** NF526 and NF527 keep their current pools |
| RP-8 | A derived `??_G` folded onto its base's body as a fold_list line? | **Yes, after the five-pair sample.** Each folded name must be in a PDB set |
| RP-9 | The four RHP28-2 NUISystem emitters (305 hidden pairs) | **No** local-model respell (it breaks the shared-headers rule). The NUISystem branch goes to HEADER_QUEUE as header-lane work |
