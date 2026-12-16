# N1_TOOLS3: the shared gate counts NEQ_AMBIG, checks that HEAD-debt copies are unchanged, grades no-home copies, finds orphaned spellings, and stops reading a moved first definer as gained

Five patches against origin `18b78ddaea` (`patches/`). They change no tool until the coordinator applies them.
- Each patch passes `git apply --check` on that commit.
- The five apply together, and the result is byte-identical to the files that were replayed.
- Apply all five: patch 05 (`land_check.sh`) calls the helpers that 01-04 add.
- The test is `test_n1_tools3.sh WT [OUT]`. It prints `TEST_N1_TOOLS3_OK` (`logs/test_n1_tools3.log`).
- The patches also pass `git apply --check` at `eda1f3c721`, the tip at commit time; none of the five files changed after `18b78ddaea`. S2_E2W, S2_E2X and S2_STY landed after the replays and were not replayed.

| patch | file(s) | what | origin |
|---|---|---|---|
| `01_pk_all_nohome_reach.patch` | `pk_all/pk_all.py`, new `rebuild/oracles/nohome_copies.tsv` (header only) | `--nohome=FILE` grades booked no-home copies; `--reach-vtables` lets reach follow stored vftables and `??_E` aliases. Both are opt-in, so the default output is byte-identical | N1_DIS-3, advisor ruling (b) |
| `02_debt_copy_compare.patch` | `coordinator/kit/comdat_cmp.py` (options), new `coordinator/kit/debt_changed.py` | an owner's HEAD-debt copy must be comdat_cmp IDENTICAL to HEAD's own copy | coordinator ruling on fix 1 |
| `03_lnk_gained_moved.patch` | `coordinator/kit/lnk_gained.py` | a first definer that only moved is not a gained definer | N1_TCP-3 |
| `04_orphan_check.patch` | new `coordinator/kit/orphan_check.py` | census of every symbol whose last address the kit removes | advisor ruling, correction 2 |
| `05_land_check.patch` | `coordinator/kit/land_check.sh` | steps 3n, 3d, 5, 7 and 7b use the above | all |

Step 6b is not touched. No other pending tools kit edits these files: `tools02d`, `tools02f` and `tools02i`, which also edit `land_check.sh`, are already applied. Checked over `pending/2026-12-15_plan3/*/patches`.

## 1. Step 5 counts NEQ_AMBIG (N1_DIS-1)
- Step 5 used to count only pk_all verdict `NEQ`. A symbol with two or more table homes reads `NEQ_AMBIG`, so such a copy passed ungraded.
- `NEQ` and `NEQ_AMBIG` now count alike in both branches (new rows and owners), keyed address + symbol against HEAD as before, with the same `rmap` (TABLE_CHANGES `replace`) and PK_DEBT handling.
- The coordinator audited the landed batches: only g12 had `NEQ_AMBIG` lines, identical to HEAD's, so no landed kit gained one. That audit is the coordinator's; this kit did not reproduce it.

## 2. A HEAD-debt copy must be the same copy (coordinator ruling)
- An owner's NEQ / NEQ_AMBIG copy whose key HEAD's object also has is debt only when `debt_changed.py` finds it comdat_cmp IDENTICAL to HEAD's own copy. The comparison covers selection, size, bytes and relocation names, with `?A0x` normalised.
- HEAD's relocation names go through the kit's respells first: TABLE_CHANGES `replace`, RENAME.tsv, RENAMED.tsv -> the kit's SELF_SYMBOLS spelling, and the regenerated `$L` map.
- A changed copy counts as gained. The step line reads `<addr> debt copy changed: <symbol>`, and the summary prints `of them debt copies changed: N`.
- A copy made IDENTICAL to its home reads `EQ` in pk_all and never reaches this check: a fix, not a gain.
- The same check applies to the no-home copies an owner's HEAD object already emitted (`no-home debt copy changed`).
- Replays: `debt copies changed: 0` on 17 of the 18 replayed kits; N1_DIS is the one with 1. This is a sample of 17 kits, not a proof.
- Offline audit of the landed batches' `pk/` logs: 172 batches, 1,172 `pk` / `pkhead` pairs, 305 NEQ copies kept by key.
  - Only the size column is logged, so only a size change shows. There is 1: batch `2026-12-15_landing_p3_G01`, owner 0x008A8570, `??$GetAllThings<...>` at 0x005ED860. HEAD had a strong 26 B copy, the kit a pick-any 126 B copy, both NEQ against retail's 140 B.
  - The coordinator has booked it (T3, FINDINGS_LOG). A change that keeps the size cannot be seen from the logs.

