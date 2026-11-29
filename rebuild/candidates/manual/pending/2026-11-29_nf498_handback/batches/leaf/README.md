# NF498 item 5: Leaf lines for the 139 landed rows that have none

## The 139 rows
- These are the tracker's `none` rows: no `// Leaf:` line, and no usable self_symbols.tsv measurement.
- They are not the compiled, objgate-equal population the plan assumed:

| Kind | Rows | self_symbols.tsv state |
|---|---:|---|
| toolchain_library / vendor stubs (import thunks, CRT, strmbase, zlib) | 111 | 101 LIBRARY_MISMATCH (the lane lacks the import libs and vendor trees), 10 LIBRARY_MATCH whose symbol is_std() rejects |
| compiled rows | 28 | 25 DIFFER, 2 NOT_GRADED, 1 never measured |

## What lands
- **b1 (1 row, land_scripted form):** 0x00C6BE60 SAL_CalcMacroFxGains.
  - `// Leaf: ?SAL_CalcMacroFxGains@@YAXMMMMPAM@Z`.
  - vland HEAD RELOCATION_MATCH PASS = new RELOCATION_MATCH PASS.
  - objgate ALL_EQ: every non-debug section, relocations by name, external symbols and .drectve (`evidence/objgate_00c6be60.txt`).
    The tool's planted control on an unrelated object flags NEQ.
  - The graded symbol is the Leaf (verify_and_land.obj_text).
  - Purity stays retail_asm (libpk/FtoL.h).
  - The symbol is the GameCODA SDK name exactly (CODAApi.lib, OpenAL32.lib), and the landed caller 0x00C54C10 binds the same
    spelling. The row's own comment calls it "descriptive, not a PDB name". The SDK is a second source, so the descriptive_names
    line can be re-based (R498-6).
- **lib1 / lib2 / lib3 (50 + 50 + 9 rows, verdict `RULING`, R498-3):** toolchain_library stubs.
  - `// Leaf: <claim symbol>`: the symbol of the row's own `// Toolchain-library:` / `// Vendor-library:` line, i.e. what lib_verify
    proves at that address.
  - They have no object, so land_scripted cannot gate them (it needs MATCH + an object). It would hold all of them.
  - Their gates instead:
    - vland HEAD = new per row: 10 LIBRARY_MATCH, 99 LIBRARY_MISMATCH on the lane, the same both sides;
    - crawl/purity.classify toolchain_library both sides;
    - the line is comment-only, so lib_verify.parse_claim reads the same claim.
  - Apply with `naming_batch/apply_rows.py batches/leaf/libN/rows` once R498-3 says yes. They are marked `RULING` so that a
    land_scripted run does not REJECT them into T3.

## Held (29, `HELD.tsv`)
- 24 rows DIFFER against retail on the lane, recorded in self_symbols.tsv. NF498 re-graded 7 of them at HEAD: all still DIFFER.
  - A Leaf would make the tracker trust a self the grade never matched.
  - The cause is not determined per row. The 2026-11-23 measurement journal already lists 0x0082E3D0 / 0x0082E420 / 0x008ED590 as
    DIFFER in the committed gate. 0x00BF4570's row moves retail's body into helpers in a candidates/*.h header (316 v 4431 bytes).
    Holding on non-MATCH goes past the brief's gate (HEAD = new) and is ruling R498-10; the 24 are a grade-repair finding.
- 0x00BF8810: HP3's lock (and DIFFER).
- 0x004D5AAA: RELOCATION_MATCH, but its graded self is the flattened stand-in `?CTCTavernGameCardBlackjack_Alloc@@YI...`. The
  caller binds the PDB `?Alloc@CTCTavernGameCardBlackjack@@SI...`, so a Leaf would turn an agree_pdb address into a new split. It is
  a T3 self respell instead.
- 0x009F9EE0: RELOCATION_MATCH, but TCC_FAIL (the test compile times out on the lane). Its self is the stand-in
  CTexturePreallocatedView while a caller binds CTexture, so a Leaf would surface a split (T3).
- 0x00CB0C10 / 0x00F3FE0A: two import thunks for one symbol `_timeSetEvent@20`. Leaves on both hit the shared-name rule (R498-4).

## Tracker dry run (`TRACKER_DRYRUN.txt`, sandbox overlay of b1 + lib1-3 against the same snapshot)
- unmeasured 102 -> **18**.
- Leaf `none` 139 -> **29**.
- Moves: 75 unmeasured -> agree_std, 3 -> agree_pdb, 6 -> agree_unverified (the strmbase adjustor thunks `W..@AG`, which are not in
  the PDB sets).
- **0 new splits**; no other address moves.
- With b1 alone, there are 0 status moves: 0x00C6BE60 was already measured through its caller.
- The dry run was re-run at HEAD 453dafb731 (`work/st_453` v `work/st_453f`), with the same result. The 110 row files still equal the
  current landed sources plus the one Leaf line.
