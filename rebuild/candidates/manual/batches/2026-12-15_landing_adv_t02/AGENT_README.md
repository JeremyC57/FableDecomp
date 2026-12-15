# Advisor kit t02: never-recorded bindings, batch B (per-TU classes and stand-ins, table-only, RULINGS A3.2)

Staged and gated; nothing landed. Base: `BASE` (9ed0ee726c, origin/FullDecomp after r10 landed, 2026-12-15), measured on the table **after t01** (`TABLE_SHA1_BEFORE`). The kit adds
**558 lines** to `rebuild/oracles/reloc_bindings.tsv` and touches nothing else: no source, header, test, catalog or manifest.
Bytes cannot change. Gates and lander as t01 (`land_check.sh`, last line `T02_GATES_PASS`).

## What it adds
Every line binds a symbol that the table, or another line of the never-recorded list, already binds at another retail address.
Retail has no ICF (identical-code folding), so such a line is legitimate only for a per-TU name or a stand-in. `tools/mk_t02.py`
classes each held two-target line (docstring there):

| class | lines | why one name at two addresses is legitimate |
|---|---:|---|
| `einit` | 392 | `_$E<n>`: the compiler's TU-local dynamic-initializer / atexit thunk name, spelt through `reloc_identity.binding_spelling` as record_bindings would. One more pair is already in the table under its compiler_locals PDB name, so it is skipped |
| `static` | 61 | the witness object **defines** the symbol with storage class 3 (internal linkage: one per TU). `LINKAGE.tsv` lists each one, and land_check re-reads it from the freshly compiled witness object |
| `anon` | 11 | `?A0x<hash>` anonymous namespace (internal linkage by construction). The hash is retail RTTI's where the exe has one, else a PDB set's (4 lines), else **the hash the table's own `?A0x` lines of the same witness carry** (7 lines: the same TU compiled in the landing tree). The hash depends on the build path: 0 of 392 census lines of landed `?A0x` table lines carry the table's hash, so the census build's own hash is never used. 2 lines with none of the three are held (in `AUDIT.tsv`, `anon held`) |
| `vft_standin` | 31 | `??_7X@@6B@` of a class that is in no PDB set (a stand-in model class: single letter, template arguments dropped, made up) |
| `placeholder` | 63 | the census classes the spelling as a placeholder, or its class is a single letter, or it carries an AutoTiny name. These feed the placeholder queue |

The 77 other held lines (a real name at two addresses; one is `??0?$CArray@G@@QAE@ABV0@@Z`, a FableWin name the template argument `G` made look like a single-letter stand-in) are not added here, nor are the 2 held `?A0x` lines. They go to the t03 callee-identity audit (`AUDIT.tsv`
here = t03's input; verdicts in `../t03/CALLEE_IDENTITY_AUDIT.tsv`).

**`_$E` convention check (RULINGS A3.2, 10-line sample first).** The 10 seeded einit lines all target thunk rows whose self is
`?GlobalMethodTailThunk_<addr>@@YIXXZ`. Each such row moves standin -> split_unknown, because the thunk gains its real `_$E` name
beside the stand-in self. Of the 406 moves, **0** is a row whose own self is an `_$E` name: the tracker's R498-2 rule (an `_$E` self row
closes by datum) is untouched. Over the whole kit, 261 of the 406 moves are such thunk rows.

## Expected effect
- tracker: `EXPECTED_MOVES.tsv` **406 status moves**, `SPELLING_MOVES.tsv` 36 spelling-count changes. Main kinds: standin -> split_unknown 323, new address -> standin 53, agree_pdb -> split_fixable 14, 16 others.
- **multi-target `bindings_multi_check` 20 -> 45 (`MULTI_AFTER`): fin.sh must run with `MULTI=45`.** Every new
  multi-target symbol is one of the classes above.
- RELOC_CONFLICT (the grader's WARN: a row binds a symbol at a target other than the symbol's first table target): 766 -> 768, 2 gained (row 0x00B6D4B0)
  (`CONFLICT_DELTA.tsv`). The gained WARNs come from the single-letter stand-ins `??1A@@QAE@XZ` / `??1B@@QAE@XZ`, placeholder lines.
  WARN only; LANDVERIFY_STRICT_RELOCS is off. The tools01 A3.4 patch clears them, because its check() reads every target a symbol
  has, and stand-ins are flagged there.
- pk_all: `PK_DELTA.tsv` empty (0 changes); vtgate2: `VT_DELTA.tsv` empty (0 changes) (sample: 120 seeded witnesses + every ??_7 witness, `VT_ROWS.txt`).
- descriptive_check: 658 -> 667 FAIL (11 lines) (`DESCRIPTIVE_DELTA.tsv`).

## Gates (`land_check.sh`, as t01)
- base / table sha1;
- exhaustive proof from the census cache (an `?A0x` line may carry retail's or a PDB's hash, compared hash-normalised);
- RELOC_CONFLICT over every catalog row, before v after == `CONFLICT_DELTA.tsv`;
- fidelity: every witness recompiled live;
- **linkage: each `static` line's fresh witness object defines the symbol with storage class 3**;
- pk_all / vtgate2 / descriptive deltas;
- multi-target == `MULTI_AFTER`;
- tracker exactly.

`logs/land_check.log` is the MEASURE run at BASE (`logs/regen.log`: regen.sh). The lander's run is the compare.

## Landing
**After t01, and on the exact table measured** (land_check stops with "not the table the kit was measured on" otherwise):

    MULTI=45 KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv TITLE="never-recorded bindings, batch B" \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh t02 "land: never-recorded reloc bindings batch B (558 per-TU and stand-in table lines)" \
      "Table-only (RULINGS A3.2): _\$E thunks, proven statics, anonymous-namespace names, stand-in vftables and placeholders; each line's class is in CLASSES.tsv."

Apply tools01 after this. If the tree moved, `tools/regen.sh` rebuilds the kit at origin/FullDecomp in a scratch worktree (census
delta, fresh binder objects, `mk_t02.py`, MEASURE run).

## Files
`TABLE_CHANGES.tsv`, `WITNESS_PROOF.tsv`, `LINKAGE.tsv`, `CLASSES.tsv` (every held line with its class), `AUDIT.tsv`,
`EXPECTED_MOVES.tsv`, `SPELLING_MOVES.tsv`, `PK_DELTA.tsv`, `VT_DELTA.tsv`, `DESCRIPTIVE_DELTA.tsv`, `CONFLICT_DELTA.tsv`, `MULTI_AFTER`,
`BASE`, `TABLE_SHA1_BEFORE`, `VT_ROWS.txt`, `BATCH`. `tools/`: `mk_t02.py`, `regen.sh`, `tablegate.py` (t01's, plus `?A0x`-normalised
proof), `fid.py`.