## 3. No-home copies are graded (N1_DIS-3; advisor ruling (b))
- **The table.** `rebuild/oracles/nohome_copies.tsv` (`symbol shape source note`) is the one machine-read booking table. It is new and empty.
  - A kit adds lines through `NOHOME_BOOK.tsv` (step 3n, same columns).
  - A shape is `addr:<8 hex>` (a retail address the copy must equal) or `emitter:<8 hex>` (a landed row whose copy it must equal).
  - A shapeless line, or a second shape for a booked symbol, stops step 3n. The README escape and the T3-text bookings of the first draft are gone.
- **Grading (pk_all `--nohome`).** A NOADDR copy booked `addr:` is compared with retail there, relocation fields masked, and each relocation whose symbol the tables bind at exactly one address must reach that address. It reads `NOHOME_EQ` or `NOHOME_NEQ`.
  - Test C: `?GetPosition@CDataInputStream@@UBEKXZ` at 0x00405FA0 grades EQ. `??_GCDataInputStream@@UAEPAXI@Z` at 0x0040EC50 grades NEQ: the bytes are equal with relocations masked, but its call reaches 0x0099B510, not ~CDataStream 0x00993B10.
  - A copy booked `emitter:` reads `NOHOME_BOOKED`, and step 5 compares it with the emitter's HEAD-tree object (comdat_cmp).
- **Reach (`--reach-vtables`, passed at both step 5 pk_all call sites).** reach now also walks the data the code relocates to: the slots of a stored `??_7`. It resolves weak-external aliases (storage class 105, `??_E` -> `??_G`).
  - Without this, every virtual-function and deleting-destructor copy read unreached.
  - Test C, on the N1_DIS unit's object: GetPosition (slot 2) and `??_GCDataInputStream` (slot 0, through `??_ECDataInputStream`) read reach=y. `??_GCDataStream` reads reach=n, because the leaf stores only `??_7CDataInputStream`.
- **The step 5 rule, per kit object.** The gained pick-any no-home copies are all of a new row's, and an owner's that its HEAD object lacks or changed.
  - Reached by the graded leaf (leafref or reach y): clears only with an `addr:` booking that grades EQ, or by a reloc_bindings line, after which the copy is no longer NOADDR. An `emitter:` booking does not clear a reached copy.
  - Unreached: an `emitter:` booking must be IDENTICAL, an `addr:` booking must be EQ, and an unbooked copy is listed (`NOHOME_gained.txt`, counted in the step line, not a stop).
  - A booked shape that differs always stops.
- Each object prints `no-home pick-any copies gained N: booked and graded EQ e, listed (unbooked, unreached) l, stopping x (static / strong copies with no address, not graded: s)`. The step prints the totals.

## 4. Orphaned spellings (advisor ruling, correction 2; step 3d)
- **Which symbols.** `orphan_check.py` takes every symbol that HEAD's self_symbols.tsv or reloc_bindings.tsv gives an address and the tree, after step 3, gives none: the old self of a respell, or a reloc_bindings delete / replace, compared up to `?A0x`.
- **Which objects.** It compiles every catalog row whose translation unit names the symbol's identifiers. These are the class, plus every enclosing class or namespace of a plain qualified name, plus the method for a member. The match is closed over the shared headers that name them, as strongdef_check's `namers`, plus HEAD's witness rows of the symbol.
- **What stops.** An object outside the kit that defines or references the symbol stops the run. The exceptions are a definition booked in `nohome_copies.tsv` that grades against its shape: `addr:` EQ, or `emitter:` IDENTICAL. A reference-only object is never cleared.
- **When it stops.** The stop is taken at the end of step 5, with step 5's reasons, so one run reports all of them. No step after 5 runs.
- **Cost and the cache.**
  - Each candidate's defined and undefined names are cached in `$ORPHAN_CACHE`, default `$S/orphan_cache`. The key is the row, its catalog flags, and the sha1 of its source preprocessed with gcc cpp (equiv_check's reading, tree path neutralised).
  - A row is compiled only when its preprocessed text changed. Every gate run writes the cache, so landings keep it warm: after a landing, only the rows whose sources or included headers changed miss.
  - Each new entry drops the row's older entries beyond the newest 2 (`ORPHAN_CACHE_KEEP`), so the cache stays near one entry a row. That is about 5 KB each: 45 MB for the first 8,400 rows, so a full warm cache of all landed rows is a few hundred MB.
  - A cold census of a common class is slow: N1_DIS's 8,401 candidates took 32 min on 4 jobs (`ORPHAN_JOBS`, default 3). The same census warm took 45 s. The replays below give each kit's step time and counts.
  - Keep the cache in place between landings. It is not under `$S/census`, and the gate only adds to it.

