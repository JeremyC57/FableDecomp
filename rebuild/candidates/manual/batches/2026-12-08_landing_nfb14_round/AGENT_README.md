# Run round (agent NFB14): 0x005CC530 -> ?GFRoundFloatNear@@YIMMJ@Z

**Serves:** account B's queue line acctB_b12b19 (line 14469, from B's NAME_FIXES_00b1bc80.tsv).

**Row (1):** 0x005CC530 (rebuild/src/compiled/00/5c/global_RoundToDecimalPlaces_005cc530.cpp, with its test).
- **Self:** `?RoundToDecimalPlaces@@YIMJM@Z` (descriptive catalog name) -> `?GFRoundFloatNear@@YIMMJ@Z`.
- **Signature:** `float __fastcall GFRoundFloatNear(float value, long places)`. Fastcall puts the only integer argument (places) in ecx and the float on the stack, so the register use matches retail's `ret 4` shape either way.
- **Catalog:** relabel.tsv `005cc530 _global GFRoundFloatNear`. The lander may rename the file to global_GFRoundFloatNear_005cc530.cpp: the path is untouched here.
- **Binders:** none. No reloc_bindings line targets 0x005CC530, and no landed source names RoundToDecimalPlaces outside this row, its test and the generated oracle lists. The table is unchanged: no line deleted or respelt.

## Evidence for the name (one PDB, used as proven)
- The name is in FableWin.pdb only: `?GFRoundFloatNear@@YIMMJ@Z` @0x021BC850 (ghidra_out/fablewin_pdb_names.tsv:55127). It is in neither Ego_r nor the carved Ego_d set. Per the owner's 2026-11-30 rule it is used as proven, with no descriptive_names line; the tracker records pdb_sets = fablewin.
- **Same body, confirmed:** the new row body is the shared engine/GFPackFloat.h GFRoundFloatNear text, written out of line. It grades RELOCATION_MATCH at 0x005CC530 in both modes.
  - The precedent is GFPackFloat 0x00AF8D50: the header's functions are __forceinline, so a row defines the plain function.
  - B's independent check agrees: the header COMDAT in row 0x00B1BC80's object is pk EQ to 0x005CC530.
- Rows include only engine/GFFloatToLongNear.h, the shared asm helper with its FABLE_PORTABLE twin. The row carries no asm of its own, and its purity grade stays retail_asm (unchanged).

## Gates (evidence/)
- GRADE_head_*: HEAD non-strict RELOCATION_MATCH; HEAD strict LEAF_MISMATCH(?RoundToDecimalPlaces@@YIMJM@Z).
- GRADE_new_*: RELOCATION_MATCH in both modes; the test passes.
- GRADE_after_*: RELOCATION_MATCH. The STANDIN_LEAF warning names the old catalog label; relabel.tsv fixes it.
- pk: the only NOADDR is `?GFFloatToLongNear@@YIJM@Z` (15 bytes), the same as HEAD; no NEQ.
- RELSYM: 0 problems. PPCHECK: same / same. VTGATE2 / vtmi: OK. PURITY: retail_asm / retail_asm.
- TRACKER_moves.txt: 0x005CC530 agree_unverified -> agree_pdb (EXPECTED_MOVES.tsv).
- Witness stage: 0 table lines.
- land_check pre: it stops only at the claim. lcrest: PASS. No T3 line, so there is no T3_PULL.

## Test
tests/005cc530_test.cpp has its function renamed and its argument order swapped; the calls are reordered to match.
- It keeps HEAD's RA_FISTP harness form, like the GFPackFloat 0x00AF8D50 test.
- Under g++ it prints `005cc530_TEST PASS`.

No header changes, no `// Flags:` change, no DESCRIPTIVE_NAMES.
