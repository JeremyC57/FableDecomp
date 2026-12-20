# B_C4DVEC_1: CShaderRenderManager::UpdatePixelShaderConstants (0x00989BF0) builds its static constant array from the shared C4DVector, so its vector-constructor reference binds C4DVector::C4DVector 0x00987670

Account B link-first kit (B2, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edit; `logs/B_C4DVEC_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at bb01c4dc1e. Gated at bb01c4dc1e: `KIT_B_C4DVEC_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x00989BF0 modelled the 16-byte pixel-shader constant element as a row-local `CPixelShaderConstantVector` with a strong
out-of-line empty default constructor, so the `??_H` (vector constructor iterator) reference for its `static ... constants[8]` named
`??0CPixelShaderConstantVector@@QAE@XZ`, defined strong in that row, instead of the PDB spelling `??0C4DVector@@QAE@XZ` that row
0x00987670 defines (group 2, wrong binding for 0x00987670; tag W_nonrow_copy_strong).

**Row (1).**
- 0x00989BF0 (binder respell; in band, not on B_LIST): the local struct and its strong constructor are removed; the row includes
  `engine/C4DVector.h` and uses `C4DVector` for the static array and the constants pointer. The header's inline empty default constructor
  is emitted pick-any (selection 2) with the same bytes as the home 0x00987670's pick-any copy (both `mov eax,ecx; ret`). objeq_rename
  with two map lines: the constructor reference (to 0x00987670) and the function-local static's own mangled name (`PAU...` -> `PAV...C4DVector`,
  a definition with no retail target; HAND, map only). RELOCATION_MATCH before and after. Its behaviour test
  (`rebuild/tests/00/98/..._00989bf0_test.cpp`) carried the same local struct; it now includes the header too (`.values[0..3]` read as `.X/.Y/.Z/.W`).

**Headers.** None changed.

**Table.** One delete: `??0CPixelShaderConstantVector@@QAE@XZ` at 0x00987670 (its only binder respelt). The other binder 0x00A5CB90
already spells `??0C4DVector@@QAE@XZ`.

**Link items cleared (1 address, group 2 wrong binding).** 0x00987670.

**Home changes.** None: 0x00987670 stays the pick-any home; the strong local copy in 0x00989BF0 leaves (it becomes an identical pick-any copy of the header inline).

**Rows touched that are in band, not on B_LIST.** 0x00989BF0 (the binder of the on-list item); no pause file lists it.

**Moves.** See EXPECTED_MOVES.tsv (0x00987670 split_fixable -> agree_pdb).

**Left.** 0 lines.

## Landing
- Queue subject: `land: CShaderRenderManager::UpdatePixelShaderConstants 0x00989BF0 builds its static constant array from the shared C4DVector, so its constructor reference binds C4DVector::C4DVector 0x00987670, 1 row (B kit B_C4DVEC_1)`
- Body: `Link-first group 2 (account B, B2): 0x00989BF0 carried a row-local CPixelShaderConstantVector with a strong empty constructor, so its vector-constructor reference never reached 0x00987670. The row now uses engine/C4DVector.h (inline constructor, pick-any, identical to the home's copy). One table delete. Built at bb01c4dc1e.`
