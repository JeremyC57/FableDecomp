# NF501 BLINDSPOT: what reloc_bindings.tsv does not record (read only, no landing)

Two meanings of "no table line", counted apart throughout:
- **pair-level**: the leaf relocation's (symbol, target) is not in the table at all. Only these can become `add` lines.
- **witness-level**: the (symbol, target) is in the table, but under ANOTHER witness row. The table keeps one witness per pair
  (GOTCHAS 2026-11-19), so everything that reads the table by witness (R498-2's datum rule, a T1 respell wave, a census of binders from
  table witnesses) cannot see this row.

Tool: `tools/witness501.py` (compile + reloc_identity.check of the leaf; positive control 87 / 87 table lines reproduced on 20 witness
rows, evidence/control20.txt). Baseline: tracker on the working tree at 13:57:04 (after NF500 / HP6 / the ??_E commit).

## Population
- Landed rows 57,422: 451 toolchain_library (no object), 1,360 EH funclet sources (graded as slices of a parent; not walked), 55,612
  eligible. **36,216 of the 55,612 witness no table line at all** (from the table alone, no compile).
- Rate (bs sample, first and last result file 13:59:27 / 14:24:21): 1,000 rows in about 25 minutes, ~40 rows a minute single-job, so a
  full witness pass over the 55,612 is ~23 compile-hours. A shared object cache refreshed per landing would make it a one-off (F501-8).

## Covered
1. **The 253 open `_$E` rows with no datum line** (all of them; batches/w1/rows_covered.txt): all RELOCATION_MATCH.
2. **A random sample of 1,000 eligible landed rows** (every graded row was walked: 0 with a reloc_identity hard error, 0 RELOC_UNCHECKED) (seed 5011, batches/w3/rows_sampled.txt; per-row grade in
   batches/w3/rows_covered.tsv): 991 graded (792 RELOCATION_MATCH, 199 MATCH), 7 skipped on a clang precheck FAIL, 2 skipped because their
   lock was released mid-run (they are also e253 rows, covered there). 653 of the 991 are in the zero-witness stratum.

## Counts: the 253 `_$E` rows (sample = population)
| Kind | Leaf relocations | Missing pair (no table line) | Witness-level (pair under another witness) | Witnessed by this row |
|---|---:|---:|---:|---:|
| func | 142 | 6 | 110 | 26 |
| data | 280 | 0 | 280 | 0 |
| vftable | 6 | 0 | 6 | 0 |
| c | 463 | 194 | 168 | 101 |
| all | 891 | 200 | 564 | 127 |

- **0 datum pairs are pair-level missing; all 280 datum relocations are witness-level** (in the table under another row). That is why
  R498-2 sees "no datum line" for 253 rows: an `add` cannot fix it (apply_table rejects a second add of a pair). R501-1 asks for a
  second-witness action or a sidecar; with it, 28 rows close (batches/w2_witness).
