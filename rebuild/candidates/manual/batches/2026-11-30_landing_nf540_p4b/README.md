# NF540 landing, part 2 (2026-11-30): 0x009B05F0 under HP31-1 (P4B)

0x009B05F0 `?CheckDependencies@CDefinitionManager@@IAEXABV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z` was pulled from
NF540's P4 (`../2026-11-30_landing_nf540_w3/README.md`) after run 1's pk stop, and is landed here alone.
- **Result:** 1 row. agree_pdb 32,291 -> 32,292.
- **Why it lands (HP31-1):**
  - It keeps HEAD's leaf-referenced NEQ strong `?InsertGrow@CFileChecksumMap@@...` copy (0x009B71B0, 203 v 248).
  - The coordinator's objdump compare maps the old and new self together. Disassembly with relocations and the symbol set are identical
    HEAD against new, except two pick-any helpers that move from the `CWideStringVector` stand-in to the STLport spelling (`begin` /
    `end`). pk reads both as `leafref n / reach n` NOADDR gained copies: HP31-1's "swapped pick-any helper" case, as in HP31's tc_overrides
    landing. Every pk row that has an address is identical HEAD against new.
  - Run 1's first compare script read the wrong column for the new self and was fixed before this decision.
- **Checks:** pre OK; land 1, 0 held; multi-target 21 -> 21; tracker exactly 1 expected move (on NF539's post rec); pk stopped by design on
  the HP31-1 copy; witness by hand: 0 missing, control 3 of 3.
