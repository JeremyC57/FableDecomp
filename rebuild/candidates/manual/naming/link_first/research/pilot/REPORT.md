# Link-naming automation pilot: report (RP1, 2026-12-20)

## For the owner, in plain words
- **What was asked.** Can the rest of the link-breaking naming work (4,727 open addresses) be researched once and then applied by a tool?
- **Short answer.** About half of it, and only if you allow one thing: generated stand-in names that end in the address, for functions whose real name cannot be found. Without that, a tool can finish under 5 %.
- **The research step works.** It is now one command, takes under a minute, and covers all 4,727 addresses with their evidence.
- **Why only half.** 2,159 addresses (46 %) have no name evidence of any kind; 1,181 of them are not even referenced by the game's code. They break the build only because many rows share one made-up name. Giving each its own name is a one-row rename that cannot change the compiled bytes. Finding their real names is not possible from what is on disk.
- **What has a retail name with evidence.** 1,236 addresses (26 %). Only 217 of them are a plain rename. The other 1,019 need the function or its caller moved onto a shared header first, which is the hand work the agents do now. 370 of the 1,236 rest on one untested source (a caller's spelling).
- **What stays with agents.** About 2,260 addresses (48 %): the 1,019 above, 695 where callers already agree on a made-up name of a different shape, and 548 where no rule can say which side is right. The table gives the agent the evidence for each, so the research is done, but the edit is not automatic.
- **Your decision.** Section 4 gives three naming options with counts. Option (iii), with a short reviewed table of name stems, is the only one a tool can do without judgement.
- **Not done in this pilot.** Nothing was compiled or gated. The apply tool is a spec, not code. The caller-binding recipes have no backtest.

## 1. What was built
- `tools/build_index.py`: one pass over the exe, the census cache, the tracker, the PDB name sets, the symbol map and the row sources (25 s).
- `tools/evidence.py LIST.tsv OUT.tsv`: the evidence table and a recipe per address (10 s for all 4,727). `--holdout N` scores the object-order rule.
- `tools/backtest.py`: scores the name recipes against the landed kits' RENAME.tsv. `tools/summarize.py`: tier counts and the family table.
- Full run: `S=<scratchpad> python3 tools/build_index.py && python3 tools/evidence.py OPEN_ALL.tsv EVIDENCE_ALL.tsv`.
- Outputs: EVIDENCE.tsv (100 sample rows, 37 columns), EVIDENCE_ALL.tsv (4,727), FAMILIES.tsv (52 families), BACKTEST.txt, RECIPES.md, VERIFY20.md.

## 2. Automatable fraction
Tier A = evidence-backed name, rename-only edit. B = rename-only edit, link-only stand-in name. C = name known, a port is needed. C2 = link-only name, a port is needed. D = hand.
"Rename-only" is tested mechanically: same kind of symbol, no template instance, equal signature once named types are masked.

| tier | recipe | sample (100) | all 4,727 | confidence in the name |
|---|---|---:|---:|---|
| A | R2 tracker PDB spelling, same source form | 1 | 136 | high; medium where twinned |
| A | R1 RTTI deleting destructor, class rename | 2 | 38 | high (backtest 17 / 0) |
| A | R4 symbol map proven, same form | 0 | 25 | at most 96 % (backtest 704 / 28, an upper bound: some kits predate the map, and one map source saw the tracker) |
| A | R3 self already right, caller rename | 1 | 6 | high |
| A | R12 / R5 / R7 | 1 | 12 | 93 % / 97 % / untested |
| **A total** | | **5** | **217 (4.6 %)** | |
| B | R9 unique stand-in | 40 | 2,159 | link-only |
| B | R8b / R8c self takes the callers' spelling, same form | 2 | 89 | link-only |
| **B total** | | **42** | **2,248 (47.6 %)** | |
| C | R8a caller spelling is header-made, self moves onto the header | 8 | 370 | medium, one source, untested |
| C | R2 with a form change | 4 | 272 | high / medium |
| C | R3 self already right, caller port | 3 | 206 | high |
| C | R3c, R4, R1, R1b, R12, R5, R7 with a port | 7 | 171 | mixed |
| **C total** | | **22** | **1,019 (21.6 %)** | |
| C2 | R8b / R8c, the callers' spelling has another form | 16 | 695 (14.7 %) | link-only |
| D | R3b unify to self: direction not decidable | 10 | 423 | hand |
| D | R10, R10b, R11, R6 | 5 | 125 | hand |
| **D total** | | **15** | **548 (11.6 %)** | |

The sample and the full run agree within sampling error (5 / 42 / 22 / 16 / 15 against 4.6 / 47.6 / 21.6 / 14.7 / 11.6 %).

**Two corrections made during the pilot, both downward.** The first cut called 80 % mechanical. A hand check and a form test moved three buckets:
- "Self already right" (R3, 212): the name is right, but in 206 the caller's edit is a port (the caller uses a local class, or its declaration changes template arguments or signature). 6 are a plain rename.
- "Group 2 unify to self" (R3b, 423): six sample rows checked by hand gave 2 right, 2 wrong direction, 2 undecidable. No rule picks the side. It is not mechanical.
- "Self takes the callers' spelling" (R8b / R8c, 784): only 89 keep the self's form.

## 3. Projection to the 4,727, as a range
The whole queue was run, so the tier counts are measured. The uncertainty is how many rows pass the gates.
- **With the stand-in ruling: about 2,400 to 2,470 (51 to 52 %).** Low end: single-row edits with no caller edit: 2,235 tier B rows with no binder, plus 145 tier A self respells that are "high" and have no twin. High end: all of A and B (2,465).
- **Without the ruling: 145 to 217 (3 to 5 %).**
- **Research saved, edit still by an agent: 1,714 (36 %)** in tiers C and C2. The table names the target spelling, the callers to carry, the twins, the header and the probe's break. An earlier measurement (link_first README: 620 of 802 renames clashed with caller-row copies) says most of these will not pass as a scripted rename.
- **Hand: 548 (12 %).**
- Family structure: the 52 big families hold 2,305 addresses, and 25 of them take R9 for 90 % or more of their members. So the families are where the tier B count comes from; they do not add named rows.

## 4. R9 and the other link-only names: what the owner rules on

### 4.1 Do they really break the link?
Read from the COFF scan of the built objects (`link_probe2/coffonly/duplicates.tsv`, at c5f33c0efc), not from tracker status.

| R9 bucket (how the exe uses the address) | count | strong, same spelling at other addresses | pick-any, differing | pick-any, identical | not in the probe |
|---|---:|---:|---:|---:|---:|
| unreferenced (no call, table or immediate) | 1,181 | 1,177 | 4 | 0 | 0 |
| only in tables with no RTTI | 711 | 711 | 0 | 0 | 0 |
| only an immediate reference (callbacks, pushes) | 125 | 125 | 0 | 0 | 0 |
| called | 78 | 74 | 1 | 1 | 2 |
| RTTI vftable slot | 64 | 64 | 0 | 0 | 0 |
| **all R9** | **2,159** | **2,151** | **5** | **1** | **2** |

- A strong definition that nothing references still collides: LNK2005 for every extra definer. So 2,151 break the link outright.
- The 5 differing pick-any ones link, but the linker keeps one body for all addresses, which is wrong code.
- At most 3 (1 identical pick-any, 2 not in the probe) may need no rename. They should be re-read after the next probe.
- R8b (269): 261 strong, 8 differing pick-any. R8c (515): 266 strong, 228 not in the duplicates table (wrong bindings, group 2). R3b (423) is mostly group 2: no duplicate, the callers bind elsewhere.
- Only 10 of the 2,159 R9 addresses have a landed binder of their spelling. For the rest the rename touches one row.

### 4.2 Naming options
| option | what it is | addresses it can cover | tool without judgement? |
|---|---|---:|---|
| (i) | A descriptive name from behaviour, in the class's style, as agents write today (descriptive line, basis made-up) | all 2,159 in principle | **No.** It needs someone to read the body. The catalog already has a behaviour label for 1,742 of them, but 1,410 of those end in the address already (`CIVCountedPointer_Release_004044d0`), 195 are shared between addresses, and only 137 are unique without an address. These labels are propagated across identical bodies and are often wrong (0x00428D39 is labelled `CAction` scalar deleting destructor; nothing references it). 417 have only `sub_<addr>`. |
| (ii) | A class-derived name where the class is known | 64 by RTTI vftable (sound); 4 by a ctor storing the table at slot 0 (sound); 427 by a ctor store off slot 0 (**unreliable**: the table walk merges tables, see VERIFY20 row 17) | **Partly.** The class is mechanical for 68. The method name is still made-up. Putting a made-up virtual on a real class's shared header is a header edit with includers, not a rename. Deleting destructors are the exception: 133 R9 rows have the shape and a stored table; with a ruling that a table's class is the class its ctor row uses, even a made-up one, they become `??_G<class>` (port form). |
| (iii) | A generated stand-in: `<stem>_<address>`, same signature letters as today | all 2,159, plus the 8 R8b / R3b names that carry `Unproven` | **Yes.** The edit changes identifiers only, so the bytes cannot change. Example: `?Release@CIVCP@@QAEXXZ` at 0x004299F0 becomes `?Release@CIVCP_004299f0@@QAEXXZ` (row-local class renamed). |

- The weak point of (iii) is the stem. Today's stems are shape-cluster labels, and some name the wrong class (`CTCCarryable_OnKill` on 135 unrelated bodies, `CLandscapeBackgroundPatch_vector_deleting_destructor` on 199 deleting destructors of other classes, `OnInitialActivate(CTCVillage*)` on 37).
- Proposal: one reviewed table, `FAMILY_STEMS.tsv` (old self spelling -> neutral descriptive stem, e.g. `ScalarDeletingDestructor`, `CountedPointer_Release`, `List_Clear`). 52 lines cover 2,305 addresses; about 400 lines cover every shared stand-in in the queue (394 distinct collision selves). That is the judgement, made once per family instead of once per address. The tool then writes `<stem>_<addr>` and a descriptive_names.tsv line per address, basis `made-up:family-stem`, note naming the family and what the exe shows (unreferenced / table slot / class).
- This form is already common in landed code (`Dest_val_0043cfd0`, `SortTreeRecursively_00436900`, `CRetailTree_erase00510da0`). It differs from the forbidden `VirtualNN_<addr>` / `Unproven` in that the stem says what the function does. Whether an address suffix is acceptable at this scale is the ruling.
- Under the standing rule these are made-up names: used consistently, one per address, listed with their basis. They would be about 2,250 new descriptive lines (the file has 3,243), and must be counted apart from proven names.

## 5. What stays manual, and why
- **R3b (423).** Self and callers disagree and neither is header-made. Checked by hand, the right side is the self, the caller, or neither (VERIFY20 rows 21-26).
- **R10 (61), R10b (1), R11 (26), R6 (37).** The break is a non-row copy, a C decoration, or two header-made spellings that disagree; or the only name is a symbol-map candidate (backtest 17 / 5 for the better class, 41 / 33 for the rest).
- **Tier C (1,019) and C2 (695).** The name (or the callers' agreed stand-in) is known but the edit is a port: a free stand-in becomes a compiler-generated destructor, a template instance, or a member of a class with a shared header. Each needs the form the rulings prescribe (explicit instantiation, DEFDTOR harness, R4b caller declarations), and the 6b copy check decides.
- **Twinned template instances.** 62 of the R2 names and 17 of the 28 symbol-map backtest errors sit on byte-identical bodies. The element-run ruling needs label_trust and a run check per pair.
- **Inlining differences read as spellings** (VERIFY20 row 12): a caller that calls `??0list` where retail called the base ctor. The table cannot tell this from a mangling variant.
- **Deleting-destructor families beyond R1 / R1b** until main rules on made-up table classes; the gthin history says these fail on their ctor models.

## 6. Risks
1. **Wrong names presented as proven.** Measured error: symbol map 3.8 %, R12 7 %, object order 3 to 6 %. R2 (408, the largest evidence class) and all caller-binding recipes (R8a 370) have no backtest; 171 R2 names rest on FableWin alone. Twins, propagated labels (R12 trusts the landed label for placement) and a derived ctor storing its base's table (R1b) are the known failure classes. Mitigation: the tool lands only "high" rows without twins automatically (145 self respells); everything else goes through main.
2. **Gate cost and clashes.** The clash column found only 18 proposals already used by another address, but it cannot see pick-any copies inside caller objects; the earlier link_chunk run saw 620 of 802 renames clash. Every kit pays the full land_check. About 2,450 addresses at 25 to 100 rows per kit is 30 to 80 kits. A respelled self also carries every exact-spelling binder; only 13 of the 2,248 tier B rows have one.
3. **Stand-ins that look finished.** About 2,250 generated names would link, and the tracker would read them as named. If they count as done, the real-name work disappears from view. They need their own status and their own line in the dashboard. Stems from propagated labels would also spread wrong class names unless the stem table is reviewed.
- Byte-match regressions: rename-only edits should not change code bytes (reasoned, not measured here: no probe compile was run). Caller edits that change parameter types can (leafeq and the grade guard catch it; the row reverts). Size-TU rows (`#pragma optimize("s")`) emit differing pick-any copies when moved onto headers.
- Header purges: tier C adds includers to shared headers; step 4b must read 0 includers differ. No header edit is proposed for tiers A and B.
- Stale inputs: the queue is at d1bddab846, the link probe at c5f33c0efc, the symbol map at 7eefa5473e. LF19 and CX1k are landing kits now. The tool must rebuild the index at its HEAD and run reserved.py per kit.

## 7. Apply-tool spec
**Inputs.** EVIDENCE_ALL.tsv rebuilt at the kit's HEAD (index + evidence, under a minute); a fresh link probe for the probe columns; `FAMILY_STEMS.tsv` (reviewed); a recipe allow-list; the ownership lists (reserved.py, CX1_owned.txt, B's list).

**Lanes, kept separate** (as main asked):
1. **Lane G, generated stand-ins (R9 2,159; R8b / R8c same form 89).** Identifier-only rename of the self row (row-local class or function name, `// Leaf:`), a DESCRIPTIVE.tsv line per address, SELF_SYMBOLS / RENAME lines. No caller edit except the 13 rows with a binder. `respell_batch.py prep / build` with X_self lines. Kits batched by family and address band so one README describes one shape.
2. **Lane N, evidence-backed self respells (R1, R2, R4, R5, R12, R7 rename-only: 211; 145 at "high" with no twin).** X_self lines; the tool renames the row-local class or function and carries every exact-spelling binder (column `n_exact_binders`, re-read with curbind.py). README cites the evidence columns verbatim.
3. **Lane S, "self already right" (R3, 212).** Kept apart because the name needs no decision: the kit is binder-only (HAND.tsv `owner old new target`), no self or table change, no DESCRIPTIVE line. The tool can build the 6 rename-only kits. For the other 206 it writes the plan (which caller, which header, which declaration) for an agent; 118 of them also list the copy of the self spelling that stays behind.
4. **Lane U, "group 2 unify to self" (R3b, 423).** Kept apart because it must **not** be applied by rule: the tool writes both spellings, the probe line, the twins and the header-or-model reading of each side, and an agent picks the direction. A follow-up worth testing: compile the shared-header instance once per spelling and read which one the real header emits; that could settle the STLport cases (VERIFY rows 21, 23, 24).
5. **Lane C, ports (tier C 813 beyond lane S, tier C2 695).** Plan only: target spelling, header present or not, twins, binders, proposed form.

**Batching.** 25 to 40 rows per kit for lanes N and S (the size of today's respell kits); up to 100 for lane G, since each row is independent and one failing row reverts alone. One family per kit; the kit that moves a stand-in's last definer writes "link items cleared", earlier ones "definers reduced".

**Gates.** Unchanged: respell_batch's per-row proof (HEAD object against new object, rename map only), then land_check (4b, 5, 6b, 7b, 7d leafeq, 8 moves). No private tool copies. A row that fails is reverted and written to LEFT.tsv with its reason; two failures in a row on one shape stop that family.

**Mechanical acceptance per row, before the gate.** The new mangled name differs from the old only in identifier tokens (`same_form`; lane G: must hold, and a row that fails it leaves the lane); the new spelling is no other address's self and is bound to no other address; the address has no twin unless the recipe is G; the row's grade is MATCH or RELOCATION_MATCH.

**What main still reviews.**
- The stem table, once.
- The first three kits of each lane.
- Every row with confidence below "high", any twinned address, any `_G` / `_E` disagreement.
- 6b lines reading fewer identical copies than definers; RESIDUAL_OK lines.
- The tracker and dashboard counting of generated names.

## 8. Limits of this pilot
- No recipe was compiled or gated. "Rename-only cannot change bytes" is reasoning, not a measurement.
- The row-source form is read with regular expressions (local struct, namespace std, includes). The header-made / local-model split behind R8a, R3b, R3c and R8c is therefore approximate.
- VERIFY20 found 1 wrong fix kind and 1 first-cut error in 20, and the R3b check found 2 wrong directions in 6. The tier boundaries moved twice during the pilot; treat tiers C / C2 / D as one "agent" pool of about 2,260.
- The no-RTTI table walk merges adjacent tables; only slot 0 is trusted.
