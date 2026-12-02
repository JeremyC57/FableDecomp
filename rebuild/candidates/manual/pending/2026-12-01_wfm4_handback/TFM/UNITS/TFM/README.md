# UNITS/TFM: land_scripted run dir (WM4TFM, wfm4, 2026-12-02)

This unit ports the owners and binders of CThreadedFileManager's two maps onto `engine/CThreadedFileManager.h` and
`stlport/fable_map.h` with their PDB / std spellings. It also respells `0x009F26B0` onto `engine/CMemoryAllocator.h`.

- It lands on its own; it does not need NEW or R-WM4TFM-1.
- Land it before NEW 0x0098E7D0: NEW uses this unit's `FABLE_RETAIL_CTHREADEDFILE_PENDING_BASE_LOOKUPS`.

## Rows

| unit | rows | change |
|---|---|---|
| 0098e770 | 0098e770 (owner), 0098eb20, 0098eff0 (owner + binder), 0098f1e0 (binders) | Header port of RemoveObjectFromPendingMap (PDB private spelling; pick-any through scaffolding), RemoveObject and SetObjectPriority (PDB spelling). The binders move to the std map callees. 0x0098F1E0 respells only its SetObjectPriority callee. |
| 0098fca0 | 0098fca0 (owner), 009906b0 | Access-only: `_M_upper_bound` self private (ABE). 0x009906B0's row-local bounds become private. |
| 009f26b0 | 009f26b0 | Header port: `?ClearPerformanceStats@CMemoryAllocator@@QAEXXZ`, real critical-section imports. |

- 0x00991350 was pulled from the unit (R-WM4STAM-1: leaf-referenced pre-existing NEQ copy `insert_unique` 0x00990DC0;
  F-WM4TFM-6).
- 0x0098FE70 / 0x009902D0 / 0x00990CD0 / 0x0098F9D0 sources are unchanged. They are relocation targets whose spellings the unit
  completes.