## 5. lnk_gained: a first definer that only moved (N1_TCP-3)
- An LNK2005 line's `already defined in` object is the first definition the linker read.
- Given each side's object list (step 7: the row link and the definers-alone link; 7b: the new and HEAD owner links), a definer seen only on that side of the new log is not counted when both of these hold:
  - its copy of the symbol is pick-any (selection 2);
  - the same unit's object on the HEAD side defines the symbol too. An Option S thin row counts as its parent.
- It goes to `LINK_excused.txt` as `moved`. A strong first definer, or a pick-any one whose unit did not define the symbol at HEAD, still counts. Without object lists, the log-only reading is unchanged.
- Test D, real VC7.1 links of `fixtures/`:
  - HEAD link: pa pb s. Reordered (pb first) and the Option S stand-in pc (pb's unit) first read `+pb` unpatched and 0 patched (`moved`).
  - A strong first definer `k` still reads `+k` (and `+pb`, which now reports); a new pick-any first definer `pn` reads `+pn`.
  - Measured on the way: VC7.1 reports a pick-any copy that follows a strong one too.
- On real kits, no replay hit a moved definer (`moved` 0 everywhere, table below). The first real test is the N1_DIS rebuild (0x00993B10 re-parented into the unit).

## Replays (the patched gate at each kit's landing parent; pending kits at the tip; logs `logs/replay/`)
Each replay ran in the `$S/wt_names8` worktree with the five patches committed locally (never pushed): the gate refuses an untracked `rebuild/oracles` file.

| kit | base | result | 3d: symbols / candidates / cache hits / compiled / step s | 5: NEQ gained (debt copies changed / unchanged) | no-home: stop / listed | 7 / 7b gained; moved |
|---|---|---|---|---|---|---|
| N1_DIS | 18b78ddaea | STOP | 2 / 8405 / 8388 / 17 / 45s | 4 (1 / 0) | 2 / 2 | - / -; 0 |
| S2_MBC | 18b78ddaea | PASS | 1 / 122 / 107 / 15 / 4s | 0 (0 / 0) | 0 / 0 | - / 0; 0 |
| N1_TCP | 619c34ff9a^ | PASS | 4 / 0 / 0 / 0 / 19s | 0 (0 / 6) | 0 / 17 | 0 / 0; 0 |
| N1_IDD | 03c3e43703^ | PASS | 0 / - / - / - / 0s | 0 (0 / 0) | 0 / 0 | 0 / 0; 0 |
| S2_FC9 | 905def063e^ | PASS | 0 / - / - / - / 0s | 0 (0 / 0) | 0 / 32 | - / 0; 0 |
| S2_E2T | c89ed31778 | PASS | 5 / 676 / 670 / 6 / 19s | 0 (0 / 0) | 0 / 0 | - / 0; 0 |
| S2_FC1 | cac2af0e0d^ | PASS | 0 / - / - / - / 0s | 0 (0 / 1) | 0 / 59 | - / 0; 0 |
| S2_FC3 | 81425e07ec^ | PASS | 0 / - / - / - / 1s | 0 (0 / 2) | 0 / 38 | - / 0; 0 |
| S2_FC5 | 64a6ad3f2f^ | PASS | 0 / - / - / - / 1s | 0 (0 / 0) | 0 / 40 | - / 0; 0 |
| S2_FC3S | e017fb6a86^ | PASS | 0 / - / - / - / 1s | 0 (0 / 0) | 0 / 0 | - / 0; 0 |
| S2_FC4 | 3e673ac130^ | PASS | 0 / - / - / - / 0s | 0 (0 / 2) | 0 / 39 | - / 0; 0 |
| S2_FC8 | 19df2bd3ed^ | PASS | 0 / - / - / - / 1s | 0 (0 / 0) | 0 / 28 | - / 0; 0 |
| S2_E2U | 29723dc2d4^ | PASS | 23 / 1173 / 1127 / 46 / 35s | 0 (0 / 2) | 0 / 0 | - / 0; 0 |
| S2_E2V | 1cfeae3807^ | PASS | 11 / 3293 / 3184 / 109 / 64s | 0 (0 / 0) | 0 / 0 | - / 0; 0 |
| S2_STX | ef5f38211f^ | PASS | 4 / 2643 / 2640 / 3 / 28s | 0 (0 / 4) | 0 / 0 | - / 0; 0 |
| S2_FC4S | c9db76db70^ | PASS | 0 / - / - / - / 1s | 0 (0 / 0) | 0 / 0 | - / 0; 0 |
| S2_FC8S | 18b78ddaea^ | PASS | 0 / - / - / - / 1s | 0 (0 / 0) | 0 / 0 | - / 0; 0 |
| S2_PMC | 1f4dbe20d8^ | PASS | 13 / 20027 / 20026 / 1 / 83s | 0 (0 / 8) | 0 / 0 | - / 0; 0 |

Reading the table:
- **Result.** 17 of the 18 kits pass the patched gate. N1_DIS stops (next section). Every replay reads `debt copies changed: 0` except N1_DIS (1). Every reached no-home copy in the 17 passing kits had an address; the listed ones are unreached inline helpers: CDefPointer<T> members, StatGetTypeName, C3DVector / CRightHandedSet ctors, CThing::GetPhysics.
- **Step 3d cost.**
  - Cold: N1_DIS's 8,401 candidates took 1,946 s; S2_PMC's 20,027 candidates took 727 s with 6,639 compiled, the rest already cached.
  - Warm (the runs in the table): 45 s and 83 s. The other kits need 0-64 s.
  - A kit that removes no address reads 0 symbols and costs about 1 s.
  - The first S2_PMC run stopped on one COMPILE_FAIL (0x00A5BBA0, /Zi), which compiles alone. Parallel /Zi compiles can collide, so a failed compile is now retried once under a lock, and the rerun passed.
- **Step 6b is unchanged, but slow in one replay.** S2_FC1's 6b took 2,315 s against its own gate's 26 s. Its new-self check compiled 2,651 candidates against its own gate's 17, because the census cache describes today's tip, where more rows bind the address, while the replay ran at S2_FC1's old base. At landing, the base and the census agree.
- **7 / 7b.** No replay gained an LNK2005 symbol or definer. No replay hit a moved first definer (`moved` 0), so fix 3 is proven by the synthetic links only. The N1_DIS rebuild is its first real case.
- **The cache after all replays:** 26,093 entries, 124 MB (`$S/orphan_cache`). Most of the replays ran before the per-row pruning was added, and the old bases added their own texts; with pruning, a cache that follows the tip stays near one entry per landed row (about 60k rows x 5 KB, about 300 MB at most).

## Kit N1_DIS on the patched gate: four reasons in one run (`logs/replay/r3_N1_DIS.log`)
- 3d: `??0CDataStream@@QAE@XZ` (0x00993AF0's old self) loses its last address.
  - Its 8 definers outside the kit read ORPHAN: 0x00993B20, 0x00995DC0, 0x00996BE0, 0x00996EA0, 0x00996ED0, 0x00996F00, 0x00996F30, 0x009971A0.
  - No object of the 8,405 candidates references it undefined.
  - `??0CDataInputStream@@QAE@PAXJJ@Z` has no definer or referrer left.
- 5, NEQ_AMBIG: 0x00993B50 gains the two `??_GCDataStream` lines (00996ea0, 00996ed0).
- 5, debt copy changed: 0x00993AF0's `??_GCDataStream` (bytes same, relocations DIFF).
- 5, no-home: 0x00993B50's `??_GCDataInputStream` (changed against HEAD's) and `GetPosition` are reached through `??_7CDataInputStream` and unbooked.
- `CHAIN_STOP orphaned spellings: 8 landed objects ...; pk NEQ 4; no-home pick-any copies gained that stop: 2`

## Test (`logs/test_n1_tools3.log`)
`test_n1_tools3.sh WT [OUT]` replays each case with and without its patch. Part A gates N1_DIS twice: unpatched it passes, and patched it stops with the four reasons above.
- Part B covers debt_changed.
- Part C covers pk_all `--nohome` / `--reach-vtables` and step 3n.
- Part D covers lnk_gained on five real links.
- A warm `$S/orphan_cache` keeps part A at a few minutes.
