# PLAN5 kit P4A_CPU2: the CPersistTraits<> unit's short / signed char / unsigned long homes become pick-any header inlines, 3 tracker moves

PLAN5 agent A, round 18 (2026-12-17). The CPersistTraits<> unit by the coordinator's rulings (S2_SUBDEF-4 for header-inline member
specializations, EXTRA_RULES; round-18 rulings (1) `_K` held, (2) FABLE_RETAIL_CPERSISTTRAITS_ULONG_TRANSFEROUT_SIZE).

- **Queue subject:** `land: P4A_CPU2, CPersistTraits<short / signed char / unsigned long> homes take their PDB spellings as pick-any header inlines and CThing's binary save / load use them, 3 tracker moves (PLAN5 kit P4A_CPU2)`
- **Body:** `engine/CPersistTraits.h gains two guarded, off-by-default opt-ins: FABLE_RETAIL_CPERSISTTRAITS_NARROW_BINARYIN (the signed char / short TransferBinaryIn member specializations, 0x004C84B0's text) and FABLE_RETAIL_CPERSISTTRAITS_ULONG_TRANSFEROUT_SIZE (nested under TRANSFEROUT: the unsigned long TransferOut as an explicit specialization between optimize("s") pragmas, since VC7.1 takes a template instance's mode at the end of the TU). Homes 0x004CBC70 / 0x004CBD50 / 0x005D8185 drop their row-local models and emit pick-any through the address-taking scaffolding helper (r16's form); CThing::SaveBinary 0x004C84B0 and ConstructFromBinarySave 0x004CA390 drop their strong short / signed char / bool definitions for the header inlines (bool: the existing BOOL_CLASS + BOOL_BINARYIN_NOINLINE, as home 0x00403EB0), leaves LEAFEQ unchanged, the _K definition unchanged (strong). 0x0040F970 takes the full header with the size opt-in: its unreferenced TransferOut<unsigned long> copy goes from DIFFERENT (31 B speed) to comdat_cmp IDENTICAL with 0x005D8978's (30 B), leaf LEAFEQ. The three size-mode GFSerialiseMapBinaryIn<bool, ..> rows 0x0045DF5E / 0x0045E37F / 0x0045EC72 compile their same-TU bool reader copy in the default speed mode (pragma reset around the non-template member, size mode re-stated after): their referenced copies go from DIFFERENT (99 B) to comdat_cmp IDENTICAL with home 0x00403EB0 (114 B), leaves LEAFEQ (S2_SELFIX-5: gate run 1 stopped on them at the 0x004C84B0 / 0x004CA390 bool selection change). 0x0044B890 / 0x00619130 to T3 (S2_SELFIX-5, caller 0x0057F9E9).`

## Tracker moves: 3
| address | from | to | name |
|---|---|---|---|
| 0x004CBC70 | split_fixable | agree_pdb | `?TransferBinaryIn@?$CPersistTraits@F@@QAEXAAVCMemoryDataInputStream@@AAF@Z` |
| 0x004CBD50 | split_fixable | agree_pdb | `?TransferBinaryIn@?$CPersistTraits@C@@QAEXAAVCMemoryDataInputStream@@AAC@Z` |
| 0x005D8185 | split_fixable | agree_pdb | `?TransferOut@?$CPersistTraits@K@@QAEXAAVCPersistContext@@AAVCCharString@@ABK@Z` |

## Lane proofs (objects compiled from the same root path)
- comdat_cmp 004CBC70 v 004C84B0 / 004CA390 copies (short): IDENTICAL; 004CBD50 v 004C84B0 (signed char): IDENTICAL; 005D8185 v 005D8978: IDENTICAL; 0040F970 copy v 005D8978: IDENTICAL.
- 004C84B0 / 004CA390 HEAD v kit: short / signed char / bool COMDATs bytes + relocations same, selection 1 -> 2 only; bool IDENTICAL to home 0x00403EB0's; `_K` IDENTICAL including selection 1 (004C84B0).
- LEAFEQ PASS: 004C84B0 (1070 B), 004CA390 (1430 B), 0040F970 (30 B), 005D8185 (30 B, old self -> new self).
- 0x0045DF5E / 0x0045E37F / 0x0045EC72: bool copy v 0x00403EB0 IDENTICAL (was 99 v 114 B); LEAFEQ PASS (179 / 175 / 179 B).
- pragscan: 0x005D8185 sets `optimize("s")` and re-states it after its includes; 0x0040F970 sets none.

## LEFT
- 0x0044B890 / 0x00619130: T3 (caller port 0x0057F9E9 replaces that row's whole stream model).
- 0x007E3820 / 0x007E3930: binders 0x00F33480 / 0x00F334A0 define same-TU strong stand-in bodies of the readers (the tail-jump shape), so a self respell collides; needs the readers' header body.
- 0x004B85D0: binder 0x00569B30 carries an in-class noinline stand-in copy; 0x0040FE60 (28 definers) and 0x00452335 (004E89F7): need the pick-any home route and a copy census.