## Files
- **Run files:** rows.txt, `rows/`, `orig/` (HEAD source + test of every run row), `head/payload.json` (recheck.py at HEAD),
  `tests/` (new tests for 0098e770 / 0098eb20 / 0098eff0 / 009f26b0; the other rows keep HEAD's), RESULTS.tsv (7 ACCEPT),
  UNITS.tsv, SELF_SYMBOLS.tsv.
- **Table:**
  - TABLE_CHANGES.tsv: 11 delete, 6 add, 1 rewitness; `apply_table --dry`: 0 misses, multi-target 21 -> 21.
  - HAND_TABLE_CHANGES.tsv: none. The untabled PDB binding of 0x0098ECD0 is the same (symbol, target) as an add.
- **Moves and catalog:** EXPECTED_MOVES.tsv (stage UNITS), relabel.tsv (0x00990CD0, 0x00990430 catalog labels -> the std
  `_Rb_tree` erase names; needed by strict RELOC_IDENTITY of 0x0098E770 / 0x0098EB20), DESCRIPTIVE.tsv (empty).
- **Other:** T3_PULL.tsv (1 line), LOCAL_OK.tsv (the 0x0098E770 scaffolding class for name_gate `--local-ok`).
- **Headers:** `HEADERS/` + `HEADERS_TFM.diff`. Add-only against the current repo headers: 0 lines removed, 41 added, every
  addition behind a new opt-in macro that no landed row defines.
- **evidence/:** grades, leafcmp, objcmp, pk, name_gate, definer_link, tracker_dry_run, mutations, objeq_includer_sample,
  callee pairs, apply_table_dry.

## Gates (round 2: re-taken at HEAD after the 05:51 wfm4 STAM landing)

- Pinned at the start of the final run (05:53:56) and again at its end, unchanged: reloc_bindings `49b425867dbb`, catalog
  `60ec55841149`, build_candidates `55e17f29c1b3`, `rebuild/include` tree `dbf53bea61b2`.
- The STAM landing changed `stlport/fable_containers.h` (included by fable_map.h), so every compile gate was re-run on top of it.
- The 7 co-row sources and tests are byte-equal to `orig/`.
- `HEADERS_TFM.diff` still reproduces `HEADERS/` exactly against the current repo headers: +12 / +29, 0 removed.
- No grade was taken while `LANDING_IN_PROGRESS` existed.
- Every gate below was re-run in round 2; nothing is carried over.

### vland, HEAD v new (`evidence/grades.txt`)
- Non-strict: all 7 MATCH / RELOCATION_MATCH PASS.
- Strict:
  - 0x009F26B0: LEAF_MISMATCH -> RELOCATION_MATCH.
  - 0x0098E770, 0x0098EB20, 0x0098EFF0: HEADER_POLICY -> RELOCATION_MATCH.
  - 0x0098FCA0, 0x0098F1E0, 0x009906B0: HEADER_POLICY as HEAD (row-local models, DEBT).

### Leaf and object compare (`evidence/leafcmp_head_v_new.txt`, `evidence/objcmp_head_v_new.txt`)
- Leaf raw-equal for all 7, with the same relocation offsets and types. The renamed relocation symbols are listed.
- 0x0098E770's leaf COMDAT changes NoDuplicates -> Any, on purpose.
- `.drectve` equal for all 7.
- Object compare: no DIFF symbol (16 RAW_EQUAL, 5 BYTES_EQ_RELOC_DIFF, 18 ONLY_A, 60 ONLY_B).

### pk_all `--leaf` (`evidence/pk/`)
- 0 NEQ.
- Every gained reach-y copy is EQ: 0x0098F9D0, 0x0098FE70, 0x00990CD0, 0x009902D0, 0x0098FF50.

### Definer link (`evidence/definer_link.txt`)
- Objects were rebuilt in round 2.
- Planted control (stated first): 1 expected, 1 found.
- Real link: 0 new duplicates.
- The other owners of NEW's pick-any copies define every shared symbol `Any`.

### Includer closure
- The new opt-in macros appear in no landed row or test.
- objeq sample HEAD v overlay, re-run in round 2 after the STAM landing: all 9 includers have every defined symbol RAW_EQUAL and
  `.drectve` equal (`evidence/objeq_includer_sample.txt`).

### name_gate, HEAD -> new
New is measured on top of the unit's table, selfs and relabels (`evidence/name_gate/`).
- 0x0098E770: `co_n2_` is with `--local-ok LOCAL_OK.tsv`, which the coordinator accepted in R-WM4TFM-1. `co_n_` is without it: one
  LOCAL_CLASS FAIL for the scaffolding class.

| row | HEAD | new |
|---|---|---|
| 0x009F26B0 | FAIL 3 | PASS |
| 0x0098E770 | FAIL 11 | PASS (with LOCAL_OK.tsv) |
| 0x0098EB20 | FAIL 10 | FAIL 1 (pre-existing 0x009902D0 split, 3 -> 2) |
| 0x0098EFF0 | FAIL 16 | FAIL 1 (same) |
| 0x0098F1E0 | FAIL 9 | FAIL 7 |
| 0x009906B0 | FAIL 12 | FAIL 10 |
| 0x0098FCA0 | FAIL 15 | FAIL 14 |

All remaining FAILs are HEAD's (local models and the 0x009902D0 split).

### Tests and purity
- New tests PASS (re-run in round 2). Each has two FAILing mutations (`evidence/mutations.txt`).
- Controls: 0x009F26B0 and 0x0098E770 have an explicit unmutated PASS in `mutations.txt`. For 0x0098EB20 and 0x0098EFF0 the
  control is the unmutated test's PASS in vland.
- Purity: genuine (rows and tests).

### Tracker dry run (`evidence/tracker_dry_run.txt`)
- Exactly EXPECTED_MOVES: 6 closures to agree_std, 3 to agree_pdb, 0x013CAA70 -> agree_unverified, 0x0098EFF0 ->
  split_fixable, 0x009902D0 3 -> 2.
- 0 new splits.
- base / stage 1 / stage 2: agree_pdb 32977 / 32980 / 32980, agree_std 5359 / 5365 / 5365.
