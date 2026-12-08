# runs/bq409 (DEF60): the char size-constructor swap (B's 0x00409730 question (a)), 9 rows

0x00410F30 and 0x00411910 hold byte-identical 77-byte bodies, but their names were swapped:
- 0x00410F30 is `vector<char>(size_type)`.
- 0x00411910 is `CArray<char>(unsigned)`.

The evidence is in ../../B_ANSWERS.md (a): the retail callers against their FableWin twins, and the four identical bodies.

## Table changes
| row | change |
|---|---|
| 0x00410F30 | self: descriptive `??0?$vector@CV?$allocator@C@std@@@std@@QAE@I@Z` (vector<signed char>) -> `??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z`. The same row-local STLport body with char |
| 0x00411910 | self: `??0?$vector@DV...@QAE@I@Z` -> `??0?$CArray@D@@QAE@I@Z`. engine/CArray.h explicit instantiation (the 0x00514E20 form) + `FABLE_RETAIL_STLP_FILL_CHAR` |
| 0x00507C30 | buffer `CArray<char> text` -> `std::vector<char> text` (FableWin 0x01C79A1F, Xbox PDB `text` std::vector<char>). `FABLE_RETAIL_CARRAY_SIZE_CTOR_VISIBLE_NOINLINE` -> `FABLE_RETAIL_STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE`. The three asserts lose the dead-arm form: `FABLE_RETAIL_ASSERT_DEAD_ARM` is dropped, so they expand to `((void)0)` (Inferred note rewritten) |
| 0x004B6380 | made-up `N_00411910::CByteArray` stand-in -> engine/CArray.h `CArray<char>` with `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE`. The test model is renamed to match |
| 0x00996390 | `FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE` -> `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE`. The test adds `template CArray<char>::CArray(unsigned int);` |
| 0x009A8840 | + `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE` |
| 0x009EC890 | row-local CArray stand-in -> engine/CArray.h with `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE`. The SHARED_HEADER_AVAILABLE CArray warning is gone |
| 0x00B41FA0 | `FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE` + `template<> CArray<unsigned char>::CArray(unsigned int);` -> `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE` (both buffers' constructors called out of line, as retail does) |
| 0x00409730 | **B-authored** (not in UNMATCHED_ROWS.tsv): `FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE` -> `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE`. Pick-any comment rewritten. Ruling R60-1 |

Also:
- **Unchanged rows.** 0x004A0D90 (LoadQuestsFromFile) already calls `std::vector<char>(n)` and is unchanged. It is the witness of the new vector line.
  It was regraded with the run: RELOCATION_MATCH PASS, its HEAD RELOC_CONFLICT warning disappears with the table change (GRADE_new_*_with_004a0d90.txt).
- **Headers.** No header change. The opt-ins used all exist:
  - `FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE`, `FABLE_RETAIL_STLP_FILL_CHAR`, `FABLE_RETAIL_STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE`;
  - CArray.h line 129's comment (SIZE_CTOR_VISIBLE_NOINLINE) still names 0x00410F30 as CArray<char>. It is now stale; no row uses that opt-in
    after this run (DEBT D60-1).
- **Flags.** No `// Flags:` change.
- **Tests.**
  - New tests: 00410f30 (char), 00411910 (comment), 004b6380 (model renamed), 00996390 (explicit instantiation).
  - Pass patterns are unchanged.
- **Catalog relabels.** relabel.tsv, 2 lines.
- **Descriptive names.** None: 0x00410F30 had no descriptive_names line. The new 0x00411910 name is one PDB set (FableWin), used as proven.

## Table (TABLE_CHANGES.tsv): 3 deletes, 2 adds. For account B:
- delete `??0?$CArray@D@@QAE@I@Z 00410f30 00507c30`
- delete `??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z 00411910 009ec890`
- delete `??0CByteArray@N_00411910@@QAE@K@Z 00411910 004b6380`
- add `??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z 00410f30 004a0d90`
- add `??0?$CArray@D@@QAE@I@Z 00411910 009ec890`

All three deleted lines are in the main checkout's table (checked). The two added spellings are bound nowhere else.

## Gates (evidence/)
- **Grades:**
  - HEAD, non-strict: 10 / 10 RELOCATION_MATCH PASS.
  - HEAD, strict: 7 pass; 0x004B6380 / 0x009EC890 / 0x00B41FA0 are HEADER_POLICY (pre-existing local models).
  - New, non-strict: 10 / 10 RELOCATION_MATCH PASS.
  - New, strict: the same 7 pass and the same 3 HEADER_POLICY rows. 0x009EC890 has one fewer local model (CArray).
- **relsym:** 9 objects, 0 problems.
- **pk_all v HEAD (GATES.txt):**
  - No new NEQ symbol. The 0x00507C30 "NEW NEQ" line is the 88-byte `vector<char>(n)` copy, which was already NEQ in HEAD; it now prints two
    lines (a and b addresses).
  - Fewer NEQ in 0x00996390 / 0x009A8840 / 0x009EC890 / 0x00B41FA0 / 0x00409730: the 19-byte CArray<char> wrappers are gone.
- **Object-level argument.** The two retail bodies are byte-identical, so swapping the addresses cannot change any non-leaf copy's EQ/NEQ
  verdict. The leaf references are exactly the 8 retail callers (complete E8/E9 scan, no absolute references), all graded here.
- **Leaf-referenced pick-any copy (DEBT D60-2).** 0x00507C30's leaf calls `vector<char>(n)`, whose visible body is the generic-loop 88-byte copy
  (NEQ). HEAD's leaf-referenced copy was a 19-byte CArray wrapper, also NEQ.
  - `FABLE_RETAIL_STLP_FILL_CHAR` makes the copy 77 bytes (EQ), but it moves the parse-loop exit reloads.
  - The only FILL_CHAR form that matches keeps `FABLE_RETAIL_ASSERT_DEAD_ARM` defined with no row assert (fc_1_0), and that is a weaker device.
- **Tracker (TRACKER_bq409.txt):** 2 moves, 0x00410F30 and 0x00411910 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv).
- orig/ = the main checkout for all 18 files.

## To land
Independent of the other runs. 0x00409730 (B's row) must land in the same batch (R60-1), else its leaf mis-binds after the table swap.
