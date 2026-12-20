# B_MESHHELP_1: six STLport helper selves of the mesh / sound-bank vectors take their callers' spellings on the shared headers

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_MESHHELP_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 98e7f8020a. Gated at a0c9449aa1: `KIT_B_MESHHELP_1_GATES_PASS` (`logs/land_check.log`).
No header edit, no binder port, no new row-local model, no new per-row flag (0x00A31F20 keeps its existing catalog `/Gr`).

**Problem.** Each self was a row-local stand-in (local element / pair models, `FableFill_*` namespaces, `_global::` or `CUnproven*` catalog names) while its
callers bind the STLport 4.6 helper spelling and emit their own pick-any copy (group 2 split_unknown). Each self is now that explicit instantiation on the shared
headers; every shared pick-any COMDAT of its object is comdat_cmp IDENTICAL to each caller's HEAD object.

**Rows (6).**
- 0x00A31EC0 `std::__uninitialized_copy<C3DGeneratorObject*, C3DGeneratorObject*>` (FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26); callers
  vector<C3DGeneratorObject>::_M_insert_overflow 0x00A33C50 / ::_M_fill_insert 0x00A33F80.
- 0x00A31F20 `std::__uninitialized_fill_n<C3DGeneratorObject*, unsigned int, C3DGeneratorObject>` (catalog `/Gr` kept); same callers. Its CCharString member copy now
  relocates to the proven `??0CCharString@@QAE@ABV0@@Z` 0x0099EC30 (HAND.tsv callee pair from the local `??0CCharString@FableFill_00a31f20@@QAE@ABV01@@Z`).
- 0x00A32FB0 `std::__uninitialized_fill_n<pair<unsigned long, C3DMeshVolume>*, ...>` (FABLE_RETAIL_GROUP_REMAP_PASS29); callers
  vector<pair<unsigned long, C3DMeshVolume> >::_M_insert_overflow 0x00A34F00 / ::_M_fill_insert 0x00A35010.
- 0x00A6EE30 `std::__uninitialized_copy<pair<CCharString, C3DDummyObject>*, ...>` (UNINIT_COPY_FALSE_FASTCALL_PASS26); caller
  vector<pair<CCharString, C3DDummyObject> >::_M_insert_overflow 0x00A720E0.
- 0x00A6FE70 `std::__uninitialized_fill_n<pair<long, C3DMeshVolume>*, ...>` (GROUP_REMAP_PASS29); caller vector<pair<long, C3DMeshVolume> >::_M_insert_overflow 0x00A72CC0.
- 0x00A3FCD0 `std::__copy<pair<CCharString, CSoundBankLH*>*, ..., int>` (the header's random-access __copy is `__fastcall`); caller
  vector<pair<CCharString, CSoundBankLH*> >::erase 0x00A40CB0.
Element types from engine/C3DGeneratorObject.h, C3DMeshVolume.h, C3DDummyObject.h, CSoundBankLH.h and fable_string.h (Ego_r.pdb layouts).

**Names.** No self spelling is in a PDB name set (grep -F of the full mangled name in egor / fablewin / egod_carved: 0 each). DESCRIPTIVE.tsv adds all six, basis
`one-source:caller-binding`. ORACLE_EDITS.tsv respells the three stand-in catalog names (0x00A32FB0, 0x00A6FE70, 0x00A3FCD0 `CUnprovenSoundNameEntry_00A3FCD0`).

**Not taken (found while screening).** 0x00A6FF40 (its ~C3DMeshVolume copy differs from the caller's), 0x00A70EE0 (__destroy_aux copy differs vs 0x00A72DD0),
0x00A32020 / 0x00A6EDE0 / 0x00A85810 / 0x009FFFC0 / 0x00A00460 (no header-form candidate compiles), 0x00A2BBB0 / 0x00ADC120 / 0x00B6B700 / 0x00B6BAB0 / 0x00A37A80 (DIFFER).

**Link items cleared (group 2 wrong binding).** 0x00A31EC0, 0x00A31F20, 0x00A32FB0, 0x00A6EE30, 0x00A6FE70, 0x00A3FCD0.

**Home changes.** Each self becomes the pick-any home of its instance; the callers' copies stay (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST / out of band.** None.

**Moves.** EXPECTED_MOVES.tsv: the six selves split_unknown -> agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: six STLport helper selves of the mesh / sound-bank vectors (0x00A31EC0 .. 0x00A6FE70) take their callers' spellings on the shared headers, 6 rows, 6 tracker moves`