- The 194 missing `c` pairs are `_$E2` thunk references (128, held: R501-5), `_atexit` is already witnessed, and file-static data named
  C-style by VC7.1 (`_WATER_MESH_VERT_SPAN_COSINE`, storage class 3 in the row's own object, evidence/symclass.txt; 54 lines held, R501-4).
- R499-2: 148 rows bind at least one spelling that is not the target's self; 0 of those at an agree_pdb target.

## Counts: the 1,000-row sample (labelled extrapolations are x 55,612 / 991, not measured)
| Kind | Leaf relocations | Missing pair (no table line) | Witness-level (pair under another witness) | Witnessed by this row |
|---|---:|---:|---:|---:|
| func | 5549 | 73 | 4879 | 597 |
| data | 382 | 11 | 320 | 51 |
| vftable | 438 | 16 | 285 | 137 |
| c | 351 | 5 | 320 | 26 |
| all | 6720 | 105 | 5804 | 811 |

R499-2 (the symbol is not the target's self), pairs by table class x target status:

| Table | Target status | Pairs |
|---|---|---:|
| other_witness | split_fixable | 218 |
| same_witness | split_unknown | 125 |
| same_witness | split_fixable | 88 |
| other_witness | split_unknown | 45 |
| missing | agree_pdb | 18 |
| missing | split_fixable | 14 |
| missing | split_unknown | 11 |
| missing | standin | 9 |
| missing | agree_std | 9 |
| other_witness | split_pdb_multi | 8 |
| missing | agree_unverified | 7 |
| same_witness | split_pdb_multi | 4 |
| missing | agree_descriptive | 2 |
| missing | split_pdb_multi | 1 |

Rows with >= 1 missing pair: 85; rows with >= 1 other-spelling pair: 279; rows binding another spelling at an agree_pdb target (a split the table hides): 18.
Of the zero-witness rows, 70 have >= 1 missing pair; 204 have no relocation the table could record at all.
Rows binding another spelling where the table records that spelling under ANOTHER witness (a binder no table line names; a T1 respell wave driven by the table misses it): 128.

Reading it:
- **Pair-level missing is small: 105 of 6,720 leaf relocations (1.6%), in 85 of 991 rows (8.6%)**; extrapolated ~4,800 rows / ~5,900 lines
  catalog-wide (an extrapolation). Most of the zero-witness stratum is rows whose leaf has nothing the table could record (204 of 653), or
  whose pairs are all witnessed by others.
- **Witness-level is the bulk: 5,804 of 6,720 (86%).** Harmless for spelling counts (the spelling is already in the table), but every
  rule that reads by witness misses these rows.
- **R499-2 hidden defects:** 18 rows bind a spelling other than the self at an agree_pdb target with no table line (the table hides a
  split: batches/w3/blind_bs1_hidden_splits.tsv: stand-in destructor helpers `?dtor_scalar_529ad0@@...`, `?Dtor@CThingMap@@...`,
  `?CTCBattleCharge_dtor@@...` where the self is `??1X@@UAE@XZ`); extrapolated ~1,000 rows. And **128 rows bind a wrong spelling that the
  table records under another witness** (hidden binders); extrapolated ~7,200. The standing gates already require a compiled census of
  every old spelling, so these are not lost at landing: the count measures how much that census must find beyond the table's witnesses.

## Batches from this pass (table-only)
| Batch | Lines | From | Tracker effect (dry run, per address) |
|---|---:|---|---|
| w1 | 9 add | the 253 `_$E` rows | 0 closes; 5 surfaced splits (0x007AE0E0 agree_std; 0x0137CFD4, 0x0137CFEC, 0x013B8BCC, 0x013B8BE4 agree_descriptive -> split_unknown); 4 more spellings at addresses already split; 0 other |
| w2_witness | 28 add_witness (R501-1) | the 28 `_$E` rows whose datums are all agree_pdb | **28 closes** (standin -> agree_std), 0 other; controls flag |
| w3 | 70 add | the 1,000 sample | 0 closes; **27 surfaced splits** (kinds in batches/w3/SURFACED_KINDS.tsv: stand-ins and made-up helper names such as `?CTCBattleCharge_dtor@@YIX..`, `?Dtor@CThingMap@@QAEXXZ`, `CRetailVector_dword`, where the self is the PDB `??1X` / STL member; 1 letters-only; 0x00519970 and 0x00990A10 are one STL member under two instantiations at one address, the fold shape of FOLD.md, so they are fold candidates to compile, not defects yet; 0x0066ECBE, 0x006924B0, 0x00800020 bind a different function name: identity questions) by status: 17 agree_pdb -> split_fixable, 6 agree_std -> split_unknown, 2 agree_unverified, 2 agree_descriptive; 8 stand-in targets gain a second spelling (standin -> split_unknown); 2 `_$E` rows reopened (0x0121A770, 0x0121EC60: their datums 0x013B8AF4 / 0x013BACFC now carry a stand-in `?g_AutoTinyThunkObject_<addr>` spelling, so R498-2 correctly reopens them); 0 unexplained |
Held lines (each batch's HELD_LINES.tsv): w1 182 (128 `_$E<n>`, 54 file-static multi-target); w3 20 (11 new_address: the target is
untracked; 6 multi_target: a stand-in symbol already bound at another target, e.g. `??_7T@@6B@`, `?Invoke@AutoTinyThunkTarget@@QAEXXZ`,
which apply_table reports as a new RELOC_CONFLICT; 3 `_$E<n>`). No target or line is shared between w1, w2_witness and w3.

## Non-leaf copies (item 3, second bullet): tools/nonleaf501.py
For every other external text COMDAT a row's object defines, it finds the copy's retail address (tracker self, only spelling, or the RTTI
slot name), grades the copy there and runs the callee check. Controls on NF500's cases (evidence/nonleaf_nl4.tsv, nonleaf_nl2.tsv):
0x00A12CC0's `??_GCPhysicsMeshObject` copy is byte-equal but binds `??1CBaseClass@@UAE@XZ` at 0x00A127D0 (self `??1CPhysicsMeshObject`,
agree_pdb): flagged (F500-2); 0x006A6B80's copy (the landed v1 owner) is clean; 0x00AC3E00's `??_GC3DClothPrimitive` grades DIFFER(40v30)
at 0x00A96000 (F500-3); 0x00A95FE0's copy is clean. New: 0x00AC3E00's `?DeleteData@?$CCountedPointer@VCParticleProgram@@@@SIXPAX@Z` copy
grades DIFFER(8v11) at 0x00AC3FD0 (R491-6 research).
