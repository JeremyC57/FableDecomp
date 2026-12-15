# Advisor tools01: lander and gate patches (RULINGS A3.4, A1.3, A1.5, A4.1, A4.3)

Patches and tests only; nothing in `tools/` changes until the coordinator applies them. Each patch is a unified diff against
origin/FullDecomp at 2026-12-15 (bd6c9af535; the four files are unchanged through a6a50bba0a). Apply with `git apply -p1 tools01/patches/<n>.patch` from the repo root; all four
`git apply --check` clean there.

| patch / file | ruling | change |
|---|---|---|
| `patches/01_reloc_identity_a34.patch` | A3.4 | `record_bindings` writes **every** missing (symbol, target) pair, not only symbols new to the table. A symbol already bound elsewhere passes `second_target()` first: `flag:per_tu` (`_$E<n>`, `?$S`, `?A0x`), `flag:internal_linkage` (the object defines it with storage class 3), `flag:standin` (naming_status' STANDIN pattern, copied; or a single-letter class), else `refuse`. Returns (written, flagged, refused). `check()` raises RELOC_CONFLICT only when the target is in none of the symbol's table targets and `second_target` refuses. |
| `patches/02_verify_and_land_a34.patch` | A3.4 | EH funclet relocations are recorded too (`funclet_pairs()`). A refused second target holds the row (RELOC_SECOND_TARGET). BINDING_FLAGGED / BINDING_REFUSED are printed. |
| `patches/03_vtgate2_manifest_start.patch` | A4.1 | `table_end()` reports RETAIL_LONGER only when the next dword is a manifest function start: `functions.tsv`, boundary starts, manifest-gaps starts, catalog addresses. RTTI cross-check: the highest listed code slot + 1 must not exceed the slot count. Self-tests added (`--selftest`). |
| `patches/04_land_check_gates.patch` | A1.3, A1.5, A4.3 | `coordinator/land_check.py`. A gained NEQ pick-any copy counts as booked debt only through `pk_debt_ok()`: PK_DEBT line + COMDAT byte / relocation equality with the emitter + T3 booking. `stage_rename` compares under the new name with `objeq_rename.py`: symbol table, section bytes and relocations equal under a whole-name map. New default stage `stage_linkorder`. |
| `shared_gates.py` | A1.3, A1.5 | `comdat_cmp`, `pkdebt`, `linkorder` (docstring). Copy to `lane_tools/coordinator/`. |
| `objeq_rename.py` | A4.3 | Two objects equal under a simultaneous whole-symbol rename map; every map line must be used. Copy to `lane_tools/coordinator/`; the t04+ kits carry their own copy. |
| `LINKORDER_BASELINE.tsv` | A1.5 | The 24 (home, emitter) pairs out of link order at 2026-12-15 HEAD, over 19 home rows. Booked so the gate fails only on new pairs; each is a queued fix. Copy beside shared_gates.py. |

## Tests (`test_tools01.sh`, prints `TEST_TOOLS01_OK`)
The script builds a mirror tools tree (symlinks, with the four files copied and patched) and runs each gate on today's landed kits
(must pass) and on a planted negative (must fail). Run from a checkout that holds this folder, lane env sourced. Results:
`logs/test_tools01.log`.

| test | positive (today) | negative |
|---|---|---|
| A3.4 (`test_a34.py`) | 18 checks: STANDIN copy equals naming_status'; per-TU / stand-in second targets written and flagged; a storage-class-3 datum of 0x007AAC50's freshly compiled object (`_MAX_ALLOWED_Z_CHANGE_FOR_RUSH_MOVE`) flagged at a second target with its object; over every census pair of every catalog row, no row landed by the pass 33 or follow-on kits is refused (171 refused pairs over 230 rows at 2026-12-15 HEAD after t01, the t03 audit input); funclet pairs of 4 freshly compiled EH rows (0x01210DF0, 0x01210EB9, 0x01210ED1, 0x012114F4) equal the census cache | an external non-placeholder name at a second target is refused; the same static without its object is refused (linkage unproven) |
| PK_DEBT (g45 0x0065A5BB HasTC) | `PK_DEBT_OK` (COMDAT IDENTICAL with emitter 0x0065A41C, T3 booked) | emitter 0x004118C0: DIFFERENT (size 8 v 58); empty T3: no booking |
| land_check.py hook | `pk_debt_ok` books g45's copy | refuses the wrong emitter |
| link order | today passes against the baseline | a planted emitter before its home row fails |
| vtgate2 | self-tests; g44's 0x00447A40 reads GATE2 OK without its VT_ACCEPT line (HEAD vtgate2 reads BAD) | self-test controls |
| objeq_rename | t04's respelt row equals the row as committed before t04 landed (`git show` at the kit's commit) under the swap map | same pair without the map fails |

Only `coordinator/vtgate2.py` is patched; the two byte-identical copies under `lane_tools/agent_kits/beh66/` and `agent_kits/def56/`
are agent-kit snapshots and are left as they are.

On the 58 objects of today's landed kits that define a vftable, patched vtgate2 gives the same verdict as HEAD for 57. The other,
0x00447A40, goes BAD -> OK, so g44's VT_ACCEPT line can go.

## Applying (coordinator)
1. Land t01 and t02 **before** patches 01 / 02: they change RELOC_CONFLICT semantics, and t01 / t02 measured RELOC_CONFLICT
   with the HEAD reader.
2. Copy `shared_gates.py`, `objeq_rename.py` and `LINKORDER_BASELINE.tsv` into `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/`.
3. `git apply -p1` the four patches between landings, run `test_tools01.sh` once in the shared tree, and commit as `tools:`.
