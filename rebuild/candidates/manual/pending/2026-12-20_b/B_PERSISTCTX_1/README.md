# B_PERSISTCTX_1: the text-load CPersistContext constructor (0x009BADD0) moves onto engine/CPersistContext.h with its PDB spelling, so its caller's binding reaches it

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edit; `logs/B_PERSISTCTX_1.tsv`, `logs/edits.patch`). Built at dd61ffcc7b. Gated at dd61ffcc7b: `KIT_B_PERSISTCTX_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x009BADD0 modelled CPersistContext locally with pointer / `__cdecl` parameters, so it defined
`??0CPersistContext@@QAE@PAVCStringParser@@P6AXPAVCCharString@@@Z_NPAVCDefinitionManager@@PAVCSymbolMap@@1@Z`, while its caller
0x009AE150 binds the PDB spelling `??0CPersistContext@@QAE@AAVCStringParser@@P6IXABVCCharString@@@Z_NPBVCDefinitionManager@@PBVCSymbolMap@@PAV2@@Z`
(Ego_r.pdb + FableWin.pdb), which the row never defined (group 2 wrong binding, split_fixable, T3 signature).

**Rows (3).**
- 0x009BADD0 (self respell; on B_LIST): includes `engine/CPersistContext.h` (which already declares this constructor with the PDB
  signature and carries the Ego_r layout) instead of the local model; the body is the inlined Init (0x009BA9D0) stores in the same order.
  MATCH before and after; leafeq of the constructor COMDAT under the self rename. Home form (a) (rule 3): the constructor is an inline
  body emitted as this row's pick-any COMDAT by a scaffolding placement-new helper under `#pragma inline_depth(0)` (the B_PICKHOME_1
  0x00B98A50 form), because the two rows below emit pick-any copies of it (a strong home would meet them as LNK2005; the first gate of
  this kit stopped at step 6b on exactly that). Its behaviour test (which re-implemented the class
  inline and never called the row) now calls the row's constructor through the header (members are protected there, so it checks the Ego_r layout through offsets).

- 0x009BBCC0 (CPersistContext::TransferSubComponentLoadText) and 0x009BC120 (TransferVectorOfSubComponentsLoadText), in band, not on
  B_LIST: each defined the same constructor as a strong same-TU body (retail's CPersistContext.cpp TU, where VC7.1 expands it in place).
  The definition is now `inline` (one keyword): the expansion is unchanged (objects equal but for the copy, strong -> pick-any; HAND map
  lines with old = new admit the rows), and the copy each still emits is comdat_cmp IDENTICAL to the home's. RELOCATION_MATCH, the same
  pk_all lines as HEAD.

**Headers.** None changed (the declaration was already there).

**Table.** No line: the old self spelling had no table entry and no other binder.

**Link items cleared (1 address, group 2 wrong binding).** 0x009BADD0.

**Home changes.** 0x009BADD0 becomes the pick-any home (form (a), inline + inline_depth(0) placement-new helper); the strong copies in 0x009BBCC0 and 0x009BC120 become pick-any copies, comdat_cmp IDENTICAL to the home's (no copy retired).

**Rows touched that are in band, not on B_LIST.** 0x009BBCC0 and 0x009BC120 (the strong copies of the new self); no pause file lists them.

**Moves.** See EXPECTED_MOVES.tsv (0x009BADD0 split_fixable -> agree_pdb).

**Left.** 0 lines.

## Landing
- Queue subject: `land: the text-load CPersistContext constructor 0x009BADD0 moves onto the shared CPersistContext header with its PDB spelling, so its caller 0x009AE150 binds it, 3 rows (B kit B_PERSISTCTX_1)`
- Body: `Link-first group 2 (account B, B2): 0x009BADD0 defined a local-model spelling (pointer and __cdecl parameters) while its caller binds the PDB constructor (parser by reference, __fastcall callback, const managers). The row now uses engine/CPersistContext.h, which declares that constructor; bytes unchanged (MATCH), leafeq under the self rename; its test calls the row. The home is form (a) (inline + inline_depth(0) placement-new helper) and the two same-TU strong copies in 0x009BBCC0 / 0x009BC120 become inline (pick-any, IDENTICAL). Built at dd61ffcc7b.`
