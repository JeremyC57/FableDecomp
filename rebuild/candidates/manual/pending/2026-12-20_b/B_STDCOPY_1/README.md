# B_STDCOPY_1: __copy<const C3DSkeletalBoneMorph*> 0x00A45990 leaves its row-local stand-in for the shared STLport and C3DSkeletalBoneMorph headers, with the spelling its caller binds

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_STDCOPY_1.tsv`, `logs/edits.patch`). Built at 75e1363d48. Gated at 937fbf2cc4.

**Problem.** 0x00A45990 was a row-local stand-in under a made-up name (`?Copy_NamedRecord20_00a45990@@YIPAUSNamedRecord20@@...`) while its only
caller, vector<C3DSkeletalBoneMorph>::operator= 0x00A46790 (Ego_r.pdb name), binds the STLport
`??$__copy@PBVC3DSkeletalBoneMorph@@PAV1@H@std@@YIPAVC3DSkeletalBoneMorph@@PBV1@0PAV1@ABUrandom_access_iterator_tag@0@PAH@Z` spelling (probe:
split_unknown, W_nonrow_copy_pickany).

**Rows (1).**
- 0x00A45990 self respell onto that spelling: one explicit instantiation of the stlport/fable_containers.h random-access __copy over
  engine/C3DSkeletalMorph.h C3DSkeletalBoneMorph (existing FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30; Ego_r.pdb / FableWin.pdb 20-byte element, implicit
  assignment: CCharString::operator= 0x0099EFB0 from fable_string.h). Flags unchanged (none; __fastcall from the header). RELOCATION_MATCH (as at HEAD),
  pk_all NEQ 0. No row-local class model is left.
- comdat_cmp of the shared pick-any COMDATs against the caller 0x00A46790 (HEAD object, its own pre-existing local model, not edited): 2 shared / 0 differ.

**Names.** grep -F of the full spelling in egor / fablewin / egod_carved: 0 / 0 / 0 (the PDBs are Dinkumware). DESCRIPTIVE.tsv adds it
(`one-source:caller-binding`). ORACLE_EDITS.tsv renames the stand-in catalog name `_global::Copy_NamedRecord20_00a45990` to `std::__copy` (gate step 1c).
The old spelling had no binder but the self.

**Link items cleared (group 2 wrong binding).** 0x00A45990 (split_unknown -> agree_descriptive). On B_LIST.
Dropped while building (kept for later, FINDINGS): 0x00A2BBB0 (the same form grades RELOCATION_MATCH but its object emits the NEQ HEAD-debt pick-any
??4C3DMeshInfo@@QAEAAV0@ABV0@@Z, home 0x00A2B3C0) and 0x00BEE7B0 (RELOCATION_MATCH, IDENTICAL to its caller 0x00BEF510, but gate 6b: the landed
vector::_M_clear row 0x00BEF580 defines a DIFFERENT pick-any copy of the new spelling from its local model; needs that row ported first).

**Home changes.** None (the self stays the pick-any home of its instance; no copy retired).

**Rows touched that are in band, not on B_LIST / out of band.** None. In no pause file.

**Moves.** EXPECTED_MOVES.tsv: 0x00A45990 split_unknown -> agree_descriptive (the build predicts agree_std; the DESCRIPTIVE line makes it agree_descriptive).

**Left.** 0 lines.

## Landing
- Queue subject: `land: __copy<const C3DSkeletalBoneMorph*> 0x00A45990 moves from a row-local stand-in onto the shared STLport and C3DSkeletalBoneMorph headers with the spelling vector<C3DSkeletalBoneMorph>::operator= binds, 1 row, 1 tracker move`
- Body: `Link-first group 2 (account B, B2): 0x00A45990 was a row-local stand-in under a made-up name; it is now one explicit instantiation of the fable_containers.h random-access __copy over engine/C3DSkeletalMorph.h + fable_string.h, flags unchanged, RELOCATION_MATCH, pick-any copies IDENTICAL to the caller's; descriptive one-source:caller-binding name, catalog name fixed by ORACLE_EDITS. Built at 75e1363d48.`
